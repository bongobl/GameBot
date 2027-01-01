#include <iostream>
#include <GameBot/CoreEntry.h>
#include <GameBot/Scene.h>
#include <algorithm>
#include <type_traits>

extern "C" __declspec(dllexport) bool instance_initialize(InstanceData* pInstanceData)
{
	if (!pInstanceData) {
		std::cerr << "Core entry instance_initialize(): pInstanceData was null" << std::endl;
		return false;
	}
	pInstanceData->pCoreData = new CoreData();

	return true;
}

extern "C" __declspec(dllexport) bool instance_dispose(InstanceData* pInstanceData)
{
	if (!pInstanceData) {
		std::cerr << "Core entry instance_dispose(): pInstanceData was null" << std::endl;
		return false;
	}

	if (!pInstanceData->pCoreData) {
		std::cerr << "Core entry instance_dispose(): pInstanceData->pCoreData was null" << std::endl;
		return false;
	}

	delete static_cast<CoreData*>(pInstanceData->pCoreData);
	pInstanceData->pCoreData = nullptr;
	return true;
}

extern "C" __declspec(dllexport) bool scene_initialize(InstanceData instanceData, int64_t windowHandle, RenderConfig renderConfig)
{
	if (!instanceData.pCoreData) {
		std::cerr << "Core entry scene_initialize(): instanceData.pCoreData was null" << std::endl;
		return false;
	}

	CoreData* pCoreData = static_cast<CoreData*>(instanceData.pCoreData);

	std::unique_lock<std::shared_mutex> lock(pCoreData->m_SceneMutex);
	pCoreData->m_pScene = new Scene(windowHandle, renderConfig);

	return true;
}

extern "C" __declspec(dllexport) bool scene_dispose(InstanceData instanceData)
{
	if (!instanceData.pCoreData) {
		std::cerr << "Core entry scene_dispose(): instanceData.pCoreData was null" << std::endl;
		return false;
	}

	CoreData* pCoreData = static_cast<CoreData*>(instanceData.pCoreData);

	std::unique_lock<std::shared_mutex> lock(pCoreData->m_SceneMutex);
	delete pCoreData->m_pScene;
	pCoreData->m_pScene = nullptr;
	return true;
}

template<typename ReplyT>
Scene* openSceneForEditing(InstanceData& instanceData, ReplyT* pReply, std::string functionName)
{
	if (!instanceData.pCoreData) {
		std::cerr << "Core entry function " + functionName + "(): instanceData.pCoreData was nullptr" << std::endl;

		if constexpr (!std::is_null_pointer_v<ReplyT>)
		{
			pReply->success = false;
			std::string failureString = "Internal failure in framework on " + functionName + "()";
			strcpy(pReply->message, failureString.c_str());
		}
		return nullptr;
	}

	CoreData* pCoreData = static_cast<CoreData*>(instanceData.pCoreData);

	pCoreData->m_SceneMutex.lock_shared();

	if (!pCoreData->m_pScene) {
		std::cerr << "Core entry function " + functionName + "(): pCoreData->m_pScene was nullptr" << std::endl;

		if constexpr (!std::is_null_pointer_v<ReplyT>)
		{
			pReply->success = false;
			std::string failureString = "Internal failure in framework: calling " + functionName + "() on a non-existent scene";
			strcpy(pReply->message, failureString.c_str());
		}

		pCoreData->m_SceneMutex.unlock_shared();
		return nullptr;
	}
	return pCoreData->m_pScene;
}

void closeSceneForEditing(InstanceData& instanceData)
{
	CoreData* pCoreData = static_cast<CoreData*>(instanceData.pCoreData);
	pCoreData->m_SceneMutex.unlock_shared();
}

extern "C" __declspec(dllexport) bool scene_updateFrame(InstanceData instanceData, float deltaTime)
{
	if (Scene* pScene = openSceneForEditing(instanceData, (std::nullptr_t*)nullptr, std::string("scene_updateFrame")))
	{
		pScene->stepFrame(deltaTime);
		pScene->render();
		closeSceneForEditing(instanceData);
		return true;
	}
	return false;
}

extern "C" __declspec(dllexport) bool scene_isSelfManagedRenderWindowOpen(InstanceData instanceData)
{
	if (Scene* pScene = openSceneForEditing(instanceData, (std::nullptr_t*)nullptr, std::string("scene_isSelfManagedRenderWindowOpen"))) {
		bool ret = pScene->isSelfManagedRenderWindowOpen();
		closeSceneForEditing(instanceData);
		return ret;
	}
	return false;
}

extern "C" __declspec(dllexport) bool scene_updateRenderConfig(InstanceData instanceData, RenderConfig renderConfig)
{
	if (Scene* pScene = openSceneForEditing(instanceData, (std::nullptr_t*)nullptr, std::string("scene_updateRenderConfig"))) {
		pScene->updateRenderConfig(renderConfig);
		closeSceneForEditing(instanceData);
		return true;
	}
	
	return false;
}

extern "C" __declspec(dllexport) bool scene_onUIFrame(InstanceData instanceData, UIFrameData frameData, ScreenSpaceControls controls)
{
	if (Scene* pScene = openSceneForEditing(instanceData, (std::nullptr_t*)nullptr, std::string("scene_onUIFrame"))) {
		pScene->updateUIFrameData(frameData);
		pScene->updateScreenSpaceCameraControlRig(controls);
		closeSceneForEditing(instanceData);
		return true;
	}
	
	return false;
}

extern "C" __declspec(dllexport) bool scene_onUIEvent(InstanceData instanceData, UIEventData uiEventData)
{
	if (Scene* pScene = openSceneForEditing(instanceData, (std::nullptr_t*)nullptr, std::string("scene_onUIEvent"))) {
		EventManager* pEventTracker = pScene->getEventManager();
		pEventTracker->onUIEvent(uiEventData);
		closeSceneForEditing(instanceData);
		return true;
	}
	
	return false;
}

extern "C" __declspec(dllexport) bool scene_setCameraTransform(InstanceData instanceData, PlainReply* pReply, Transform transform)
{
	if (Scene* pScene = openSceneForEditing(instanceData, pReply, std::string("scene_setCameraTransform"))) {
		Camera* pCamera = pScene->getCamera();
		pCamera->API_setTransform(pReply, transform);
		closeSceneForEditing(instanceData);
		return pReply->success;
	}
	return false;
}

extern "C" __declspec(dllexport) bool scene_getCameraTransform(InstanceData instanceData, TransformReply* pReply)
{
	if (Scene* pScene = openSceneForEditing(instanceData, pReply, std::string("scene_getCameraTransform"))) {
		const Camera* pCamera = pScene->getCamera();
		pCamera->API_getTransform(pReply);
		closeSceneForEditing(instanceData);
		return pReply->success;
	}
	return false;
}

extern "C" __declspec(dllexport) bool scene_addEntity(InstanceData instanceData, AddEntityReply* pReply, EntityData params)
{
	if (Scene* pScene = openSceneForEditing(instanceData, pReply, std::string("scene_addEntity"))) {
		EntityList* pEntityList = pScene->getEntityList();
		pEntityList->API_addEntity(pReply, params);
		closeSceneForEditing(instanceData);
		return pReply->success;
	}
	return false;
}

extern "C" __declspec(dllexport) bool scene_modifyEntity(InstanceData instanceData, PlainReply* pReply, EntityData params)
{
	if (Scene* pScene = openSceneForEditing(instanceData, pReply, std::string("scene_modifyEntity"))) {
		EntityList* pEntityList = pScene->getEntityList();
		pEntityList->API_modifyEntity(pReply, params);
		closeSceneForEditing(instanceData);
		return pReply->success;
	}
	return false;
}
extern "C" __declspec(dllexport) bool scene_getEntityData(InstanceData instanceData, EntityDataReply* pReply, EntityQuerySpec querySpec)
{
	if (Scene* pScene = openSceneForEditing(instanceData, pReply, std::string("scene_getEntityData"))) {
		EntityList* pEntityList = pScene->getEntityList();
		pEntityList->API_getEntityData(pReply, querySpec);
		closeSceneForEditing(instanceData);
		return pReply->success;
	}
	return false;
}

extern "C" __declspec(dllexport) bool scene_removeEntity(InstanceData instanceData, PlainReply* pReply, uint64_t entityId)
{
	if (Scene* pScene = openSceneForEditing(instanceData, pReply, std::string("scene_removeEntity"))) {
		EntityList* pEntityList = pScene->getEntityList();
		pEntityList->API_removeEntity(pReply, entityId);
		closeSceneForEditing(instanceData);
		return pReply->success;
	}
	return false;
}

extern "C" __declspec(dllexport) bool scene_removeAllEntities(InstanceData instanceData, PlainReply* pReply)
{
	if (Scene* pScene = openSceneForEditing(instanceData, pReply, std::string("scene_removeAllEntities"))) {
		EntityList* pEntityList = pScene->getEntityList();
		pEntityList->API_removeAllEntities(pReply);
		closeSceneForEditing(instanceData);
		return pReply->success;
	}
	return false;
}

extern "C" __declspec(dllexport) bool scene_makeSnapshot(InstanceData instanceData, PlainReply* pReply, SnapshotData* pSnapshot, uint8_t transformSpace)
{
	if (Scene* pScene = openSceneForEditing(instanceData, pReply, std::string("scene_makeSnapshot"))) {
		pScene->makeSnapshot(pSnapshot, pReply, transformSpace);
		closeSceneForEditing(instanceData);
		return pReply->success;
	}
	return false;
}

extern "C" __declspec(dllexport) bool scene_createStateNodeFromEntity(InstanceData instanceData, NodeCreationReply* pReply, bool isReadNode, uint64_t entityId, int entityState)
{

	// TODO: move to one (or more) of the scene internals
	if (Scene* pScene = openSceneForEditing(instanceData, pReply, std::string("scene_createStateNodeFromEntity"))) {

		EntityList* pEntityList = pScene->getEntityList();
		Entity* pEntity = nullptr; 
		
		if (!pEntityList->getEntityFromId(pEntity, entityId))
		{
			std::cerr << "scene_createStateNodeFromEntity(): Entity id " << entityId << " not found" << std::endl;

			std::string message = "No entity with a given ID of " + std::to_string(entityId) + " found";
			strcpy(pReply->message, message.c_str());
			pReply->success = false;
			closeSceneForEditing(instanceData);
			return false;
		}

		EventManager* pEventManager = pScene->getEventManager();

		pEventManager->createStateNodeFromEntity(pReply, isReadNode, pEntity, (EntityState)entityState);

		closeSceneForEditing(instanceData);
		return pReply->success;
	}
	return false;
}

extern "C" __declspec(dllexport) bool scene_linkNodes(InstanceData instanceData, PlainReply* pReply, uint64_t sourceNodeId, uint64_t destNodeId, int destPort)
{
	if (Scene* pScene = openSceneForEditing(instanceData, pReply, std::string("scene_linkNodes"))) {

		EventManager* pEventManager = pScene->getEventManager();
		pEventManager->API_linkNodes(pReply, sourceNodeId, destNodeId, (NodeInputPort)destPort);
		closeSceneForEditing(instanceData);
		return pReply->success;
	}
	return false;
}
extern "C" __declspec(dllexport) bool scene_createUIEvent(InstanceData instanceData, EventCreationReply* pReply, UIEventCreationParams params)
{
	if (Scene* pScene = openSceneForEditing(instanceData, pReply, std::string("scene_createUIEvent"))) {
		EventManager* pEventManager = pScene->getEventManager();
		pEventManager->createUIEvent(pReply, params);
		closeSceneForEditing(instanceData);
		return pReply->success;
	}
	return false;
}

extern "C" __declspec(dllexport) bool scene_deleteEvent(InstanceData instanceData, PlainReply* pReply, char* eventId)
{
	if (Scene* pScene = openSceneForEditing(instanceData, pReply, std::string("scene_deleteEvent"))) {
		EventManager* pEventManager = pScene->getEventManager();
		pEventManager->deleteEvent(pReply, eventId);
		closeSceneForEditing(instanceData);
		return pReply->success;
	}
	return false;
}