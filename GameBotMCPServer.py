"""GameBot MCP server.

A stdio-based Model Context Protocol server. The Claude host app spawns this
process on startup and communicates with it over stdin/stdout, so nothing here
should print to stdout directly (that stream is the protocol channel). Use the
`logging` module, which writes to stderr, for any diagnostics.
"""

import socket
import pythonPackage as gb

import logging
import ctypes
from ctypes import *
from typing import Annotated, Literal
from pydantic import Field
from fastmcp import FastMCP
from fastmcp.exceptions import ToolError

# Logs go to stderr; stdout is reserved for the MCP protocol.
logging.basicConfig(level=logging.INFO)
logger = logging.getLogger("gamebot")


mcp = FastMCP(
    "GameBot",
    instructions=(
        "This server connects to an active GameBot app instnace and tells it to draw whatever the user wishes. "
        "With every shape you draw, you specify a Transform describing its position, orientation and scale "
        "in the 2D world, in addition you can also query the camera Transform to see what the user is currently looking at"
    ),
)

def connectToGameBotApp() -> bool:

    global connToServer
    
    try:
        connToServer = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        connToServer.connect((gb.HOST_IP, gb.PORT))
        logger.info(f"Connecting to GameBot app")
    except (TimeoutError, ConnectionRefusedError) as e:
        logger.info(f"Connection attempt failed: {e}\nTrying again...")
        connToServer.close()
        return False
    
    return True

def disconnectFromGameBotApp():

    commIn = gb.Command.Disconnecting
    commandBuffer = bytes(commIn.value.to_bytes(gb.COMMAND_SIZE))

    try:
        connToServer.sendall(commandBuffer)
    except ConnectionResetError as e:
        logger.error(f"Note: disconnecting failed: ConnectionResetError: {e}\n\n")
    finally:
        connToServer.close()

def communicateWithApp(
    command: gb.Command, 
    params, 
    ReplyType: type, 
    connectAtStart = True, 
    disconnectAtEnd = True):

    logger.info(f"To server: {params}")

    # connect to app
    if connectAtStart:
        if not connectToGameBotApp():
            raise ToolError("communicateWithApp(): Failed to connect to GameBot app")

    # send data (command and optionally params) to app
    if command is not None:
        # send command
        commandBuffer = bytes(command.value.to_bytes(gb.COMMAND_SIZE))
        sendStatus, sendResultMessage = gb.sendMessage(buffer = commandBuffer, connection = connToServer)
        if not sendStatus:
            logger.error(f"Error sending command buffer to server: {sendResultMessage}\n\n")
            disconnectFromGameBotApp()
            raise ToolError(f"communicateWithApp(): Failed to send command buffer to GameBot app: {sendResultMessage}")

    # send params if required
    if params is not None:
        paramsBuffer = bytes(params)
        sendStatus, sendResultMessage = gb.sendMessage(buffer = paramsBuffer, connection = connToServer)

        if not sendStatus:
            logger.error(f"Error sending params buffer to server: {sendResultMessage}\n\n")
            disconnectFromGameBotApp()
            raise ToolError(f"communicateWithApp(): Failed to send params buffer to GameBot app: {sendResultMessage}")

    # receive reply
    if ReplyType is not None:
        replyBuffer = bytearray()
    
        # wait here and receive message from client
        success, errorMessage = gb.receiveMessage(buffer = replyBuffer, connection = connToServer, size = ctypes.sizeof(ReplyType))
        if not success:
            # log error message and return to connecting state
            logger.error(errorMessage)
            disconnectFromGameBotApp()
            raise ToolError("communicateWithApp(): Failed to receive reply from GameBot app")
    
        # deserialize client message and log
        reply = ReplyType.from_buffer_copy(replyBuffer)
        logger.info(f"From server: {reply}")

    # disconnect from app
    if disconnectAtEnd:
        disconnectFromGameBotApp()

    return reply

@mcp.tool()
def setCameraTransform(
    transform: Annotated[gb.TransformMCPPayload, Field(description = f"specifies the new transform of the camera.")],
) -> gb.PlainReplyMCPPayload:
    """sets the transform of the camera, note the scale determines the camera view rectangle's half Y extent
    where the halfX extent is then internally determined by the screen aspect ratio
    """

    transformRaw = gb.Transform()
    transformRaw.fromMCPPayload(transform)

    logger.info(f"To server: {transformRaw}")

    return communicateWithApp(gb.Command.SetCameraTransform, transformRaw, gb.PlainReply).toMCPPayload()

@mcp.tool()
def getCameraTransform() -> gb.CameraTransformReplyMCPPayload:
    """
    returns the rectangle representing the camera's world transform. Note that the "scale" parameter denotes the
    half Y extent of the camera in world units where the half X extent can be obtained from multiplying that by the 
    returned widthFromHeight value
    """

    return communicateWithApp(gb.Command.GetCameraTransform, None, gb.TransformReply).toCameraMCPPayload()

@mcp.tool()
def addEntity3(
    transform: Annotated[gb.TransformModelForEntityAdding, Field(description = f"the transform of this new entity")],
    color: Annotated[gb.ColorMCPPayload, Field(description = f"specifies the color to draw this shape")],
    zOrder: Annotated[int, Field(description = f"the Z order, {gb.Z_ORDER_DOC}")],
    shape: Annotated[gb.ShapeDataUnionMCPPayload, Field(description = gb.SHAPE_DATA_UNION_DOC)],
    parentEntityId: Annotated[int, Field(description = f"the id of the entity that will be this new one's parent in the scene graph entity hierarchy, set it to 0 to put it directly under the world")],
):

    """
    Places a new entity within the world
    """
    entityParams = gb.EntityData()
    entityParams.fromAddEntityMCPPayload(transform, color, zOrder, shape, parentEntityId)
    
    return communicateWithApp(gb.Command.AddEntity, entityParams, gb.AddEntityReply).toMCPPayload()

@mcp.tool()
def modifyEntity3(
    entityId: Annotated[int, Field(description = "The id of the entity to modify")],
    shapeType: Annotated[gb.EntityTypeMCPPayload, Field(description = "an optional new shape to set for the entity")] = None,
    position: Annotated[gb.ModifyPositionModel, Field(description = "an optional new position of the transform to set for the entity")] = None,
    orientation: Annotated[gb.ModifyOrientationModel, Field(description = "an optional new orientation of the transform to set for the entity")] = None,
    scale: Annotated[gb.ModifyScaleModel, Field(description = "an optional new scale of the transform to set for the entity")] = None,
    transformSpace: Annotated[gb.TransformSpaceModelForModifying, Field(description = gb.MODIFY_TRANSFORM_DESC)] = None, 
    color: Annotated[gb.ColorMCPPayload, Field(description = "an optional new color to set for the entity")] = None,
    zOrder: Annotated[int, Field(description = f"an optional new zOrder to set for the entity, {gb.Z_ORDER_DOC}")] = None,
    halfExtents: Annotated[gb.Vec2MCPPayload, Field(description = "optional new half extents to set for an ellipse/rectangle entity")] = None,
    trianglePoint1: Annotated[gb.Vec2MCPPayload, Field(description = "optional new 'point1' to set for a triangle entity")] = None,
    trianglePoint2: Annotated[gb.Vec2MCPPayload, Field(description = "optional new 'point2' to set for a triangle entity")] = None,
    trianglePoint3: Annotated[gb.Vec2MCPPayload, Field(description = "optional new 'point3' to set for a triangle entity")] = None,
    newParent: Annotated[gb.ReparentModel, Field(description = "an optional new parent of this entity")] = None,
):
    """
    Use this function to modify various properties of existing entities given its id. All fields apart from 'entityId' are optional
    meaning they remain the same if you don't provide values for them. The shape specific parameters {halfExtents, trianglePoint<N>}
    will only be applied if the existing entity is of that shape, you will receive an error message if not. To change the shape entirely
    with fresh parameters, use the 'shapeType' parameter, you must then provide its shape specific parameters.
    """

    entityParams = gb.EntityData()
    reply = entityParams.fromModifyEntityMCPPayload(
        entityId, shapeType, position, orientation, scale, transformSpace, color, zOrder, 
        halfExtents, trianglePoint1, trianglePoint2, trianglePoint3, 
        newParent)

    if not reply.success:
        return reply

    return communicateWithApp(gb.Command.ModifyEntity, entityParams, gb.PlainReply).toMCPPayload()

@mcp.tool()
def getEntityData0(
    entityId: Annotated[int, Field(description = "The id of the entity to get info on")],
    transformSpace: Annotated[gb.TransformSpaceModel, Field(description = "choose 'local' to obtain the transform in local space, and 'world' to obtain it in world space'")]
):
    """
    Returns data on an entity given its id
    """

    querySpec = gb.EntityQuerySpec()
    querySpec.fromMCPArgs(entityId, transformSpace)

    return communicateWithApp(gb.Command.GetEntityData, querySpec, gb.EntityDataReply).toMCPPayload()

@mcp.tool()
def queryScene0(
    transformSpace: Annotated[gb.TransformSpaceModel, Field(description = "choose 'local' to obtain all the entity transforms in local space, and 'world' to obtain them in world space'")]
):
    
    """
    Return the scene's current state containing the camera transform and data on all entities
    """

    # tell app to make a snapshot of the scene, it will immediately return to us the number of entities
    transformSpaceRaw = ctypes.c_uint8(gb.TransformSpace.LOCAL if (transformSpace == "local") else gb.TransformSpace.WORLD)
    fetchNumEntitiesReply = communicateWithApp(gb.Command.GetSceneSnapshot, transformSpaceRaw, gb.NumEntitiesReply, disconnectAtEnd = False)

    if not fetchNumEntitiesReply.success:
        disconnectFromGameBotApp() # prev call to communicateWithApp did not disconnect so we must call it manually here
        return gb.PlainReplyMCPPayload(success = False, message = fetchNumEntitiesReply.message.decode('utf-8'))

    # use numEntities to define snapshot payload that it will send us next
    class SceneSnapshotReply(ctypes.Structure):
        _fields_ = [
            ("success", ctypes.c_bool),
            ("message", ctypes.c_char * gb.MAX_REPLY_MESSAGE_LENGTH),
            ("cameraTransform", gb.Transform),
            ("cameraWidthFromHeight", ctypes.c_float), # only used when getting camera transform
            ("entitiesData", gb.EntityData * fetchNumEntitiesReply.numEntities),
        ]

        def __str__(self):
            return f"(SceneSnapshotReply: success = {self.success}, message = {self.message.decode('utf-8')}, entitiesData = <Entity Data>)"

    # receive snapshot payload from app
    sceneSnapshotReply = communicateWithApp(None, None, SceneSnapshotReply, connectAtStart = False)
    
    if not sceneSnapshotReply.success:
        return gb.PlainReplyMCPPayload(success = False, message = sceneSnapshotReply.message.decode('utf-8'))

    # produce json representation of entity array
    parsedEntities = []
    for entityRaw in sceneSnapshotReply.entitiesData:
        if entityRaw.entityType == gb.EntityType.NULL:
            entityModel = {
                "entityId": entityRaw.entityId, 
                "shape": "null",
                "transform": {"position": {"x": entityRaw.transform.position.x, "y": entityRaw.transform.position.y}, "orientation": entityRaw.transform.orientation, "scale": entityRaw.transform.scale},
                "color": {"red": entityRaw.color.red, "green": entityRaw.color.green, "blue": entityRaw.color.blue, "alpha": entityRaw.color.alpha},
                "zOrder": entityRaw.zOrder,
                "parentEntityId": entityRaw.parentEntityId,
            }
            parsedEntities.append(entityModel)
        elif entityRaw.entityType == gb.EntityType.ELLIPSE:
            entityModel = {
                "entityId": entityRaw.entityId, 
                "shape": "ellipse",
                "transform": {"position": {"x": entityRaw.transform.position.x, "y": entityRaw.transform.position.y}, "orientation": entityRaw.transform.orientation, "scale": entityRaw.transform.scale},
                "color": {"red": entityRaw.color.red, "green": entityRaw.color.green, "blue": entityRaw.color.blue, "alpha": entityRaw.color.alpha},
                "zOrder": entityRaw.zOrder,
                "parentEntityId": entityRaw.parentEntityId,
                "halfExtents": {"x": entityRaw.ellipse.halfExtents.x, "y": entityRaw.ellipse.halfExtents.y},
            }
            parsedEntities.append(entityModel)
        elif entityRaw.entityType == gb.EntityType.RECTANGLE:
            entityModel = {
                "entityId": entityRaw.entityId, 
                "shape": "rectangle",
                "transform": {"position": {"x": entityRaw.transform.position.x, "y": entityRaw.transform.position.y}, "orientation": entityRaw.transform.orientation, "scale": entityRaw.transform.scale},
                "color": {"red": entityRaw.color.red, "green": entityRaw.color.green, "blue": entityRaw.color.blue, "alpha": entityRaw.color.alpha},
                "zOrder": entityRaw.zOrder,
                "parentEntityId": entityRaw.parentEntityId,
                "halfExtents": {"x": entityRaw.rectangle.halfExtents.x, "y": entityRaw.rectangle.halfExtents.y},
            }
            parsedEntities.append(entityModel)
        elif entityRaw.entityType == gb.EntityType.TRIANGLE:
            entityModel = {
                "entityId": entityRaw.entityId, 
                "shape": "triangle",
                "transform": {"position": {"x": entityRaw.transform.position.x, "y": entityRaw.transform.position.y}, "orientation": entityRaw.transform.orientation, "scale": entityRaw.transform.scale},
                "color": {"red": entityRaw.color.red, "green": entityRaw.color.green, "blue": entityRaw.color.blue, "alpha": entityRaw.color.alpha},
                "zOrder": entityRaw.zOrder,
                "parentEntityId": entityRaw.parentEntityId,
                "point1": {"x": entityRaw.triangle.point1.x, "y": entityRaw.triangle.point1.y},
                "point2": {"x": entityRaw.triangle.point2.x, "y": entityRaw.triangle.point2.y},
                "point3": {"x": entityRaw.triangle.point3.x, "y": entityRaw.triangle.point3.y},
            }
            parsedEntities.append(entityModel)
        else:
            raise ToolError(f"queryScene(): Received an unknown entity type value {entityRaw.entityType} ")

    # construct final json model for harness
    snapshotModel = gb.SceneDataReplyModel(
        success = True, 
        message = "Scene queried successfully", 
        cameraTransform = sceneSnapshotReply.cameraTransform.toMCPPayload(),
        cameraWidthFromHeight = sceneSnapshotReply.cameraWidthFromHeight,
        numEntities = fetchNumEntitiesReply.numEntities, 
        entities = parsedEntities
    )

    return snapshotModel

@mcp.tool()
def removeEntity(
    entityId: Annotated[int, Field(description = "The id of the entity to remove")],
) -> gb.PlainReplyMCPPayload:
    """
    Allows entity removal given its id
    """

    entityIdRaw = ctypes.c_uint64(entityId)
    return communicateWithApp(gb.Command.RemoveEntity, entityIdRaw, gb.PlainReply).toMCPPayload()

@mcp.tool()
def removeAllEntities() -> gb.PlainReplyMCPPayload:
    """clears the world of all spawned entities"""

    return communicateWithApp(gb.Command.RemoveAllEntities, None, gb.PlainReply).toMCPPayload()

# TODO add information on events to the doc
@mcp.tool()
def createKeyboardEvent(
    keySymbol: Annotated[str, Field(description = "tcl based symbol for the key for which to create the event")],
    keyAction: Annotated[gb.UIActionModel, Field(description = "choose 'onPress' for the event to happen when the user presses the key, choose 'onRelease' for it to happen when they release the key")]
):
    """
    Creates a keyboard event given a key symbol representing the key the event is for. GameBot uses TCL to handle keyboard input. Take a look at 
    https://www.tcl-lang.org/man/tcl8.4/TkCmd/keysyms.htm for all the keysym strings.
    """

    params = gb.UIEventCreationParams()
    params.fromMCPArgs(isMouse = False, keysymStr = keySymbol, uiActionMod = keyAction)

    return communicateWithApp(gb.Command.CreateUIEvent, params, gb.UIEventCreationReply).toMCPPayload()

@mcp.tool()
def createMouseEvent0(
    mouseButton: Annotated[gb.MouseButtonModel, Field(description = "which mouse button for which to create the event")],
    keyAction: Annotated[gb.UIActionModel, Field(description = "choose 'onPress' for the event to happen when the user presses the button, choose 'onRelease' for it to happen when they release the button")]
):
    """
    Creates a mouse button event given the number specifying which of the three buttons to create. 
    """

    params = gb.UIEventCreationParams()
    params.fromMCPArgs(isMouse = True, mouseButtonMod = mouseButton, uiActionMod = keyAction)

    return communicateWithApp(gb.Command.CreateUIEvent, params, gb.UIEventCreationReply).toMCPPayload()

@mcp.tool()
def deleteEvent(
    eventKey: Annotated[str, Field(description = "unique event key for event to delete")],
):

    """
    Delete an event given its unique event key
    """
    EventKeyT = ctypes.c_char * gb.MAX_EVENT_KEY_LENGTH
    eventKeyRaw = EventKeyT()
    eventKeyRaw.value = eventKey.encode('utf-8')
    return communicateWithApp(gb.Command.DeleteEvent, eventKeyRaw, gb.PlainReply).toMCPPayload()

if __name__ == "__main__":
    mcp.run()
