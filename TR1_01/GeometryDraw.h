#pragma once

#include "math/Vector.h"
#include "math/Matrix.h"
#include "WorldTransform.h"
#include <cstdint>

struct Transform;


namespace MathUtility {

	void DrawGrid(const Matrix4x4 &viewProjectionMatrix, const Matrix4x4 &viewportMatrix);

	void DrawBox(const WorldTransform &transform, const Matrix4x4 &viewProjectionMatrix, const Matrix4x4 &viewportMatrix, uint32_t color);

}