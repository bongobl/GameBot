#pragma once
#include <GameBot/CoreCommon.h>
#include <GameBot/CoreAndAPIShared.h>
#include <shared_mutex>
#include <queue>
#include <mutex>
#include <unordered_set>
#include <shared_mutex>
#include <iostream>

struct Entity;
struct Datum {

	enum class Type {
		Bool = 0,
		Int = 1,
		Float = 2,
		Vec2 = 3,
		Transform = 4,
		Color = 5
	};

	Type m_Type;
	
	union {
		bool boolValue = false;
		int intValue;
		float floatValue;
		Vec2 vec2Value;
		Transform transformValue;
		Color colorValue;
	};

	void loadValue(const void* pSource)
	{
		switch (m_Type) {
		case Type::Bool:
			boolValue = *static_cast<const bool*>(pSource);
			break;
		case Type::Int:
			intValue = *static_cast<const int*>(pSource);
			break;
		case Type::Float:
			floatValue = *static_cast<const float*>(pSource);
			break;
		case Type::Vec2:
			vec2Value = *static_cast<const Vec2*>(pSource);
			break;
		case Type::Transform:
			transformValue = *static_cast<const Transform*>(pSource);
			break;
		case Type::Color:
			colorValue = *static_cast<const Color*>(pSource);
			break;
		default:
			std::cerr << "Datum::load(): Unhandled case for m_Type = " << (int)m_Type << std::endl;
			exit(1);
		}
	}
	void storeValue(void* pDest)
	{
		switch (m_Type) {
		case Type::Bool:
			*static_cast<bool*>(pDest) = boolValue;
			break;
		case Type::Int:
			*static_cast<int*>(pDest) = intValue;
			break;
		case Type::Float:
			*static_cast<float*>(pDest) = floatValue;
			break;
		case Type::Vec2:
			*static_cast<Vec2*>(pDest) = vec2Value;
			break;
		case Type::Transform:
			*static_cast<Transform*>(pDest) = transformValue;
			break;
		case Type::Color:
			*static_cast<Color*>(pDest) = colorValue;
			break;
		default:
			std::cerr << "Datum::store(): Unhandled case for m_Type = " << (int)m_Type << std::endl;
			exit(1);
		}
	}
};

struct Node {

	enum class Type {
		StateRead = 0,
		StateWrite = 1,
	};

	Type m_Type;
	std::shared_mutex m_PortsMutex;

	Node(Type type) : m_Type(type) {}
	virtual ~Node() {}
	virtual Datum calcDatum() = 0;
	virtual void execute() {}
};

struct StateReadNode : Node {
	
	const void* m_pTrackedState;
	std::shared_mutex& m_DatumMutex;
	Datum m_Datum;

	StateReadNode(Datum::Type m_DatumType, const void* pTrackedState, std::shared_mutex& mutex)
		: Node(Node::Type::StateRead), m_pTrackedState(pTrackedState), m_DatumMutex(mutex), m_Datum({.m_Type = m_DatumType})
	{
	}

	Datum calcDatum() override {
		std::shared_lock<std::shared_mutex> lock(m_DatumMutex);

		m_Datum.loadValue(m_pTrackedState);
		return m_Datum;
	}
};

struct StateWriteNode : Node {

	void* m_pTrackedState;

	std::shared_mutex& m_DatumMutex;
	Datum m_Datum;

	Node* m_pSourceNodePort;

	StateWriteNode(Datum::Type m_DatumType, void* pTrackedState, std::shared_mutex& mutex)
		: Node(Node::Type::StateWrite), m_pTrackedState(pTrackedState), m_DatumMutex(mutex), m_pSourceNodePort(nullptr)
	{}

	Datum calcDatum() override {
		std::cerr << "StateWriteNode::calcValue(): no value to calculate for StateWriteNode" << std::endl;
		return {};
	}

	void execute() override {

		std::shared_lock<std::shared_mutex> portsLock(m_PortsMutex);
		if (m_pSourceNodePort == nullptr) {
			return;
		}
		Datum datumToWrite = m_pSourceNodePort->calcDatum();

		std::unique_lock<std::shared_mutex> datumLock(m_DatumMutex);
		datumToWrite.storeValue(m_pTrackedState);
	}
};

/////////////////////////////////////////////////////////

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

	// All nodes
	mutable std::shared_mutex m_AllNodesMutex;
	std::vector<Node*> m_AllNodes;

public:

	EventManager();
	~EventManager();
	
	void runNodeGraph();
	void processFrameEvents();
	void createUIEvent(EventCreationReply* pReply, UIEventCreationParams params);
	void onUIEvent(UIEventData uiEvent);
	void deleteEvent(PlainReply* pReply, const char* eventId);

	// Node creation
	bool createStateNodeFromEntity(bool isReadNode, Entity* pEntity, EntityState entityState);
	bool linkNodes(Node* pSource, Node* pDest, NodeInputPort destPort);
	EventManager(const EventManager& other) = delete;
	EventManager operator=(const EventManager& other) = delete;
};