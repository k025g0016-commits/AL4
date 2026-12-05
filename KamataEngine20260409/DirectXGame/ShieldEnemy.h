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

	// 当たり判定半径
	static constexpr float kRadius = 0.8f;

	// 敵の消滅フラグ
	bool isDead_ = false;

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