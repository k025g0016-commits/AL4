#pragma once
#include "KamataEngine.h"

// タイトルシーン
class TitleScene 
{
public:
	// 初期化
	void Initialize();

	// 更新
	void Update();

	// 描画
	void Draw();

	// 終了処理
	~TitleScene();

	// ハイスコアを再読み込みして表示を更新
	void RefreshHighScore();

private:
	// タイトル画面専用のカメラ
	KamataEngine::Camera camera_;

	// タイトル画面の背景モデル
	KamataEngine::Model* titleBackgroundModel_ = nullptr;

	// タイトル画面の背景のワールド変換
	KamataEngine::WorldTransform titleBackgroundWorldTransform_;

	// プレイヤーのモデル
	KamataEngine::Model* playerModel_ = nullptr;

	// プレイヤーのワールド変換
	KamataEngine::WorldTransform playerWorldTransform_;

	// 武器の種類数
	static constexpr int kWeaponCount = 3;

	// 武器モデル
	KamataEngine::Model* weaponModels_[kWeaponCount] = {};

	// 武器のワールド変換
	KamataEngine::WorldTransform weaponWorldTransforms_[kWeaponCount];

	// 武器の公転範囲
	static constexpr float kOrbitRadiusX = 6.0f;
	static constexpr float kOrbitRadiusZ = 2.5f;

	// 武器の公転速度（6秒で1周）
	static constexpr float kOrbitSpeed = 6.2831853f / 360.0f;

	// 武器の現在の公転角度
	float orbitAngle_ = 0.0f;

	// 武器の公転位置を更新
	void UpdateWeaponOrbit();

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

	// ハイスコア
	int highScore_ = 0;

	// HIGH SCOREの文字モデル
	KamataEngine::Model* highScoreWordModel_ = nullptr;

	// HIGH SCOREの文字のワールド変換
	KamataEngine::WorldTransform highScoreWordWorldTransform_;

	// 数字モデル
	KamataEngine::Model* numberModels_[10] = {};

	// ハイスコアの最大桁数
	static constexpr int kHighScoreDigits = 8;

	// ハイスコアの数字のワールド変換
	KamataEngine::WorldTransform highScoreNumberWorldTransforms_[kHighScoreDigits];

	// 表示する数字
	int highScoreDigits_[kHighScoreDigits] = {};

	// 表示する桁数
	int highScoreDigitCount_ = 1;

	// ハイスコアの読み込み
	void LoadHighScore();

	// ハイスコアの表示位置を更新
	void UpdateHighScoreDisplay();
};