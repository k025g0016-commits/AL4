#include "Enemy.h"
#include <cmath>

using namespace KamataEngine;
using namespace KamataEngine::MathUtility;

void Enemy::Initialize(Model* model, const Vector3& position)
{
	// モデルを設定
	model_ = model;

	// ワールド変換を初期化
	worldTransform_.Initialize();

	// 初期位置を設定
	worldTransform_.translation_ = position;

	// 初期状態のワールド行列を更新
	worldTransform_.matWorld_ = MakeScaleMatrix(worldTransform_.scale_) * MakeRotateXMatrix(worldTransform_.rotation_.x) * MakeRotateYMatrix(worldTransform_.rotation_.y) *
	                            MakeRotateZMatrix(worldTransform_.rotation_.z) * MakeTranslateMatrix(worldTransform_.translation_);

	worldTransform_.TransferMatrix();

	// 消滅フラグを初期化
	isDead_ = false;

}

void Enemy::Update(const Vector3& playerPosition) 
{
	// 倒された敵は更新しない
	if (isDead_)
	{
		return;
	}

	// プレイヤーへの方向を計算
	Vector3 direction = playerPosition - worldTransform_.translation_;

	// XZ平面上だけで移動する
	direction.y = 0.0f;

	// プレイヤーとの距離が十分にある場合のみ移動
	if (Length(direction) > 0.01f) 
	{
		// 移動方向を正規化
		direction = Normalize(direction);

		// 移動方向からY軸の回転角度を求める
		float angle = std::atan2(direction.x, direction.z);

		// 敵を進行方向へ向ける
		worldTransform_.rotation_.y = angle;

		// プレイヤーに向かって移動
		worldTransform_.translation_ += direction * kMoveSpeed;
	}

	// ワールド行列を更新
	worldTransform_.matWorld_ = MakeScaleMatrix(worldTransform_.scale_) * MakeRotateXMatrix(worldTransform_.rotation_.x) * MakeRotateYMatrix(worldTransform_.rotation_.y) *
	                            MakeRotateZMatrix(worldTransform_.rotation_.z) * MakeTranslateMatrix(worldTransform_.translation_);

	worldTransform_.TransferMatrix();
}

void Enemy::Draw(const Camera& camera)
{
	// 倒されていない敵だけ描画
	if (!isDead_ && model_)
	{
		model_->Draw(worldTransform_, camera);
	}
}
