#pragma once
#include <GameBot/API.h>
#include <SFML/Graphics.hpp>
#include <shared_mutex>
#include <cmath>

// C++ constructs allowed here

class Scene;
struct CoreData 
{
	Scene* m_pScene = nullptr;
	
	// keeps reads/writes to the scene pointer atomic
	mutable std::shared_mutex m_SceneMutex;
};

using FrameworkColor = Color;
using FrameworkTransform = Transform;

// SFML <-> Framework translations
namespace sf {
	sf::Color fromCore(FrameworkColor color);
	sf::Vector2f fromCore(Vec2 vector);
	Vec2 toCore(sf::Vector2f vector);
	sf::Transform fromCore(FrameworkTransform transform);
}

const Vec2 operator+(const Vec2& a, const Vec2& b);
const Vec2 operator*(const Transform& transform, const Vec2& orig);
const Transform operator*(const Transform& A, const Transform& B);
const Transform inverse(const Transform& orig);