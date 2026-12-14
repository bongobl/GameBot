#include <GameBot/Camera.h>
#include <GameBot/CoreCommon.h>

Camera::Camera() :
	m_WorldFromCamera({ .position = { .x = 0, .y = 0 }, .orientation = 0, .scale = Camera::StartingScale }),
	m_widthFromHeight(0)
{}

void Camera::setPosition(Vec2 position)
{
	std::unique_lock<std::shared_mutex> lock(m_TransformMutex);
	m_WorldFromCamera.position = position;
}

void Camera::updateComputedState(int initialWindowHeight)
{
	std::unique_lock<std::shared_mutex> lock(computedStatesMutex);

	const Transform& cameraTransform = getTransform();

	// computes (pixels per camera unit) * (camera unit per world unit)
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