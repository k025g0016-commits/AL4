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

	// 描画色を初期化
	objectColor_.Initialize();

	// 通常時の描画色を設定
	objectColor_.SetColor({1.0f, 1.0f, 1.0f, 1.0f});

	// 被弾時の点滅タイマーを初期化
	damageFlashTimer_ = 0;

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

	// HPを初期化
	hp_ = kInitialHP;

	// 剣による被弾フラグを初期化
	isHitBySword_ = false;

	// 盾による被弾フラグを初期化
	ResetShieldHitFlags();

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

	// 被弾時の点滅タイマーを更新
	if (damageFlashTimer_ > 0)
	{
		--damageFlashTimer_;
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
		// 点滅中に暗色で表示するか判定
		const bool isDamageFlash = damageFlashTimer_ > 0 && ((kDamageFlashDuration - damageFlashTimer_) / kDamageFlashInterval) % 2 == 0;

		if (isDamageFlash) 
		{
			// 被弾時の描画色
			objectColor_.SetColor({0.2f, 0.2f, 0.2f, 1.0f});
		} else {
			// 通常時の描画色
			objectColor_.SetColor({1.0f, 1.0f, 1.0f, 1.0f});
		}

		// 描画色を指定して敵本体を描画
		model_->Draw(worldTransform_, camera, &objectColor_);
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

// ダメージを受ける
void ArrowEnemy::OnDamage(int damage) 
{
	// 倒されている場合や無効なダメージは処理しない
	if (isDead_ || damage <= 0)
	{
		return;
	}

	// HPを減らす
	hp_ -= damage;

	// 被弾時の点滅を開始
	damageFlashTimer_ = kDamageFlashDuration;

	// HPが0以下になったら敵を倒す
	if (hp_ <= 0)
	{
		hp_ = 0;
		isDead_ = true;
	}
}

// HPを増加させる
void ArrowEnemy::AddHP(int amount) 
{
	// 倒されている敵のHPは増加させない
	if (isDead_ || amount <= 0)
	{
		return;
	}

	// HPを増加させる
	hp_ += amount;
}