#pragma once

#include "math/Vector.h"
#include "WorldTransform.h"


struct Box {
	WorldTransform transform{};
	Vector4 color{};

	Vector3 GetTranslate() const {
		return transform.translate;
	}
	void SetTranslate(const Vector3 &translate) {
		transform.translate = translate;
	}

	Vector3 GetRotate() const {
		return transform.rotate;
	}
	void SetRotate(const Vector3 &rotate) {
		transform.rotate = rotate;
	}

	Vector3 GetScale() const {
		return transform.scale;
	}
	void SetScale(const Vector3 &scale) {
		transform.scale = scale;
	}

	Vector4 GetColor() const {
		return color;
	}
	void SetColor(const Vector4 &col) {
		color = col;
	}
};