#pragma once
#include <GameBot/CoreCommon.h>
#include <GameBot/CoreAndAPIShared.h>
#include <shared_mutex>
#include <queue>
#include <mutex>
#include <unordered_set>
#include <map>
#include <shared_mutex>
#include <iostream>

struct Entity;
struct Datum {

	enum class Type {
		Undefined = 0,
		Bool = 1,
		Int = 2,
		Float = 3,
		Vec2 = 4,
		Transform = 5,
		Color = 6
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
	uint64_t m_Id;

	Node(uint64_t id, Type type) : m_Id(id), m_Type(type) {}
	virtual ~Node() {}
	virtual Datum::Type getOutputDatumType() const { return Datum::Type::Undefined; }
	virtual Datum calcOutputDatum() = 0;
	virtual void execute() {} // Only for exeutable nodes
};

struct StateReadNode : Node {
	
	const void* m_pTrackedState;
	std::shared_mutex& m_DatumMutex;
	Datum m_Datum;

	StateReadNode(uint64_t id, Datum::Type datumType, const void* pTrackedState, std::shared_mutex& mutex)
		: Node(id, Node::Type::StateRead), m_pTrackedState(pTrackedState), m_DatumMutex(mutex), m_Datum({.m_Type = datumType })
	{
	}

	Datum::Type getOutputDatumType() const override {
		return m_Datum.m_Type;
	}

	Datum calcOutputDatum() override {
		std::shared_lock<std::shared_mutex> lock(m_DatumMutex);

		m_Datum.loadValue(m_pTrackedState);
		return m_Datum;
	}
};

struct StateWriteNode : Node {

	Datum::Type m_TrackedDatumType;
	void* m_pTrackedState;

	std::shared_mutex& m_DatumMutex;

	Node* m_pSourceNodePort;

	StateWriteNode(uint64_t id, Datum::Type datumType, void* pTrackedState, std::shared_mutex& mutex)
		: Node(id, Node::Type::StateWrite), m_TrackedDatumType(datumType), m_pTrackedState(pTrackedState), m_DatumMutex(mutex), m_pSourceNodePort(nullptr)
	{}

	Datum calcOutputDatum() override {
		std::cerr << "StateWriteNode::calcValue(): no value to calculate for StateWriteNode" << std::endl;
		return {};
	}

	void execute() override {

		std::shared_lock<std::shared_mutex> portsLock(m_PortsMutex);
		if (m_pSourceNodePort == nullptr) {
			return;
		}
		Datum datumToWrite = m_pSourceNodePort->calcOutputDatum();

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
	mutable std::shared_mutex m_NodeFromIdMutex;
	std::map<uint64_t, Node*> m_NodeFromId;

	uint64_t m_NextNodeId;

public:

	EventManager();
	~EventManager();
	
	void runNodeGraph();
	void processFrameEvents();
	void createUIEvent(EventCreationReply* pReply, UIEventCreationParams params);
	void onUIEvent(UIEventData uiEvent);
	void deleteEvent(PlainReply* pReply, const char* eventId);

	// Node creation
	bool createStateNodeFromEntity(NodeCreationReply* pReply, bool isReadNode, Entity* pEntity, EntityState entityState);
	bool linkNodes(Node* pSource, Node* pDest, NodeInputPort destPort, std::string& message);

	void API_linkNodes(PlainReply* pReply, uint64_t sourceNodeId, uint64_t destNodeId, NodeInputPort destPort);
	EventManager(const EventManager& other) = delete;
	EventManager operator=(const EventManager& other) = delete;

private:
	Node* getNodeFromId(uint64_t nodeId);
};