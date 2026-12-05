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

	// 指定された移動量だけプレイヤーを移動させる
	void Move(const KamataEngine::Vector3& movement);

	// プレイヤーの向きを設定
	void SetRotationY(float rotationY);

	// プレイヤーのY軸回転角度を取得
	float GetRotationY() const { return worldTransform_.rotation_.y; }

	// プレイヤーの当たり判定半径を取得
	float GetRadius() const { return 0.5f; }

	// ダメージを受ける
	void OnDamage();

	// 剣の前進による無敵状態を設定
	void SetSwordStepInvincible(bool isInvincible) { isSwordStepInvincible_ = isInvincible; }

	// HPを1回復する（追加）
	void Heal();

	// 現在のHPを取得
	int GetHP() const { return hp_; }

	// 無敵状態かどうか
	bool IsInvincible() const { return invincibleTimer_ > 0 || isSwordStepInvincible_; }

	// プレイヤーの状態を初期化する
	void Reset();

private:

	// 被弾SEのハンドル
	uint32_t damageSEHandle_ = 0;

	// プレイヤーのモデル（GameScene側で管理）
	KamataEngine::Model* model_ = nullptr;

	// ワールド変換
	KamataEngine::WorldTransform worldTransform_;

	// プレイヤーの移動速度
	static constexpr float kMoveSpeed = 0.2f;

	// 最大HP
	static constexpr int kMaxHP = 5;

	// 現在のHP
	int hp_ = kMaxHP;

	// ダメージ後の無敵時間（60FPS想定で約1秒）
	static constexpr int kInvincibleTime = 60;

	// 無敵時間の残りフレーム数
	int invincibleTimer_ = 0;

	// 剣の前進による無敵フラグ
	bool isSwordStepInvincible_ = false;

};