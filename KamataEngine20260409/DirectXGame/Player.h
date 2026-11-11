#pragma once
#include "KamataEngine.h"

// プレイヤー
class Player
{
public:
	// 初期化
	void Initialize(KamataEngine::Model* model);

	// 更新
	void Update();

	// 描画
	void Draw(const KamataEngine::Camera& camera);

	// プレイヤーのワールド座標を取得
	const KamataEngine::Vector3& GetPosition() const
	{ 
		return worldTransform_.translation_;
	}

	// プレイヤーの向きを設定
	void SetRotationY(float rotationY);

private:
	// プレイヤーのモデル（GameScene側で管理）
	KamataEngine::Model* model_ = nullptr;

	// ワールド変換
	KamataEngine::WorldTransform worldTransform_;

	// プレイヤーの移動速度
	static constexpr float kMoveSpeed = 0.2f;

};
