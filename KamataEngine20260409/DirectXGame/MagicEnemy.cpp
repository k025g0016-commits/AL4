#include "MagicEnemy.h"
#include <cmath>

using namespace KamataEngine;
using namespace KamataEngine::MathUtility;

// 初期化
void MagicEnemy::Initialize(Model* model, Model* magicLodModel, const Vector3& position) 
{
	// モデルを受け取る
	model_ = model;
	magicLodModel_ = magicLodModel;

	// 本体のワールド変換を初期化
	worldTransform_.Initialize();

	// 本体の位置・大きさ・回転
	worldTransform_.translation_ = position;
	worldTransform_.scale_ = {1.0f, 1.0f, 1.0f};
	worldTransform_.rotation_ = {0.0f, 0.0f, 0.0f};

	// 杖のワールド変換を初期化
	magicLodWorldTransform_.Initialize();

	// 杖の大きさ・回転
	magicLodWorldTransform_.scale_ = {1.0f, 1.0f, 1.0f};
	magicLodWorldTransform_.rotation_ = {0.0f, 0.0f, 0.0f};

	// 撃破フラグを初期化
	isDead_ = false;

	// 攻撃タイマーを初期化
	attackTimer_ = 0;

	// 最初は十字方向へ攻撃する
	isDiagonalAttack_ = false;

	// ワールド行列を更新
	UpdateWorldTransform();
	UpdateMagicLodTransform();
}

// 更新
void MagicEnemy::Update(const Vector3& playerPosition)
{
	// 撃破された敵は更新しない
	if (isDead_)
	{
		return;
	}

	// プレイヤーへの方向を求める
	Vector3 direction = playerPosition - worldTransform_.translation_;

	// XZ平面上の方向にする
	direction.y = 0.0f;

	// プレイヤーの方向を向く
	if (Length(direction) > 0.01f)
	{
		worldTransform_.rotation_.y = std::atan2(direction.x, direction.z);
	}

	// 魔法型の敵は移動しない

	// ワールド行列を更新
	UpdateWorldTransform();
	UpdateMagicLodTransform();

	// 攻撃タイマーを進める
	if (attackTimer_ < kAttackInterval) 
	{
		++attackTimer_;
	}
}

// 描画
void MagicEnemy::Draw(const Camera& camera) 
{
	// 撃破された敵は描画しない
	if (isDead_)
	{
		return;
	}

	// 本体を描画
	if (model_)
	{
		model_->Draw(worldTransform_, camera);
	}

	// 杖を描画
	if (magicLodModel_)
	{
		magicLodModel_->Draw(magicLodWorldTransform_, camera);
	}
}

// 本体のワールド行列を更新
void MagicEnemy::UpdateWorldTransform()
{
	worldTransform_.matWorld_ = MakeScaleMatrix(worldTransform_.scale_) * MakeRotateXMatrix(worldTransform_.rotation_.x) * MakeRotateYMatrix(worldTransform_.rotation_.y) *
	                            MakeRotateZMatrix(worldTransform_.rotation_.z) * MakeTranslateMatrix(worldTransform_.translation_);

	// GPUへ転送
	worldTransform_.TransferMatrix();
}

// 杖のワールド行列を更新
void MagicEnemy::UpdateMagicLodTransform() 
{
	// 本体の回転角度を取得
	const float angle = worldTransform_.rotation_.y;

	// 本体の回転に合わせて装備位置を回転
	const float offsetX = magicLodOffset_.x * std::cos(angle) + magicLodOffset_.z * std::sin(angle);

	const float offsetZ = -magicLodOffset_.x * std::sin(angle) + magicLodOffset_.z * std::cos(angle);

	// 杖の位置を更新
	magicLodWorldTransform_.translation_ = {worldTransform_.translation_.x + offsetX, worldTransform_.translation_.y + magicLodOffset_.y, worldTransform_.translation_.z + offsetZ};

	// 杖の向きを本体に合わせる
	magicLodWorldTransform_.rotation_ = worldTransform_.rotation_;

	// 杖のワールド行列を更新
	magicLodWorldTransform_.matWorld_ = MakeScaleMatrix(magicLodWorldTransform_.scale_) * MakeRotateXMatrix(magicLodWorldTransform_.rotation_.x) *
	                                    MakeRotateYMatrix(magicLodWorldTransform_.rotation_.y) * MakeRotateZMatrix(magicLodWorldTransform_.rotation_.z) *
	                                    MakeTranslateMatrix(magicLodWorldTransform_.translation_);

	// GPUへ転送
	magicLodWorldTransform_.TransferMatrix();
}