#include "ArrowEnemy.h"
#include <cmath>

using namespace KamataEngine;
using namespace KamataEngine::MathUtility;

void ArrowEnemy::Initialize(Model* model, Model* bowModel, const Vector3& position)
{
	// モデルを設定
	model_ = model;

	// 弓のモデルを設定
	bowModel_ = bowModel;

	// 弓のワールド変換を初期化
	bowWorldTransform_.Initialize();

	// 弓の大きさを設定
	bowWorldTransform_.scale_ = {1.0f, 1.0f, 1.0f};

	// ワールド変換を初期化
	worldTransform_.Initialize();

	// モデルの大きさ
	worldTransform_.scale_ = {1.0f, 1.0f, 1.0f};

	// モデルの初期回転
	worldTransform_.rotation_ = {0.0f, 0.0f, 0.0f};

	// 初期位置を設定
	worldTransform_.translation_ = position;

	// 初期状態のワールド行列を更新
	worldTransform_.matWorld_ = MakeScaleMatrix(worldTransform_.scale_) * MakeRotateXMatrix(worldTransform_.rotation_.x) * MakeRotateYMatrix(worldTransform_.rotation_.y) *
	                            MakeRotateZMatrix(worldTransform_.rotation_.z) * MakeTranslateMatrix(worldTransform_.translation_);

	// GPUへ転送
	worldTransform_.TransferMatrix();

	// 攻撃タイマーを初期化
	attackTimer_ = 0;

	// 消滅フラグを初期化
	isDead_ = false;

	// 弓のワールド行列を更新
	UpdateBowTransform();

}

void ArrowEnemy::Update(const Vector3& playerPosition) 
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

	// プレイヤーとの距離を計算
	const float distance = Length(direction);

	// 方向ベクトルが有効な場合のみ処理
	if (distance > 0.01f)
	{
		// 方向を正規化
		direction = Normalize(direction);

		// 常にプレイヤーの方向を向く
		worldTransform_.rotation_.y = std::atan2(direction.x, direction.z);

		// プレイヤーから離れすぎている場合
		if (distance > kApproachDistance)
		{
			// プレイヤーに接近
			worldTransform_.translation_ += direction * kMoveSpeed;
		}
		// プレイヤーに近づかれすぎた場合
		else if (distance < kRetreatDistance)
		{
			// プレイヤーから後退
			worldTransform_.translation_ += direction * (-kMoveSpeed);
		}

		// 適正距離内では移動しない
	}

	// ワールド行列を更新
	worldTransform_.matWorld_ = MakeScaleMatrix(worldTransform_.scale_) * MakeRotateXMatrix(worldTransform_.rotation_.x) * MakeRotateYMatrix(worldTransform_.rotation_.y) *
	                            MakeRotateZMatrix(worldTransform_.rotation_.z) * MakeTranslateMatrix(worldTransform_.translation_);

	// GPUへ転送
	worldTransform_.TransferMatrix();

	// 弓の位置と回転を更新
	UpdateBowTransform();

	// 攻撃タイマーを更新
	if (attackTimer_ < kAttackInterval) 
	{
		++attackTimer_;
	}

}

void ArrowEnemy::Draw(const Camera& camera) 
{
	// 倒された敵は描画しない
	if (isDead_)
	{
		return;
	}

	// 敵本体を描画
	if (model_)
	{
		model_->Draw(worldTransform_, camera);
	}

	// 弓を描画
	if (bowModel_)
	{
		bowModel_->Draw(bowWorldTransform_, camera);
	}
}

// 弓のワールド行列を更新
void ArrowEnemy::UpdateBowTransform() 
{
	// 敵の回転角度を取得
	const float angle = worldTransform_.rotation_.y;

	// 敵の回転に合わせて弓の相対位置を回転
	Vector3 rotatedOffset =
	{
	    bowOffset_.x * std::cos(angle) + bowOffset_.z * std::sin(angle),

	    bowOffset_.y,

	    -bowOffset_.x * std::sin(angle) + bowOffset_.z * std::cos(angle)};

	// 敵の位置に弓の相対位置を加える
	bowWorldTransform_.translation_ = worldTransform_.translation_ + rotatedOffset;

	// 敵と同じ方向を向く
	bowWorldTransform_.rotation_ = worldTransform_.rotation_;

	// 弓のワールド行列を更新
	bowWorldTransform_.matWorld_ = MakeScaleMatrix(bowWorldTransform_.scale_) * MakeRotateXMatrix(bowWorldTransform_.rotation_.x) * MakeRotateYMatrix(bowWorldTransform_.rotation_.y) *
	                               MakeRotateZMatrix(bowWorldTransform_.rotation_.z) * MakeTranslateMatrix(bowWorldTransform_.translation_);

	// GPUへ転送
	bowWorldTransform_.TransferMatrix();
}