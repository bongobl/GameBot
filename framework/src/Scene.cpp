#include <GameBot/Scene.h>
#include <GameBot/CoreCommon.h>
#include <windows.h>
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

Camera::Camera() : 
	m_WorldFromCamera({ .position = { .x = 0, .y = 0 }, .orientation = 0, .scale = Camera::StartingScale }),
	m_widthFromHeight(0)
{
}

void Camera::setPosition(Vec2 position) 
{
	std::unique_lock<std::shared_mutex> lock(m_TransformMutex);
	m_WorldFromCamera.position = position;
}

void Camera::updateComputedState(int initialWindowHeight)
{
	std::unique_lock<std::shared_mutex> lock(computedStatesMutex);

	const Transform& cameraTransform = getTransform();

	m_ComputedState.pixelsPerWorldUnit = (initialWindowHeight / 2.0f) / cameraTransform.scale;
	m_ComputedState.cameraFromWorld = inverse(cameraTransform);
	m_ComputedState.glsl_homogFromWorld = sf::Glsl::Mat4(m_sfHomogFromCamera * sf::fromCore(m_ComputedState.cameraFromWorld));
}

Camera::ComputedState Camera::getComputedState() const
{
	std::shared_lock<std::shared_mutex> lock(computedStatesMutex);
	return m_ComputedState;
}
void Camera::setOrientation(float orientation) {
	std::unique_lock<std::shared_mutex> lock(m_TransformMutex);
	m_WorldFromCamera.orientation = orientation;
}

void Camera::setScale(float scale) {
	std::unique_lock<std::shared_mutex> lock(m_TransformMutex);
	m_WorldFromCamera.scale = scale;
	validateScale();
}

void Camera::move(Vec2 delta) {

	std::unique_lock<std::shared_mutex> lock(m_TransformMutex);
	m_WorldFromCamera.position.x += delta.x;
	m_WorldFromCamera.position.y += delta.y;
}

void Camera::rotate(float deltaDegrees) {
	std::unique_lock<std::shared_mutex> lock(m_TransformMutex);
	m_WorldFromCamera.orientation += deltaDegrees;
}

void Camera::incrementScale(float deltaScale) {
	std::unique_lock<std::shared_mutex> lock(m_TransformMutex);
	m_WorldFromCamera.scale += deltaScale;
	validateScale();
}

bool Camera::setTransform(const Transform& transform, std::string* pMessage) {

	std::unique_lock<std::shared_mutex> lock(m_TransformMutex);
	m_WorldFromCamera = transform;

	return validateScale(pMessage);
}

Transform Camera::getTransform() const {
	std::shared_lock<std::shared_mutex> lock(m_TransformMutex);
	return m_WorldFromCamera;
}

bool Camera::validateScale(std::string* pMessage)
{
	if (m_WorldFromCamera.scale > Camera::MaxScale) {

		if (pMessage) {
			*pMessage = "Warning: camera scale can not be greater than " + std::to_string(Camera::MaxScale) + ", setting camera scale to " + std::to_string(Camera::MaxScale);
		}
		
		m_WorldFromCamera.scale = Camera::MaxScale;
	}
	else if (m_WorldFromCamera.scale < Camera::MinScale) {

		if (pMessage) {
			*pMessage = "Warning: camera scale can not be less than " + std::to_string(Camera::MinScale) + ", setting camera scale to " + std::to_string(Camera::MinScale);
		}
		
		m_WorldFromCamera.scale = Camera::MinScale;
	}
	return true;
}

void Camera::API_setTransform(PlainReply* pReply, Transform transform)
{
	// tentatively set success string
	std::string message;

	pReply->success = setTransform(transform, &message);

	if (message == "") {
		message = "Camera transform set successfully";
	}
	strcpy(pReply->message, message.c_str());
}

void Camera::API_getTransform(TransformReply* pReply) const
{
	pReply->transform = getTransform();
	pReply->cameraWidthFromHeight = m_widthFromHeight;

	pReply->success = true;
	strcpy(pReply->message, "Camera transform obtained successfully");
}
///////////////////////////////////////////////////////////////////

GridView::GridView()
{
	if (!m_VertexShader.loadFromFile("gridShader.vert", sf::Shader::Type::Vertex)) {
		std::cerr << "Vertex shader not found" << std::endl;
		exit(1);
	}

	m_VertexBuffer.setPrimitiveType(sf::PrimitiveType::Lines);
	if (!m_VertexBuffer.create(1600)) {
		std::cerr << "Failed to create grid vertex buffer" << std::endl;
		exit(1);
	}
}

void GridView::draw(sf::RenderWindow& window, const Camera& camera)
{

	const Transform& cameraTransform = camera.getTransform();

	float minX = 0, maxX = 0, minY = 0, maxY = 0;
	Vec2 cameraCorners[4] = {
		{ .x = camera.m_widthFromHeight, .y = 1 },
		{ .x = camera.m_widthFromHeight, .y = -1 },
		{ .x = -camera.m_widthFromHeight, .y = 1 },
		{ .x = -camera.m_widthFromHeight, .y = -1 },
	};

	for (int i = 0; i < 4; ++i) {

		Vec2 worldCorner = cameraTransform * cameraCorners[i];

		if (i == 0) {
			minX = maxX = worldCorner.x;
			minY = maxY = worldCorner.y;
		}
		else {
			maxX = worldCorner.x > maxX ? worldCorner.x : maxX;
			minX = worldCorner.x < minX ? worldCorner.x : minX;
			maxY = worldCorner.y > maxY ? worldCorner.y : maxY;
			minY = worldCorner.y < minY ? worldCorner.y : minY;
		}
	}

	int numXLines = (int)std::max(0, (int)floor(maxX) - (int)ceil(minX) + 1);
	int numYLines = (int)std::max(0, (int)floor(maxY) - (int)ceil(minY) + 1);

	int numTotalVerts = (numXLines + numYLines) * 2;
	// std::cout << "numXLines = " << numXLines << ", numYLines = " << numYLines << ", numTotalVerts = " << numTotalVerts << std::endl;

	m_VertexShader.setUniform("homogFromWorld", camera.getComputedState().glsl_homogFromWorld);
	m_VertexShader.setUniform("cameraScale", cameraTransform.scale);
	m_VertexShader.setUniform("minX", minX);
	m_VertexShader.setUniform("maxX", maxX);
	m_VertexShader.setUniform("minY", minY);
	m_VertexShader.setUniform("maxY", maxY);
	m_VertexShader.setUniform("numXLines", numXLines);
	m_VertexShader.setUniform("numTotalVerts", numTotalVerts);

	sf::RenderStates states;
	states.shader = &m_VertexShader;
	window.draw(m_VertexBuffer, 0, numTotalVerts, states);
}

///////////////////////////////////////////////////////////////////
EventTracker::EventTracker()
{

}
EventTracker::~EventTracker()
{
	// Clear event-action bindings, need to delete heap allocated actions arrays
	std::unique_lock<std::shared_mutex> eventMapLock(m_ActionsFromEventMutex);

	for (auto iter = m_ActionsFromEvent.begin(); iter != m_ActionsFromEvent.end(); ++iter) {

		EventTracker::ActionArrayT& actions = iter->second;

		for (int i = 0; i < actions.size(); ++i) {
			Action*& pCurrAction = actions.at(i);
			std::cout << "deleting action " << pCurrAction->m_SampleBehaviorProse << std::endl;
			delete pCurrAction;
			pCurrAction = nullptr;
		}
	}

	m_ActionsFromEvent.clear();
}

void EventTracker::processFrameEvents()
{
	std::unique_lock<std::mutex> eventsLock(m_FrameEventQueueMutex);
	std::shared_lock<std::shared_mutex> eventMapLock(m_ActionsFromEventMutex);

	while (!m_FrameEventQueue.empty()) {
		Event currEvent = m_FrameEventQueue.front();

		const auto& eventAndActionsIter = m_ActionsFromEvent.find(currEvent.m_KeyStr);

		if (eventAndActionsIter != m_ActionsFromEvent.end()) {
			const EventTracker::ActionArrayT& actions = eventAndActionsIter->second;

			std::cout << "---" << std::endl;
			for (int i = 0; i < actions.size(); ++i) {
				Action* pCurrAction = actions.at(i);
				pCurrAction->execute();
			}
		}
		m_FrameEventQueue.pop();
	}
}

void EventTracker::createUIEvent(UIEventCreationReply* pReply, UIEventCreationParams params)
{
	std::unique_lock<std::shared_mutex> eventMapLock(m_ActionsFromEventMutex);

	std::string message = "";

	std::string deviceStr = params.isMouse ? "Mouse" : "Keyboard";
	std::string uiElemStr = params.isMouse ? mouseStringFromButtonNumber(params.buttonNum) : std::string(params.keysym);

	std::string eventKey;
	Action* pAction = nullptr;

	if (params.isMouse) {
		eventKey = (params.onPress ? "MouseButtonPress-" : "MouseButtonRelease-") + uiElemStr;
		 pAction= new Action("sample action for mouse " + uiElemStr + (params.onPress ? " button press" : " button release"));
	}
	else {
		eventKey = (params.onPress ? "KeyPress-" : "KeyRelease-") + uiElemStr;
		pAction = new Action("sample action for " + uiElemStr + (params.onPress ? " key press" : " key release"));
	}
	 
	EventTracker::ActionArrayT singleActionArray = { pAction };
	auto [iter, wasInserted] = m_ActionsFromEvent.try_emplace(eventKey, singleActionArray);

	strcpy(pReply->eventKey, eventKey.c_str());

	if (params.isMouse) {
		if (!wasInserted) {
			message = "Mouse event for " + uiElemStr + (params.onPress ? " button press" : " button release") + " already exists, event key provided";
		}

		if (message == "") {
			message = "Mouse event for " + uiElemStr + (params.onPress ? " button press" : " button release") + " added successfully";
		}
	}
	else {
		if (!wasInserted) {
			message = "Keyboard event for '" + uiElemStr + "'" + (params.onPress ? " key press" : " key release") + " already exists, event key provided";
		}

		if (message == "") {
			message = "Keyboard event for '" + uiElemStr + "'" + (params.onPress ? " key press" : " key release") + " added successfully";
		}
	}
	
	strcpy(pReply->message, message.c_str());
	pReply->success = wasInserted;
}

void EventTracker::onUIEvent(UIEventData uiEventData)
{
	std::unique_lock<std::mutex> eventQueueLock(m_FrameEventQueueMutex);

	Event keyEvent;

	// convert raw UI event into Event
	if (uiEventData.isMouse) {

		keyEvent =  {.m_KeyStr = (uiEventData.isPressed ? "MouseButtonPress-" : "MouseButtonRelease-") + mouseStringFromButtonNumber(uiEventData.buttonNum) };
	}
	else {
		keyEvent = { .m_KeyStr = (uiEventData.isPressed ? "KeyPress-" : "KeyRelease-") + std::string(uiEventData.keysym) };
	}
	

	//std::cout << keyEvent.m_KeyStr << std::endl;
	m_FrameEventQueue.push(keyEvent);
}

void EventTracker::deleteEvent(PlainReply* pReply, const char* eventKey)
{
	std::unique_lock<std::shared_mutex> eventMapLock(m_ActionsFromEventMutex);

	std::string message = "";
	auto iter = m_ActionsFromEvent.find(std::string(eventKey));
	
	if (iter == m_ActionsFromEvent.end()) {
		message = "Event with key " + std::string(eventKey) + " not found";
		strcpy(pReply->message, message.c_str());
		pReply->success = false;
		return;
	}

	// delete actions associated with event
	const EventTracker::ActionArrayT& actions = iter->second;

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
		message = "Event with key " + std::string(eventKey) + " successfully removed";
	}
	strcpy(pReply->message, message.c_str());
	pReply->success = true;
}
///////////////////////////////////////////////////////////////////
Scene::Scene(int64_t windowHandle, RenderConfig renderConfig) :
	m_RenderConfig(renderConfig)
{
	sf::ContextSettings settings;
	settings.antiAliasingLevel = 8;

	if (windowHandle) {
		m_isWindowSelfManaged = false;
		m_pWindow = new sf::RenderWindow((HWND)windowHandle, settings);
	}
	else {
		m_isWindowSelfManaged = true;
		m_pWindow = new sf::RenderWindow(sf::VideoMode({ 1920, 1480 }), "GameBot self managed window", sf::State::Windowed, settings);

		m_pWindow->setKeyRepeatEnabled(false);
	}

	sf::RenderWindow& window = *m_pWindow;

	// TODO: We also have a frame rate limiter in the app layer which gives us the delta time.
	// Leaning towards keeping it in the app and removing this call, need to investigate
	window.setFramerateLimit(120);

	// read window initial size
	windowInitialExtents = (sf::Vector2f)window.getSize();

	m_sfScreenFromHomog = sf::Transform()
		.translate(sf::Vector2f(windowInitialExtents.x / 2, windowInitialExtents.y / 2))
		.scale(sf::Vector2f(windowInitialExtents.x / 2, -windowInitialExtents.y / 2));

	// camera constants
	m_Camera.m_widthFromHeight = (float)windowInitialExtents.x / windowInitialExtents.y;
	m_Camera.m_sfHomogFromCamera = m_Camera.m_sfHomogFromCamera.scale(sf::Vector2f((float)windowInitialExtents.y / windowInitialExtents.x, 1));

	mousePosition = sf::Mouse::getPosition(window);

	// The thread that initializes this window may not be the one that renders to it
	// deactivate OpenGL context for this thread. (in all our apps they are the same thread though)
	(void)window.setActive(false);
}
Scene::~Scene()
{
	delete m_pWindow;
	m_pWindow = nullptr;
}

bool Scene::isSelfManagedRenderWindowOpen() const
{
	if (!m_isWindowSelfManaged) {
		std::cerr << "\nError: Calling Scene::isSelfManagedRenderWindowOpen() on a non-self managed window" << std::endl;
		exit(1);
	}
	return m_pWindow->isOpen();
}

void Scene::updateState(float deltaTime)
{
	// activate OpenGL context for on thread (idk if we need to do this for event polling/window stuff, but leaving it here to be safe)
	(void)m_pWindow->setActive(true);

	// Update mouse tracking
	sf::Vector2i prevFrameMousePosition = mousePosition;
	mousePosition = sf::Mouse::getPosition(*m_pWindow);
	sf::Vector2i deltaMouseScreenSpace = mousePosition - prevFrameMousePosition;

	// process accumulated events
	m_EventTracker.processFrameEvents();

	// Scene controls for self managed windows
	if (m_isWindowSelfManaged) {

		ScreenSpaceControls controls;

		while (const std::optional event = m_pWindow->pollEvent())
		{
			if (event->is<sf::Event::Closed>())
				m_pWindow->close();

			if (m_pWindow->hasFocus()) {
				if (const sf::Event::MouseWheelScrolled* mouseWheelScrolled = event->getIf<sf::Event::MouseWheelScrolled>()) {

					float scrollDelta = mouseWheelScrolled->delta;
					controls.zoom = scrollDelta;
				}

				if (const sf::Event::MouseButtonPressed* MouseButtonPressed = event->getIf<sf::Event::MouseButtonPressed>()) {

					if (MouseButtonPressed->button == sf::Mouse::Button::Middle) {
						m_Camera.setTransform({ .position = Vec2(0,0), .orientation = 0, .scale = 13 });
					}
				}
			}
		}

		if (m_pWindow->hasFocus()) {
			if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {

				controls.moveX = deltaMouseScreenSpace.x;
				controls.moveY = deltaMouseScreenSpace.y;
			}

			if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Right)) {
				
				controls.rotate = deltaMouseScreenSpace.x;
			}
		}

		updateUIFrameData({ .mouseScreenPosition = sf::toCore((sf::Vector2f)mousePosition) });
		updateScreenSpaceCameraControlRig(controls);
	} // END is self managed window

	m_Camera.updateComputedState(windowInitialExtents.y);

	// Test just to make sure window updates every frame
	m_EntityList.dummyUpdateShapes(deltaTime);
}
void Scene::render()
{
	std::shared_lock<std::shared_mutex> renderConfigLock(m_RenderConfigMutex);

	// activate OpenGL context for on thread for drawing
	(void)m_pWindow->setActive(true);

	// Draw
	m_pWindow->clear();

	// Grid background mode
	if (m_RenderConfig.gridViewMode == GRID_VIEW_MODE_BACKGROUND)
	{
		m_GridView.draw(*m_pWindow, m_Camera);
	}
	
	// draw rest of scene
	m_EntityList.draw(*m_pWindow, m_Camera, m_RenderConfig);

	// Grid foreground mode
	if (m_RenderConfig.gridViewMode == GRID_VIEW_MODE_FOREGROUND)
	{
		m_GridView.draw(*m_pWindow, m_Camera);
	}
	m_pWindow->display();
}

void Scene::updateRenderConfig(RenderConfig renderConfig)
{
	std::unique_lock<std::shared_mutex> renderConfigLock(m_RenderConfigMutex);
	m_RenderConfig = renderConfig;
}

void Scene::updateUIFrameData(UIFrameData frameData)
{
	m_UIFrameData = frameData;

	// test converting screen coordinates to world coordinates
	sf::Transform worldFromScreen = sf::fromCore(m_Camera.m_WorldFromCamera) * (m_sfScreenFromHomog * m_Camera.m_sfHomogFromCamera).getInverse();
	sf::Vector2f worldMousePosition = worldFromScreen * sf::fromCore(m_UIFrameData.mouseScreenPosition);
	//std::cout << "worldMousePosition: " << worldMousePosition.x << ", " << worldMousePosition.y << std::endl;
}
void Scene::updateScreenSpaceCameraControlRig(ScreenSpaceControls controls)
{
	sf::Vector2f deltaMouseScreenSpace(controls.moveX, controls.moveY);

	const Transform& cameraTransform = m_Camera.getTransform();

	// Move
	sf::Vector2f cameraDeltaWorldSpaceYFlipped = deltaMouseScreenSpace.rotatedBy(-sf::degrees(cameraTransform.orientation)) / m_Camera.getComputedState().pixelsPerWorldUnit;
	m_Camera.move(Vec2(-cameraDeltaWorldSpaceYFlipped.x, cameraDeltaWorldSpaceYFlipped.y));

	// Rotate
	m_Camera.rotate(controls.rotate / 14.0f);

	// Scale
	m_Camera.incrementScale(-controls.zoom);

	// keep in bounds
	m_Camera.validateScale();
}

EntityList* Scene::getEntityList()
{
	return &m_EntityList;
}

Camera* Scene::getCamera()
{
	return &m_Camera;
}

EventTracker* Scene::getEventTracker()
{
	return &m_EventTracker;
}
void Scene::makeSnapshot(SnapshotData* pSnapshotData, PlainReply* pReply, uint8_t transformSpace)
{
	// Lock camera and entities mutexes so that snapshot is atomic
	std::scoped_lock lock(m_Camera.m_TransformMutex, m_EntityList.m_RootEntity.m_Mutex);

	std::string message = "";

	// Camera data
	pSnapshotData->cameraTransform = m_Camera.m_WorldFromCamera;
	pSnapshotData->cameraWidthFromHeight = m_Camera.m_widthFromHeight;

	// Entities data
	const EntityList::MapT& entityIterFromId = m_EntityList.m_EntityIterFromId;
	pSnapshotData->numEntities = entityIterFromId.size();

	if (pSnapshotData->numEntities > 0) {
		pSnapshotData->pEntitiesData = (EntityData*)malloc(pSnapshotData->numEntities * sizeof(EntityData));

		uint64_t index = 0;
		for (auto iter = entityIterFromId.begin(); iter != entityIterFromId.end(); ++iter, ++index) {
			Entity* pCurrEntity = *(iter->second);
			EntityQuerySpec querySpec = { .entityId = pCurrEntity->m_Id, .transformSpace = transformSpace };
			pSnapshotData->pEntitiesData[index] = pCurrEntity->getData(querySpec);
		}
	}
	
	if (message == "") {
		message = "Snapshot captured successfully";
	}

	pReply->success = true;
	strcpy(pReply->message, message.c_str());
}