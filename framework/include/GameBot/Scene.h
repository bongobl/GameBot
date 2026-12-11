#pragma once
#include <GameBot/API.h>
#include <GameBot/Entity.h>
#include <GameBot/CoreAndAPIShared.h>
#include <SFML/Graphics.hpp>
#include <shared_mutex>
#include <mutex>
#include <queue>
#include <iostream>

class Camera {
public: // TODO: look into making this private
	struct ComputedState {
		// computed states
		float pixelsPerWorldUnit = 1;
		Transform cameraFromWorld;
		sf::Glsl::Mat4 glsl_homogFromWorld = sf::Glsl::Mat4(sf::Transform::Identity);
	};

	// keeping public so we can manually lock/unlock it when producing snapshot
	mutable std::shared_mutex m_TransformMutex;
	Transform m_WorldFromCamera;

	ComputedState m_ComputedState;
	mutable std::shared_mutex computedStatesMutex;
	
public:

	// constant over lifetime (no mutex needed)
	float m_widthFromHeight;
	sf::Transform m_sfHomogFromCamera = sf::Transform::Identity;

	
	static constexpr float MaxScale = 100.0f;
	static constexpr float MinScale = 1.0f;
	static constexpr float StartingScale = 13.0f;

	Camera();
	
	// setters
	void setPosition(Vec2 position);
	void setOrientation(float orientation);
	void setScale(float scale);

	// delta setters
	void move(Vec2 delta);
	void rotate(float deltaDegrees);
	void incrementScale(float deltaScale);

	bool setTransform(const Transform& transform, std::string* pMessage = nullptr);
	Transform getTransform() const;

	bool validateScale(std::string* pMessage = nullptr);

	// Computed state
	void updateComputedState(int initialWindowHeight);
	ComputedState getComputedState() const;

	void API_setTransform(PlainReply* pReply, Transform transform);
	void API_getTransform(TransformReply* pReply) const;
};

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

enum class EventType {
	Undefined = 0,
	Keyboard = 1,
	Mouse = 2
};
struct MouseEventData {
	Vec2 screenPosition;
};

struct Event {
	using KeyT = std::string;
	KeyT m_KeyStr;
	EventType m_Type;
};

class EventTracker {
	
	// Queue of frame events
	mutable std::mutex m_FrameEventQueueMutex;
	std::queue<Event> m_FrameEventQueue;

public:
	EventTracker();
	~EventTracker();
	// Map of events to actions
	mutable std::shared_mutex m_ActionsFromEventMutex;
	using ActionArrayT = std::vector<Action*>;
	std::unordered_map<Event::KeyT, ActionArrayT> m_ActionsFromEvent;

	void processFrameEvents();
	void createUIEvent(UIEventCreationReply* pReply, UIEventCreationParams params);
	void onUIEvent(UIEventData uiEvent);
	void deleteEvent(PlainReply* pReply, const char* eventKey);

	EventTracker(const EventTracker& other) = delete;
	EventTracker operator=(const EventTracker& other) = delete;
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
	EventTracker m_EventTracker;
	

public:

	Scene(int64_t windowHandle, RenderConfig renderConfig);
	~Scene();
	bool isSelfManagedRenderWindowOpen() const;

	// Scene lifecycle
	void updateState(float deltaTime);
	void render();
	void updateRenderConfig(RenderConfig renderConfig);

	void updateUIFrameData(UIFrameData frameData);
	void updateScreenSpaceCameraControlRig(ScreenSpaceControls controls);

	EntityList* getEntityList();
	Camera* getCamera();
	EventTracker* getEventTracker();

	void makeSnapshot(SnapshotData* pSnapshotData, PlainReply* pReply, uint8_t transformSpace);
};