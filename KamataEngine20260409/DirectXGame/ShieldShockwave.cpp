#include "ShieldShockwave.h"

using namespace KamataEngine;
using namespace KamataEngine::MathUtility;

// 初期化
void ShieldShockwave::Initialize(Model* model, const Vector3& position, float radius) 
{
	model_ = model;

	// ワールド変換の初期化
	worldTransform_.Initialize();

	// 衝撃波の初期位置
	worldTransform_.translation_ = position;

	// 地面との重なりを防ぐ
	worldTransform_.translation_.y = 0.5f;

	// 初期スケール
	worldTransform_.scale_ = {kStartRadius, kStartRadius, kStartRadius};

	// 初期回転
	worldTransform_.rotation_ = {1.5707963f, 0.0f, 0.0f};

	// 最終半径
	endRadius_ = radius;

	// 状態の初期化
	timer_ = 0;
	isDead_ = false;

	// ワールド行列の更新
	UpdateWorldTransform();
}

// 更新
void ShieldShockwave::Update() 
{
	if (isDead_)
	{
		return;
	}

	// 経過時間を加算
	++timer_;

	// 表示時間が終了したら消滅
	if (timer_ > kDuration) 
	{
		isDead_ = true;
		return;
	}

	// 経過時間を0.0～1.0に変換
	const float t = static_cast<float>(timer_) / static_cast<float>(kDuration);

	// EaseOutQuad
	const float easedT = 1.0f - (1.0f - t) * (1.0f - t);

	// 現在の半径を計算
	const float radius = kStartRadius + (endRadius_ - kStartRadius) * easedT;

	// 衝撃波を拡大
	worldTransform_.scale_ = {radius, radius, radius};

	// ワールド行列の更新
	UpdateWorldTransform();
}

// 描画
void ShieldShockwave::Draw(const Camera& camera)
{
	if (!isDead_ && model_)
	{
		model_->Draw(worldTransform_, camera);
	}
}

// ワールド行列の更新
void ShieldShockwave::UpdateWorldTransform()
{
	worldTransform_.matWorld_ = MakeScaleMatrix(worldTransform_.scale_) * MakeRotateXMatrix(worldTransform_.rotation_.x) * MakeRotateYMatrix(worldTransform_.rotation_.y) *
	                            MakeRotateZMatrix(worldTransform_.rotation_.z) * MakeTranslateMatrix(worldTransform_.translation_);

	worldTransform_.TransferMatrix();
}