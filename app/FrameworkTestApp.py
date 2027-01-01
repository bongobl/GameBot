import pygame, threading, time, ctypes, tkinter as tk
from ctypes import *
import GameBotPackage as gb

def runShapesLatticeTest():

    gameBotFramework = window.framework

    keyboardEventCreationReply = gb.EventCreationReply()

    window.manageKeyboardCallback("u", True)
    gameBotFramework.CreateUIEvent(keyboardEventCreationReply, gb.UIEventCreationParams(keysym=b"u", onPress=True))
    window.manageKeyboardCallback("u", True)
    gameBotFramework.CreateUIEvent(keyboardEventCreationReply, gb.UIEventCreationParams(keysym=b"u", onPress=False))

    window.manageKeyboardCallback("Up", True)
    gameBotFramework.CreateUIEvent(keyboardEventCreationReply, gb.UIEventCreationParams(keysym=b"Up", onPress=True))

    window.manageKeyboardCallback("Down", True)
    gameBotFramework.CreateUIEvent(keyboardEventCreationReply, gb.UIEventCreationParams(keysym=b"Down", onPress=True))

    window.manageKeyboardCallback("Left", True)
    gameBotFramework.CreateUIEvent(keyboardEventCreationReply, gb.UIEventCreationParams(keysym=b"Left", onPress=True))

    
    window.manageKeyboardCallback("Right", True)
    gameBotFramework.CreateUIEvent(keyboardEventCreationReply, gb.UIEventCreationParams(keysym=b"Right", onPress=True))

    window.manageKeyboardCallback("Right", True)
    gameBotFramework.CreateUIEvent(keyboardEventCreationReply, gb.UIEventCreationParams(keysym=b"Right", onPress=False))

    gameBotFramework.CreateUIEvent(keyboardEventCreationReply, gb.UIEventCreationParams(isMouse = True, buttonNum=1, onPress=True))
    gameBotFramework.CreateUIEvent(keyboardEventCreationReply, gb.UIEventCreationParams(isMouse = True, buttonNum=3, onPress=False))

    print(keyboardEventCreationReply)

    plainReply = gb.PlainReply()
    gameBotFramework.DeleteEvent(plainReply, b"KeyPress-Right")
    window.manageKeyboardCallback("Right", False)
    gameBotFramework.DeleteEvent(plainReply, b"KeyRelease-Right")
    window.manageKeyboardCallback("Right", False)

    input("Press Enter")

    transformReply = gb.TransformReply();
    if not gameBotFramework.GetCameraTransform(transformReply):
        print(f"GameBot framework error: {transformReply.message.decode('utf-8')}")
    else:
        print(f"GameBot framework success: {transformReply.message.decode('utf-8')}")
        print(f"camera scaleX = {transformReply.transform.scale * transformReply.cameraWidthFromHeight}, scaleY = {transformReply.transform.scale}")

    dimX = 8
    dimY = 6
    spacingX = 2.4
    spacingY = 1.3

    startX = (dimX - 1) / 2 * spacingX
    startY = (dimY - 1) / 2 * spacingY

    addEntityReply = gb.AddEntityReply()

    for i in range(dimY):
        for j in range(dimX):

            if not gameBotFramework.AddEntity(
                addEntityReply,
                gb.EntityData(
                    entityType = gb.EntityType.ELLIPSE, 
                    transform = gb.Transform(position = gb.Vec2(x = j * spacingX - startX, y = i * spacingY - startY), orientation = 0, scale = 1),
                    color = gb.Color(red = 1, green = 0, blue = 0, alpha = 1),
                    zOrder = -1,
                    ellipse = gb.EllipseData(halfExtents = gb.Vec2(0.5, 0.35))
                )
            ):
                print(f"GameBot framework: {addEntityReply.message.decode('utf-8')}")
    
    entityDataReply = gb.EntityDataReply()
    input("Press Enter")
    if gameBotFramework.GetEntityData(entityDataReply, gb.EntityQuerySpec(entityId=26)):
        entity26Pos = entityDataReply.entityData.transform.position;
        print(f"Found entity: pos = ({entity26Pos.x}, {entity26Pos.y})")
    else:
        print(f"GameBot framework: {entityDataReply.message.decode('utf-8')}")

    if not gameBotFramework.RemoveEntity(plainReply, 26):
        print(f"GameBot framework: {plainReply.message.decode('utf-8')}")

    if not gameBotFramework.GetEntityData(entityDataReply, gb.EntityQuerySpec(entityId=26)):
        print(f"Correct not-found entity: {entityDataReply.message.decode('utf-8')}")

    input("Press Enter")
    if not gameBotFramework.RemoveAllEntities(plainReply):
        print(f"GameBot framework: {plainReply.message.decode('utf-8')}")

    input("Press Enter")
    for i in range(dimY):
        for j in range(dimX):
            if not gameBotFramework.AddEntity(
                addEntityReply,
                gb.EntityData(
                    entityType = gb.EntityType.RECTANGLE, 
                    transform = gb.Transform(position = gb.Vec2(x = j * spacingX - startX, y = i * spacingY - startY), orientation = 0, scale = 1),
                    color = gb.Color(red = 0, green = 1, blue = 1, alpha = 1),
                    zOrder = -1,
                    rectangle = gb.RectangleData(halfExtents = gb.Vec2(0.5, 0.35))
                )
            ):
                print(f"GameBot framework: {addEntityReply.message.decode('utf-8')}")
    
    input("Press Enter")
    if not gameBotFramework.ModifyEntity(
        plainReply,
        gb.EntityData(
            entityType = gb.EntityType.ELLIPSE, 
            transform = gb.Transform(position = gb.Vec2(x = 3, y = 2)),
            color = gb.Color(red = 1, green = 0, blue = 0, alpha = 1),
            zOrder = 47,
            ellipse = gb.EllipseData(halfExtents = gb.Vec2(1, 0.7)),
            entityId = 57,
            fieldsToModify = gb.EntityDataModifiable.TYPE | gb.EntityDataModifiable.COLOR | gb.EntityDataModifiable.POSITION | gb.EntityDataModifiable.Z_ORDER,
        )
    ):
        print(f"GameBot framework: {plainReply.message.decode('utf-8')}")

    input("Press Enter")
    if not gameBotFramework.RemoveEntity(plainReply, 57):
        print(f"GameBot framework: {plainReply.message.decode('utf-8')}")

    input("Press Enter")
    if not gameBotFramework.RemoveAllEntities(plainReply):
        print(f"GameBot framework: {plainReply.message.decode('utf-8')}")

    input("Press Enter")
    for i in range(dimY):
        for j in range(dimX):
            if not gameBotFramework.AddEntity(
                addEntityReply,
                gb.EntityData(
                    entityType = gb.EntityType.TRIANGLE, 
                    transform = gb.Transform(position = gb.Vec2(x = j * spacingX - startX, y = i * spacingY - startY), orientation = 0, scale = 1),
                    color = gb.Color(red = 1, green = 1, blue = 0, alpha = 1),
                    zOrder = -1,
                    triangle = gb.TriangleData(
                        point1 = gb.Vec2(-0.5, 0.35), 
                        point2 = gb.Vec2(-0.5, -0.35), 
                        point3 = gb.Vec2(0.5, 0)
                    )
                )
            ):
                print(f"GameBot framework: {addEntityReply.message.decode('utf-8')}")
    
    input("Press Enter")
    if not gameBotFramework.RemoveAllEntities(plainReply):
        print(f"GameBot framework: {plainReply.message.decode('utf-8')}")


def runEntityParentingTest():
    
    gameBotFramework = window.framework

    addEntityReply = gb.AddEntityReply()
    plainReply = gb.PlainReply();

    if not gameBotFramework.AddEntity(
        addEntityReply,
        gb.EntityData(
            entityType = gb.EntityType.ELLIPSE, 
            transform = gb.Transform(position = gb.Vec2(x = 2.5, y = 1), orientation = 0, scale = 1),
            color = gb.Color(red = 1, green = 0, blue = 0, alpha = 1),
            ellipse = gb.EllipseData(halfExtents = gb.Vec2(3, 2))
        )
    ):
        print(f"GameBot framework: {addEntityReply.message.decode('utf-8')}")
    ellipseId = addEntityReply.entityId

    input("Press Enter")
    if not gameBotFramework.AddEntity(
        addEntityReply,
        gb.EntityData(
            entityType = gb.EntityType.RECTANGLE, 
            transform = gb.Transform(position = gb.Vec2(x = -20, y = -4), orientation = 0, scale = 1),
            color = gb.Color(red = 1, green = 0, blue = 1, alpha = 1),
            rectangle = gb.RectangleData(halfExtents = gb.Vec2(2, 1.5)),
            parentEntityId = ellipseId,
            transformSpace = gb.TransformSpace.WORLD
        )
    ):
        print(f"GameBot framework: {addEntityReply.message.decode('utf-8')}")
    rectangleId = addEntityReply.entityId;

    input("Press Enter")
    if not gameBotFramework.AddEntity(
        addEntityReply,
        gb.EntityData(
            entityType = gb.EntityType.TRIANGLE, 
            transform = gb.Transform(position = gb.Vec2(x = 8, y = -5), orientation = 0, scale = 1),
            color = gb.Color(red = 0.5, green = 1, blue = 0.5, alpha = 1),
            zOrder = -1,
            triangle = gb.TriangleData(
                point1 = gb.Vec2(-1, 0.7), 
                point2 = gb.Vec2(-1, -0.7), 
                point3 = gb.Vec2(1, 0)
            ),
            parentEntityId = rectangleId
        )
    ):
        print(f"GameBot framework: {addEntityReply.message.decode('utf-8')}")

    triangleId = addEntityReply.entityId;

    input("Press Enter")
    if not gameBotFramework.ModifyEntity(
        plainReply,
        gb.EntityData(
            entityId = triangleId,
            parentEntityId = ellipseId,
            fieldsToModify = gb.EntityDataModifiable.PARENT,
        )
    ):
        print(f"GameBot framework: {plainReply.message.decode('utf-8')}")

def runNodeGraphTest():

    gameBotFramework = window.framework

    addEntityReply = gb.AddEntityReply()
    plainReply = gb.PlainReply()
    nodeCreationReply = gb.NodeCreationReply()

    input("Press Enter")
    if not gameBotFramework.AddEntity(
        addEntityReply,
        gb.EntityData(
            entityType = gb.EntityType.ELLIPSE, 
            transform = gb.Transform(position = gb.Vec2(x = -2.5, y = 3.26), orientation = 0, scale = 1),
            color = gb.Color(red = 1, green = 0, blue = 0, alpha = 1),
            ellipse = gb.EllipseData(halfExtents = gb.Vec2(3, 2)),
            transformSpace = gb.TransformSpace.WORLD
        )
    ):
        print(f"GameBot framework: {addEntityReply.message.decode('utf-8')}")

    ellipseId = addEntityReply.entityId

    input("Press Enter")
    if not gameBotFramework.AddEntity(
        addEntityReply,
        gb.EntityData(
            entityType = gb.EntityType.RECTANGLE, 
            transform = gb.Transform(position = gb.Vec2(x = 12, y = -4), orientation = 0, scale = 1),
            color = gb.Color(red = 1, green = 0, blue = 1, alpha = 1),
            rectangle = gb.RectangleData(halfExtents = gb.Vec2(2, 1.5)),
            transformSpace = gb.TransformSpace.WORLD
        )
    ):
        print(f"GameBot framework: {addEntityReply.message.decode('utf-8')}")

    rectangleId = addEntityReply.entityId;

    gameBotFramework.CreateStateNodeFromEntity(nodeCreationReply, True, ellipseId, gb.EntityState.LOCAL_POSITION_X)
    nodeAId = nodeCreationReply.nodeId;
    gameBotFramework.CreateStateNodeFromEntity(nodeCreationReply, False, rectangleId, gb.EntityState.LOCAL_POSITION_X)
    nodeBId = nodeCreationReply.nodeId;

    input("Press Enter")
    if not gameBotFramework.LinkNodes(plainReply, nodeAId, nodeBId, gb.NodeInputPort.ONLY):
        print(f"GameBot framework: {plainReply.message.decode('utf-8')}")


if __name__ == "__main__":

    ttt = gb.Transform()
    # create UI
    window = gb.Window(name = "Framework Test App", windowSize="1920x1480")    
    
    testThread = threading.Thread(target = runNodeGraphTest)
    testThread.start()

    # run UI
    window.onFrameUpdate()
    window.mainloop()
 
    testThread.join()

    window.cleanUp()