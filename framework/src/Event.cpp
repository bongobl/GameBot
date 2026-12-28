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


EventManager::EventManager()
{
}
EventManager::~EventManager()
{
	std::unique_lock<std::shared_mutex> lock(m_TrackedEventsMutex);
	m_TrackedEvents.clear();
}

void EventManager::runNodeGraph()
{
	std::shared_lock<std::shared_mutex> eventMapLock(m_AllNodesMutex);

	for (auto iter = m_AllNodes.begin(); iter != m_AllNodes.end(); ++iter) {
		Node* pCurrNode = *iter;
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
		case ENTITY_STATES_POSITION_X:
			return &pEntity->m_Transform.position.x;
		case ENTITY_STATES_POSITION_Y:
			return &pEntity->m_Transform.position.y;
		case ENTITY_STATES_POSITION:
			return &pEntity->m_Transform.position;
		case ENTITY_STATES_ORIENTATION:
			return &pEntity->m_Transform.orientation;
		case ENTITY_STATES_SCALE:
			return &pEntity->m_Transform.scale;
		case ENTITY_STATES_TRANSFORM:
			return &pEntity->m_Transform;
		case ENTITY_STATES_COLOR:
			return &pEntity->m_Color;
	}
	std::cerr << "getDatumPointer(): Unhandled EntityState case for state with value " << (int)state << std::endl;
	exit(1);
	return nullptr;
}

static Datum::Type datumTypeFromEntityState(EntityState state)
{
	switch (state) {
	case ENTITY_STATES_POSITION_X:
		return Datum::Type::Float;
	case ENTITY_STATES_POSITION_Y:
		return Datum::Type::Float;
	case ENTITY_STATES_POSITION:
		return Datum::Type::Vec2;
	case ENTITY_STATES_ORIENTATION:
		return Datum::Type::Float;
	case ENTITY_STATES_SCALE:
		return Datum::Type::Float;
	case ENTITY_STATES_TRANSFORM:
		return Datum::Type::Transform;
	case ENTITY_STATES_COLOR:
		return Datum::Type::Color;
	}
	std::cerr << "datumTypeFromEntityState(): Unhandled EntityState case for state with value " << (int)state << std::endl;
	exit(1);
	return {};
}

bool EventManager::createStateNodeFromEntity(bool isReadNode, Entity* pEntity, EntityState entityState)
{

	Datum::Type datumType = datumTypeFromEntityState(entityState);
	void* pTrackedState = datumPointerFromEntityState(entityState, pEntity);
	Node* pNodeToAdd = nullptr;
	if(isReadNode) {

		// Construt node
		pNodeToAdd = new StateReadNode(datumType, pTrackedState, pEntity->m_Mutex);
	}
	else {
		// Construt node
		pNodeToAdd = new StateWriteNode(datumType, pTrackedState, pEntity->m_Mutex);
	}
	
	// Add node
	std::unique_lock<std::shared_mutex> nodesLock(m_AllNodesMutex);
	m_AllNodes.push_back(pNodeToAdd);
	return true;
}

bool EventManager::linkNodes(Node* pSource, Node* pDest, NodeInputPort destPort)
{
	switch (pDest->m_Type) {
	case Node::Type::StateRead: {

		std::cerr << "EventManager::linkNodes(): StateReadNode can't be a destination node, it gets its value from the state it tracks " << (int)pDest->m_Type << std::endl;
		return false;
	}
	case Node::Type::StateWrite: {

		// No need to read destPort here since StateWrite nodes only have the one input port
		StateWriteNode* pStateWriteNode = static_cast<StateWriteNode*>(pDest);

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