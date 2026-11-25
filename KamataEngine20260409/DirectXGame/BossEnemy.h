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

	// 今回の剣攻撃で被弾したか
	bool IsHitBySword() const { return isHitBySword_; }

	// 剣攻撃の被弾フラグを設定
	void SetHitBySword(bool isHit) { isHitBySword_ = isHit; }

	// 現在のHPを取得
	int GetHP() const { return hp_; }

	// 最大HPを取得
	int GetMaxHP() const { return kMaxHP; }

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

	// 最大HP
	static constexpr int kMaxHP = 10;

	// 現在のHP
	int hp_ = kMaxHP;

	// 攻撃間隔（3秒）
	static constexpr int kAttackInterval = 180;

	// 攻撃タイマー
	int attackTimer_ = 0;

	// 死亡フラグ
	bool isDead_ = false;

	// 今回の剣攻撃で被弾したか
	bool isHitBySword_ = false;

	// 本体のワールド行列を更新
	void UpdateWorldTransform();

	// クロスボウのワールド行列を更新
	void UpdateCrossbowTransform();
};