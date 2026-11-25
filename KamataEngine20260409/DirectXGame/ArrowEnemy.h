#pragma once
#include "KamataEngine.h"

// 遠距離型の敵
class ArrowEnemy
{
public:
	// 初期化
	void Initialize(KamataEngine::Model* model, KamataEngine::Model* bowModel, const KamataEngine::Vector3& position);

	// 更新
	void Update(const KamataEngine::Vector3& playerPosition);

	// 矢を発射するタイミングか
	bool CanShoot() const { return !isDead_ && attackTimer_ >= kAttackInterval; }

	// 攻撃タイマーをリセット
	void ResetAttackTimer() { attackTimer_ = 0; }

	// 矢の発射位置を取得
	const KamataEngine::Vector3& GetShootPosition() const { return bowWorldTransform_.translation_; }

	// 描画
	void Draw(const KamataEngine::Camera& camera);

	// 敵の現在位置を取得
	const KamataEngine::Vector3& GetPosition() const { return worldTransform_.translation_; }

	// 敵の当たり判定半径を取得
	float GetRadius() const { return 0.8f; }

	// 敵を倒す
	void SetDead() { isDead_ = true; }

	// 敵が倒されたか
	bool IsDead() const { return isDead_; }

private:
	// 敵のモデル
	KamataEngine::Model* model_ = nullptr;

	// ワールド変換
	KamataEngine::WorldTransform worldTransform_;

	// 弓のモデル
	KamataEngine::Model* bowModel_ = nullptr;

	// 弓のワールド変換
	KamataEngine::WorldTransform bowWorldTransform_;

	// 弓の位置調整
	KamataEngine::Vector3 bowOffset_ = {0.0f, 0.0f, 0.5f};

	// 弓のワールド行列を更新
	void UpdateBowTransform();

	// 移動速度
	static constexpr float kMoveSpeed = 0.06f;

	// プレイヤーに近づき始める距離
	static constexpr float kApproachDistance = 9.0f;

	// プレイヤーから離れ始める距離
	static constexpr float kRetreatDistance = 6.0f;

	// 攻撃間隔（60FPSで約2秒）
	static constexpr int kAttackInterval = 120;

	// 攻撃タイマー
	int attackTimer_ = 0;

	// 敵の消滅フラグ
	bool isDead_ = false;
};