#include <GameBot/Event.h>
#include <GameBot/Entity.h>
#include <iostream>

static std::string mouseStringFromButtonNumber(int buttonNumber) {
	switch (buttonNumber) {
	case 1: return "left";
	case 2: return "middle";
	case 3: return "right";
	default:
		std::cerr << "mouseStringFromButtonNumber(): Unrecognized button number: " << buttonNumber << std::endl;
		exit(1);
		return "<Unrecognized>";
	}
}


EventManager::EventManager() : m_NextNodeId(0)
{
}
EventManager::~EventManager()
{
	std::unique_lock<std::shared_mutex> lock(m_TrackedEventsMutex);
	m_TrackedEvents.clear();
}

void EventManager::runNodeGraph()
{
	std::shared_lock<std::shared_mutex> eventMapLock(m_NodeFromIdMutex);

	for (auto iter = m_NodeFromId.begin(); iter != m_NodeFromId.end(); ++iter) {
		Node* pCurrNode = iter->second;
		pCurrNode->execute();
	}
}
void EventManager::processFrameEvents()
{
	std::unique_lock<std::mutex> eventsLock(m_FrameEventQueueMutex);
	std::shared_lock<std::shared_mutex> eventMapLock(m_TrackedEventsMutex);

	while (!m_FrameEventQueue.empty()) {
		Event currEvent = m_FrameEventQueue.front();

		const auto& eventIdIter = m_TrackedEvents.find(currEvent.m_Identifier);

		if (eventIdIter != m_TrackedEvents.end()) {
			std::cout <<"Event " << *eventIdIter << " happened" << std::endl;
		}
		m_FrameEventQueue.pop();
	}
}

void EventManager::createUIEvent(EventCreationReply* pReply, UIEventCreationParams params)
{
	std::unique_lock<std::shared_mutex> eventMapLock(m_TrackedEventsMutex);

	std::string message = "";

	std::string deviceStr = params.isMouse ? "Mouse" : "Keyboard";
	std::string uiElemStr = params.isMouse ? mouseStringFromButtonNumber(params.buttonNum) : std::string(params.keysym);

	std::string identifier;

	if (params.isMouse) {
		identifier = (params.onPress ? "MouseButtonPress-" : "MouseButtonRelease-") + uiElemStr;
	}
	else {
		identifier = (params.onPress ? "KeyPress-" : "KeyRelease-") + uiElemStr;
	}

	auto [iter, wasInserted] = m_TrackedEvents.emplace(identifier);

	strcpy(pReply->identifier, identifier.c_str());

	if (params.isMouse) {
		if (!wasInserted) {
			message = "Mouse event for " + uiElemStr + (params.onPress ? " button press" : " button release") + " already exists, event identifier provided";
		}

		if (message == "") {
			message = "Mouse event for " + uiElemStr + (params.onPress ? " button press" : " button release") + " added successfully";
		}
	}
	else {
		if (!wasInserted) {
			message = "Keyboard event for '" + uiElemStr + "'" + (params.onPress ? " key press" : " key release") + " already exists, event identifier provided";
		}

		if (message == "") {
			message = "Keyboard event for '" + uiElemStr + "'" + (params.onPress ? " key press" : " key release") + " added successfully";
		}
	}

	strcpy(pReply->message, message.c_str());
	pReply->success = wasInserted;
}

void EventManager::onUIEvent(UIEventData uiEventData)
{
	std::unique_lock<std::mutex> eventQueueLock(m_FrameEventQueueMutex);

	Event uiEvent;

	// convert raw UI event into Event
	if (uiEventData.isMouse) {

		uiEvent = { .m_Identifier = (uiEventData.isPressed ? "MouseButtonPress-" : "MouseButtonRelease-") + mouseStringFromButtonNumber(uiEventData.buttonNum) };
	}
	else {
		uiEvent = { .m_Identifier = (uiEventData.isPressed ? "KeyPress-" : "KeyRelease-") + std::string(uiEventData.keysym) };
	}


	//std::cout << uiEvent.m_Identifier << std::endl;
	m_FrameEventQueue.push(uiEvent);
}

void EventManager::deleteEvent(PlainReply* pReply, const char* eventId)
{
	std::unique_lock<std::shared_mutex> eventMapLock(m_TrackedEventsMutex);

	std::string message = "";
	auto iter = m_TrackedEvents.find(std::string(eventId));

	if (iter == m_TrackedEvents.end()) {
		message = "Event with identifier " + std::string(eventId) + " not found";
		strcpy(pReply->message, message.c_str());
		pReply->success = false;
		return;
	}

	// delete event itself
	m_TrackedEvents.erase(iter);
	if (message == "") {
		message = "Event with identifier " + std::string(eventId) + " successfully removed";
	}
	strcpy(pReply->message, message.c_str());
	pReply->success = true;
}

// TODO move statics up top
static void* datumPointerFromEntityState(EntityState state, Entity* pEntity)
{
	switch (state) {
		case ENTITY_STATE_LOCAL_POSITION_X:
			return &pEntity->m_Transform.position.x;
		case ENTITY_STATE_LOCAL_POSITION_Y:
			return &pEntity->m_Transform.position.y;
		case ENTITY_STATE_LOCAL_POSITION:
			return &pEntity->m_Transform.position;
		case ENTITY_STATE_LOCAL_ORIENTATION:
			return &pEntity->m_Transform.orientation;
		case ENTITY_STATE_LOCAL_SCALE:
			return &pEntity->m_Transform.scale;
		case ENTITY_STATE_LOCAL_TRANSFORM:
			return &pEntity->m_Transform;
		case ENTITY_STATE_COLOR:
			return &pEntity->m_Color;
	}
	std::cerr << "getDatumPointer(): Unhandled EntityState case for state with value " << (int)state << std::endl;
	exit(1);
	return nullptr;
}

static Datum::Type datumTypeFromEntityState(EntityState state)
{
	switch (state) {
	case ENTITY_STATE_LOCAL_POSITION_X:
		return Datum::Type::Float;
	case ENTITY_STATE_LOCAL_POSITION_Y:
		return Datum::Type::Float;
	case ENTITY_STATE_LOCAL_POSITION:
		return Datum::Type::Vec2;
	case ENTITY_STATE_LOCAL_ORIENTATION:
		return Datum::Type::Float;
	case ENTITY_STATE_LOCAL_SCALE:
		return Datum::Type::Float;
	case ENTITY_STATE_LOCAL_TRANSFORM:
		return Datum::Type::Transform;
	case ENTITY_STATE_COLOR:
		return Datum::Type::Color;
	}
	std::cerr << "datumTypeFromEntityState(): Unhandled EntityState case for state with value " << (int)state << std::endl;
	exit(1);
	return {};
}

static void handleEntitySyncTransforms(EntityState state, Entity* pEntity)
{
	switch (state) {
	case ENTITY_STATE_LOCAL_POSITION_X:
	case ENTITY_STATE_LOCAL_POSITION_Y:
	case ENTITY_STATE_LOCAL_POSITION:
	case ENTITY_STATE_LOCAL_ORIENTATION:
	case ENTITY_STATE_LOCAL_SCALE:
	case ENTITY_STATE_LOCAL_TRANSFORM:
		pEntity->syncTransforms(true);
	case ENTITY_STATE_COLOR:
		return;
	// TODO: add global transforms here and pEntity->syncTransforms(false)
	}
	std::cerr << "handleEntitySyncTransforms(): Unhandled EntityState case for state with value " << (int)state << std::endl;
	exit(1);
}
bool EventManager::createStateNodeFromEntity(NodeCreationReply* pReply, bool isReadNode, Entity* pEntity, EntityState entityState)
{
	Datum::Type datumType = datumTypeFromEntityState(entityState);
	void* pTrackedState = datumPointerFromEntityState(entityState, pEntity);
	Node* pNodeToAdd = nullptr;
	if(isReadNode) {

		auto fnReadState = [=]() {
			std::shared_lock<std::shared_mutex> lock(pEntity->m_Mutex);
			Datum datum = {.m_Type = datumType };

			datum.loadValue(pTrackedState);
			return datum;
		};

		// Construt node
		pNodeToAdd = new StateReadNode(m_NextNodeId, datumType, fnReadState);
	}
	else {

		auto fnWriteState = [=](Datum datum) {
			std::unique_lock<std::shared_mutex> lock(pEntity->m_Mutex);
			datum.storeValue(pTrackedState);
			handleEntitySyncTransforms(entityState, pEntity);
		};

		// Construt node
		pNodeToAdd = new StateWriteNode(m_NextNodeId, datumType, fnWriteState);
	}
	
	// Add node
	std::unique_lock<std::shared_mutex> nodesLock(m_NodeFromIdMutex);
	m_NodeFromId[m_NextNodeId] = pNodeToAdd;

	++m_NextNodeId;

	*pReply = {
		.success = true, .message = "State node created successfully", .nodeId = pNodeToAdd->m_Id
	};
	return true;
}

bool EventManager::linkNodes(Node* pSource, Node* pDest, NodeInputPort destPort, std::string &message)
{
	switch (pDest->m_Type) {
	case Node::Type::StateRead: {

		std::cerr << "EventManager::linkNodes(): StateReadNode can't be a destination node, it gets its value from the state it tracks " << (int)pDest->m_Type << std::endl;
		return false;
	}
	case Node::Type::StateWrite: {

		// No need to read destPort here since StateWrite nodes only have the one input port
		StateWriteNode* pStateWriteNode = static_cast<StateWriteNode*>(pDest);

		if (pSource->getOutputDatumType() != pStateWriteNode->m_TrackedDatumType) {
			std::cout << "Source node output type does not match destination port input type" << std::endl;
			message = "Source node output type does not match destination port input type";
			return false;
		}
		// Link
		std::unique_lock<std::shared_mutex> portsLock(pDest->m_PortsMutex);
		pStateWriteNode->m_pSourceNodePort = pSource;
		return true;
	}
	default:
		std::cerr << "EventManager::linkNodes(): Unhandled node type with value " << (int)pDest->m_Type << std::endl;
		exit(1);
	}// End switch
	
	return false;
}

void EventManager::API_linkNodes(PlainReply* pReply, uint64_t sourceNodeId, uint64_t destNodeId, NodeInputPort destPort)
{
	std::shared_lock<std::shared_mutex> nodesLock(m_NodeFromIdMutex);

	std::string message = "";

	Node* pSourceNode = getNodeFromId(sourceNodeId);
	Node* pDestNode = getNodeFromId(destNodeId);


	if (!pSourceNode) {
		std::cerr << "API_linkNodes(): source node with id " << sourceNodeId << " not found" << std::endl;
		message = "Error: Source node with id " + std::to_string(sourceNodeId) + " not found";
		strcpy(pReply->message, message.c_str());
		pReply->success = false;
		return;
	}

	if (!pDestNode) {
		std::cerr << "API_linkNodes(): destination node with id " << destNodeId << " not found" << std::endl;
		message = "Error: Destination node with id " + std::to_string(destNodeId) + " not found";
		strcpy(pReply->message, message.c_str());
		pReply->success = false;
		return;
	}

	pReply->success = linkNodes(pSourceNode, pDestNode, destPort, message);

	if (!pReply->success) {
		strcpy(pReply->message, message.c_str());
		return;
	}

	if (message == "") {
		message = "Nodes linked successfully";
	}

	strcpy(pReply->message, message.c_str());
}

Node* EventManager::getNodeFromId(uint64_t nodeId)
{
	auto mapIter = m_NodeFromId.find(nodeId);

	if (mapIter != m_NodeFromId.end()) {
		return mapIter->second;
	}
	return nullptr;
}