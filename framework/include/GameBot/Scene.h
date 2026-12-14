#pragma once
#include <GameBot/API.h>
#include <GameBot/Entity.h>
#include <GameBot/Camera.h>
#include <GameBot/Event.h>
#include <GameBot/CoreAndAPIShared.h>
#include <SFML/Graphics.hpp>
#include <shared_mutex>

class GridView
{
	// Grid
	sf::Shader m_VertexShader;
	sf::VertexBuffer m_VertexBuffer;

public:
	GridView();

	void draw(sf::RenderWindow& window, const Camera& camera);
};

class Scene {

	RenderConfig m_RenderConfig;
	mutable std::shared_mutex m_RenderConfigMutex;

	bool m_isWindowSelfManaged = true;

	sf::RenderWindow* m_pWindow = nullptr;
	sf::Vector2f windowInitialExtents = sf::Vector2f(0, 0);
	sf::Transform m_sfScreenFromHomog;
	sf::Vector2i m_selfManagedWindowMousePosition;

	std::shared_mutex m_UIFrameDataMutex;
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
	void stepFrame(float deltaTime);
	void render();
	void updateRenderConfig(RenderConfig renderConfig);

	void updateUIFrameData(UIFrameData frameData);
	void updateScreenSpaceCameraControlRig(ScreenSpaceControls controls);

	EntityList* getEntityList();
	Camera* getCamera();
	EventManager* getEventManager();

	void makeSnapshot(SnapshotData* pSnapshotData, PlainReply* pReply, uint8_t transformSpace);
private:
	void handleSelfManagedWindowUIEvents();
};