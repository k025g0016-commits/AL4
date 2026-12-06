#pragma once
#include "KamataEngine.h"

// 高速・突進型の敵の行動状態
enum class ShieldEnemyBehavior
{
	kChase,       // 追尾
	kChargeReady, // 突進の予備動作
	kCharge,      // 突進
	kRecovery,    // 突進後の硬直
};

class ShieldEnemy
{
public:
	// 初期化
	void Initialize(KamataEngine::Model* model, const KamataEngine::Vector3& position);

	// 更新
	void Update(const KamataEngine::Vector3& playerPosition);

	// 描画
	void Draw(const KamataEngine::Camera& camera);

	// 敵の現在位置を取得
	const KamataEngine::Vector3& GetPosition() const { return worldTransform_.translation_; }

	// 敵の当たり判定半径を取得
	float GetRadius() const { return kRadius; }

	// ダメージを受ける
	void OnDamage(int damage);

	// HPを増加させる
	void AddHP(int amount);

	// 現在のHPを取得
	int GetHP() const { return hp_; }

	// 剣による被弾フラグを設定
	void SetHitBySword(bool isHit) { isHitBySword_ = isHit; }

	// 剣による被弾フラグを取得
	bool IsHitBySword() const { return isHitBySword_; }

	// 盾の往路で被弾したか
	bool IsHitByShieldFlying() const { return isHitByShieldFlying_; }

	// 盾の往路での被弾フラグを設定
	void SetHitByShieldFlying(bool isHit) { isHitByShieldFlying_ = isHit; }

	// 盾の帰路で被弾したか
	bool IsHitByShieldReturning() const { return isHitByShieldReturning_; }

	// 盾の帰路での被弾フラグを設定
	void SetHitByShieldReturning(bool isHit) { isHitByShieldReturning_ = isHit; }

	// 盾による被弾フラグをリセット
	void ResetShieldHitFlags()
	{
		isHitByShieldFlying_ = false;
		isHitByShieldReturning_ = false;
	}

	// 敵を倒す
	void SetDead() { isDead_ = true; }

	// 敵が倒されたか
	bool IsDead() const { return isDead_; }

private:
	// 敵のモデル
	KamataEngine::Model* model_ = nullptr;

	// ワールド変換
	KamataEngine::WorldTransform worldTransform_;

	// モデルの描画色
	KamataEngine::ObjectColor objectColor_;

	// 被弾時の点滅時間
	static constexpr int kDamageFlashDuration = 12;

	// 被弾時の点滅間隔
	static constexpr int kDamageFlashInterval = 3;

	// 被弾時の点滅タイマー
	int damageFlashTimer_ = 0;

	// 当たり判定半径
	static constexpr float kRadius = 0.8f;

	// 敵の消滅フラグ
	bool isDead_ = false;

	// 敵の初期HP
	static constexpr int kInitialHP = 1;

	// 敵の現在のHP
	int hp_ = kInitialHP;

	// 今回の剣攻撃でダメージを受けたか
	bool isHitBySword_ = false;

	// 盾の往路でダメージを受けたか
	bool isHitByShieldFlying_ = false;

	// 盾の帰路でダメージを受けたか
	bool isHitByShieldReturning_ = false;

	// ワールド行列を更新
	void UpdateWorldTransform();

	// 通常移動速度
	static constexpr float kMoveSpeed = 0.22f;

	// 突進速度
	static constexpr float kChargeSpeed = 0.6f;

	// 突進を開始する距離
	static constexpr float kChargeStartDistance = 6.0f;

	// 突進の予備動作時間
	static constexpr int kChargeReadyDuration = 30;

	// 突進の予備動作中の点滅間隔
	static constexpr int kChargeFlashInterval = 5;

	// 突進時間
	static constexpr int kChargeDuration = 30;

	// 突進後の硬直時間
	static constexpr int kRecoveryDuration = 60;

	// 現在の行動状態
	ShieldEnemyBehavior behavior_ = ShieldEnemyBehavior::kChase;

	// 行動状態の経過時間
	int behaviorTimer_ = 0;

	// 突進方向
	KamataEngine::Vector3 chargeDirection_ = {0.0f, 0.0f, 1.0f};
};