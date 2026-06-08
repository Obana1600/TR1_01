#include "Novice.h"
#include "Box.h"
#include "Camera.h"
#include "GeometryDraw.h"
#include "math/Vector.h"
#include "math/Matrix.h"
#include "Tween/TweenManager.h"
#include <imgui.h>
#include <algorithm>
#include <string>
#include <numbers>
#include <cmath>
#include <cstdlib>


uint32_t Vector4ToUint(const Vector4 &vec) {
	uint32_t r = static_cast<uint32_t>(vec.x * 255.0f + 0.5f) & 0xFF;
	uint32_t g = static_cast<uint32_t>(vec.y * 255.0f + 0.5f) & 0xFF;
	uint32_t b = static_cast<uint32_t>(vec.z * 255.0f + 0.5f) & 0xFF;
	uint32_t a = static_cast<uint32_t>(vec.w * 255.0f + 0.5f) & 0xFF;
	return (r << 24) | (g << 16) | (b << 8) | a;
}


const char kWindowTitle[] = "LE2B_05_オバナ_サトル";
const int kWindowWidth = 1280;
const int kWindowHeight = 720;

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, int(kWindowWidth), int(kWindowHeight));

	// キー入力結果を受け取る箱
	char keys[256] = { 0 };
	char preKeys[256] = { 0 };


	// local var ---------------------------------------------------------

	using namespace MathUtility;

	Camera camera{ { 0.0f, 1.9f, -6.49f }, { 0.26f, 0.0f, 0.0f } };

	float deltaTime = 1.0f / 60.0f;

	Box boxes[10] = {};
	for (auto &box : boxes) {
		box.transform.scale = { 0.1f, 0.1f, 0.1f };
		box.color = { 1.0f, 1.0f, 1.0f, 1.0f };
	}

	// -------------------------------------------------------------------


	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0) {
		// フレームの開始
		Novice::BeginFrame();

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		///
		/// ↓更新処理ここから
		///

		// imgui ----------------------------------------------------------------------------------

		ImGui::Begin("Animation");
		if (ImGui::Button("Start")) {
			for (int i = 0; i < 10; i++) {
				TweenManager::ToSequence()
					.Append(TweenManager::Create(&boxes[i], &Box::GetScale, &Box::SetScale, { 0.5f, 0.5f, 0.5f }, 0.2f)
					.SetDelay(0.05f * i))

					.Join(TweenManager::Create(&boxes[i], &Box::GetRotate, &Box::SetRotate, { std::numbers::pi_v<float>, std::numbers::pi_v<float>, std::numbers::pi_v<float> }, 0.4f))
					.Join(TweenManager::Create(&boxes[i], &Box::GetColor, &Box::SetColor, { 1.0f, 0.0f, 0.0f, 1.0f }, 0.8f))

					.Append(TweenManager::Create(&boxes[i], &Box::GetScale, &Box::SetScale, { 0.05f, 0.05f, 0.05f }, 0.2f))

					.Append(TweenManager::Create(&boxes[i], &Box::GetScale, &Box::SetScale, { 1.0f, 1.0f, 1.0f }, 0.2f))
					.Join(TweenManager::Create(&boxes[i], &Box::GetRotate, &Box::SetRotate, { 0.0f, 0.0f, 0.0f }, 0.4f))

					.Append(TweenManager::Create(&boxes[i], &Box::GetScale, &Box::SetScale, { 0.5f, 0.5f, 0.5f }, 0.2f))

					.Append(TweenManager::Create(&boxes[i], &Box::GetTranslate, &Box::SetTranslate, { 0.0f, 1.0f, 0.0f }, 0.5f)
					.SetEase(EaseType::InQuart))

					.Append(TweenManager::Create(&boxes[i], &Box::GetTranslate, &Box::SetTranslate, { -2.0f, -1.0f, -2.0f }, 0.2f))
					.Join(TweenManager::Create(&boxes[i], &Box::GetColor, &Box::SetColor, { 1.0f, 1.0f, 0.0f, 1.0f }, 0.2f))

					.Append(TweenManager::Create(&boxes[i], &Box::GetTranslate, &Box::SetTranslate, { 2.0f, -2.0f, 0.0f }, 0.2f))
					.Join(TweenManager::Create(&boxes[i], &Box::GetColor, &Box::SetColor, { 0.0f, 1.0f, 0.0f, 1.0f }, 0.2f))

					.Append(TweenManager::Create(&boxes[i], &Box::GetTranslate, &Box::SetTranslate, { -2.0f, 1.0f, 1.0f }, 0.15f))
					.Join(TweenManager::Create(&boxes[i], &Box::GetColor, &Box::SetColor, { 0.0f, 1.0f, 1.0f, 1.0f }, 0.15f))

					.Append(TweenManager::Create(&boxes[i], &Box::GetTranslate, &Box::SetTranslate, { 0.0f, -2.0f, -2.0f }, 0.15f))
					.Join(TweenManager::Create(&boxes[i], &Box::GetColor, &Box::SetColor, { 0.0f, 0.0f, 1.0f, 1.0f }, 0.15f))

					.Append(TweenManager::Create(&boxes[i], &Box::GetTranslate, &Box::SetTranslate, { 0.0f, 2.0f, 0.0f }, 0.1f))
					.Join(TweenManager::Create(&boxes[i], &Box::GetColor, &Box::SetColor, { 1.0f, 0.0f, 1.0f, 1.0f }, 0.1f))

					.Append(TweenManager::Create(&boxes[i], &Box::GetTranslate, &Box::SetTranslate, { 0.0f, 0.0f, 0.0f }, 1.0f)
					.SetEase(EaseType::InQuart))
					.Join(TweenManager::Create(&boxes[i], &Box::GetColor, &Box::SetColor, { 1.0f, 1.0f, 1.0f, 1.0f }, 1.0f))
					.Join(TweenManager::Create(&boxes[i], &Box::GetScale, &Box::SetScale, { 0.05f, 0.05f, 0.05f }, 1.0f));
			}
		}
		ImGui::End();

		// ----------------------------------------------------------------------------------------


		// update ---------------------------------------------------------------------------------

		camera.UpdateTransform(keys);
		camera.UpdateMatrix();

		TweenManager::GetInstance()->UpdateAll(deltaTime);

		// ----------------------------------------------------------------------------------------

		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///

		DrawGrid(camera.GetViewProjectionMatrix(), camera.GetViewportMatrix());

		for (int i = 0; i < 10; i++) {
			Vector4 color = { boxes[i].color.x, boxes[i].color.y, boxes[i].color.z, float(10 - i) / 10.0f };
			DrawBox(boxes[i].transform, camera.GetViewProjectionMatrix(), camera.GetViewportMatrix(), Vector4ToUint(color));
		}

		///
		/// ↑描画処理ここまで
		///

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}