#include "Camera.h"
#include "Novice.h"
#include <imgui.h>

using namespace MathUtility;


// public func ====================================================================================

void Camera::UpdateMatrix() {

	Matrix4x4 cameraMatrix = MakeAffineMatrix({ 1.0f, 1.0f, 1.0f }, m_rotation, m_translation);
	Matrix4x4 viewMatrix = Inverse(cameraMatrix);
	Matrix4x4 projectionMatrix = MakePerspectiveFovMatrix(0.45f, 1280.0f / 720.0f, 0.1f, 1000.0f);
	m_viewProjectionMatrix = viewMatrix * projectionMatrix;
	m_viewportMatrix = MakeViewportMatrix(0.0f, 0.0f, 1280.0f, 720.0f, 0.0f, 1.0f);

}


void Camera::UpdateTransform(const char *keys) {
	Matrix4x4 rotateMatrix = MakeRotateXMatrix(m_rotation.x) * MakeRotateYMatrix(m_rotation.y) * MakeRotateZMatrix(m_rotation.z);

	Vector3 right = { rotateMatrix.m[0][0], rotateMatrix.m[0][1], rotateMatrix.m[0][2] };	// 右方向のベクトル
	Vector3 up = { rotateMatrix.m[1][0], rotateMatrix.m[1][1], rotateMatrix.m[1][2] };		// 上方向のベクトル
	Vector3 forward = { rotateMatrix.m[2][0], rotateMatrix.m[2][1], rotateMatrix.m[2][2] };	// 奥方向のベクトル

	UpdateKeyboardInput(right, up, forward, keys);
	UpdateMouseInput(right, up, forward);

	if (keys[DIK_R]) {
		Reset();
	}
}

// ==================================================================================== public func



// private func ===================================================================================

void Camera::UpdateKeyboardInput(const Vector3 &right, const Vector3 &up, const Vector3 &forward, const char *keys) {
	// A/Dでx移動
	if (keys[DIK_A]) {
		m_translation -= m_keyboardTranslateSpeed * right;
	}
	if (keys[DIK_D]) {
		m_translation += m_keyboardTranslateSpeed * right;
	}

	// Q/Eでy移動
	if (keys[DIK_Q]) {
		m_translation += m_keyboardTranslateSpeed * up;
	}
	if (keys[DIK_E]) {
		m_translation -= m_keyboardTranslateSpeed * up;
	}

	// W/Sでz移動
	if (keys[DIK_W]) {
		m_translation += m_keyboardTranslateSpeed * forward;
	}
	if (keys[DIK_S]) {
		m_translation -= m_keyboardTranslateSpeed * forward;
	}

	// J/Lでx回転
	if (keys[DIK_J]) {
		m_rotation.x -= m_keyboardRotateSpeed;
	}
	if (keys[DIK_L]) {
		m_rotation.x += m_keyboardRotateSpeed;
	}

	// U/Oでy回転
	if (keys[DIK_U]) {
		m_rotation.y += m_keyboardRotateSpeed;
	}
	if (keys[DIK_O]) {
		m_rotation.y -= m_keyboardRotateSpeed;
	}

	// I/Kでz回転
	if (keys[DIK_I]) {
		m_rotation.z += m_keyboardRotateSpeed;
	}
	if (keys[DIK_K]) {
		m_rotation.z -= m_keyboardRotateSpeed;
	}
}


void Camera::UpdateMouseInput(const Vector3 &right, const Vector3 &up, const Vector3 &forward) {
	if (ImGui::GetIO().WantCaptureMouse) {
		return; // ImGuiがマウスを使っているときは無効
	}

	static int prevMouseX = 0, prevMouseY = 0;
	int mouseX = 0, mouseY = 0;
	Novice::GetMousePosition(&mouseX, &mouseY);

	int deltaX = mouseX - prevMouseX;
	int deltaY = mouseY - prevMouseY;

	// 左クリックでxy回転
	if (Novice::IsPressMouse(0)) {
		m_rotation.x += deltaY * m_mouseRotateSpeed;
		m_rotation.y += deltaX * m_mouseRotateSpeed;
	}

	// 右クリックでxy移動
	if (Novice::IsPressMouse(1)) {
		m_translation -= deltaX * m_mouseTranslateSpeed * right;
		m_translation += deltaY * m_mouseTranslateSpeed * up;
	}

	// ホイールでz移動
	int wheel = Novice::GetWheel();
	if (wheel != 0) {
		m_translation += wheel * m_mouseZoomSpeed * forward;
	}

	prevMouseX = mouseX;
	prevMouseY = mouseY;
}


void Camera::Reset() {
	m_translation = kDefaultTranslation;
	m_rotation = kDefaultRotation;
}

// =================================================================================== private func