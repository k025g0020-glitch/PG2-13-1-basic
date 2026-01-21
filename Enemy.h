#pragma once

class Enemy {
public:
	// コンストラクタ
	Enemy(float posX, float posY);

	// メンバ関数
	void Update();
	void Draw();
	void OnCollision();

	float GetX() const { return x_; }
	float GetY() const { return y_; }
	float GetRadius() const { return radius_; }

public:
	static bool isAlive;

private:
	float x_;
	float y_;
	float speedX_;
	float radius_;
};