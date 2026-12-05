#pragma once
#include "KamataEngine.h"

// 操作説明シーン
class HowToPlayScene
{
public:
	// 初期化
	void Initialize();

	// 更新
	void Update();

	// 描画
	void Draw();

	// 終了処理
	~HowToPlayScene();

private:
	// 操作説明画面専用のカメラ
	KamataEngine::Camera camera_;

	// 操作説明画面の背景モデル
	KamataEngine::Model* backgroundModel_ = nullptr;

	// 背景のワールド変換
	KamataEngine::WorldTransform backgroundWorldTransform_;

	// ゲーム開始の操作案内モデル
	KamataEngine::Model* startWordModel_ = nullptr;

	// ゲーム開始の操作案内のワールド変換
	KamataEngine::WorldTransform startWordWorldTransform_;

	// 操作案内の表示時間
	static constexpr int kStartWordVisibleTime = 60;

	// 操作案内の非表示時間
	static constexpr int kStartWordInvisibleTime = 30;

	// 操作案内の点滅周期
	static constexpr int kStartWordBlinkInterval = kStartWordVisibleTime + kStartWordInvisibleTime;

	// 操作案内の点滅タイマー
	int startWordBlinkTimer_ = 0;
};