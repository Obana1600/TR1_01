#pragma once

#include "math/Vector.h"
#include "math/Matrix.h"


class Camera {
public: // public関数

	Camera(const Vector3 &translation, const Vector3 &rotation)
		: m_translation(translation)
		, m_rotation(rotation)
		, kDefaultTranslation(translation)
		, kDefaultRotation(rotation) {
	}

	void UpdateMatrix();

	void UpdateTransform(const char *keys);


	// getter ------------------------------------------------------------

	const Matrix4x4 &GetViewProjectionMatrix() const {
		return m_viewProjectionMatrix;
	}

	const Matrix4x4 &GetViewportMatrix() const {
		return m_viewportMatrix;
	}

	// -------------------------------------------------------------------


private: // private関数

	void UpdateKeyboardInput(const Vector3 &right, const Vector3 &up, const Vector3 &forward, const char *keys);

	void UpdateMouseInput(const Vector3 &right, const Vector3 &up, const Vector3 &forward);

	void Reset();


private: // private変数

	Vector3 m_translation{};
	Vector3 m_rotation{};
	const Vector3 kDefaultTranslation{};
	const Vector3 kDefaultRotation{};
	float m_keyboardTranslateSpeed = 0.02f;	// キーボード移動速度
	float m_keyboardRotateSpeed = 0.005f;	// キーボード回転速度
	float m_mouseRotateSpeed = 0.001f;		// マウス回転速度
	float m_mouseTranslateSpeed = 0.002f;	// マウスxy移動速度
	float m_mouseZoomSpeed = 0.002f;		// ホイールz移動速度

	Matrix4x4 m_viewProjectionMatrix{};
	Matrix4x4 m_viewportMatrix{};

};

