#pragma once
#include "raylib.h"
typedef struct Object{
    Vector2 positions;
    Texture2D texture;
} Object;

void ObjectDraw( const Object* object);