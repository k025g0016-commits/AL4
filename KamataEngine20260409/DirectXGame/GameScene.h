#pragma once
#include "KamataEngine.h"
#include "Player.h"

// ゲームシーン
class GameScene
{
public:
	// 初期化
	void Initialize();

	// 更新
	void Update();

	// 描画
	void Draw();

	// 終了処理
	~GameScene();

private:
	// 真上視点のカメラ
	KamataEngine::Camera camera_;

	// 仮フィールドのモデル
	KamataEngine::Model* fieldModel_ = nullptr;

	// 仮フィールドのワールド変換
	KamataEngine::WorldTransform fieldWorldTransform_;

	// プレイヤーのモデル
	KamataEngine::Model* playerModel_ = nullptr;

	// プレイヤー
	Player* player_ = nullptr;
};