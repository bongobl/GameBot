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

Action::Action(std::string sampleBehaviorProse) : m_SampleBehaviorProse(sampleBehaviorProse) {

}
void Action::execute() 
{
	// TODO: will likely need a mutex here
	std::cout << "Executing " << m_SampleBehaviorProse << std::endl;
}

EventManager::EventManager()
{

}
EventManager::~EventManager()
{
	// Clear event-action bindings, need to delete heap allocated actions arrays
	std::unique_lock<std::shared_mutex> eventMapLock(m_ActionsFromEventMutex);

	for (auto iter = m_ActionsFromEvent.begin(); iter != m_ActionsFromEvent.end(); ++iter) {

		EventManager::ActionArrayT& actions = iter->second;

		for (int i = 0; i < actions.size(); ++i) {
			Action*& pCurrAction = actions.at(i);
			std::cout << "deleting action " << pCurrAction->m_SampleBehaviorProse << std::endl;
			delete pCurrAction;
			pCurrAction = nullptr;
		}
	}

	m_ActionsFromEvent.clear();
}

void EventManager::processFrameEvents()
{
	std::unique_lock<std::mutex> eventsLock(m_FrameEventQueueMutex);
	std::shared_lock<std::shared_mutex> eventMapLock(m_ActionsFromEventMutex);

	while (!m_FrameEventQueue.empty()) {
		Event currEvent = m_FrameEventQueue.front();

		const auto& eventAndActionsIter = m_ActionsFromEvent.find(currEvent.m_Identifier);

		if (eventAndActionsIter != m_ActionsFromEvent.end()) {
			const EventManager::ActionArrayT& actions = eventAndActionsIter->second;

			std::cout << "---" << std::endl;
			for (int i = 0; i < actions.size(); ++i) {
				Action* pCurrAction = actions.at(i);
				pCurrAction->execute();
			}
		}
		m_FrameEventQueue.pop();
	}
}

void EventManager::createUIEvent(EventCreationReply* pReply, UIEventCreationParams params)
{
	std::unique_lock<std::shared_mutex> eventMapLock(m_ActionsFromEventMutex);

	std::string message = "";

	std::string deviceStr = params.isMouse ? "Mouse" : "Keyboard";
	std::string uiElemStr = params.isMouse ? mouseStringFromButtonNumber(params.buttonNum) : std::string(params.keysym);

	std::string identifier;
	Action* pAction = nullptr;

	if (params.isMouse) {
		identifier = (params.onPress ? "MouseButtonPress-" : "MouseButtonRelease-") + uiElemStr;
		pAction = new Action("sample action for mouse " + uiElemStr + (params.onPress ? " button press" : " button release"));
	}
	else {
		identifier = (params.onPress ? "KeyPress-" : "KeyRelease-") + uiElemStr;
		pAction = new Action("sample action for " + uiElemStr + (params.onPress ? " key press" : " key release"));
	}

	EventManager::ActionArrayT singleActionArray = { pAction };
	auto [iter, wasInserted] = m_ActionsFromEvent.try_emplace(identifier, singleActionArray);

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
	std::unique_lock<std::shared_mutex> eventMapLock(m_ActionsFromEventMutex);

	std::string message = "";
	auto iter = m_ActionsFromEvent.find(std::string(eventId));

	if (iter == m_ActionsFromEvent.end()) {
		message = "Event with identifier " + std::string(eventId) + " not found";
		strcpy(pReply->message, message.c_str());
		pReply->success = false;
		return;
	}

	// delete actions associated with event
	const EventManager::ActionArrayT& actions = iter->second;

	std::cout << "---" << std::endl;
	for (int i = 0; i < actions.size(); ++i) {
		Action* pCurrAction = actions.at(i);
		std::cout << "deleting action " << pCurrAction->m_SampleBehaviorProse << std::endl;
		delete pCurrAction;
		pCurrAction = nullptr;
	}

	// delete event itself
	m_ActionsFromEvent.erase(iter);
	if (message == "") {
		message = "Event with identifier " + std::string(eventId) + " successfully removed";
	}
	strcpy(pReply->message, message.c_str());
	pReply->success = true;
}