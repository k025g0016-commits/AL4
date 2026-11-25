#pragma once
#include "KamataEngine.h"
#include <array>

// 敵撃破時のパーティクル
class DeathParticles
{
public:
	// 初期化
	void Initialize(KamataEngine::Model* model, const KamataEngine::Vector3& position);

	// 更新
	void Update();

	// 描画
	void Draw(const KamataEngine::Camera& camera);

	// 演出が終了したか
	bool IsFinished() const { return isFinished_; }

private:
	// パーティクル数
	static constexpr int kParticleCount = 8;

	// 演出時間
	static constexpr int kDuration = 20;

	// 移動速度
	static constexpr float kSpeed = 0.15f;

	// パーティクルの初期サイズ
	static constexpr float kStartScale = 1.0f;

	// モデル（GameSceneが所有）
	KamataEngine::Model* model_ = nullptr;

	// パーティクルのワールド変換
	std::array<KamataEngine::WorldTransform, kParticleCount> worldTransforms_;

	// 移動方向
	std::array<KamataEngine::Vector3, kParticleCount> directions_;

	// 経過フレーム数
	int timer_ = 0;

	// 終了フラグ
	bool isFinished_ = false;
};