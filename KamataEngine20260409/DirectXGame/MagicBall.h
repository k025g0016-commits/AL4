#pragma once
#include "KamataEngine.h"

class MagicBall
{
public:
	// 初期化
	void Initialize(KamataEngine::Model* model, const KamataEngine::Vector3& position, const KamataEngine::Vector3& direction);

	// 更新
	void Update();

	// 描画
	void Draw(const KamataEngine::Camera& camera);

	// 位置の取得
	const KamataEngine::Vector3& GetPosition() const { return worldTransform_.translation_; }

	// 当たり判定半径の取得
	float GetRadius() const { return kRadius; }

	// 消滅状態にする
	void SetDead() { isDead_ = true; }

	// 消滅状態の取得
	bool IsDead() const { return isDead_; }

private:
	// 魔法弾のモデル
	KamataEngine::Model* model_ = nullptr;

	// ワールド変換
	KamataEngine::WorldTransform worldTransform_;

	// 移動方向
	KamataEngine::Vector3 direction_ = {0.0f, 0.0f, 1.0f};

	// 移動速度
	static constexpr float kMoveSpeed = 0.15f;

	// 当たり判定半径
	static constexpr float kRadius = 0.3f;

	// 寿命（5秒）
	static constexpr int kLifeTime = 300;

	// 経過時間
	int lifeTimer_ = 0;

	// 消滅フラグ
	bool isDead_ = false;

	// ワールド行列の更新
	void UpdateWorldTransform();
};