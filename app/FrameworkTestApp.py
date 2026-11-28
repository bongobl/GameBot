import pygame, threading, time, ctypes, tkinter as tk
from ctypes import *
import GameBotPackage as gb

def runShapesLatticeTest():

    imageWriter = window.framework

    input("Press Enter")

    transformReply = gb.TransformReply();
    if not imageWriter.GetCameraTransform(transformReply):
        print(f"ImageWriter: {transformReply.message.decode('utf-8')}")
    else:
        print(f"ImageWriter success: {transformReply.message.decode('utf-8')}")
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

            if not imageWriter.AddEntity(
                addEntityReply,
                gb.EntityData(
                    entityType = gb.EntityType.ELLIPSE, 
                    transform = gb.Transform(position = gb.Vec2(x = j * spacingX - startX, y = i * spacingY - startY), orientation = 0, scale = 1),
                    color = gb.Color(red = 1, green = 0, blue = 0, alpha = 1),
                    zOrder = -1,
                    ellipse = gb.EllipseData(halfExtents = gb.Vec2(0.5, 0.35))
                )
            ):
                print(f"ImageWriter: {addEntityReply.message.decode('utf-8')}")
    
    plainReply = gb.PlainReply();
    entityDataReply = gb.EntityDataReply()
    input("Press Enter")
    if imageWriter.GetEntityData(entityDataReply, gb.EntityQuerySpec(entityId=26)):
        entity26Pos = entityDataReply.entityData.transform.position;
        print(f"Found entity: pos = ({entity26Pos.x}, {entity26Pos.y})")
    else:
        print(f"ImageWriter: {entityDataReply.message.decode('utf-8')}")

    if not imageWriter.RemoveEntity(plainReply, 26):
        print(f"ImageWriter: {plainReply.message.decode('utf-8')}")

    if not imageWriter.GetEntityData(entityDataReply, gb.EntityQuerySpec(entityId=26)):
        print(f"Correct not-found entity: {entityDataReply.message.decode('utf-8')}")

    input("Press Enter")
    if not imageWriter.RemoveAllEntities(plainReply):
        print(f"ImageWriter: {plainReply.message.decode('utf-8')}")

    input("Press Enter")
    for i in range(dimY):
        for j in range(dimX):
            if not imageWriter.AddEntity(
                addEntityReply,
                gb.EntityData(
                    entityType = gb.EntityType.RECTANGLE, 
                    transform = gb.Transform(position = gb.Vec2(x = j * spacingX - startX, y = i * spacingY - startY), orientation = 0, scale = 1),
                    color = gb.Color(red = 0, green = 1, blue = 1, alpha = 1),
                    zOrder = -1,
                    rectangle = gb.RectangleData(halfExtents = gb.Vec2(0.5, 0.35))
                )
            ):
                print(f"ImageWriter: {addEntityReply.message.decode('utf-8')}")
    
    input("Press Enter")
    if not imageWriter.ModifyEntity(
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
        print(f"ImageWriter: {plainReply.message.decode('utf-8')}")

    input("Press Enter")
    if not imageWriter.RemoveEntity(plainReply, 57):
        print(f"ImageWriter: {plainReply.message.decode('utf-8')}")

    input("Press Enter")
    if not imageWriter.RemoveAllEntities(plainReply):
        print(f"ImageWriter: {plainReply.message.decode('utf-8')}")

    input("Press Enter")
    for i in range(dimY):
        for j in range(dimX):
            if not imageWriter.AddEntity(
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
                print(f"ImageWriter: {addEntityReply.message.decode('utf-8')}")
    
    input("Press Enter")
    if not imageWriter.RemoveAllEntities(plainReply):
        print(f"ImageWriter: {plainReply.message.decode('utf-8')}")


def runEntityParentingTest():
    
    imageWriter = window.framework

    addEntityReply = gb.AddEntityReply()
    plainReply = gb.PlainReply();

    if not imageWriter.AddEntity(
        addEntityReply,
        gb.EntityData(
            entityType = gb.EntityType.ELLIPSE, 
            transform = gb.Transform(position = gb.Vec2(x = 2.5, y = 1), orientation = 0, scale = 1),
            color = gb.Color(red = 1, green = 0, blue = 0, alpha = 1),
            ellipse = gb.EllipseData(halfExtents = gb.Vec2(3, 2))
        )
    ):
        print(f"ImageWriter: {addEntityReply.message.decode('utf-8')}")
    ellipseId = addEntityReply.entityId

    input("Press Enter")
    if not imageWriter.AddEntity(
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
        print(f"ImageWriter: {addEntityReply.message.decode('utf-8')}")
    rectId = addEntityReply.entityId;

    input("Press Enter")
    if not imageWriter.AddEntity(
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
            parentEntityId = rectId
        )
    ):
        print(f"ImageWriter: {addEntityReply.message.decode('utf-8')}")

    triangleId = addEntityReply.entityId;

    input("Press Enter")
    if not imageWriter.ModifyEntity(
        plainReply,
        gb.EntityData(
            entityId = triangleId,
            parentEntityId = ellipseId,
            fieldsToModify = gb.EntityDataModifiable.PARENT,
        )
    ):
        print(f"ImageWriter: {plainReply.message.decode('utf-8')}")


if __name__ == "__main__":

    ttt = gb.Transform()
    # create UI
    window = gb.Window(name = "Framework Test App", windowSize="960x740")    
    
    apiThread = threading.Thread(target = runShapesLatticeTest)
    apiThread.start()

    # run UI
    window.onFrameUpdate()
    window.mainloop()
 
    apiThread.join()

    window.cleanUp()