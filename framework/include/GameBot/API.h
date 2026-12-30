#pragma once
#include <stdio.h>
#include <cstdint>
#include <GameBot/Common.h>

struct Framework
{
    void* pData;
};

typedef Framework HGameBotInstance;

struct Snapshot
{
    void* pData = nullptr;
};

typedef Snapshot HSnapshot;

enum GridViewMode {
    GRID_VIEW_MODE_NONE = 0,
    GRID_VIEW_MODE_FOREGROUND = 1,
    GRID_VIEW_MODE_BACKGROUND = 2,
};

struct RenderConfig {
    int gridViewMode;
    bool showTransforms;
};

struct UIFrameData {
    Vec2 mouseScreenPosition = { 0,0 };
};
struct UIEventData {
    bool isMouse = false;
    int buttonNum = -1;
    char* keysym = nullptr;
    bool isPressed = false;
};

// instance
extern "C" __declspec(dllexport) bool GameBot_Instance_Intialize(HGameBotInstance* pInstance);
extern "C" __declspec(dllexport) bool GameBot_Instance_Dispose(HGameBotInstance* pInstance);

// scene lifecycle
extern "C" __declspec(dllexport) bool GameBot_Scene_Init(HGameBotInstance instance, int64_t windowHandle, RenderConfig renderConfig);
extern "C" __declspec(dllexport) bool GameBot_Scene_Dispose(HGameBotInstance instance);
extern "C" __declspec(dllexport) bool GameBot_Scene_UpdateFrame(HGameBotInstance instance, float deltaTime);
extern "C" __declspec(dllexport) bool GameBot_Scene_IsSelfManagedRenderWindowOpen(HGameBotInstance instance);
extern "C" __declspec(dllexport) bool GameBot_Scene_UpdateRenderConfig(HGameBotInstance instance, RenderConfig renderConfig);
extern "C" __declspec(dllexport) bool GameBot_Scene_OnUIFrame(HGameBotInstance instance, UIFrameData frameData, ScreenSpaceControls controls);
extern "C" __declspec(dllexport) bool GameBot_Scene_OnUIEvent(HGameBotInstance instance, UIEventData uiEventData);


// scene API
extern "C" __declspec(dllexport) bool GameBot_Scene_SetCameraTransform(HGameBotInstance instance, PlainReply* pReply, Transform transform);
extern "C" __declspec(dllexport) bool GameBot_Scene_GetCameraTransform(HGameBotInstance instance, TransformReply* pReply);
extern "C" __declspec(dllexport) bool GameBot_Scene_AddEntity(HGameBotInstance instance, AddEntityReply* pReply, EntityData params);
extern "C" __declspec(dllexport) bool GameBot_Scene_ModifyEntity(HGameBotInstance instance, PlainReply* pReply, EntityData params);
extern "C" __declspec(dllexport) bool GameBot_Scene_GetEntityData(HGameBotInstance instance, EntityDataReply* pReply, EntityQuerySpec querySpec);
extern "C" __declspec(dllexport) bool GameBot_Scene_RemoveEntity(HGameBotInstance instance, PlainReply* pReply, uint64_t entityId);
extern "C" __declspec(dllexport) bool GameBot_Scene_RemoveAllEntities(HGameBotInstance instance, PlainReply* pReply);
extern "C" __declspec(dllexport) bool GameBot_Scene_MakeSnapshot(HGameBotInstance instance, PlainReply* pReply, HSnapshot* pSnapshot, uint8_t transformSpace);
extern "C" __declspec(dllexport) bool GameBot_Scene_CreateStateNodeFromEntity(HGameBotInstance instance, NodeCreationReply* pReply, bool isReadNode, uint64_t entityId, EntityState entityState);
extern "C" __declspec(dllexport) bool GameBot_Scene_LinkNodes(HGameBotInstance instance, PlainReply* pReply, uint64_t sourceNodeId, uint64_t destNodeId, NodeInputPort destPort);
extern "C" __declspec(dllexport) bool GameBot_Scene_CreateUIEvent(HGameBotInstance instance, EventCreationReply* pReply, UIEventCreationParams params);
extern "C" __declspec(dllexport) bool GameBot_Scene_DeleteEvent(HGameBotInstance instance, PlainReply* pReply, char* eventId);

// snapshot API
extern "C" __declspec(dllexport) bool GameBot_Snapshot_Dispose(HSnapshot* pSnapshot, PlainReply* pReply);
extern "C" __declspec(dllexport) bool GameBot_Snapshot_GetNumEntities(HSnapshot snapshot, PlainReply* pReply, uint64_t* pNumEntities);
extern "C" __declspec(dllexport) bool GameBot_Snapshot_ReadData(
    HSnapshot snapshot, PlainReply* pReply, Transform* pCameraTransform, 
    float* pCameraWidthFromHeight, uint64_t* pNumEntities, EntityData* pEntitiesData);
