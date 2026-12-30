#pragma once
#include <GameBot/API.h>
#include <GameBot/CoreAndAPIShared.h>
#include <GameBot/CoreCommon.h>
#include <cstdint>

// instance
extern "C" __declspec(dllexport) bool instance_initialize(InstanceData* pInstanceData);
extern "C" __declspec(dllexport) bool instance_dispose(InstanceData* pInstanceData);

// scene lifecycle
extern "C" __declspec(dllexport) bool scene_initialize(InstanceData instanceData, int64_t windowHandle, RenderConfig renderConfig);
extern "C" __declspec(dllexport) bool scene_dispose(InstanceData instanceData);
extern "C" __declspec(dllexport) bool scene_updateFrame(InstanceData instanceData, float deltaTime);
extern "C" __declspec(dllexport) bool scene_isSelfManagedRenderWindowOpen(InstanceData instanceData);
extern "C" __declspec(dllexport) bool scene_updateRenderConfig(InstanceData instanceData, RenderConfig renderConfig);
extern "C" __declspec(dllexport) bool scene_onUIFrame(InstanceData instanceData, UIFrameData frameData, ScreenSpaceControls controls);
extern "C" __declspec(dllexport) bool scene_onUIEvent(InstanceData instanceData, UIEventData uiEventData);

// scene API
extern "C" __declspec(dllexport) bool scene_setCameraTransform(InstanceData instanceData, PlainReply* pReply, Transform transform);
extern "C" __declspec(dllexport) bool scene_getCameraTransform(InstanceData instanceData, TransformReply* pReply);
extern "C" __declspec(dllexport) bool scene_addEntity(InstanceData instanceData, AddEntityReply* pReply, EntityData params);
extern "C" __declspec(dllexport) bool scene_modifyEntity(InstanceData instanceData, PlainReply* pReply, EntityData params);
extern "C" __declspec(dllexport) bool scene_getEntityData(InstanceData instanceData, EntityDataReply* pReply, EntityQuerySpec querySpec);
extern "C" __declspec(dllexport) bool scene_removeEntity(InstanceData instanceData, PlainReply* pReply, uint64_t entityId);
extern "C" __declspec(dllexport) bool scene_removeAllEntities(InstanceData instanceData, PlainReply* pReply);
extern "C" __declspec(dllexport) bool scene_makeSnapshot(InstanceData instanceData, PlainReply* pReply, SnapshotData* pSnapshot, uint8_t transformSpace);

extern "C" __declspec(dllexport) bool scene_createStateNodeFromEntity(InstanceData instanceData, NodeCreationReply* pReply, bool isReadNode, uint64_t entityId, EntityState entityState);
extern "C" __declspec(dllexport) bool scene_linkNodes(InstanceData instanceData, PlainReply* pReply, uint64_t sourceNodeId, uint64_t destNodeId, NodeInputPort destPort);

extern "C" __declspec(dllexport) bool scene_createUIEvent(InstanceData instanceData, EventCreationReply* pReply, UIEventCreationParams params);
extern "C" __declspec(dllexport) bool scene_deleteEvent(InstanceData instanceData, PlainReply* pReply, char* eventId);
