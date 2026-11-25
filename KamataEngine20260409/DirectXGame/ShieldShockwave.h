#pragma once
#include "KamataEngine.h"

class ShieldShockwave 
{
public:
	// 初期化
	void Initialize(KamataEngine::Model* model, const KamataEngine::Vector3& position, float radius);

	// 更新
	void Update();

	// 描画
	void Draw(const KamataEngine::Camera& camera);

	// 消滅判定
	bool IsDead() const { return isDead_; }

private:
	// モデル
	KamataEngine::Model* model_ = nullptr;

	// ワールド変換
	KamataEngine::WorldTransform worldTransform_;

	// エフェクトの表示時間
	static constexpr int kDuration = 20;

	// 初期半径
	static constexpr float kStartRadius = 0.5f;

	// 最終半径
	float endRadius_ = 4.0f;

	// 経過時間
	int timer_ = 0;

	// 消滅フラグ
	bool isDead_ = false;

	// ワールド行列の更新
	void UpdateWorldTransform();
};