#include "MagicBall.h"

using namespace KamataEngine;
using namespace KamataEngine::MathUtility;

// 初期化
void MagicBall::Initialize(Model* model, const Vector3& position, const Vector3& direction) 
{
	// モデルを受け取る
	model_ = model;

	// ワールド変換を初期化
	worldTransform_.Initialize();

	// 初期位置
	worldTransform_.translation_ = position;

	// モデルの大きさ
	worldTransform_.scale_ = {1.0f, 1.0f, 1.0f};

	// モデルの回転
	worldTransform_.rotation_ = {0.0f, 0.0f, 0.0f};

	// 移動方向を設定
	direction_ = direction;

	// XZ平面上を移動するようにする
	direction_.y = 0.0f;

	// 移動方向を正規化
	if (Length(direction_) > 0.0001f)
	{
		direction_ = Normalize(direction_);
	}
	else
	{
		direction_ = {0.0f, 0.0f, 1.0f};
	}

	// 経過時間を初期化
	lifeTimer_ = 0;

	// 消滅フラグを初期化
	isDead_ = false;

	// ワールド行列を更新
	UpdateWorldTransform();
}

// 更新
void MagicBall::Update() 
{
	// 消滅した魔法弾は更新しない
	if (isDead_) 
	{
		return;
	}

	// 発射方向へ移動
	worldTransform_.translation_ += direction_ * kMoveSpeed;

	// 経過時間を進める
	++lifeTimer_;

	// 寿命に達したら消滅
	if (lifeTimer_ >= kLifeTime)
	{
		isDead_ = true;
	}

	// ワールド行列を更新
	UpdateWorldTransform();
}

// 描画
void MagicBall::Draw(const Camera& camera)
{
	// 消滅していない場合のみ描画
	if (!isDead_ && model_)
	{
		model_->Draw(worldTransform_, camera);
	}
}

// ワールド行列の更新
void MagicBall::UpdateWorldTransform() 
{
	worldTransform_.matWorld_ = MakeScaleMatrix(worldTransform_.scale_) * MakeRotateXMatrix(worldTransform_.rotation_.x) * MakeRotateYMatrix(worldTransform_.rotation_.y) *
	                            MakeRotateZMatrix(worldTransform_.rotation_.z) * MakeTranslateMatrix(worldTransform_.translation_);

	// GPUへ転送
	worldTransform_.TransferMatrix();
}