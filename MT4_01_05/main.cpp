#include <Novice.h>
#include <cmath>
#include <cstring>

const char kWindowTitle[] = "LC1C_24_マキノハルト_タイトル";

struct Vector3 {
	float x, y, z;
};

struct Quaternion {
	float x, y, z, w;
};

float DotQ(const Quaternion& a, const Quaternion& b) {
	return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

Vector3 NormalizeV(const Vector3& v) {
	float len = std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
	if (len == 0.0f) {
		return { 0.0f, 0.0f, 0.0f };
	}
	float inv = 1.0f / len;
	return { v.x * inv, v.y * inv, v.z * inv };
}

Quaternion NormalizeQ(const Quaternion& q) {
	float len = std::sqrt(DotQ(q, q));
	if (len == 0.0f) {
		return { 0.0f, 0.0f, 0.0f, 1.0f };
	}
	float inv = 1.0f / len;
	return { q.x * inv, q.y * inv, q.z * inv, q.w * inv };
}

Quaternion operator-(const Quaternion& q) {
	return { -q.x, -q.y, -q.z, -q.w };
}

Quaternion operator+(const Quaternion& a, const Quaternion& b) {
	return { a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w };
}

Quaternion operator*(const Quaternion& q, float s) {
	return { q.x * s, q.y * s, q.z * s, q.w * s };
}

Quaternion MakeRotateAxisAngleQuaternion(const Vector3& axis, float angle) {
	Vector3 n = NormalizeV(axis);
	float half = angle * 0.5f;
	float s = std::sinf(half);
	float c = std::cosf(half);
	return NormalizeQ({ n.x * s, n.y * s, n.z * s, c });
}

Quaternion Slerp(Quaternion q0, Quaternion q1, float t) {
	float dot = DotQ(q0, q1);

	if (dot < 0.0f) {
		q1 = -q1;
		dot = -dot;
	}

	if (dot > 1.0f) dot = 1.0f;
	if (dot < -1.0f) dot = -1.0f;

	float diff = 1.0f - dot;
	if (diff < 1e-6f) {
		return (q0 * (1.0f - t)) + (q1 * t);
	}

	float theta = std::acosf(dot);
	float sinTheta = std::sinf(theta);
	float scale0 = std::sinf((1.0f - t) * theta) / sinTheta;
	float scale1 = std::sinf(t * theta) / sinTheta;

	return (q0 * scale0) + (q1 * scale1);
}

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1280, 720);

	// キー入力結果を受け取る箱
	char keys[256] = { 0 };
	char preKeys[256] = { 0 };

	Quaternion rotation0 = MakeRotateAxisAngleQuaternion({ 0.71f, 0.71f, 0.0f }, 0.3f);
	Quaternion rotation1 = MakeRotateAxisAngleQuaternion({ 0.71f, 0.0f, 0.71f }, 3.141592f);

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
		Quaternion interpolate0 = NormalizeQ(Slerp(rotation0, rotation1, 0.0f));
		Quaternion interpolate1 = NormalizeQ(Slerp(rotation0, rotation1, 0.3f));
		Quaternion interpolate2 = NormalizeQ(Slerp(rotation0, rotation1, 0.5f));
		Quaternion interpolate3 = NormalizeQ(Slerp(rotation0, rotation1, 0.7f));
		Quaternion interpolate4 = NormalizeQ(Slerp(rotation0, rotation1, 1.0f));
		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///
		Novice::ScreenPrintf(40, 30, "%.2f  %.2f  %.2f  %.2f  :  interpolate0, Slerp(q0, q1, 0.0f)",
			interpolate0.x, interpolate0.y, interpolate0.z, interpolate0.w);

		Novice::ScreenPrintf(40, 60, "%.2f  %.2f  %.2f  %.2f  :  interpolate1, Slerp(q0, q1, 0.3f)",
			interpolate1.x, interpolate1.y, interpolate1.z, interpolate1.w);

		Novice::ScreenPrintf(40, 90, "%.2f  %.2f  %.2f  %.2f  :  interpolate2, Slerp(q0, q1, 0.5f)",
			interpolate2.x, interpolate2.y, interpolate2.z, interpolate2.w);

		Novice::ScreenPrintf(40, 120, "%.2f  %.2f  %.2f  %.2f  :  interpolate3, Slerp(q0, q1, 0.7f)",
			interpolate3.x, interpolate3.y, interpolate3.z, interpolate3.w);

		Novice::ScreenPrintf(40, 150, "%.2f  %.2f  %.2f  %.2f  :  interpolate4, Slerp(q0, q1, 1.0f)",
			interpolate4.x, interpolate4.y, interpolate4.z, interpolate4.w);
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
