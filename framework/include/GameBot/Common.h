#pragma once
#define MAX_REPLY_MESSAGE_LENGTH 512
#define MAX_UI_EVENT_KEYSYM_LENGTH 128
#define MAX_EVENT_IDENTIFIER_LENGTH 256
#define ROOT_ENTITY_ID 0x0

#include <stdint.h>

struct Vec2 {
    float x = 0;
    float y = 0;
};

struct Transform {
    Vec2 position = { 0,0 };
    float orientation = 0;
    float scale = 1;
};

enum EntityState {
    ENTITY_STATE_LOCAL_POSITION_X = 0,
    ENTITY_STATE_LOCAL_POSITION_Y = 1,
    ENTITY_STATE_LOCAL_POSITION = 2,
    ENTITY_STATE_LOCAL_ORIENTATION = 3,
    ENTITY_STATE_LOCAL_SCALE = 4,
    ENTITY_STATE_LOCAL_TRANSFORM = 5,
    ENTITY_STATE_COLOR = 6
};

enum NodeInputPort {
    NODE_INPUT_PORT_ONLY = 0
};

enum TransformApplyModes {
    TRANSFORM_APPLY_MODE_NONE = 0x0,
    TRANSFORM_APPLY_MODE_POSITION_AS_OFFSET = 1 << 0x0,
    TRANSFORM_APPLY_MODE_ORIENTATION_AS_OFFSET = 1 << 0x1,
    TRANSFORM_APPLY_MODE_SCALE_AS_OFFSET = 1 << 0x2,
};

enum TransformSpace {
    TRANSFORM_SPACE_SELF = 0,
    TRANSFORM_SPACE_SELF_WITH_POSITION_OFFSET_IN_WORLD_UNITS = 1,
    TRANSFORM_SPACE_LOCAL = 2,
    TRANSFORM_SPACE_WORLD = 3,
};

struct Color {
    float red = 0;
    float green = 0;
    float blue = 0;
    float alpha = 0;
};

struct ScreenSpaceControls {
    int moveX = 0;
    int moveY = 0;
    int rotate = 0;
    int zoom = 0;
};

enum EntityType {
    ENTITY_TYPE_UNDEFINED = 0,
    ENTITY_TYPE_NULL = 1,
    ENTITY_TYPE_ELLIPSE = 2,
    ENTITY_TYPE_RECTANGLE = 3,
    ENTITY_TYPE_TRIANGLE = 4,
};

struct EllipseData {
    Vec2 halfExtents;
};

typedef EllipseData RectangleData;

struct TriangleData {
    Vec2 point1;
    Vec2 point2;
    Vec2 point3;
};

enum EntityDataModifiable {
    ENTITY_DATA_MODIFIABLE_NONE = 0x0,
    ENTITY_DATA_MODIFIABLE_TYPE = 1 << 0x0,
    ENTITY_DATA_MODIFIABLE_POSITION = 1 << 0x1,
    ENTITY_DATA_MODIFIABLE_ORIENTATION = 1 << 0x2,
    ENTITY_DATA_MODIFIABLE_SCALE = 1 << 0x3,
    ENTITY_DATA_MODIFIABLE_COLOR = 1 << 0x4,
    ENTITY_DATA_MODIFIABLE_Z_ORDER = 1 << 0x5,
    ENTITY_DATA_MODIFIABLE_HALF_EXTENTS = 1 << 0x6,
    ENTITY_DATA_MODIFIABLE_TRIANGLE_POINT_1 = 1 << 0x7,
    ENTITY_DATA_MODIFIABLE_TRIANGLE_POINT_2 = 1 << 0x8,
    ENTITY_DATA_MODIFIABLE_TRIANGLE_POINT_3 = 1 << 0x9,
    ENTITY_DATA_MODIFIABLE_PARENT = 1 << 0x10,
    ENTITY_DATA_MODIFIABLE_REPARENT_PRESERVE_LOCAL_TRANSFORM = 1 << 0x11
};

struct EntityData {
    int entityType = ENTITY_TYPE_UNDEFINED;
    Transform transform;
    Color color;
    int zOrder = -1;
    
    union {
        EllipseData ellipse = {};
        RectangleData rectangle;
        TriangleData triangle;
    };

    uint64_t entityId = ROOT_ENTITY_ID;
    uint64_t parentEntityId = ROOT_ENTITY_ID;
    uint32_t fieldsToModify = ENTITY_DATA_MODIFIABLE_NONE; // stores EntityDataModifiable
    uint8_t transformFieldApplyModes = TRANSFORM_APPLY_MODE_NONE; // stores TransformApplyModes
    uint8_t transformSpace = TRANSFORM_SPACE_LOCAL;  // stores TransformSpace
};

struct EntityQuerySpec {
    uint64_t entityId = ROOT_ENTITY_ID;
    uint8_t transformSpace = TRANSFORM_SPACE_LOCAL;  // stores TransformSpace
};

struct UIEventCreationParams {
    bool isMouse = false;
    int buttonNum = -1;
    char keysym[MAX_UI_EVENT_KEYSYM_LENGTH] = "UNINITIALIZED_EVENT_KEYSYM_STRING";
    bool onPress = false;
};
// Replies
struct PlainReply {
    bool success = false;
    char message[MAX_REPLY_MESSAGE_LENGTH] = "UNINITIALIZED_MESSAGE";
};

struct TransformReply {
    bool success = false;
    char message[MAX_REPLY_MESSAGE_LENGTH] = "UNINITIALIZED_MESSAGE";
    Transform transform;
    float cameraWidthFromHeight = 0;
};

struct AddEntityReply {
    bool success = false;
    char message[MAX_REPLY_MESSAGE_LENGTH] = "UNINITIALIZED_MESSAGE";
    uint64_t entityId = -1;
    int zOrder = -1;
};
struct EntityDataReply {
    bool success = false;
    char message[MAX_REPLY_MESSAGE_LENGTH] = "UNINITIALIZED_MESSAGE";
    EntityData entityData;
};

struct NodeCreationReply {
    bool success = false;
    char message[MAX_REPLY_MESSAGE_LENGTH] = "UNINITIALIZED_MESSAGE";
    uint64_t nodeId = -1;
};

struct EventCreationReply {
    bool success = false;
    char message[MAX_REPLY_MESSAGE_LENGTH] = "UNINITIALIZED_MESSAGE";
    char identifier[MAX_EVENT_IDENTIFIER_LENGTH] = "UNINITIALIZED_EVENT_KEY";
};