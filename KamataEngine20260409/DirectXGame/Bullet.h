#pragma once
#include "KamataEngine.h"

class Bullet 
{
public:
	// 初期化
	void Initialize(KamataEngine::Model* model, const KamataEngine::Vector3& position, const KamataEngine::Vector3& direction);

	// 更新
	void Update();

	// 描画
	void Draw(const KamataEngine::Camera& camera);

	// 消滅したか
	bool IsDead() const { return isDead_; }

private:
	// モデル
	KamataEngine::Model* model_ = nullptr;

	// ワールド変換
	KamataEngine::WorldTransform worldTransform_;

	// 移動方向
	KamataEngine::Vector3 direction_ = {0.0f, 0.0f, 1.0f};

	// 弾の移動速度
	static constexpr float kSpeed = 0.4f;

	// 弾の生存時間（60FPS想定）
	static constexpr int kLifeTime = 120;

	// 経過フレーム数
	int lifeTimer_ = 0;

	// 消滅フラグ
	bool isDead_ = false;
};
