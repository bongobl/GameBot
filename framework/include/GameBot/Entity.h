#pragma once
#include <GameBot/API.h>
#include <GameBot/Common.h>
#include <SFML/Graphics.hpp>
#include <list>
#include <map>
#include <shared_mutex>
#include <mutex>
#include <cstdint>

class Camera;

struct EntityGeometry : public sf::VertexArray {
	mutable std::shared_mutex m_Mutex;

	template<typename... Params>
	EntityGeometry(Params... params) : sf::VertexArray(std::forward<Params>(params)...) {};

	void draw(sf::RenderWindow& renderWindow, sf::Shader& vertexShader) const {

		std::shared_lock<std::shared_mutex> lock(m_Mutex);
		renderWindow.draw(*this, &vertexShader);
	};
};

// Note: Must mirror API level EntityType (for correct typecasting)
enum class Core_Internal_EntityType
{
	Undefined = ENTITY_TYPE_UNDEFINED,
	Null = ENTITY_TYPE_NULL,
	Ellipse = ENTITY_TYPE_ELLIPSE,
	Rectangle = ENTITY_TYPE_RECTANGLE,
	Triangle = ENTITY_TYPE_TRIANGLE
};

struct Entity {

	using Type = Core_Internal_EntityType;

	struct DrawUtils {

		EntityGeometry m_EllipseVerts;
		EntityGeometry m_RectangleVerts;
		EntityGeometry m_TriangleVerts;

		sf::Shader m_VertexShader;

		sf::Shader m_TransformsVertexShader;
		sf::VertexArray m_TransformsVerts;

		DrawUtils();
	};

	Type m_Type;

	Transform m_Transform;
	Transform m_WorldTransform;

	Color m_Color;
	uint64_t m_Id;
	int m_zOrder;


	mutable std::shared_mutex m_Mutex;

	Entity* m_pParent;
	std::list<Entity*> m_Children;

	union {
		EllipseData ellipse;
		RectangleData rectangle;
		TriangleData triangle;
	};
	
	Entity(uint64_t id, EntityData entityData, Entity* pParent);
	Entity(const Entity& other) = delete;

	Transform getTransform(bool wantLocal) const;

	void applyCustomDrawingProperties(EntityGeometry& geometry, sf::Shader& vertexShader) const;
	bool validateModifyParams(EntityData params, std::string* pMessage) const;
	void modify(EntityData params);
	
	void updateDummy(float deltaTime);

	EntityData getData(EntityQuerySpec querySpec);

	void draw(sf::RenderWindow& window, DrawUtils& drawUtils) const;

	bool isDecendantOf(Entity* pElder);
	void syncTransforms(bool preserveLocal);
};

struct EntityList {

	// Managing
	using ListT = std::list<Entity*>;
	using IterT = ListT::iterator;
	using MapT = std::map<uint64_t, IterT>;
	uint64_t m_NextEntityId;

	// entity iterators from id map
	MapT m_EntityIterFromId;
	mutable std::shared_mutex m_EntityIterFromIdMutex;

	// Entity root
	Entity m_RootEntity;

	// Rendering
	Entity::DrawUtils m_DrawUtils;
	
public:

	EntityList();
	~EntityList();

	bool addChildToParent(
		Entity* pChild, Entity* pParent, int& zOrder, 
		IterT& iter, std::string* pMessage = nullptr);

	bool removeEntityFromParent(
		Entity* pParent, IterT entityIter,
		std::string* pMessage = nullptr);

	bool changeEntityZOrderInParent(
		Entity* pParent,
		IterT& entityIter,
		int& zOrder,
		std::string* pMessage = nullptr);

	bool getEntityFromId(Entity* &pEntity, uint64_t id);


	void dummyUpdateShapes(float deltaTime);
	void draw(sf::RenderWindow& window, const Camera& camera, const RenderConfig& renderConfig);
	void deleteAllEntities();


	void API_addEntity(AddEntityReply* pReply, EntityData params);
	void API_removeEntity(PlainReply* pReply, uint64_t entityId);
	void API_removeAllEntities(PlainReply* pReply);
	void API_getEntityData(EntityDataReply* pReply, EntityQuerySpec querySpec);
	void API_modifyEntity(PlainReply* pReply, EntityData params);
	

private:

	IterT* getEntityIter(uint64_t entityId);

	void deleteEntity(Entity* pEntity);

	void drawTransforms(sf::RenderWindow& window, const Camera& camera);

	// Brute force Z order setting
	void realignAllEntityZOrders(std::list<Entity*>& currSiblings);
};