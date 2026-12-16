#pragma once
#include <GameBot/CoreCommon.h>
#include <GameBot/CoreAndAPIShared.h>
#include <shared_mutex>
#include <queue>
#include <mutex>
#include <unordered_set>
#include <shared_mutex>


struct Datum {

	enum class Type {
		Bool = 0,
		Int = 1,
		Float = 2,
		Vec2 = 3,
		Transform = 4
	};

	Type m_Type;
	
	union {
		bool boolDatum = false;
		int intDatum;
		float floatDatum;
		Vec2 vec2Datum;
		Transform transformDatum;
	};
};

template<typename T>
struct DatumUtils
{
	using Type = std::nullopt_t;
};

template<>
struct DatumUtils<bool> {

	static constexpr Datum::Type m_DatumType = Datum::Type::Bool;
	static Datum getDatum(bool src) {
		return { .m_Type = m_DatumType , .boolDatum = src };
	}
};

template<>
struct DatumUtils<int> {

	static constexpr Datum::Type m_DatumType = Datum::Type::Int;
	static Datum getDatum(int src) {
		return { .m_Type = m_DatumType , .intDatum = src };
	}
};

template<>
struct DatumUtils<float> {

	static constexpr Datum::Type m_DatumType = Datum::Type::Float;
	static Datum getDatum(float src) {
		return { .m_Type = m_DatumType , .floatDatum = src };
	}
};

template<>
struct DatumUtils<Vec2> {

	static constexpr Datum::Type m_DatumType = Datum::Type::Vec2;
	static Datum getDatum(Vec2 src) {
		return { .m_Type = m_DatumType , .vec2Datum = src };
	}
};

template<>
struct DatumUtils<Transform> {

	static constexpr Datum::Type m_DatumType = Datum::Type::Transform;
	static Datum getDatum(Transform src) {
		return { .m_Type = m_DatumType , .transformDatum = src };
	}
};

struct Node {

	bool m_IsDestinationNode;

	Node(bool isDestinationNode) : m_IsDestinationNode(isDestinationNode) {}
	virtual ~Node() {}
	virtual Datum calcValue() = 0;

};

template<typename T>
struct StateNode : Node {
	
	T& m_trackedState;
	std::shared_mutex& m_Mutex;


	StateNode(T& trackedState, std::shared_mutex& mutex)
		: Node(false), m_trackedState(trackedState), m_Mutex(mutex)
	{
		
	}

	Datum calcValue() override {
		std::shared_lock<std::shared_mutex> lock(m_Mutex);
		Datum datum = DatumUtils<T>::getDatum(m_trackedState);

		return datum;
	}
};

//////////////////////////////////////////////////////////

struct Event {
	using IdentifierT = std::string;
	IdentifierT m_Identifier;
};

// TODO: rename to also include fact that this manages states
class EventManager {

	// Queue of frame events
	mutable std::mutex m_FrameEventQueueMutex;
	std::queue<Event> m_FrameEventQueue;

	// Set of all tracked events
	mutable std::shared_mutex m_TrackedEventsMutex;
	std::unordered_set<Event::IdentifierT> m_TrackedEvents;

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