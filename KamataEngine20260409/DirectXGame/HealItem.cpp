#include "HealItem.h"
#include <cmath>
#include <numbers>

using namespace KamataEngine;
using namespace KamataEngine::MathUtility;

// 初期化
void HealItem::Initialize(Model* model, const Vector3& position) 
{
	// モデルを設定
	model_ = model;

	// ワールド変換を初期化
	worldTransform_.Initialize();

	// モデルの大きさ
	worldTransform_.scale_ = {1.0f, 1.0f, 1.0f};

	// ハートの正面をカメラに向ける
	worldTransform_.rotation_ = {4.7123890f, 3.1415927f, 0.0f};

	// 出現位置を設定
	basePosition_ = position;

	// 地面から少し浮かせる
	basePosition_.y = 0.5f;

	// 初期位置を設定
	worldTransform_.translation_ = basePosition_;

	// 上下動の角度を初期化
	floatAngle_ = 0.0f;

	// 取得状態を初期化
	isDead_ = false;

	// ワールド行列を更新
	UpdateWorldTransform();
}

// 更新
void HealItem::Update() 
{
	// 取得済みなら更新しない
	if (isDead_) {
		return;
	}

	// 上下動の角度を進める
	floatAngle_ += kFloatSpeed;

	// 角度が大きくなりすぎないようにする
	if (floatAngle_ >= 2.0f * std::numbers::pi_v<float>) 
	{
		floatAngle_ -= 2.0f * std::numbers::pi_v<float>;
	}

	// 基準位置を設定
	worldTransform_.translation_ = basePosition_;

	// サイン波を利用して上下に移動
	worldTransform_.translation_.y += std::sin(floatAngle_) * kFloatAmplitude;

	// ワールド行列を更新
	UpdateWorldTransform();
}

// 描画
void HealItem::Draw(const Camera& camera)
{
	// 取得済みなら描画しない
	if (isDead_)
	{
		return;
	}

	// モデルを描画
	if (model_)
	{
		model_->Draw(worldTransform_, camera);
	}
}

// ワールド行列を更新
void HealItem::UpdateWorldTransform() 
{
	worldTransform_.matWorld_ = MakeScaleMatrix(worldTransform_.scale_) * MakeRotateXMatrix(worldTransform_.rotation_.x) * MakeRotateYMatrix(worldTransform_.rotation_.y) *
	                            MakeRotateZMatrix(worldTransform_.rotation_.z) * MakeTranslateMatrix(worldTransform_.translation_);

	// GPUへ転送
	worldTransform_.TransferMatrix();
}