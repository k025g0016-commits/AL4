#include "Bullet.h"
#include <cmath>

using namespace KamataEngine;
using namespace KamataEngine::MathUtility;

void Bullet::Initialize(Model* model, const Vector3& position, const Vector3& direction) 
{
	// モデルを設定
	model_ = model;

	// ワールド変換を初期化
	worldTransform_.Initialize();

	// 弾の大きさ
	worldTransform_.scale_ = {1.0f, 1.0f, 1.0f};

	// -Y方向を向いている矢をXZ平面に寝かせる
	worldTransform_.rotation_.x = 1.5707963f;

	// 発射方向に合わせて矢を回転させる
	worldTransform_.rotation_.y = std::atan2(direction.x, direction.z) + 1.5707963f;

	// 初期位置
	worldTransform_.translation_ = position;

	// 発射方向を保存
	direction_ = direction;

	// 発射方向を正規化
	direction_ = Normalize(direction_);

	// 生存時間を初期化
	lifeTimer_ = 0;
	isDead_ = false;

	// 初期状態の行列を更新
	worldTransform_.matWorld_ = MakeScaleMatrix(worldTransform_.scale_) * MakeRotateXMatrix(worldTransform_.rotation_.x) * MakeRotateYMatrix(worldTransform_.rotation_.y) *
	                            MakeRotateZMatrix(worldTransform_.rotation_.z) * MakeTranslateMatrix(worldTransform_.translation_);

	worldTransform_.TransferMatrix();
}

void Bullet::Update() 
{
	if (isDead_)
	{
		return;
	}

	// 発射方向に移動
	worldTransform_.translation_ += direction_ * kSpeed;

	// 生存時間を更新
	lifeTimer_++;

	// 一定時間経過したら消滅
	if (lifeTimer_ >= kLifeTime)
	{
		isDead_ = true;
		return;
	}

	// ワールド行列を更新
	worldTransform_.matWorld_ = MakeScaleMatrix(worldTransform_.scale_) * MakeRotateXMatrix(worldTransform_.rotation_.x) * MakeRotateYMatrix(worldTransform_.rotation_.y) *
	                            MakeRotateZMatrix(worldTransform_.rotation_.z) * MakeTranslateMatrix(worldTransform_.translation_);

	worldTransform_.TransferMatrix();
}

void Bullet::Draw(const Camera& camera) 
{
	if (!isDead_ && model_)
	{
		model_->Draw(worldTransform_, camera);
	}
}
