#include <ImageWriter/API.h>
#include <cstdlib>
#include <iostream>
#include <thread>
#include <chrono>

void runShapesLatticeTest(HImageWriterInstance instance)
{

	TransformReply transformReply;
	if (!ImageWriter_Scene_GetCameraTransform(instance, &transformReply))
	{
		std::cerr << "ImageWriter error: " << transformReply.message << std::endl;
	}
	else 
	{
		std::cout << "ImageWriter success: " << transformReply.message << std::endl;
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
			if (!ImageWriter_Scene_AddEntity(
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
				std::cerr << "ImageWriter: " << addEntityReply.message << std::endl;
			}
		}
	}
	
	PlainReply plainReply;
	EntityDataReply entityDataReply = {};
	system("pause");
	if (ImageWriter_Scene_GetEntityData(instance, &entityDataReply, { .entityId = 26 }))
	{
		Vec2 entity26Position = entityDataReply.entityData.transform.position;
		std::cerr << "Found entity: pos = (" << entity26Position.x << ", " << entity26Position.y << ")" << std::endl;
	}
	else {
		std::cerr << "ImageWriter: " << entityDataReply.message << std::endl;
	}
	if (!ImageWriter_Scene_RemoveEntity(instance, &plainReply, 26))
	{
		std::cerr << "ImageWriter: " << plainReply.message << std::endl;
	}
	if (!ImageWriter_Scene_GetEntityData(instance, &entityDataReply, { .entityId = 26 }))
	{
		std::cerr << "Correct not-found entity: " << entityDataReply.message << std::endl;
	}

	system("pause");
	if(!ImageWriter_Scene_RemoveAllEntities(instance, &plainReply))
	{
		std::cerr << "ImageWriter: " << plainReply.message << std::endl;
	}

	// Rectangles
	system("pause");
	for (int i = 0; i < dimY; ++i) {
		for (int j = 0; j < dimX; ++j) {
			if (!ImageWriter_Scene_AddEntity(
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
				std::cerr << "ImageWriter: " << addEntityReply.message << std::endl;
			}
		}
	}

	system("pause");

	if (!ImageWriter_Scene_ModifyEntity(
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
		std::cerr << "ImageWriter: " << plainReply.message << std::endl;
	}

	system("pause");
	if (!ImageWriter_Scene_RemoveEntity(instance, &plainReply, 57))
	{
		std::cerr << "ImageWriter: " << plainReply.message << std::endl;
	}

	system("pause");
	if (!ImageWriter_Scene_RemoveAllEntities(instance, &plainReply))
	{
		std::cerr << "ImageWriter: " << plainReply.message << std::endl;
	}

	// Triangles
	system("pause");
	for (int i = 0; i < dimY; ++i) {
		for (int j = 0; j < dimX; ++j) {
			if (!ImageWriter_Scene_AddEntity(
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
				std::cerr << "ImageWriter: " << addEntityReply.message << std::endl;
			}
		}
	}

	system("pause");
	if (!ImageWriter_Scene_RemoveAllEntities(instance, &plainReply))
	{
		std::cerr << "ImageWriter: " << plainReply.message << std::endl;
	}
}

void runEntityParentingTest(HImageWriterInstance instance)
{
	AddEntityReply addEntityReply;
	PlainReply plainReply;

	if (!ImageWriter_Scene_AddEntity(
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
		std::cerr << "ImageWriter: " << addEntityReply.message << std::endl;
	}
	uint64_t ellipseId = addEntityReply.entityId;

	system("pause");
	if (!ImageWriter_Scene_AddEntity(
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
		std::cerr << "ImageWriter: " << addEntityReply.message << std::endl;
	}
	uint64_t rectId = addEntityReply.entityId;

	system("pause");
	if (!ImageWriter_Scene_AddEntity(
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
			.parentEntityId = rectId
		})
		)

	{
		std::cerr << "ImageWriter: " << addEntityReply.message << std::endl;
	}

	uint64_t triangleId = addEntityReply.entityId;

	system("pause");
	if (!ImageWriter_Scene_ModifyEntity(
		instance,
		&plainReply,
		{
			.entityId = triangleId,
			.parentEntityId = ellipseId,
			.fieldsToModify = ENTITY_DATA_MODIFIABLE_PARENT,
		})
		)
	{
		std::cerr << "ImageWriter: " << plainReply.message << std::endl;
	}
}

int main(void)
{
	HImageWriterInstance instance = {};

	if (!ImageWriter_Instance_Intialize(&instance)) {
		return EXIT_FAILURE;
	}

	// Create an isolated window with a handle value of 0
	int windowHwnd = 0;
	ImageWriter_Scene_Init(instance, windowHwnd, { .gridViewMode = GRID_VIEW_MODE_BACKGROUND, .showTransforms = false });
	std::thread imageWriterThread(runShapesLatticeTest, instance);


	auto prevTime = std::chrono::steady_clock::now();

	while (ImageWriter_Scene_IsSelfManagedRenderWindowOpen(instance)) {
		auto currentTime = std::chrono::steady_clock::now();

		std::chrono::duration<float> elapsed = currentTime - prevTime;

		float deltaTime = elapsed.count();

		std::this_thread::sleep_for(std::chrono::milliseconds(8));

		ImageWriter_Scene_UpdateFrame(instance, deltaTime);

		prevTime = currentTime;
	}

	ImageWriter_Scene_Dispose(instance);

	if (imageWriterThread.joinable()) {
		imageWriterThread.join();
	}
	ImageWriter_Instance_Dispose(&instance);
	
	return EXIT_SUCCESS;
}