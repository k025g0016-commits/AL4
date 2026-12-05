#include "TitleScene.h"
#include <cmath>
#include <fstream>
#include <string>
#include <algorithm>

using namespace KamataEngine;
using namespace KamataEngine::MathUtility;

void TitleScene::Initialize()
{
	// カメラの初期化
	camera_.Initialize();

	// カメラを真上に配置
	camera_.translation_ = {0.0f, 30.0f, 0.0f};

	// カメラを真下に向ける
	camera_.rotation_ = {1.5707963f, 0.0f, 0.0f};

	// カメラ行列を計算
	Matrix4x4 cameraWorld = MakeRotateXMatrix(camera_.rotation_.x) * MakeRotateYMatrix(camera_.rotation_.y) * MakeRotateZMatrix(camera_.rotation_.z) * MakeTranslateMatrix(camera_.translation_);

	// ビュー行列を計算
	camera_.matView = Inverse(cameraWorld);

	// カメラ行列をGPUへ転送
	camera_.TransferMatrix();

	// タイトル画面の背景モデルを読み込む
	titleBackgroundModel_ = Model::CreateFromOBJ("Rotation_Survivor_TitleBackground", true);

	// 背景のワールド変換を初期化
	titleBackgroundWorldTransform_.Initialize();

	// 背景の大きさ
	titleBackgroundWorldTransform_.scale_ = {1.38f, 1.38f, 1.38f};

	// 背景の向き
	titleBackgroundWorldTransform_.rotation_ = {4.7123890f, 3.1415927f, 0.0f};

	// 背景の位置
	titleBackgroundWorldTransform_.translation_ = {0.0f, 0.0f, 0.0f};

	// 背景のワールド行列を計算
	titleBackgroundWorldTransform_.matWorld_ = MakeScaleMatrix(titleBackgroundWorldTransform_.scale_) * MakeRotateXMatrix(titleBackgroundWorldTransform_.rotation_.x) *
	                                           MakeRotateYMatrix(titleBackgroundWorldTransform_.rotation_.y) * MakeRotateZMatrix(titleBackgroundWorldTransform_.rotation_.z) *
	                                           MakeTranslateMatrix(titleBackgroundWorldTransform_.translation_);

	// GPUへ転送
	titleBackgroundWorldTransform_.TransferMatrix();

	// プレイヤーモデルを読み込む
	playerModel_ = Model::CreateFromOBJ("player", true);

	// プレイヤーのワールド変換を初期化
	playerWorldTransform_.Initialize();

	// プレイヤーの大きさ
	playerWorldTransform_.scale_ = {4.5f, 4.5f, 4.5f};

	// プレイヤーの向き
	playerWorldTransform_.rotation_ = {-1.5707963f, 3.1415927f, 0.0f};

	// プレイヤーの位置
	playerWorldTransform_.translation_ = {0.0f, 5.0f, -2.0f};

	// プレイヤーのワールド行列を計算
	playerWorldTransform_.matWorld_ = MakeScaleMatrix(playerWorldTransform_.scale_) * MakeRotateXMatrix(playerWorldTransform_.rotation_.x) * MakeRotateYMatrix(playerWorldTransform_.rotation_.y) *
	                                  MakeRotateZMatrix(playerWorldTransform_.rotation_.z) * MakeTranslateMatrix(playerWorldTransform_.translation_);

	// GPUへ転送
	playerWorldTransform_.TransferMatrix();

	// 武器モデルを読み込む
	weaponModels_[0] = Model::CreateFromOBJ("Crossbow", true);
	weaponModels_[1] = Model::CreateFromOBJ("Sword", true);
	weaponModels_[2] = Model::CreateFromOBJ("Shild", true);

	// 武器の公転角度を初期化
	orbitAngle_ = 0.0f;

	// 武器のワールド変換を初期化
	for (int i = 0; i < kWeaponCount; ++i)
	{
		WorldTransform& transform = weaponWorldTransforms_[i];

		transform.Initialize();

		// 武器の大きさ
		transform.scale_ = {2.0f, 2.0f, 2.0f};

		// 武器ごとに向きを設定
		switch (i)
		{
		case 0:
			// クロスボウ
			transform.rotation_ = {0.0f, 0.0f, 0.0f};
			break;

		case 1:
			// 剣
			transform.rotation_ = {0.0f, 0.0f, 1.5707963f};
			break;

		case 2:
			// 盾
			transform.rotation_ = {-1.5707963f, 3.1415927f, 0.0f};
			break;
		}
	}

	// 武器の初期位置を設定
	UpdateWeaponOrbit();

	// ゲーム開始の操作案内モデルを読み込む
	startWordModel_ = Model::CreateFromOBJ("TitlePressSPACE_Rotation_Survivor", true);

	// ワールド変換を初期化
	startWordWorldTransform_.Initialize();

	// 操作案内の大きさ
	startWordWorldTransform_.scale_ = {1.0f, 1.0f, 1.0f};

	// 操作案内の向き
	startWordWorldTransform_.rotation_ = {4.7123890f, 3.1415927f, 0.0f};

	// 操作案内の位置
	startWordWorldTransform_.translation_ = {0.0f, 5.0f, -7.5f};

	// ワールド行列を計算
	startWordWorldTransform_.matWorld_ = MakeScaleMatrix(startWordWorldTransform_.scale_) * MakeRotateXMatrix(startWordWorldTransform_.rotation_.x) *
	                                     MakeRotateYMatrix(startWordWorldTransform_.rotation_.y) * MakeRotateZMatrix(startWordWorldTransform_.rotation_.z) *
	                                     MakeTranslateMatrix(startWordWorldTransform_.translation_);

	// GPUへ転送
	startWordWorldTransform_.TransferMatrix();

	// 操作案内の点滅タイマーを初期化
	startWordBlinkTimer_ = 0;

	// ハイスコアを読み込む
	LoadHighScore();

	// HIGH SCOREの文字モデルを読み込む
	highScoreWordModel_ = Model::CreateFromOBJ("HIGH_SCORE_Word", true);

	// HIGH SCOREの文字のワールド変換を初期化
	highScoreWordWorldTransform_.Initialize();

	// 数字モデルを読み込む
	for (int i = 0; i < 10; ++i) 
	{
		const std::string modelName = std::to_string(i) + "Number";

		numberModels_[i] = Model::CreateFromOBJ(modelName, true);
	}

	// ハイスコアの数字のワールド変換を初期化
	for (int i = 0; i < kHighScoreDigits; ++i) 
	{
		highScoreNumberWorldTransforms_[i].Initialize();
	}

	// ハイスコアの表示位置を更新
	UpdateHighScoreDisplay();

}

void TitleScene::Update()
{
	// 公転角度を進める
	orbitAngle_ += kOrbitSpeed;

	// 1周したら角度を戻す
	if (orbitAngle_ >= 6.2831853f)
	{
		orbitAngle_ -= 6.2831853f;
	}

	// 武器の公転位置を更新
	UpdateWeaponOrbit();

	// 操作案内の点滅タイマーを進める
	++startWordBlinkTimer_;

	// 点滅周期に達したらタイマーを戻す
	if (startWordBlinkTimer_ >= kStartWordBlinkInterval) 
	{
		startWordBlinkTimer_ = 0;
	}
}

void TitleScene::Draw() 
{
	// 3Dモデルの描画開始
	Model::PreDraw();

	// タイトル画面の背景を描画
	titleBackgroundModel_->Draw(titleBackgroundWorldTransform_, camera_);

	// プレイヤーを描画
	playerModel_->Draw(playerWorldTransform_, camera_);

	// 武器を描画
	for (int i = 0; i < kWeaponCount; ++i)
	{
		weaponModels_[i]->Draw(weaponWorldTransforms_[i], camera_);
	}

	// 表示時間中のみゲーム開始の操作案内を描画
	if (startWordBlinkTimer_ < kStartWordVisibleTime)
	{
		startWordModel_->Draw(startWordWorldTransform_, camera_);
	}

	// HIGH SCOREの文字を描画
	highScoreWordModel_->Draw(highScoreWordWorldTransform_, camera_);

	// ハイスコアの数字を描画
	for (int i = 0; i < highScoreDigitCount_; ++i)
	{
		numberModels_[highScoreDigits_[i]]->Draw(highScoreNumberWorldTransforms_[i], camera_);
	}

	// 3Dモデルの描画終了
	Model::PostDraw();
}

TitleScene::~TitleScene()
{
	// タイトル画面の背景モデルを解放
	delete titleBackgroundModel_;
	titleBackgroundModel_ = nullptr;

	// プレイヤーモデルを解放
	delete playerModel_;
	playerModel_ = nullptr;

	// 武器モデルを解放
	for (int i = 0; i < kWeaponCount; ++i)
	{
		delete weaponModels_[i];
		weaponModels_[i] = nullptr;
	}

	// ゲーム開始の操作案内モデルを解放
	delete startWordModel_;
	startWordModel_ = nullptr;

	// HIGH SCOREの文字モデルを解放
	delete highScoreWordModel_;
	highScoreWordModel_ = nullptr;

	// 数字モデルを解放
	for (int i = 0; i < 10; ++i)
	{
		delete numberModels_[i];
		numberModels_[i] = nullptr;
	}
}

// 武器の公転位置を更新
void TitleScene::UpdateWeaponOrbit() 
{
	// 武器の配置間隔（120度）
	const float angleInterval = 6.2831853f / kWeaponCount;

	for (int i = 0; i < kWeaponCount; ++i)
	{
		WorldTransform& transform = weaponWorldTransforms_[i];

		// 武器ごとの公転角度
		const float angle = orbitAngle_ + static_cast<float>(i) * angleInterval;

		// プレイヤーの周囲を公転
		transform.translation_ =
		{
		    playerWorldTransform_.translation_.x + std::sin(angle) * kOrbitRadiusX,

		    playerWorldTransform_.translation_.y,

		    playerWorldTransform_.translation_.z + std::cos(angle) * kOrbitRadiusZ};

		// クロスボウのモデル中心を補正
		if (i == 0)
		{
			transform.translation_.x += 2.0f;
			transform.translation_.z -= 1.0f;
		}

		// ワールド行列を計算
		transform.matWorld_ = MakeScaleMatrix(transform.scale_) * MakeRotateXMatrix(transform.rotation_.x) * MakeRotateYMatrix(transform.rotation_.y) * MakeRotateZMatrix(transform.rotation_.z) *
		                      MakeTranslateMatrix(transform.translation_);

		// GPUへ転送
		transform.TransferMatrix();
	}
}

// ハイスコアの読み込み
void TitleScene::LoadHighScore()
{
	highScore_ = 0;

	// ハイスコアファイルを開く
	std::ifstream file("HighScore.txt");

	if (!file.is_open()) 
	{
		return;
	}

	int loadedHighScore = 0;

	// ハイスコアを読み込む
	if (file >> loadedHighScore) 
	{
		if (loadedHighScore >= 0)
		{
			highScore_ = loadedHighScore;
		}
	}
}

// ハイスコアの表示位置を更新
void TitleScene::UpdateHighScoreDisplay() 
{
	// HIGH SCOREの文字の大きさ
	highScoreWordWorldTransform_.scale_ = {0.65f, 0.65f, 0.65f};

	// HIGH SCOREの文字の向き
	highScoreWordWorldTransform_.rotation_ = {4.7123890f, 3.1415927f, 0.0f};

	// HIGH SCOREの文字の位置
	highScoreWordWorldTransform_.translation_ = {-3.0f, 5.0f, -6.3f};

	// ワールド行列を計算
	highScoreWordWorldTransform_.matWorld_ = MakeScaleMatrix(highScoreWordWorldTransform_.scale_) * MakeRotateXMatrix(highScoreWordWorldTransform_.rotation_.x) *
	                                         MakeRotateYMatrix(highScoreWordWorldTransform_.rotation_.y) * MakeRotateZMatrix(highScoreWordWorldTransform_.rotation_.z) *
	                                         MakeTranslateMatrix(highScoreWordWorldTransform_.translation_);

	highScoreWordWorldTransform_.TransferMatrix();

	// 表示するハイスコアを最大8桁に制限
	const int displayHighScore = std::clamp(highScore_, 0, 99999999);

	// ハイスコアを文字列に変換
	const std::string highScoreString = std::to_string(displayHighScore);

	// 表示する桁数
	highScoreDigitCount_ = static_cast<int>(highScoreString.size());

	// 数字の大きさと間隔
	const float numberScale = 0.55f;
	const float numberSpacing = 0.8f;

	for (int i = 0; i < highScoreDigitCount_; ++i)
	{
		// 文字を数字に変換
		highScoreDigits_[i] = highScoreString[i] - '0';

		WorldTransform& transform = highScoreNumberWorldTransforms_[i];

		// 数字の大きさ
		transform.scale_ = {numberScale, numberScale, numberScale};

		// 数字の向き
		transform.rotation_ = {4.7123890f, 3.1415927f, 0.0f};

		// 数字の表示位置を中央揃えにする
		const float offsetX = (static_cast<float>(i) - static_cast<float>(highScoreDigitCount_ - 1) * 0.5f) * numberSpacing;

		// 数字の位置
		transform.translation_ = {3.0f + offsetX, 5.0f, -6.3f};

		// ワールド行列を計算
		transform.matWorld_ = MakeScaleMatrix(transform.scale_) * MakeRotateXMatrix(transform.rotation_.x) * MakeRotateYMatrix(transform.rotation_.y) * MakeRotateZMatrix(transform.rotation_.z) *
		                      MakeTranslateMatrix(transform.translation_);

		transform.TransferMatrix();
	}
}

// ハイスコアを再読み込みして表示を更新
void TitleScene::RefreshHighScore() 
{
	// 保存されているハイスコアを読み込む
	LoadHighScore();

	// ハイスコアの表示を更新
	UpdateHighScoreDisplay();
}