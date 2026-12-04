import pygame, ctypes, threading, time, tkinter as tk
from ctypes import *
from .Common import *
from enum import IntEnum

class GridViewMode(IntEnum):
    NONE = 0
    FOREGROUND = 1
    BACKGROUND = 2

class RenderConfig(ctypes.Structure):
    _fields_ = [
        ("gridViewMode", ctypes.c_int),
        ("showTransforms", ctypes.c_bool),
    ]

    def __init__(self):
        self.gridViewMode = GridViewMode.BACKGROUND
        self.showTransforms = False

class Framework(ctypes.Structure):
    _fields_ = [
        ("pData", ctypes.c_void_p),
    ]

    doesSceneExist = False
    sceneInitializedCondition = threading.Condition()
    sceneDisposedCondition = threading.Condition()
    renderConfig = RenderConfig()

    def __init__(self):
        
        self.runtimeLib = ctypes.CDLL("./GameBotAPI.dll")

        self.runtimeLib.GameBot_Instance_Intialize.argtypes = [ctypes.POINTER(Framework)]
        self.runtimeLib.GameBot_Instance_Intialize.restype = ctypes.c_bool

        self.runtimeLib.GameBot_Instance_Dispose.argtypes = [ctypes.POINTER(Framework)]
        self.runtimeLib.GameBot_Instance_Dispose.restype = ctypes.c_bool

        # Scene lifecycle
        self.runtimeLib.GameBot_Scene_Init.argtypes = [Framework, ctypes.c_int64, RenderConfig]
        self.runtimeLib.GameBot_Scene_Init.restype = ctypes.c_bool

        self.runtimeLib.GameBot_Scene_Dispose.argtypes = [Framework]
        self.runtimeLib.GameBot_Scene_Dispose.restype = ctypes.c_bool

        self.runtimeLib.GameBot_Scene_UpdateFrame.argtypes = [Framework, ctypes.c_float]
        self.runtimeLib.GameBot_Scene_UpdateFrame.restype = ctypes.c_bool

        self.runtimeLib.GameBot_Scene_IsSelfManagedRenderWindowOpen.argtypes = [Framework]
        self.runtimeLib.GameBot_Scene_IsSelfManagedRenderWindowOpen.restype = ctypes.c_bool

        self.runtimeLib.GameBot_Scene_UpdateRenderConfig.argtypes = [Framework, RenderConfig]
        self.runtimeLib.GameBot_Scene_UpdateRenderConfig.restype = ctypes.c_bool

        self.runtimeLib.GameBot_Scene_UpdateScreenSpaceCameraControlRig.argtypes = [Framework, ScreenSpaceControls]
        self.runtimeLib.GameBot_Scene_UpdateScreenSpaceCameraControlRig.restype = ctypes.c_bool

        self.runtimeLib.GameBot_Scene_OnKeyboardKeyUsed.argtypes = [Framework, ctypes.c_char_p, ctypes.c_bool]
        self.runtimeLib.GameBot_Scene_OnKeyboardKeyUsed.restype = ctypes.c_bool

        # Scene API
        self.runtimeLib.GameBot_Scene_SetCameraTransform.argtypes = [Framework, ctypes.POINTER(PlainReply), Transform]
        self.runtimeLib.GameBot_Scene_SetCameraTransform.restype = ctypes.c_bool

        self.runtimeLib.GameBot_Scene_GetCameraTransform.argtypes = [Framework, ctypes.POINTER(TransformReply)]
        self.runtimeLib.GameBot_Scene_GetCameraTransform.restype = ctypes.c_bool

        self.runtimeLib.GameBot_Scene_AddEntity.argtypes = [Framework, ctypes.POINTER(AddEntityReply), EntityData]
        self.runtimeLib.GameBot_Scene_AddEntity.restype = ctypes.c_bool

        self.runtimeLib.GameBot_Scene_ModifyEntity.argtypes = [Framework, ctypes.POINTER(PlainReply), EntityData]
        self.runtimeLib.GameBot_Scene_ModifyEntity.restype = ctypes.c_bool

        self.runtimeLib.GameBot_Scene_GetEntityData.argtypes = [Framework, ctypes.POINTER(EntityDataReply), EntityQuerySpec]
        self.runtimeLib.GameBot_Scene_GetEntityData.restype = ctypes.c_bool

        self.runtimeLib.GameBot_Scene_RemoveEntity.argtypes = [Framework, ctypes.POINTER(PlainReply), c_uint64]
        self.runtimeLib.GameBot_Scene_RemoveEntity.restype = ctypes.c_bool

        self.runtimeLib.GameBot_Scene_RemoveAllEntities.argtypes = [Framework, ctypes.POINTER(PlainReply)]
        self.runtimeLib.GameBot_Scene_RemoveAllEntities.restype = ctypes.c_bool
        
        self.runtimeLib.GameBot_Scene_MakeSnapshot.argtypes = [Framework, ctypes.POINTER(PlainReply), ctypes.POINTER(Snapshot), c_uint8]
        self.runtimeLib.GameBot_Scene_MakeSnapshot.restype = ctypes.c_bool

        self.runtimeLib.GameBot_Scene_CreateKeyboardEvent.argtypes = [Framework, ctypes.POINTER(CreateKeyboardEventReply), CreateKeyboardEventParams]
        self.runtimeLib.GameBot_Scene_CreateKeyboardEvent.restype = ctypes.c_bool

        self.runtimeLib.GameBot_Scene_DeleteEvent.argtypes = [Framework, ctypes.POINTER(PlainReply), ctypes.c_char_p]
        self.runtimeLib.GameBot_Scene_DeleteEvent.restype = ctypes.c_bool

        # Snapshot
        self.runtimeLib.GameBot_Snapshot_Dispose.argtypes = [ctypes.POINTER(Snapshot), ctypes.POINTER(PlainReply)]
        self.runtimeLib.GameBot_Snapshot_Dispose.restype = ctypes.c_bool

        self.runtimeLib.GameBot_Snapshot_GetNumEntities.argtypes = [Snapshot, ctypes.POINTER(PlainReply), ctypes.POINTER(ctypes.c_uint64)]
        self.runtimeLib.GameBot_Snapshot_GetNumEntities.restype = ctypes.c_bool

        self.runtimeLib.GameBot_Snapshot_ReadData.argtypes = [Snapshot, ctypes.POINTER(PlainReply), ctypes.POINTER(Transform), 
            ctypes.POINTER(ctypes.c_float), ctypes.POINTER(ctypes.c_uint64), ctypes.POINTER(EntityData)]

        self.runtimeLib.GameBot_Snapshot_ReadData.restype = ctypes.c_bool

    def Init(self, windowHandle, fnIsWindowOpen):
        if not self.runtimeLib.GameBot_Instance_Intialize(ctypes.byref(self)):
            print("GameBot: Failed to create GameBot framework instance")
            exit(1)

        # set function to tell render loop when window is still open
        # Note: if there was no window handle, the runtimeLib will create its own self managed one, so we must rely
        # on its event handling to tell us window's open/closed state
        self.fnIsWindowOpen = fnIsWindowOpen
        if windowHandle == 0:
            self.fnIsWindowOpen = lambda: self.runtimeLib.GameBot_Scene_IsSelfManagedRenderWindowOpen(self)


        # spawn render thread
        self.renderThread = threading.Thread(target = self.InitAndRunScene, args=(windowHandle, ))
        self.renderThread.start()

        with self.sceneInitializedCondition:
            self.sceneInitializedCondition.wait_for(lambda: self.doesSceneExist is True)

    def Dispose(self):

        self.renderThread.join()
        self.runtimeLib.GameBot_Instance_Dispose(ctypes.byref(self))
        print("Disposing instance")

    def InitAndRunScene(self, windowHandle):

        self.runtimeLib.GameBot_Scene_Init(self, windowHandle, self.renderConfig)

        with self.sceneInitializedCondition:
            self.doesSceneExist = True
            self.sceneInitializedCondition.notify()

        clock = pygame.time.Clock()
        while self.fnIsWindowOpen():
            deltaSeconds = clock.tick(120) / 1000.0
            self.runtimeLib.GameBot_Scene_UpdateFrame(self, deltaSeconds)

        print("Disposing scene")
        self.runtimeLib.GameBot_Scene_Dispose(self)
        with self.sceneDisposedCondition:
            self.doesSceneExist = False
            self.sceneDisposedCondition.notify()

    def WaitForSceneToDispose(self):
        
        with self.sceneDisposedCondition:
             self.sceneDisposedCondition.wait_for(lambda: self.doesSceneExist is False)

    def UpdateRenderConfig(self):
        return self.runtimeLib.GameBot_Scene_UpdateRenderConfig(self, self.renderConfig)

    def UpdateScreenSpaceCameraControlRig(self, controls):
        return self.runtimeLib.GameBot_Scene_UpdateScreenSpaceCameraControlRig(self, controls)

    def OnKeyboardUsed(self, keysym, isPressed):
        return self.runtimeLib.GameBot_Scene_OnKeyboardKeyUsed(self, keysym, isPressed)

    def SetCameraTransform(self, outReply, transform):
        return self.runtimeLib.GameBot_Scene_SetCameraTransform(self, ctypes.byref(outReply), transform)

    def GetCameraTransform(self, outReply):
        return self.runtimeLib.GameBot_Scene_GetCameraTransform(self, ctypes.byref(outReply))

    def AddEntity(self, outReply, params):
        return self.runtimeLib.GameBot_Scene_AddEntity(self, ctypes.byref(outReply), params)

    def ModifyEntity(self, outReply, params):
        return self.runtimeLib.GameBot_Scene_ModifyEntity(self, ctypes.byref(outReply), params)

    def GetEntityData(self, outReply, querySpec):
        return self.runtimeLib.GameBot_Scene_GetEntityData(self, ctypes.byref(outReply), querySpec)

    def RemoveEntity(self, outReply, entityId):
        return self.runtimeLib.GameBot_Scene_RemoveEntity(self, ctypes.byref(outReply), entityId)

    def RemoveAllEntities(self, outReply):
        return self.runtimeLib.GameBot_Scene_RemoveAllEntities(self, ctypes.byref(outReply))

    def CreateKeyboardEvent(self, outReply, params):
        return self.runtimeLib.GameBot_Scene_CreateKeyboardEvent(self, ctypes.byref(outReply), params)

    def DeleteEvent(self, outReply, eventKey):
        return self.runtimeLib.GameBot_Scene_DeleteEvent(self, ctypes.byref(outReply), eventKey)

    # snapshot
    def MakeSnapshot(self, outReply, outSnapshot, transformSpaceIn):
        return self.runtimeLib.GameBot_Scene_MakeSnapshot(self, ctypes.byref(outReply), ctypes.byref(outSnapshot), transformSpaceIn)

    def DisposeSnapshot(self, outReply, outSnapshot):
        return self.runtimeLib.GameBot_Snapshot_Dispose(ctypes.byref(outSnapshot), ctypes.byref(outReply))

    def GetNumEntitiesFromSnapshot(self, outReply, snapshot, outNumEntities):
        return self.runtimeLib.GameBot_Snapshot_GetNumEntities(snapshot, ctypes.byref(outReply), ctypes.byref(outNumEntities))

    def GetSnapshotData(self, outReply, snapshot, outCameraTransform, outCameraWidthFromHeight, outNumEntities, outEntityData):
        return self.runtimeLib.GameBot_Snapshot_ReadData(snapshot, ctypes.byref(outReply), ctypes.byref(outCameraTransform), ctypes.byref(outCameraWidthFromHeight), ctypes.byref(outNumEntities), outEntityData)

    def CheckIfEventIsFromKeyboard(self, eventName) -> (bool, str):
        
        if eventName.startswith("KeyPress-") or eventName.startswith("KeyRelease-"):
            return (True, eventName.split("-")[1])
        return (False, "")

class Snapshot(ctypes.Structure):
    _fields_ = [
        ("pData", ctypes.c_void_p),
    ]