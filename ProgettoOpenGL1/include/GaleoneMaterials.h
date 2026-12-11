#pragma once
#include "GaleoneTypes.h"

std::shared_ptr<Texture2D> loadTextureSafe(TextureLibrary& library, const char* path);

Materials loadMaterials(TextureLibrary& textures);

void applyPaint(Instance& instance, const Paint& paint);
