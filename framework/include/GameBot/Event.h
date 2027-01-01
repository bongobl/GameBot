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
	
	Datum::Type m_TrackedDatumType;
	std::function<Datum()> m_fnReadState;
	

	StateReadNode(uint64_t id, Datum::Type datumType, std::function<Datum()> fnReadState)
		: Node(id, Node::Type::StateRead), m_TrackedDatumType(datumType), m_fnReadState(fnReadState)
	{
	}

	Datum::Type getOutputDatumType() const override {
		return m_TrackedDatumType;
	}

	Datum calcOutputDatum() override {
		
		Datum datum = m_fnReadState();

		return datum;
	}
};

struct StateWriteNode : Node {

	Datum::Type m_TrackedDatumType;
	std::function<void(Datum)> m_fnWriteState;

	Node* m_pSourceNodePort;

	StateWriteNode(uint64_t id, Datum::Type datumType, std::function<void(Datum)> fnWriteState)
		: Node(id, Node::Type::StateWrite), m_TrackedDatumType(datumType), m_fnWriteState(fnWriteState), m_pSourceNodePort(nullptr)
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

		m_fnWriteState(datumToWrite);
		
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