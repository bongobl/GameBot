#pragma once
#include <GameBot/CoreCommon.h>
#include <GameBot/CoreAndAPIShared.h>
#include <mutex>
#include <shared_mutex>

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