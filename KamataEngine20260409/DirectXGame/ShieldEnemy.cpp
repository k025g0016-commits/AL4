#include "ShieldEnemy.h"
#include <cmath>

using namespace KamataEngine;
using namespace KamataEngine::MathUtility;

// 初期化
void ShieldEnemy::Initialize(Model* model, const Vector3& position)
{
	// モデルを設定
	model_ = model;

	// ワールド変換を初期化
	worldTransform_.Initialize();

	// モデルの描画色を初期化
	objectColor_.Initialize();

	// 通常色を設定
	objectColor_.SetColor({1.0f, 1.0f, 1.0f, 1.0f});

	// 初期位置を設定
	worldTransform_.translation_ = position;

	// 初期スケールを設定
	worldTransform_.scale_ = {1.0f, 1.0f, 1.0f};

	// 初期回転を設定
	worldTransform_.rotation_ = {0.0f, 0.0f, 0.0f};

	// 消滅フラグを初期化
	isDead_ = false;

	// 行動状態を初期化
	behavior_ = ShieldEnemyBehavior::kChase;

	// 行動タイマーを初期化
	behaviorTimer_ = 0;

	// 突進方向を初期化
	chargeDirection_ = {0.0f, 0.0f, 1.0f};

	// ワールド行列を更新
	UpdateWorldTransform();
}

// 更新
void ShieldEnemy::Update(const Vector3& playerPosition) 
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

	// プレイヤーまでの距離を求める
	const float distance = Length(direction);

	// 行動状態ごとに処理を切り替える
	switch (behavior_)
	{
	case ShieldEnemyBehavior::kChase:
	{
		// プレイヤーへの方向を正規化
		if (distance > 0.01f) {
			direction = Normalize(direction);

			// プレイヤーの方向を向く
			worldTransform_.rotation_.y = std::atan2(direction.x, direction.z);
		}

		// 突進開始距離まで接近した場合
		if (distance <= kChargeStartDistance)
		{
			// 現在の向きから突進方向を固定
			chargeDirection_ = {std::sin(worldTransform_.rotation_.y), 0.0f, std::cos(worldTransform_.rotation_.y)};

			// 予備動作へ移行
			behavior_ = ShieldEnemyBehavior::kChargeReady;

			// 行動タイマーをリセット
			behaviorTimer_ = 0;
		}
		else
		{
			// プレイヤーに向かって高速移動
			worldTransform_.translation_ += direction * kMoveSpeed;
		}

		break;
	}

	case ShieldEnemyBehavior::kChargeReady:
	{
		// 予備動作中は移動しない
		++behaviorTimer_;

		// 予備動作が終了したら突進開始
		if (behaviorTimer_ >= kChargeReadyDuration)
		{
			behavior_ = ShieldEnemyBehavior::kCharge;
			behaviorTimer_ = 0;
		}

		break;
	}

	case ShieldEnemyBehavior::kCharge: 
	{
		// 固定した方向へ高速で直進
		worldTransform_.translation_ += chargeDirection_ * kChargeSpeed;

		// 突進時間を計測
		++behaviorTimer_;

		// 突進が終了したら硬直へ移行
		if (behaviorTimer_ >= kChargeDuration)
		{
			behavior_ = ShieldEnemyBehavior::kRecovery;
			behaviorTimer_ = 0;
		}

		break;
	}

	case ShieldEnemyBehavior::kRecovery: 
	{
		// 硬直中は移動しない
		++behaviorTimer_;

		// 硬直が終了したら追尾を再開
		if (behaviorTimer_ >= kRecoveryDuration) 
		{
			behavior_ = ShieldEnemyBehavior::kChase;
			behaviorTimer_ = 0;
		}

		break;
	}
	}

	// ワールド行列を更新
	UpdateWorldTransform();
}

// 描画
void ShieldEnemy::Draw(const Camera& camera) 
{
	// 倒されていない敵だけ描画
	if (!isDead_ && model_) 
	{
		// 予備動作中の点滅を判定
		const bool isChargeFlash = behavior_ == ShieldEnemyBehavior::kChargeReady && (behaviorTimer_ / kChargeFlashInterval) % 2 == 0;

		// 予備動作中は黄色に点滅
		if (isChargeFlash)
		{
			objectColor_.SetColor({0.2f, 0.2f, 0.2f, 1.0f});
		}
		else 
		{
			// 通常色に戻す
			objectColor_.SetColor({1.0f, 1.0f, 1.0f, 1.0f});
		}

		// 描画色を指定してモデルを描画
		model_->Draw(worldTransform_, camera, &objectColor_);
	}
}

// ワールド行列を更新
void ShieldEnemy::UpdateWorldTransform()
{
	worldTransform_.matWorld_ = MakeScaleMatrix(worldTransform_.scale_) * MakeRotateXMatrix(worldTransform_.rotation_.x) * MakeRotateYMatrix(worldTransform_.rotation_.y) *
	                            MakeRotateZMatrix(worldTransform_.rotation_.z) * MakeTranslateMatrix(worldTransform_.translation_);

	// GPUへ転送
	worldTransform_.TransferMatrix();
}