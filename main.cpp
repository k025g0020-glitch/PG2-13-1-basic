#include <Novice.h>
#include <math.h>
#include "Enemy.h"

#ifdef USE_IMGUI
#include <imgui.h>
#endif

const char kWindowTitle[] = "LC1C_14_タキエ_コウガ_PG2-13-1-basic";

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1280, 720);

	// キー入力結果を受け取る箱
	char keys[256] = {0};
	char preKeys[256] = {0};

	// --- 初期化 ---
	Enemy* enemy1 = new Enemy(100.0f, 300.0f);
	Enemy* enemy2 = new Enemy(600.0f, 300.0f);

	// static変数のリセット
	Enemy::isAlive = true;

	// 自機データ
	float playerX = 640.0f;
	float playerY = 600.0f;
	float playerRadius = 20.0f;
	float playerSpeed = 10.0f;

	// 弾データ
	float bulletX = 0.0f;
	float bulletY = 0.0f;
	float bulletRadius = 10.0f;
	float bulletSpeed = 10.0f;
	bool isBulletShot = false;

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

		// 自機移動
		if (keys[DIK_A]) { playerX -= playerSpeed; }
		if (keys[DIK_D]) { playerX += playerSpeed; }
		if (keys[DIK_W]) { playerY -= playerSpeed; }
		if (keys[DIK_S]) { playerY += playerSpeed; }


		// 発射処理
		if (keys[DIK_SPACE] && !isBulletShot) {
			isBulletShot = true;
			bulletX = playerX;
			bulletY = playerY;
		}

		// 弾移動
		if (isBulletShot) {
			bulletY -= bulletSpeed;
			if (bulletY < -50.0f) {
				isBulletShot = false;
			}
		}

		// 敵更新
		enemy1->Update();
		enemy2->Update();

		// 当たり判定
		if (isBulletShot && Enemy::isAlive) {
			float dist1 = sqrtf(powf(bulletX - enemy1->GetX(), 2) + powf(bulletY - enemy1->GetY(), 2));
			float dist2 = sqrtf(powf(bulletX - enemy2->GetX(), 2) + powf(bulletY - enemy2->GetY(), 2));

			// どちらかに当たったら
			if (dist1 < bulletRadius + enemy1->GetRadius()) {
				enemy1->OnCollision();
				isBulletShot = false;
			} else if (dist2 < bulletRadius + enemy2->GetRadius()) {
				enemy2->OnCollision();
				isBulletShot = false;
			}
		}

		// リセット処理
		if (keys[DIK_R] && !preKeys[DIK_R]) {
			Enemy::isAlive = true;
		}

		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///

		enemy1->Draw();
		enemy2->Draw();

		Novice::DrawEllipse((int)playerX, (int)playerY, (int)playerRadius, (int)playerRadius, 0.0f, 0xFFFFFFFF, kFillModeSolid);

		if (isBulletShot) {
			Novice::DrawEllipse((int)bulletX, (int)bulletY, (int)bulletRadius, (int)bulletRadius, 0.0f, 0xFFFF00FF, kFillModeSolid);
		}

		Novice::ScreenPrintf(10, 10, "SPACE: Shot / R: Reset");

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
