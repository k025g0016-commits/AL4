#pragma once
#include "KamataEngine.h"

class Enemy 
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
	float GetRadius() const { return 0.8f; }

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

	// 敵の描画色
	KamataEngine::ObjectColor objectColor_;

	// 被弾時の点滅時間
	static constexpr int kDamageFlashDuration = 12;

	// 被弾時の点滅間隔
	static constexpr int kDamageFlashInterval = 3;

	// 被弾時の点滅タイマー
	int damageFlashTimer_ = 0;

	// 移動速度
	static constexpr float kMoveSpeed = 0.08f;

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

	// 敵の消滅フラグ
	bool isDead_ = false;

};
