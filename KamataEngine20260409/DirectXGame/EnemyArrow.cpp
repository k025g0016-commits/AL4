#include "EnemyArrow.h"
#include <cmath>

using namespace KamataEngine;
using namespace KamataEngine::MathUtility;

void EnemyArrow::Initialize(Model* model, const Vector3& position, const Vector3& direction)
{
	// モデルを設定
	model_ = model;

	// ワールド変換を初期化
	worldTransform_.Initialize();

	// 矢の大きさ
	worldTransform_.scale_ = {1.0f, 1.0f, 1.0f};

	// 矢をXZ平面に寝かせる
	worldTransform_.rotation_.x = 1.5707963f;

	// 発射方向に合わせて矢を回転させる
	worldTransform_.rotation_.y = std::atan2(direction.x, direction.z) + 1.5707963f;

	// 初期位置を設定
	worldTransform_.translation_ = position;

	// 発射方向を保存
	direction_ = direction;

	// 発射方向を正規化
	direction_ = Normalize(direction_);

	// 生存時間を初期化
	lifeTimer_ = 0;

	// 消滅フラグを初期化
	isDead_ = false;

	// ワールド行列を更新
	worldTransform_.matWorld_ = MakeScaleMatrix(worldTransform_.scale_) * MakeRotateXMatrix(worldTransform_.rotation_.x) * MakeRotateYMatrix(worldTransform_.rotation_.y) *
	                            MakeRotateZMatrix(worldTransform_.rotation_.z) * MakeTranslateMatrix(worldTransform_.translation_);

	// GPUへ転送
	worldTransform_.TransferMatrix();
}

void EnemyArrow::Update() 
{
	// 消滅した矢は更新しない
	if (isDead_)
	{
		return;
	}

	// 発射方向へ移動
	worldTransform_.translation_ += direction_ * kSpeed;

	// 生存時間を更新
	++lifeTimer_;

	// 一定時間経過したら消滅
	if (lifeTimer_ >= kLifeTime)
	{
		isDead_ = true;
		return;
	}

	// ワールド行列を更新
	worldTransform_.matWorld_ = MakeScaleMatrix(worldTransform_.scale_) * MakeRotateXMatrix(worldTransform_.rotation_.x) * MakeRotateYMatrix(worldTransform_.rotation_.y) *
	                            MakeRotateZMatrix(worldTransform_.rotation_.z) * MakeTranslateMatrix(worldTransform_.translation_);

	// GPUへ転送
	worldTransform_.TransferMatrix();
}

void EnemyArrow::Draw(const Camera& camera) 
{
	// 消滅していない矢だけ描画
	if (!isDead_ && model_)
	{
		model_->Draw(worldTransform_, camera);
	}
}