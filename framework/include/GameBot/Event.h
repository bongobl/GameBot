#pragma once
#include <GameBot/CoreCommon.h>
#include <GameBot/CoreAndAPIShared.h>
#include <shared_mutex>
#include <queue>

struct Action {

	std::string m_SampleBehaviorProse;

	Action(std::string sampleBehaviorProse);
	virtual void execute();
};

struct Event {
	using KeyT = std::string;
	KeyT m_KeyStr;
};

class EventManager {

	// Queue of frame events
	mutable std::mutex m_FrameEventQueueMutex;
	std::queue<Event> m_FrameEventQueue;

public:
	EventManager();
	~EventManager();
	// Map of events to actions
	mutable std::shared_mutex m_ActionsFromEventMutex;
	using ActionArrayT = std::vector<Action*>;
	std::unordered_map<Event::KeyT, ActionArrayT> m_ActionsFromEvent;

	void processFrameEvents();
	void createUIEvent(UIEventCreationReply* pReply, UIEventCreationParams params);
	void onUIEvent(UIEventData uiEvent);
	void deleteEvent(PlainReply* pReply, const char* eventKey);

	EventManager(const EventManager& other) = delete;
	EventManager operator=(const EventManager& other) = delete;
};