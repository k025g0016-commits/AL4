#pragma once
#include "KamataEngine.h"

// 敵が発射する矢
class EnemyArrow 
{
public:
	// 初期化
	void Initialize(KamataEngine::Model* model, const KamataEngine::Vector3& position, const KamataEngine::Vector3& direction);

	// 更新
	void Update();

	// 描画
	void Draw(const KamataEngine::Camera& camera);

	// 矢が消滅したか
	bool IsDead() const { return isDead_; }

	// 矢の現在位置を取得
	const KamataEngine::Vector3& GetPosition() const { return worldTransform_.translation_; }

	// 矢の当たり判定半径を取得
	float GetRadius() const { return 0.3f; }

	// 矢を消滅させる
	void SetDead() { isDead_ = true; }

private:
	// 矢のモデル
	KamataEngine::Model* model_ = nullptr;

	// ワールド変換
	KamataEngine::WorldTransform worldTransform_;

	// 矢の移動方向
	KamataEngine::Vector3 direction_ = {0.0f, 0.0f, 1.0f};

	// 矢の移動速度
	static constexpr float kSpeed = 0.2f;

	// 矢の生存時間（60FPSで3秒）
	static constexpr int kLifeTime = 180;

	// 経過フレーム数
	int lifeTimer_ = 0;

	// 消滅フラグ
	bool isDead_ = false;
};