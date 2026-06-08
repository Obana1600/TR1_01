#include "GeometryDraw.h"
#include "Novice.h"
#include "WorldTransform.h"
#include <numbers>
#include <cmath>


namespace MathUtility {

	void DrawGrid(const Matrix4x4 &viewProjectionMatrix, const Matrix4x4 &viewportMatrix) {
		const float kGridHalfWidth = 2.0f; // Gridの半分の幅
		const uint32_t kSubdivision = 10; // 分割数
		const float kGridEvery = (kGridHalfWidth * 2.0f) / float(kSubdivision); // 1つ分の長さ
		// 奥から手前への線を順々に引いていく
		for (uint32_t xIndex = 0; xIndex <= kSubdivision; xIndex++) {
			// ワールド座標系上の始点と終点を求める
			float x = -kGridHalfWidth + xIndex * kGridEvery;
			Vector3 worldStart{ x, 0.0f, kGridHalfWidth };
			Vector3 worldEnd{ x, 0.0f, -kGridHalfWidth };
			// スクリーン座標系まで変換をかける
			Vector3 ndcStart = Transform(worldStart, viewProjectionMatrix);
			Vector3 ndcEnd = Transform(worldEnd, viewProjectionMatrix);
			Vector3 screenStart = Transform(ndcStart, viewportMatrix);
			Vector3 screenEnd = Transform(ndcEnd, viewportMatrix);
			// 変換した座標を使って表示。色は薄い灰色(0xAAAAAAFF)
			uint32_t color = (xIndex == kSubdivision / 2) ? 0x000000FF : 0xAAAAAAFF;
			Novice::DrawLine(int(screenStart.x), int(screenStart.y), int(screenEnd.x), int(screenEnd.y), color);
		}
		// 左から右も同じように順々に引いていく
		for (uint32_t zIndex = 0; zIndex <= kSubdivision; zIndex++) {
			// ワールド座標系上の始点と終点を求める
			float z = kGridHalfWidth - zIndex * kGridEvery;
			Vector3 worldStart{ -kGridHalfWidth, 0.0f, z };
			Vector3 worldEnd{ kGridHalfWidth, 0.0f, z };
			// スクリーン座標系まで変換をかける
			Vector3 ndcStart = Transform(worldStart, viewProjectionMatrix);
			Vector3 ndcEnd = Transform(worldEnd, viewProjectionMatrix);
			Vector3 screenStart = Transform(ndcStart, viewportMatrix);
			Vector3 screenEnd = Transform(ndcEnd, viewportMatrix);
			// 変換した座標を使って表示。色は薄い灰色(0xAAAAAAFF)
			uint32_t color = (zIndex == kSubdivision / 2) ? 0x000000FF : 0xAAAAAAFF;
			Novice::DrawLine(int(screenStart.x), int(screenStart.y), int(screenEnd.x), int(screenEnd.y), color);
		}
	}


	void DrawBox(const WorldTransform &transform, const Matrix4x4 &viewProjectionMatrix, const Matrix4x4 &viewportMatrix, uint32_t color) {
		Matrix4x4 worldMatrix = MakeAffineMatrix(transform.scale, transform.rotate, transform.translate);
		Matrix4x4 wvp = worldMatrix * viewProjectionMatrix;

		Vector3 bottom[4]{}, top[4]{};
		bottom[0] = { -0.5f, -0.5f, -0.5f };
		bottom[1] = { -0.5f, -0.5f, 0.5f };
		bottom[2] = { 0.5f, -0.5f, 0.5f };
		bottom[3] = { 0.5f, -0.5f, -0.5f };
		top[0] = { -0.5f, 0.5f, -0.5f };
		top[1] = { -0.5f, 0.5f, 0.5f };
		top[2] = { 0.5f, 0.5f, 0.5f };
		top[3] = { 0.5f, 0.5f, -0.5f };

		for (uint32_t i = 0; i < 4; i++) {
			Vector3 b = Transform(Transform(bottom[i], wvp), viewportMatrix);
			Vector3 bNext = Transform(Transform(bottom[(i + 1) % 4], wvp), viewportMatrix);
			Vector3 t = Transform(Transform(top[i], wvp), viewportMatrix);
			Vector3 tNext = Transform(Transform(top[(i + 1) % 4], wvp), viewportMatrix);
			Novice::DrawLine(int(b.x), int(b.y), int(bNext.x), int(bNext.y), color);
			Novice::DrawLine(int(b.x), int(b.y), int(t.x), int(t.y), color);
			Novice::DrawLine(int(t.x), int(t.y), int(tNext.x), int(tNext.y), color);
		}
	}

}