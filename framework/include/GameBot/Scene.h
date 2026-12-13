#pragma once
#include <GameBot/API.h>
#include <GameBot/Entity.h>
#include <GameBot/Camera.h>
#include <GameBot/CoreAndAPIShared.h>
#include <SFML/Graphics.hpp>
#include <shared_mutex>
#include <queue>
#include <iostream>

class GridView
{
	// Grid
	sf::Shader m_VertexShader;
	sf::VertexBuffer m_VertexBuffer;

public:
	GridView();

	void draw(sf::RenderWindow& window, const Camera& camera);
};

struct Action {

	std::string m_SampleBehaviorProse;

	Action(std::string sampleBehaviorProse) : m_SampleBehaviorProse(sampleBehaviorProse) {

	}
	virtual void execute() {

		// TODO: will likely need a mutex here
		std::cout << "Executing " << m_SampleBehaviorProse << std::endl;
	}
};

struct MouseEventData {
	Vec2 screenPosition;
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
class Scene {

	RenderConfig m_RenderConfig;
	mutable std::shared_mutex m_RenderConfigMutex;

	bool m_isWindowSelfManaged = true;

	sf::RenderWindow* m_pWindow = nullptr;
	sf::Vector2f windowInitialExtents = sf::Vector2f(0, 0);
	sf::Transform m_sfScreenFromHomog;
	sf::Vector2i mousePosition;

	UIFrameData m_UIFrameData;

	GridView m_GridView;

	EntityList m_EntityList;
	Camera m_Camera;
	EventManager m_EventManager;
	
public:

	Scene(int64_t windowHandle, RenderConfig renderConfig);
	~Scene();

	Scene(const Scene& other) = delete;
	Scene& operator=(const Scene& other) = delete;

	bool isSelfManagedRenderWindowOpen() const;

	// Scene lifecycle
	void updateState(float deltaTime);
	void render();
	void updateRenderConfig(RenderConfig renderConfig);

	void updateUIFrameData(UIFrameData frameData);
	void updateScreenSpaceCameraControlRig(ScreenSpaceControls controls);

	EntityList* getEntityList();
	Camera* getCamera();
	EventManager* getEventManager();

	void makeSnapshot(SnapshotData* pSnapshotData, PlainReply* pReply, uint8_t transformSpace);
};