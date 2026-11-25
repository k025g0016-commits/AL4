#pragma once
#include "KamataEngine.h"

// 回復アイテム
class HealItem {
public:
	// 初期化
	void Initialize(KamataEngine::Model* model, const KamataEngine::Vector3& position);

	// 更新
	void Update();

	// 描画
	void Draw(const KamataEngine::Camera& camera);

	// 現在位置を取得
	const KamataEngine::Vector3& GetPosition() const { return worldTransform_.translation_; }

	// 当たり判定半径を取得
	float GetRadius() const { return kRadius; }

	// 取得済みにする
	void SetDead() { isDead_ = true; }

	// 取得済みかどうか
	bool IsDead() const { return isDead_; }

private:
	// モデル
	KamataEngine::Model* model_ = nullptr;

	// ワールド変換
	KamataEngine::WorldTransform worldTransform_;

	// 出現時の基準位置
	KamataEngine::Vector3 basePosition_ = {};

	// 上下動の角度
	float floatAngle_ = 0.0f;

	// 上下動の速度
	static constexpr float kFloatSpeed = 0.05f;

	// 上下動の振幅
	static constexpr float kFloatAmplitude = 0.3f;

	// 当たり判定半径
	static constexpr float kRadius = 0.8f;

	// 取得済みかどうか
	bool isDead_ = false;

	// ワールド行列を更新
	void UpdateWorldTransform();
};