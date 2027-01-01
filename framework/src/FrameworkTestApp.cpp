#include <GameBot/API.h>
#include <cstdlib>
#include <iostream>
#include <thread>
#include <chrono>

void runShapesLatticeTest(HGameBotInstance instance)
{

	TransformReply transformReply;
	if (!GameBot_Scene_GetCameraTransform(instance, &transformReply))
	{
		std::cerr << "GameBot framework error: " << transformReply.message << std::endl;
	}
	else 
	{
		std::cout << "GameBot framework success: " << transformReply.message << std::endl;
		std::cout << "scaleX = " << transformReply.transform.scale * transformReply.cameraWidthFromHeight << ", scaleY = " << transformReply.transform.scale << std::endl;
	}
	
	float dimX = 8;
	float dimY = 6;
	float spacingX = 2.4f;
	float spacingY = 1.3f;

	float startX = (dimX - 1) / 2 * spacingX;
	float startY = (dimY - 1) / 2 * spacingY;

	AddEntityReply addEntityReply;

	// Ellipses
	system("pause");
	for (int i = 0; i < dimY; ++i) {
		for (int j = 0; j < dimX; ++j) {
			if (!GameBot_Scene_AddEntity(
				instance, 
				&addEntityReply,
				{
					.entityType = ENTITY_TYPE_ELLIPSE,
					.transform = {
						.position = {
							.x = j * spacingX - startX,
							.y = i * spacingY - startY
						},
						.orientation = 0,
						.scale = 1
					},
					.color = { .red = 1, .green = 0, .blue = 0, .alpha = 1 },
					.ellipse = {
						.halfExtents = { 0.5f, 0.35f }
					}
				})
			)
				
			{
				std::cerr << "GameBot framework: " << addEntityReply.message << std::endl;
			}
		}
	}
	
	PlainReply plainReply;
	EntityDataReply entityDataReply = {};
	system("pause");
	if (GameBot_Scene_GetEntityData(instance, &entityDataReply, { .entityId = 26 }))
	{
		Vec2 entity26Position = entityDataReply.entityData.transform.position;
		std::cerr << "Found entity: pos = (" << entity26Position.x << ", " << entity26Position.y << ")" << std::endl;
	}
	else {
		std::cerr << "GameBot framework: " << entityDataReply.message << std::endl;
	}
	if (!GameBot_Scene_RemoveEntity(instance, &plainReply, 26))
	{
		std::cerr << "GameBot framework: " << plainReply.message << std::endl;
	}
	if (!GameBot_Scene_GetEntityData(instance, &entityDataReply, { .entityId = 26 }))
	{
		std::cerr << "Correct not-found entity: " << entityDataReply.message << std::endl;
	}

	system("pause");
	if(!GameBot_Scene_RemoveAllEntities(instance, &plainReply))
	{
		std::cerr << "GameBot framework: " << plainReply.message << std::endl;
	}

	// Rectangles
	system("pause");
	for (int i = 0; i < dimY; ++i) {
		for (int j = 0; j < dimX; ++j) {
			if (!GameBot_Scene_AddEntity(
				instance,
				&addEntityReply,
				{
					.entityType = ENTITY_TYPE_RECTANGLE,
					.transform = {
						.position = {
							.x = j * spacingX - startX,
							.y = i * spacingY - startY
						},
						.orientation = 0,
						.scale = 1
					},
					.color = { .red = 0, .green = 1, .blue = 1, .alpha = 1 },
					.rectangle = {
						.halfExtents = { 0.5f, 0.35f }
					}
				})
			)

			{
				std::cerr << "GameBot framework: " << addEntityReply.message << std::endl;
			}
		}
	}

	system("pause");

	if (!GameBot_Scene_ModifyEntity(
		instance, 
		&plainReply,
		{
			.entityType = ENTITY_TYPE_ELLIPSE,
			.transform = {
				.position = {.x = 3, .y = 2}
			},
			.color = { .red = 1, .green = 0, .blue = 0, .alpha = 1 },
			.zOrder = 47,
			.ellipse = {
				.halfExtents = { 1, 0.7f }
			},
			.entityId = 57,
			.fieldsToModify = ENTITY_DATA_MODIFIABLE_TYPE | ENTITY_DATA_MODIFIABLE_COLOR | ENTITY_DATA_MODIFIABLE_POSITION | ENTITY_DATA_MODIFIABLE_Z_ORDER,
		})
	)
	{
		std::cerr << "GameBot framework: " << plainReply.message << std::endl;
	}

	system("pause");
	if (!GameBot_Scene_RemoveEntity(instance, &plainReply, 57))
	{
		std::cerr << "GameBot framework: " << plainReply.message << std::endl;
	}

	system("pause");
	if (!GameBot_Scene_RemoveAllEntities(instance, &plainReply))
	{
		std::cerr << "GameBot framework: " << plainReply.message << std::endl;
	}

	// Triangles
	system("pause");
	for (int i = 0; i < dimY; ++i) {
		for (int j = 0; j < dimX; ++j) {
			if (!GameBot_Scene_AddEntity(
				instance,
				&addEntityReply,
				{
					.entityType = ENTITY_TYPE_TRIANGLE,
					.transform = {
						.position = {
							.x = j * spacingX - startX,
							.y = i * spacingY - startY
						},
						.orientation = 0,
						.scale = 1
					},
					.color = { .red = 1, .green = 1, .blue = 0, .alpha = 1 },
					.triangle = {
						.point1 = { -0.5f, 0.35f },
						.point2 = { -0.5f, -0.35f },
						.point3 = { 0.5f, 0 }
					}
				})
			)

			{
				std::cerr << "GameBot framework: " << addEntityReply.message << std::endl;
			}
		}
	}

	system("pause");
	if (!GameBot_Scene_RemoveAllEntities(instance, &plainReply))
	{
		std::cerr << "GameBot framework: " << plainReply.message << std::endl;
	}
}

void runEntityParentingTest(HGameBotInstance instance)
{
	AddEntityReply addEntityReply;
	PlainReply plainReply;

	if (!GameBot_Scene_AddEntity(
		instance,
		&addEntityReply,
		{
			.entityType = ENTITY_TYPE_ELLIPSE,
			.transform = {
				.position = {
					.x = 2.5f,
					.y = 1
				},
				.orientation = 0,
				.scale = 1
			},
			.color = { .red = 1, .green = 0, .blue = 0, .alpha = 1 },
			.ellipse = {
				.halfExtents = { 3, 2 }
			},
			.transformSpace = TRANSFORM_SPACE_WORLD
		})
		)

	{
		std::cerr << "GameBot framework: " << addEntityReply.message << std::endl;
	}
	uint64_t ellipseId = addEntityReply.entityId;

	system("pause");
	if (!GameBot_Scene_AddEntity(
		instance,
		&addEntityReply,
		{
			.entityType = ENTITY_TYPE_RECTANGLE,
			.transform = {
				.position = {
					.x = -20,
					.y = -4
				},
				.orientation = 0,
				.scale = 1
			},
			.color = { .red = 1, .green = 0, .blue = 1, .alpha = 1 },
			.ellipse = {
				.halfExtents = { 2, 1.5f }
			},
			.parentEntityId = ellipseId,
			.transformSpace = TRANSFORM_SPACE_WORLD
		})
		)

	{
		std::cerr << "GameBot framework: " << addEntityReply.message << std::endl;
	}
	uint64_t rectangleId = addEntityReply.entityId;

	system("pause");
	if (!GameBot_Scene_AddEntity(
		instance,
		&addEntityReply,
		{
			.entityType = ENTITY_TYPE_TRIANGLE,
			.transform = {
				.position = {
					.x = 8,
					.y = -5
				},
				.orientation = 0,
				.scale = 1
			},
			.color = { .red = 0.5f, .green = 1, .blue = 0.5f, .alpha = 1 },
			.triangle = {
				.point1 = { -1, 0.7f },
				.point2 = { -1, -0.7f },
				.point3 = { 1, 0 }
			},
			.parentEntityId = rectangleId
		})
		)

	{
		std::cerr << "GameBot framework: " << addEntityReply.message << std::endl;
	}

	uint64_t triangleId = addEntityReply.entityId;

	system("pause");
	if (!GameBot_Scene_ModifyEntity(
		instance,
		&plainReply,
		{
			.entityId = triangleId,
			.parentEntityId = ellipseId,
			.fieldsToModify = ENTITY_DATA_MODIFIABLE_PARENT,
		})
		)
	{
		std::cerr << "GameBot framework: " << plainReply.message << std::endl;
	}
}

void runNodeGraphTest(HGameBotInstance instance)
{
	PlainReply plainReply;
	AddEntityReply addEntityReply;
	NodeCreationReply nodeCreationReply;

	system("pause");
	if (!GameBot_Scene_AddEntity(
		instance,
		&addEntityReply,
		{
			.entityType = ENTITY_TYPE_ELLIPSE,
			.transform = {
				.position = {
					.x = -2.5f,
					.y = 3.26f
				},
				.orientation = 0,
				.scale = 1
			},
			.color = { .red = 1, .green = 0, .blue = 0, .alpha = 1 },
			.ellipse = {
				.halfExtents = { 1, 2 }
			},
			.transformSpace = TRANSFORM_SPACE_WORLD
		})
		)

	{
		std::cerr << "GameBot framework: " << addEntityReply.message << std::endl;
	}

	uint64_t ellipseId = addEntityReply.entityId;

	system("pause");
	if (!GameBot_Scene_AddEntity(
		instance,
		&addEntityReply,
		{
			.entityType = ENTITY_TYPE_RECTANGLE,
			.transform = {
				.position = {
					.x = 12,
					.y = -4
				},
				.orientation = 0,
				.scale = 1
			},
			.color = { .red = 1, .green = 0, .blue = 1, .alpha = 1 },
			.ellipse = {
				.halfExtents = { 2, 1.5f }
			},
			.transformSpace = TRANSFORM_SPACE_WORLD
		})
		)

	{
		std::cerr << "GameBot framework: " << addEntityReply.message << std::endl;
	}

	uint64_t rectangleId = addEntityReply.entityId;

	GameBot_Scene_CreateStateNodeFromEntity(instance, &nodeCreationReply, true, ellipseId, EntityState::ENTITY_STATE_LOCAL_POSITION_X);
	uint64_t nodeAId = nodeCreationReply.nodeId;
	GameBot_Scene_CreateStateNodeFromEntity(instance, &nodeCreationReply, false, rectangleId, EntityState::ENTITY_STATE_LOCAL_POSITION_X);
	uint64_t nodeBId = nodeCreationReply.nodeId;

	system("pause");
	if (!GameBot_Scene_LinkNodes(instance, &plainReply, nodeAId, nodeBId, NODE_INPUT_PORT_ONLY))
	{
		std::cerr << "GameBot framework: " << plainReply.message << std::endl;
	}
}
int main(void)
{
	HGameBotInstance instance = {};

	if (!GameBot_Instance_Intialize(&instance)) {
		return EXIT_FAILURE;
	}

	// Create an isolated window with a handle value of 0
	int windowHwnd = 0;
	GameBot_Scene_Init(instance, windowHwnd, { .gridViewMode = GRID_VIEW_MODE_BACKGROUND, .showTransforms = false });
	std::thread testThread(runNodeGraphTest, instance);


	auto prevTime = std::chrono::steady_clock::now();

	while (GameBot_Scene_IsSelfManagedRenderWindowOpen(instance)) {
		auto currentTime = std::chrono::steady_clock::now();

		std::chrono::duration<float> elapsed = currentTime - prevTime;

		float deltaTime = elapsed.count();

		std::this_thread::sleep_for(std::chrono::milliseconds(8));

		GameBot_Scene_UpdateFrame(instance, deltaTime);

		prevTime = currentTime;
	}

	GameBot_Scene_Dispose(instance);

	if (testThread.joinable()) {
		testThread.join();
	}
	GameBot_Instance_Dispose(&instance);
	
	return EXIT_SUCCESS;
}