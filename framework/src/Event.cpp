#include <GameBot/Event.h>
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
	// Test code for StateNode
	//using TestT = float;
	//TestT target = 46.367f;
	//std::shared_mutex targetMutex;
	//StateNode<TestT> testState(target, targetMutex);
	//Datum res = testState.calcValue();
	//int b = 5;
}
EventManager::~EventManager()
{
	std::unique_lock<std::shared_mutex> lock(m_TrackedEventsMutex);
	m_TrackedEvents.clear();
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