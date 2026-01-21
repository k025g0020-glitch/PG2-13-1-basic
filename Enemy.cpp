#include "Enemy.h"
#include <Novice.h>

bool Enemy::isAlive = true;


// コンストラクタ
Enemy::Enemy(float posX, float posY) {
	x_ = posX;
	y_ = posY;
	speedX_ = 8.0f;
	radius_ = 16.0f;
}

// 更新処理
void Enemy::Update() {
	if (isAlive) {
		x_ += speedX_;
		if (x_ <= radius_ || x_ >= 1280.0f - radius_) {
			speedX_ *= -1;
		}
	}
}

// 描画処理
void Enemy::Draw() {
	if (isAlive) {
		Novice::DrawEllipse((int)x_, (int)y_, (int)radius_, (int)radius_, 0.0f, 0xFF0000FF, kFillModeSolid);
	}
}

// 衝突時の処理
void Enemy::OnCollision() {
	isAlive = false;
}