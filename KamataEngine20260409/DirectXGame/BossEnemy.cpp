#include "BossEnemy.h"
#include <cmath>

using namespace KamataEngine;
using namespace KamataEngine::MathUtility;

// 初期化
void BossEnemy::Initialize(Model* model, Model* crossbowModel, const Vector3& position)
{
	// モデルを受け取る
	model_ = model;
	crossbowModel_ = crossbowModel;

	// 本体のワールド変換を初期化
	worldTransform_.Initialize();

	// 描画色を初期化
	objectColor_.Initialize();

	// 通常時の描画色を設定
	objectColor_.SetColor({1.0f, 1.0f, 1.0f, 1.0f});

	// 被弾時の点滅タイマーを初期化
	damageFlashTimer_ = 0;

	// 初期位置
	worldTransform_.translation_ = position;

	// 本体の大きさ
	worldTransform_.scale_ = {1.0f, 1.0f, 1.0f};

	// 本体の初期回転
	worldTransform_.rotation_ = {0.0f, 0.0f, 0.0f};

	// クロスボウのワールド変換を初期化
	crossbowWorldTransform_.Initialize();

	// クロスボウの大きさ
	crossbowWorldTransform_.scale_ = {1.0f, 1.0f, 1.0f};

	// 最大HPを初期化
	maxHP_ = kInitialHP;

	// 現在のHPを初期化
	hp_ = maxHP_;

	// 攻撃タイマーを初期化
	attackTimer_ = 0;

	// 死亡フラグを初期化
	isDead_ = false;
	
	// 剣攻撃の被弾フラグを初期化
	isHitBySword_ = false;

	// 盾の被弾状態を初期化
	ResetShieldHitFlags();

	// ワールド行列を更新
	UpdateWorldTransform();
	UpdateCrossbowTransform();
}

// 更新
void BossEnemy::Update(const Vector3& playerPosition)
{
	// 死亡している場合は更新しない
	if (isDead_) 
	{
		return;
	}

	// 被弾時の点滅タイマーを更新
	if (damageFlashTimer_ > 0)
	{
		--damageFlashTimer_;
	}

	// プレイヤーへの方向を求める
	Vector3 direction = playerPosition - worldTransform_.translation_;

	// XZ平面上で移動する
	direction.y = 0.0f;

	// プレイヤーまでの距離を求める
	const float distance = Length(direction);

	if (distance > 0.01f)
	{
		// 方向ベクトルを正規化
		direction = Normalize(direction);

		// プレイヤーの方向を向く
		worldTransform_.rotation_.y = std::atan2(direction.x, direction.z);

		// 移動量を計算
		const float moveDistance = (distance < kMoveSpeed) ? distance : kMoveSpeed;

		// プレイヤーに向かって移動
		worldTransform_.translation_ += direction * moveDistance;
	}

	// 本体のワールド行列を更新
	UpdateWorldTransform();

	// クロスボウのワールド行列を更新
	UpdateCrossbowTransform();

	// 攻撃タイマーを進める
	if (attackTimer_ < kAttackInterval) 
	{
		++attackTimer_;
	}
}

// ダメージ処理
void BossEnemy::OnDamage(int damage) 
{
	// 死亡済み、または無効なダメージの場合
	if (isDead_ || damage <= 0) 
	{
		return;
	}

	// HPを減少させる
	hp_ -= damage;

	// 被弾時の点滅を開始
	damageFlashTimer_ = kDamageFlashDuration;

	// HPが0以下になったら死亡
	if (hp_ <= 0)
	{
		hp_ = 0;
		isDead_ = true;
	}
}

// HPを増加させる
void BossEnemy::AddHP(int amount)
{
	// 死亡済み、または無効な増加量の場合
	if (isDead_ || amount <= 0)
	{
		return;
	}

	// 最大HPを増加させる
	maxHP_ += amount;

	// 現在のHPを増加させる
	hp_ += amount;
}

// 描画
void BossEnemy::Draw(const Camera& camera)
{
	// 死亡している場合は描画しない
	if (isDead_) 
	{
		return;
	}

	// ボス本体を描画
	if (model_)
	{
		// 点滅中に赤色で表示するか判定
		const bool isRedFlash = damageFlashTimer_ > 0 && ((kDamageFlashDuration - damageFlashTimer_) / kDamageFlashInterval) % 2 == 0;

		if (isRedFlash)
		{
			// 被弾時の赤色
			objectColor_.SetColor({1.0f, 0.0f, 0.0f, 1.0f});
		}
		else 
		{
			// 通常時の色
			objectColor_.SetColor({1.0f, 1.0f, 1.0f, 1.0f});
		}

		// 描画色を指定して本体を描画
		model_->Draw(worldTransform_, camera, &objectColor_);
	}

	// クロスボウを描画
	if (crossbowModel_) 
	{
		crossbowModel_->Draw(crossbowWorldTransform_, camera);
	}
}

// 本体のワールド行列を更新
void BossEnemy::UpdateWorldTransform() 
{
	worldTransform_.matWorld_ = MakeScaleMatrix(worldTransform_.scale_) * MakeRotateXMatrix(worldTransform_.rotation_.x) * MakeRotateYMatrix(worldTransform_.rotation_.y) *
	                            MakeRotateZMatrix(worldTransform_.rotation_.z) * MakeTranslateMatrix(worldTransform_.translation_);

	// GPUへ転送
	worldTransform_.TransferMatrix();
}

// クロスボウのワールド行列を更新
void BossEnemy::UpdateCrossbowTransform() 
{
	// ボス本体の回転角度を取得
	const float angle = worldTransform_.rotation_.y;

	// 装備位置をボスの向きに合わせて回転
	const float offsetX = crossbowOffset_.x * std::cos(angle) + crossbowOffset_.z * std::sin(angle);

	const float offsetZ = -crossbowOffset_.x * std::sin(angle) + crossbowOffset_.z * std::cos(angle);

	// クロスボウの位置を設定
	crossbowWorldTransform_.translation_ = {worldTransform_.translation_.x + offsetX, worldTransform_.translation_.y + crossbowOffset_.y, worldTransform_.translation_.z + offsetZ};

	// クロスボウの向きを本体に合わせる
	crossbowWorldTransform_.rotation_ = worldTransform_.rotation_;

	// クロスボウのワールド行列を更新
	crossbowWorldTransform_.matWorld_ = MakeScaleMatrix(crossbowWorldTransform_.scale_) * MakeRotateXMatrix(crossbowWorldTransform_.rotation_.x) *
	                                    MakeRotateYMatrix(crossbowWorldTransform_.rotation_.y) * MakeRotateZMatrix(crossbowWorldTransform_.rotation_.z) *
	                                    MakeTranslateMatrix(crossbowWorldTransform_.translation_);

	// GPUへ転送
	crossbowWorldTransform_.TransferMatrix();
}