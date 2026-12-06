#pragma once
#include "KamataEngine.h"

class MagicEnemy 
{
public:
	// 初期化
	void Initialize(KamataEngine::Model* model, KamataEngine::Model* magicLodModel, const KamataEngine::Vector3& position);

	// 更新
	void Update(const KamataEngine::Vector3& playerPosition);

	// 描画
	void Draw(const KamataEngine::Camera& camera);

	// 位置の取得
	const KamataEngine::Vector3& GetPosition() const { return worldTransform_.translation_; }

	// 当たり判定半径の取得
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

	// 撃破状態にする
	void SetDead() { isDead_ = true; }

	// 撃破状態の取得
	bool IsDead() const { return isDead_; }

	// 魔法弾を発射できるか
	bool CanShoot() const { return !isDead_ && attackTimer_ >= kAttackInterval; }

	// 斜め十字方向への攻撃か
	bool IsDiagonalAttack() const { return isDiagonalAttack_; }

	// 攻撃タイマーをリセットし、次の攻撃方向に切り替える
	void ResetAttackTimer()
	{
		attackTimer_ = 0;
		isDiagonalAttack_ = !isDiagonalAttack_;
	}

private:
	// 本体モデル
	KamataEngine::Model* model_ = nullptr;

	// 本体のワールド変換
	KamataEngine::WorldTransform worldTransform_;

	// 敵の描画色
	KamataEngine::ObjectColor objectColor_;

	// 被弾時の点滅時間
	static constexpr int kDamageFlashDuration = 12;

	// 被弾時の点滅間隔
	static constexpr int kDamageFlashInterval = 3;

	// 被弾時の点滅タイマー
	int damageFlashTimer_ = 0;

	// 杖のモデル
	KamataEngine::Model* magicLodModel_ = nullptr;

	// 杖のワールド変換
	KamataEngine::WorldTransform magicLodWorldTransform_;

	// 杖の装備位置
	KamataEngine::Vector3 magicLodOffset_ = {0.1f, 0.0f, 0.0f};

	// 当たり判定半径
	static constexpr float kRadius = 0.8f;

	// 撃破フラグ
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

	// 本体のワールド行列を更新
	void UpdateWorldTransform();

	// 杖のワールド行列を更新
	void UpdateMagicLodTransform();

	// 攻撃間隔（2秒）
	static constexpr int kAttackInterval = 120;

	// 攻撃タイマー
	int attackTimer_ = 0;

	// 斜め十字方向への攻撃フラグ
	bool isDiagonalAttack_ = false;

};