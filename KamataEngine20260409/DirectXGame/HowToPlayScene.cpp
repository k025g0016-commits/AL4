#include "HowToPlayScene.h"

using namespace KamataEngine;
using namespace KamataEngine::MathUtility;

void HowToPlayScene::Initialize()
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

	// 操作説明画面の背景モデルを読み込む
	backgroundModel_ = Model::CreateFromOBJ("HowToPlayBackground", true);

	// 背景のワールド変換を初期化
	backgroundWorldTransform_.Initialize();

	// 背景の大きさ
	backgroundWorldTransform_.scale_ = {1.38f, 1.38f, 1.38f};

	// 背景の向き
	backgroundWorldTransform_.rotation_ = {4.7123890f, 3.1415927f, 0.0f};

	// 背景の位置
	backgroundWorldTransform_.translation_ = {0.0f, 0.0f, 0.0f};

	// 背景のワールド行列を計算
	backgroundWorldTransform_.matWorld_ = MakeScaleMatrix(backgroundWorldTransform_.scale_) * MakeRotateXMatrix(backgroundWorldTransform_.rotation_.x) *
	                                      MakeRotateYMatrix(backgroundWorldTransform_.rotation_.y) * MakeRotateZMatrix(backgroundWorldTransform_.rotation_.z) *
	                                      MakeTranslateMatrix(backgroundWorldTransform_.translation_);

	// GPUへ転送
	backgroundWorldTransform_.TransferMatrix();

	// ゲーム開始の操作案内モデルを読み込む
	startWordModel_ = Model::CreateFromOBJ("TitlePressSPACE_Rotation_Survivor", true);

	// ワールド変換を初期化
	startWordWorldTransform_.Initialize();

	// 操作案内の大きさ
	startWordWorldTransform_.scale_ = {1.2f, 1.2f, 1.2f};

	// 操作案内の向き
	startWordWorldTransform_.rotation_ = {4.7123890f, 3.1415927f, 0.0f};

	// 操作案内の位置
	startWordWorldTransform_.translation_ = {-8.5f, 5.0f, -7.0f};

	// ワールド行列を計算
	startWordWorldTransform_.matWorld_ = MakeScaleMatrix(startWordWorldTransform_.scale_) * MakeRotateXMatrix(startWordWorldTransform_.rotation_.x) *
	                                     MakeRotateYMatrix(startWordWorldTransform_.rotation_.y) * MakeRotateZMatrix(startWordWorldTransform_.rotation_.z) *
	                                     MakeTranslateMatrix(startWordWorldTransform_.translation_);

	// GPUへ転送
	startWordWorldTransform_.TransferMatrix();

	// 操作案内の点滅タイマーを初期化
	startWordBlinkTimer_ = 0;
}

void HowToPlayScene::Update()
{
	// 操作案内の点滅タイマーを進める
	++startWordBlinkTimer_;

	// 点滅周期に達したらタイマーを戻す
	if (startWordBlinkTimer_ >= kStartWordBlinkInterval)
	{
		startWordBlinkTimer_ = 0;
	}
}

void HowToPlayScene::Draw()
{
	// 3Dモデルの描画開始
	Model::PreDraw();

	// 操作説明画面の背景を描画
	backgroundModel_->Draw(backgroundWorldTransform_, camera_);

	// 表示時間中のみゲーム開始の操作案内を描画
	if (startWordBlinkTimer_ < kStartWordVisibleTime)
	{
		startWordModel_->Draw(startWordWorldTransform_, camera_);
	}

	// 3Dモデルの描画終了
	Model::PostDraw();
}

HowToPlayScene::~HowToPlayScene() 
{
	// 操作説明画面の背景モデルを解放
	delete backgroundModel_;
	backgroundModel_ = nullptr;

	// ゲーム開始の操作案内モデルを解放
	delete startWordModel_;
	startWordModel_ = nullptr;

}