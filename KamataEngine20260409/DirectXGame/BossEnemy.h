#pragma once
#include "KamataEngine.h"

class BossEnemy
{
public:
	// 初期化
	void Initialize(KamataEngine::Model* model, KamataEngine::Model* crossbowModel, const KamataEngine::Vector3& position);

	// 更新
	void Update(const KamataEngine::Vector3& playerPosition);

	// 描画
	void Draw(const KamataEngine::Camera& camera);

	// 現在位置の取得
	const KamataEngine::Vector3& GetPosition() const { return worldTransform_.translation_; }

	// 当たり判定半径の取得
	float GetRadius() const { return kRadius; }

	// ダメージを受ける
	void OnDamage(int damage);

	// HPを増加させる
	void AddHP(int amount);

	// 今回の剣攻撃で被弾したか
	bool IsHitBySword() const { return isHitBySword_; }

	// 剣攻撃の被弾フラグを設定
	void SetHitBySword(bool isHit) { isHitBySword_ = isHit; }

	// 盾の往路で被弾したかを取得
	bool IsHitByShieldFlying() const { return isHitByShieldFlying_; }

	// 盾の往路の被弾状態を設定
	void SetHitByShieldFlying(bool isHit) { isHitByShieldFlying_ = isHit; }

	// 盾の復路で被弾したかを取得
	bool IsHitByShieldReturning() const { return isHitByShieldReturning_; }

	// 盾の復路の被弾状態を設定
	void SetHitByShieldReturning(bool isHit) { isHitByShieldReturning_ = isHit; }

	// 盾の被弾状態をリセット
	void ResetShieldHitFlags() 
	{
		isHitByShieldFlying_ = false;
		isHitByShieldReturning_ = false;
	}

	// 現在のHPを取得
	int GetHP() const { return hp_; }

	// 最大HPを取得
	int GetMaxHP() const { return maxHP_; }

	// 死亡判定
	bool IsDead() const { return isDead_; }

	// 射撃可能かどうか
	bool CanShoot() const { return !isDead_ && attackTimer_ >= kAttackInterval; }

	// 攻撃タイマーをリセット
	void ResetAttackTimer() { attackTimer_ = 0; }

	// 射撃位置を取得
	const KamataEngine::Vector3& GetShootPosition() const { return crossbowWorldTransform_.translation_; }

private:
	// ボス本体のモデル
	KamataEngine::Model* model_ = nullptr;

	// ボス本体のワールド変換
	KamataEngine::WorldTransform worldTransform_;

	// ボス本体の描画色
	KamataEngine::ObjectColor objectColor_;

	// 被弾時の点滅時間
	static constexpr int kDamageFlashDuration = 12;

	// 被弾時の点滅間隔
	static constexpr int kDamageFlashInterval = 3;

	// 被弾時の点滅タイマー
	int damageFlashTimer_ = 0;

	// クロスボウのモデル
	KamataEngine::Model* crossbowModel_ = nullptr;

	// クロスボウのワールド変換
	KamataEngine::WorldTransform crossbowWorldTransform_;

	// クロスボウの装備位置
	KamataEngine::Vector3 crossbowOffset_ = {1.5f, 0.0f, 0.0f};

	// 移動速度
	static constexpr float kMoveSpeed = 0.04f;

	// 当たり判定半径
	static constexpr float kRadius = 1.5f;

	// 初期HP
	static constexpr int kInitialHP = 10;

	// 現在の最大HP
	int maxHP_ = kInitialHP;

	// 現在のHP
	int hp_ = kInitialHP;

	// 攻撃間隔（3秒）
	static constexpr int kAttackInterval = 180;

	// 攻撃タイマー
	int attackTimer_ = 0;

	// 死亡フラグ
	bool isDead_ = false;

	// 今回の剣攻撃で被弾したか
	bool isHitBySword_ = false;

	// 盾の往路で被弾したか
	bool isHitByShieldFlying_ = false;

	// 盾の復路で被弾したか
	bool isHitByShieldReturning_ = false;

	// 本体のワールド行列を更新
	void UpdateWorldTransform();

	// クロスボウのワールド行列を更新
	void UpdateCrossbowTransform();
};