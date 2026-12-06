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

	// 描画色を初期化
	objectColor_.Initialize();

	// 通常時の描画色を設定
	objectColor_.SetColor({1.0f, 1.0f, 1.0f, 1.0f});

	// 被弾時の点滅タイマーを初期化
	damageFlashTimer_ = 0;

	// 初期位置を設定
	worldTransform_.translation_ = position;

	// 初期状態のワールド行列を更新
	worldTransform_.matWorld_ = MakeScaleMatrix(worldTransform_.scale_) * MakeRotateXMatrix(worldTransform_.rotation_.x) * MakeRotateYMatrix(worldTransform_.rotation_.y) *
	                            MakeRotateZMatrix(worldTransform_.rotation_.z) * MakeTranslateMatrix(worldTransform_.translation_);

	worldTransform_.TransferMatrix();

	// HPを初期化
	hp_ = kInitialHP;

	// 剣による被弾フラグを初期化
	isHitBySword_ = false;

	// 盾による被弾フラグを初期化
	ResetShieldHitFlags();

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

	// 被弾時の点滅タイマーを更新
	if (damageFlashTimer_ > 0)
	{
		--damageFlashTimer_;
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
		// 点滅中に暗色で表示するか判定
		const bool isDamageFlash = damageFlashTimer_ > 0 && ((kDamageFlashDuration - damageFlashTimer_) / kDamageFlashInterval) % 2 == 0;

		if (isDamageFlash)
		{
			// 被弾時の描画色
			objectColor_.SetColor({0.2f, 0.2f, 0.2f, 1.0f});
		}
		else 
		{
			// 通常時の描画色
			objectColor_.SetColor({1.0f, 1.0f, 1.0f, 1.0f});
		}

		// 描画色を指定して敵を描画
		model_->Draw(worldTransform_, camera, &objectColor_);
	}
}

// ダメージを受ける
void Enemy::OnDamage(int damage)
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
void Enemy::AddHP(int amount) 
{
	// 倒されている敵のHPは増加させない
	if (isDead_ || amount <= 0)
	{
		return;
	}

	// HPを増加させる
	hp_ += amount;
}