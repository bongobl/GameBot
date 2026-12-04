#include <GameBot/API.h>
#include <GameBot/CoreAndAPIShared.h>

// Note: It is important that this file remains free of any C++ constructs or else GNU won't
// be able to build it into a dll that python can load

extern "C" __declspec(dllexport) bool GameBot_Instance_Intialize(HGameBotInstance* pInstance)
{
    if(!pInstance){
        fprintf(stderr, "GameBot_Instance_Intialize: pInstance was null\n");
        return false;
    }

    HMODULE hDll = LoadLibrary("GameBotCore");

    if(!hDll){
        fprintf(stderr, "GameBot_Instance_Intialize: GameBotCore library could not load\n");
        return false;
    }
    
    PfnCore_Instance_Initialize pfnCore_Instance_Initialize = (PfnCore_Instance_Initialize)GetProcAddress(hDll, "instance_initialize");

    if(pfnCore_Instance_Initialize == NULL){
        fprintf(stderr, "GameBot_Instance_Intialize: CoreEntry function instance_initialize could not load\n");
        FreeLibrary(hDll);
        return false;
    }

    PfnCore_Instance_Dispose pfnCore_Instance_Dispose = (PfnCore_Instance_Dispose)GetProcAddress(hDll, "instance_dispose");

    if (pfnCore_Instance_Dispose == NULL) {
        fprintf(stderr, "GameBot_Instance_Intialize: CoreEntry function instance_dispose could not load\n");
        FreeLibrary(hDll);
        return false;
    }

    PfnCore_Scene_Initialize pfnCore_Scene_Initialize = (PfnCore_Scene_Initialize)GetProcAddress(hDll, "scene_initialize");

    if (pfnCore_Scene_Initialize == NULL) {
        fprintf(stderr, "GameBot_Instance_Intialize: CoreEntry function scene_initialize could not load\n");
        FreeLibrary(hDll);
        return false;
    }

    PfnCore_Scene_Dispose pfnCore_Scene_Dispose = (PfnCore_Scene_Dispose)GetProcAddress(hDll, "scene_dispose");

    if (pfnCore_Scene_Dispose == NULL) {
        fprintf(stderr, "GameBot_Instance_Intialize: CoreEntry function scene_dispose could not load\n");
        FreeLibrary(hDll);
        return false;
    }

    PfnCore_Scene_UpdateFrame pfnCore_Scene_UpdateFrame = (PfnCore_Scene_UpdateFrame)GetProcAddress(hDll, "scene_updateFrame");

    if (pfnCore_Scene_UpdateFrame == NULL) {
        fprintf(stderr, "GameBot_Instance_Intialize: CoreEntry function scene_updateFrame could not load\n");
        FreeLibrary(hDll);
        return false;
    }

    PfnCore_Scene_IsSelfManagedRenderWindowOpen pfnCore_Scene_IsSelfManagedRenderWindowOpen = (PfnCore_Scene_IsSelfManagedRenderWindowOpen)GetProcAddress(hDll, "scene_isSelfManagedRenderWindowOpen");

    if (pfnCore_Scene_IsSelfManagedRenderWindowOpen == NULL) {
        fprintf(stderr, "GameBot_Instance_Intialize: CoreEntry function scene_isSelfManagedRenderWindowOpen could not load\n");
        FreeLibrary(hDll);
        return false;
    }

    PfnCore_Scene_UpdateRenderConfig pfnCore_Scene_UpdateRenderConfig = (PfnCore_Scene_UpdateRenderConfig)GetProcAddress(hDll, "scene_updateRenderConfig");

    if (pfnCore_Scene_UpdateRenderConfig == NULL) {
        fprintf(stderr, "GameBot_Instance_Intialize: CoreEntry function scene_updateRenderConfig could not load\n");
        FreeLibrary(hDll);
        return false;
    }

    PfnCore_Scene_UpdateScreenSpaceCameraControlRig pfnCore_Scene_UpdateScreenSpaceCameraControlRig = (PfnCore_Scene_UpdateScreenSpaceCameraControlRig)GetProcAddress(hDll, "scene_updateScreenSpaceCameraControlRig");

    if (pfnCore_Scene_UpdateScreenSpaceCameraControlRig == NULL) {
        fprintf(stderr, "GameBot_Instance_Intialize: CoreEntry function scene_updateScreenSpaceCameraControlRig could not load\n");
        FreeLibrary(hDll);
        return false;
    }

    PfnCore_OnKeyboardKeyUsed pfnCore_Scene_OnKeyboardKeyUsed = (PfnCore_OnKeyboardKeyUsed)GetProcAddress(hDll, "scene_onKeyboardKeyUsed");

    if (pfnCore_Scene_OnKeyboardKeyUsed == NULL) {
        fprintf(stderr, "GameBot_Instance_Intialize: CoreEntry function scene_onKeyboardKeyUsed could not load\n");
        FreeLibrary(hDll);
        return false;
    }

    PfnCore_Scene_SetCameraTransform pfnCore_Scene_SetCameraTransform = (PfnCore_Scene_SetCameraTransform)GetProcAddress(hDll, "scene_setCameraTransform");

    if (pfnCore_Scene_SetCameraTransform == NULL) {
        fprintf(stderr, "GameBot_Instance_Intialize: CoreEntry function scene_getCameraTransform could not load\n");
        FreeLibrary(hDll);
        return false;
    }

    PfnCore_Scene_GetCameraTransform pfnCore_Scene_GetCameraTransform = (PfnCore_Scene_GetCameraTransform)GetProcAddress(hDll, "scene_getCameraTransform");

    if (pfnCore_Scene_GetCameraTransform == NULL) {
        fprintf(stderr, "GameBot_Instance_Intialize: CoreEntry function scene_getCameraTransform could not load\n");
        FreeLibrary(hDll);
        return false;
    }

    PfnCore_Scene_AddEntity pfnCore_Scene_AddEntity = (PfnCore_Scene_AddEntity)GetProcAddress(hDll, "scene_addEntity");

    if (pfnCore_Scene_AddEntity == NULL) {
        fprintf(stderr, "GameBot_Instance_Intialize: CoreEntry function scene_addEntity could not load\n");
        FreeLibrary(hDll);
        return false;
    }

    PfnCore_Scene_ModifyEntity pfnCore_Scene_ModifyEntity = (PfnCore_Scene_ModifyEntity)GetProcAddress(hDll, "scene_modifyEntity");

    if (pfnCore_Scene_AddEntity == NULL) {
        fprintf(stderr, "GameBot_Instance_Intialize: CoreEntry function scene_modifyEntity could not load\n");
        FreeLibrary(hDll);
        return false;
    }
    
    PfnCore_Scene_GetEntityData pfnCore_Scene_GetEntityData = (PfnCore_Scene_GetEntityData)GetProcAddress(hDll, "scene_getEntityData");

    if (pfnCore_Scene_GetEntityData == NULL) {
        fprintf(stderr, "GameBot_Instance_Intialize: CoreEntry function scene_getEntityData could not load\n");
        FreeLibrary(hDll);
        return false;
    }

    PfnCore_Scene_RemoveEntity pfnCore_Scene_RemoveEntity = (PfnCore_Scene_RemoveEntity)GetProcAddress(hDll, "scene_removeEntity");

    if (pfnCore_Scene_RemoveEntity == NULL) {
        fprintf(stderr, "GameBot_Instance_Intialize: CoreEntry function scene_removeEntity could not load\n");
        FreeLibrary(hDll);
        return false;
    }

    PfnCore_Scene_RemoveAllEntities pfnCore_Scene_removeAllEntities = (PfnCore_Scene_RemoveAllEntities)GetProcAddress(hDll, "scene_removeAllEntities");

    if (pfnCore_Scene_removeAllEntities == NULL) {
        fprintf(stderr, "GameBot_Instance_Intialize: CoreEntry function scene_removeAllEntities could not load\n");
        FreeLibrary(hDll);
        return false;
    }

    PfnCore_Scene_MakeSnapshot pfnCore_Scene_MakeSnapshot = (PfnCore_Scene_MakeSnapshot)GetProcAddress(hDll, "scene_makeSnapshot");

    if (pfnCore_Scene_MakeSnapshot == NULL) {
        fprintf(stderr, "GameBot_Instance_Intialize: CoreEntry function scene_makeSnapshot could not load\n");
        FreeLibrary(hDll);
        return false;
    }

    PfnCore_Scene_CreateKeyboardEvent pfnCore_Scene_CreateKeyboardEvent = (PfnCore_Scene_CreateKeyboardEvent)GetProcAddress(hDll, "scene_createKeyboardEvent");

    if (pfnCore_Scene_CreateKeyboardEvent == NULL) {
        fprintf(stderr, "GameBot_Instance_Intialize: CoreEntry function scene_createKeyboardEvent could not load\n");
        FreeLibrary(hDll);
        return false;
    }

    PfnCore_Scene_DeleteEvent pfnCore_Scene_DeleteEvent = (PfnCore_Scene_DeleteEvent)GetProcAddress(hDll, "scene_deleteEvent");

    if (pfnCore_Scene_DeleteEvent == NULL) {
        fprintf(stderr, "GameBot_Instance_Intialize: CoreEntry function scene_deleteEvent could not load\n");
        FreeLibrary(hDll);
        return false;
    }

    pInstance->pData = (InstanceData*)malloc(sizeof(InstanceData));
    InstanceData* pInstanceData = (InstanceData*)pInstance->pData;

    *pInstanceData = {
        .hDll = hDll,
        .pfnCore_Instance_Initialize = pfnCore_Instance_Initialize,
        .pfnCore_Instance_Dispose = pfnCore_Instance_Dispose,

        .pfnCore_Scene_Initialize = pfnCore_Scene_Initialize,
        .pfnCore_Scene_Dispose = pfnCore_Scene_Dispose,
        .pfnCore_Scene_UpdateFrame = pfnCore_Scene_UpdateFrame,
        .pfnCore_Scene_IsSelfManagedRenderWindowOpen = pfnCore_Scene_IsSelfManagedRenderWindowOpen,
        .pfnCore_Scene_UpdateRenderConfig = pfnCore_Scene_UpdateRenderConfig,
        .pfnCore_Scene_UpdateScreenSpaceCameraControlRig = pfnCore_Scene_UpdateScreenSpaceCameraControlRig,
        .pfnCore_Scene_OnKeyboardKeyUsed = pfnCore_Scene_OnKeyboardKeyUsed,

        .pfnCore_Scene_SetCameraTransform = pfnCore_Scene_SetCameraTransform,
        .pfnCore_Scene_GetCameraTransform = pfnCore_Scene_GetCameraTransform,
        .pfnCore_Scene_AddEntity = pfnCore_Scene_AddEntity,
        .pfnCore_Scene_ModifyEntity = pfnCore_Scene_ModifyEntity,
        .pfnCore_Scene_GetEntityData = pfnCore_Scene_GetEntityData,
        .pfnCore_Scene_RemoveEntity = pfnCore_Scene_RemoveEntity,
        .pfnCore_Scene_RemoveAllEntities = pfnCore_Scene_removeAllEntities,
        .pfnCore_Scene_MakeSnapshot = pfnCore_Scene_MakeSnapshot,

        .pfnCore_Scene_CreateKeyboardEvent = pfnCore_Scene_CreateKeyboardEvent,
        .pfnCore_Scene_DeleteEvent = pfnCore_Scene_DeleteEvent,
    };

    // initialize core
    return pInstanceData->pfnCore_Instance_Initialize(pInstanceData);
}

extern "C" __declspec(dllexport) bool GameBot_Instance_Dispose(HGameBotInstance* pInstance)
{
    if (!pInstance || !pInstance->pData) {
        fprintf(stderr, "GameBot_Instance_Dispose: instance or instance->pData was null\n");
        return false;
    }
    InstanceData* pInstanceData = (InstanceData*)pInstance->pData;

    bool coreDisposeResult = pInstanceData->pfnCore_Instance_Dispose(pInstanceData);

    FreeLibrary(pInstanceData->hDll);

    free(pInstance->pData);
    pInstance->pData = nullptr;

    return coreDisposeResult;
}

extern "C" __declspec(dllexport) bool GameBot_Scene_Init(HGameBotInstance instance, int64_t windowHandle, RenderConfig renderConfig)
{
    if (!instance.pData) {
        fprintf(stderr, "GameBot_Scene_Init: instance.pData was null\n");
        return false;
    }

    InstanceData* pInstanceData = (InstanceData*)instance.pData;

    return pInstanceData->pfnCore_Scene_Initialize(*pInstanceData, windowHandle, renderConfig);
}

extern "C" __declspec(dllexport) bool GameBot_Scene_Dispose(HGameBotInstance instance)
{
    if (!instance.pData) {
        fprintf(stderr, "GameBot_Scene_Dispose: instance.pData was null\n");
        return false;
    }

    InstanceData* pInstanceData = (InstanceData*)instance.pData;

    return pInstanceData->pfnCore_Scene_Dispose(*pInstanceData);
}

extern "C" __declspec(dllexport) bool GameBot_Scene_UpdateFrame(HGameBotInstance instance, float deltaTime)
{
    if (!instance.pData) {
        fprintf(stderr, "GameBot_Scene_UpdateFrame: instance.pData was null\n");
        return false;
    }

    InstanceData* pInstanceData = (InstanceData*)instance.pData;

    return pInstanceData->pfnCore_Scene_UpdateFrame(*pInstanceData, deltaTime);
}

extern "C" __declspec(dllexport) bool GameBot_Scene_IsSelfManagedRenderWindowOpen(HGameBotInstance instance)
{
    if (!instance.pData) {
        fprintf(stderr, "GameBot_Scene_IsSelfManagedRenderWindowOpen: instance.pData was null\n");
        return false;
    }

    InstanceData* pInstanceData = (InstanceData*)instance.pData;

    return pInstanceData->pfnCore_Scene_IsSelfManagedRenderWindowOpen(*pInstanceData);
}

extern "C" __declspec(dllexport) bool GameBot_Scene_UpdateRenderConfig(HGameBotInstance instance, RenderConfig renderConfig)
{
    if (!instance.pData) {
        fprintf(stderr, "GameBot_Scene_UpdateRenderConfig: instance.pData was null\n");
        return false;
    }

    InstanceData* pInstanceData = (InstanceData*)instance.pData;
    return pInstanceData->pfnCore_Scene_UpdateRenderConfig(*pInstanceData, renderConfig);
}

extern "C" __declspec(dllexport) bool GameBot_Scene_UpdateScreenSpaceCameraControlRig(HGameBotInstance instance, ScreenSpaceControls controls)
{
    if (!instance.pData) {
        fprintf(stderr, "GameBot_Scene_UpdateScreenSpaceCameraControlRig: instance.pData was null\n");
        return false;
    }

    InstanceData* pInstanceData = (InstanceData*)instance.pData;
    return pInstanceData->pfnCore_Scene_UpdateScreenSpaceCameraControlRig(*pInstanceData, controls);
}

extern "C" __declspec(dllexport) bool GameBot_Scene_OnKeyboardKeyUsed(HGameBotInstance instance, char* keysym, bool isPressed)
{
    if (!instance.pData) {
        fprintf(stderr, "GameBot_Scene_UpdateScreenSpaceCameraControlRig: instance.pData was null\n");
        return false;
    }

    InstanceData* pInstanceData = (InstanceData*)instance.pData;
    return pInstanceData->pfnCore_Scene_OnKeyboardKeyUsed(*pInstanceData, keysym, isPressed);
}
extern "C" __declspec(dllexport) bool GameBot_Scene_SetCameraTransform(HGameBotInstance instance, PlainReply* pReply, Transform transform)
{
    if (!instance.pData) {
        fprintf(stderr, "GameBot_Scene_SetCameraTransform: instance.pData was null\n");
        pReply->success = false;
        strcpy(pReply->message, "App did not call GameBot_Scene_SetCameraTransform() from its underlying framework correctly");
        return false;
    }
    
    InstanceData* pInstanceData = (InstanceData*)instance.pData;
    return pInstanceData->pfnCore_Scene_SetCameraTransform(*pInstanceData, pReply, transform);
}

extern "C" __declspec(dllexport) bool GameBot_Scene_GetCameraTransform(HGameBotInstance instance, TransformReply* pReply)
{
    if (!instance.pData) {
        fprintf(stderr, "GameBot_Scene_GetCameraTransform: instance.pData was null\n");
        pReply->success = false;
        strcpy(pReply->message, "App did not call GameBot_Scene_GetCameraTransform() from its underlying framework correctly");
        return false;
    }

    InstanceData* pInstanceData = (InstanceData*)instance.pData;
    return pInstanceData->pfnCore_Scene_GetCameraTransform(*pInstanceData, pReply);
}

extern "C" __declspec(dllexport) bool GameBot_Scene_AddEntity(HGameBotInstance instance, AddEntityReply* pReply, EntityData params)
{
    if(!instance.pData) {
        fprintf(stderr, "GameBot_Scene_AddEntity: instance.pData was null\n");
        pReply->success = false;
        strcpy(pReply->message, "App did not call GameBot_Scene_AddEntity() from its underlying framework correctly");
        return false;
    }
    
    InstanceData* pInstanceData = (InstanceData*)instance.pData;
    return pInstanceData->pfnCore_Scene_AddEntity(*pInstanceData, pReply, params);
}

extern "C" __declspec(dllexport) bool GameBot_Scene_ModifyEntity(HGameBotInstance instance, PlainReply* pReply, EntityData params)
{
    if (!instance.pData) {
        fprintf(stderr, "GameBot_Scene_ModifyEntity: instance.pData was null\n");
        pReply->success = false;
        strcpy(pReply->message, "App did not call GameBot_Scene_ModifyEntity() from its underlying framework correctly");
        return false;
    }

    InstanceData* pInstanceData = (InstanceData*)instance.pData;
    return pInstanceData->pfnCore_Scene_ModifyEntity(*pInstanceData, pReply, params);
}

extern "C" __declspec(dllexport) bool GameBot_Scene_GetEntityData(HGameBotInstance instance, EntityDataReply* pReply, EntityQuerySpec querySpec)
{
    if (!instance.pData) {
        fprintf(stderr, "GameBot_Scene_GetEntityData: instance.pData was null\n");
        pReply->success = false;
        strcpy(pReply->message, "App did not call GameBot_Scene_GetEntityData() from its underlying framework correctly");
        return false;
    }

    InstanceData* pInstanceData = (InstanceData*)instance.pData;
    return pInstanceData->pfnCore_Scene_GetEntityData(*pInstanceData, pReply, querySpec);
}
extern "C" __declspec(dllexport) bool GameBot_Scene_RemoveEntity(HGameBotInstance instance, PlainReply* pReply, uint64_t entityId)
{
    if (!instance.pData) {
        fprintf(stderr, "GameBot_Scene_RemoveEntity: instance.pData was null\n");
        pReply->success = false;
        strcpy(pReply->message, "App did not call GameBot_Scene_RemoveEntity() from its underlying framework correctly");
        return false;
    }

    InstanceData* pInstanceData = (InstanceData*)instance.pData;
    return pInstanceData->pfnCore_Scene_RemoveEntity(*pInstanceData, pReply, entityId);
}
extern "C" __declspec(dllexport) bool GameBot_Scene_RemoveAllEntities(HGameBotInstance instance, PlainReply* pReply)
{
    if (!instance.pData) {
        fprintf(stderr, "GameBot_Scene_RemoveAllEntities: instance.pData was null\n");
        pReply->success = false;
        strcpy(pReply->message, "App did not call GameBot_Scene_RemoveAllEntities() from its underlying framework correctly");
        return false;
    }

    InstanceData* pInstanceData = (InstanceData*)instance.pData;
    return pInstanceData->pfnCore_Scene_RemoveAllEntities(*pInstanceData, pReply);
}

extern "C" __declspec(dllexport) bool GameBot_Scene_MakeSnapshot(HGameBotInstance instance, PlainReply* pReply, HSnapshot* pSnapshot, uint8_t transformSpace)
{
    if (!instance.pData) {
        fprintf(stderr, "GameBot_Scene_MakeSnapshot: instance.pData was null\n");
        pReply->success = false;
        strcpy(pReply->message, "App did not call GameBot_Scene_MakeSnapshot() from its underlying framework correctly");
        return false;
    }
    
    if (!pSnapshot) {
        fprintf(stderr, "GameBot_Scene_MakeSnapshot: pSnapshot was null\n");
        pReply->success = false;
        strcpy(pReply->message, "App did not call GameBot_Scene_MakeSnapshot() from its underlying framework correctly");
        return false;
    }

    InstanceData* pInstanceData = (InstanceData*)instance.pData;

    pSnapshot->pData = (SnapshotData*)malloc(sizeof(SnapshotData));
    SnapshotData* pSnapshotData = (SnapshotData*)pSnapshot->pData;
    *pSnapshotData = {};

    bool result = pInstanceData->pfnCore_Scene_MakeSnapshot(*pInstanceData, pReply, pSnapshotData, transformSpace);
    if (!result) {
        // Note: no need to free pSnapshotData->pEntitiesData, if it failed in Core then it's Core's job to clean up its allocations
        free(pSnapshotData);
        pSnapshot->pData = nullptr;
    }
    
    return result;
}

extern "C" __declspec(dllexport) bool GameBot_Scene_CreateKeyboardEvent(HGameBotInstance instance, CreateKeyboardEventReply* pReply, CreateKeyboardEventParams params)
{
    if (!instance.pData) {
        fprintf(stderr, "GameBot_Scene_RemoveAllEntities: instance.pData was null\n");
        pReply->success = false;
        strcpy(pReply->message, "App did not call GameBot_Scene_RemoveAllEntities() from its underlying framework correctly");
        return false;
    }

    InstanceData* pInstanceData = (InstanceData*)instance.pData;
    return pInstanceData->pfnCore_Scene_CreateKeyboardEvent(*pInstanceData, pReply, params);
}

extern "C" __declspec(dllexport) bool GameBot_Scene_DeleteEvent(HGameBotInstance instance, PlainReply* pReply, char* eventKey)
{
    if (!instance.pData) {
        fprintf(stderr, "GameBot_Scene_DeleteEvent: instance.pData was null\n");
        pReply->success = false;
        strcpy(pReply->message, "App did not call GameBot_Scene_DeleteEvent() from its underlying framework correctly");
        return false;
    }

    InstanceData* pInstanceData = (InstanceData*)instance.pData;
    return pInstanceData->pfnCore_Scene_DeleteEvent(*pInstanceData, pReply, eventKey);
}

// snapshot API
extern "C" __declspec(dllexport) bool GameBot_Snapshot_Dispose(HSnapshot* pSnapshot, PlainReply* pReply)
{

    if (!pSnapshot || !pSnapshot->pData) {
        fprintf(stderr, "GameBot_Snapshot_Dispose: either pSnapshot or pSnapshot->pData was null\n");
        pReply->success = false;
        strcpy(pReply->message, "App did not call GameBot_Snapshot_Dispose() from its underlying framework correctly");
        return false;
    }
    
    SnapshotData* pSnapshotData = (SnapshotData*)pSnapshot->pData;

    if (pSnapshotData) {
        if (pSnapshotData->pEntitiesData != nullptr) {
            free(pSnapshotData->pEntitiesData);
        }

        free(pSnapshotData);
    }
    
    pSnapshot->pData = nullptr;

    pReply->success = true;
    strcpy(pReply->message, "Snapshot disposed successfully");
    return true;
}

extern "C" __declspec(dllexport) bool GameBot_Snapshot_GetNumEntities(HSnapshot snapshot, PlainReply* pReply, uint64_t* pNumEntities)
{
    if (!snapshot.pData) {
        fprintf(stderr, "GameBot_Snapshot_GetNumEntities: snapshot.pData was null\n");
        pReply->success = false;
        strcpy(pReply->message, "App did not call GameBot_Snapshot_GetNumEntities() from its underlying framework correctly");
        return false;
    }

    SnapshotData* pSnapshotData = (SnapshotData*)snapshot.pData;
    *pNumEntities = pSnapshotData->numEntities;

    pReply->success = true;
    strcpy(pReply->message, "Number of entities read successfully from snapshot");
    return true;
}

extern "C" __declspec(dllexport) bool GameBot_Snapshot_ReadData(
    HSnapshot snapshot, PlainReply* pReply, Transform* pCameraTransform,
    float* pCameraWidthFromHeight, uint64_t* pNumEntities, EntityData* pEntitiesData)
{
    if (!snapshot.pData) {
        fprintf(stderr, "GameBot_Snapshot_ReadData: snapshot.pData was null\n");
        pReply->success = false;
        strcpy(pReply->message, "App did not call GameBot_Snapshot_ReadData() from its underlying framework correctly");
        return false;
    }

    SnapshotData* pSnapshotData = (SnapshotData*)snapshot.pData;

    *pCameraTransform = pSnapshotData->cameraTransform;
    *pCameraWidthFromHeight = pSnapshotData->cameraWidthFromHeight;
    *pNumEntities = pSnapshotData->numEntities;
    memcpy(pEntitiesData, pSnapshotData->pEntitiesData, pSnapshotData->numEntities * sizeof(EntityData));

    pReply->success = true;
    strcpy(pReply->message, "Snapshot data read successfully");
    return true;
}