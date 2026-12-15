#pragma once
#include <GameBot/CoreCommon.h>
#include <GameBot/CoreAndAPIShared.h>
#include <shared_mutex>
#include <queue>
#include <mutex>
#include <unordered_set>
#include <shared_mutex>

struct Event {
	using IdentifierT = std::string;
	IdentifierT m_Identifier;
};

// TODO: refactor for backward architecture
struct Node {

	std::vector<Node*> m_Dependents;
	virtual bool readyToPublish() const = 0;
	virtual void reset() = 0;
};

template<typename T>
struct StateOut : Node {
	T& m_Datum;
	std::shared_mutex& m_Mutex;
	bool m_PublishedThisFrame = false;


	StateOut(T& datum, std::shared_mutex& mutex)
		:m_Datum(datum), m_Mutex(mutex)
	{

	}

	const T& publish() const {
		std::shared_lock<std::shared_mutex> lock(m_Mutex);
		m_PublishedThisFrame = true;
		return m_Datum;
	}

	bool readyToPublish() const override {
		return !m_PublishedThisFrame;
	}

	void reset() override {
		m_PublishedThisFrame = false;
	}
};

// TODO: rename to also include fact that this manages states
class EventManager {

	// Queue of frame events
	mutable std::mutex m_FrameEventQueueMutex;
	std::queue<Event> m_FrameEventQueue;

	// Set of all tracked events
	mutable std::shared_mutex m_TrackedEventsMutex;
	std::unordered_set<Event::IdentifierT> m_TrackedEvents;

	// 
public:

	EventManager();
	~EventManager();
	
	void processFrameEvents();
	void createUIEvent(EventCreationReply* pReply, UIEventCreationParams params);
	void onUIEvent(UIEventData uiEvent);
	void deleteEvent(PlainReply* pReply, const char* eventId);

	EventManager(const EventManager& other) = delete;
	EventManager operator=(const EventManager& other) = delete;
};