#include "GameScene.h"
#include <cmath>

using namespace KamataEngine;
using namespace KamataEngine::MathUtility;

void GameScene::Initialize()
{
	// カメラの初期化
	camera_.Initialize();

	// カメラを真上に配置
	camera_.translation_ = {0.0f, 30.0f, 0.0f};

	// カメラを真下に向ける（逆方向の回転を検証）
	camera_.rotation_ = {1.5707963f, 0.0f, 0.0f};

	// カメラ行列を更新
	camera_.UpdateMatrix();

	// 仮フィールドのモデルを読み込む
	fieldModel_ = Model::CreateFromOBJ("block", true);

	// 仮フィールドのワールド変換を初期化
	fieldWorldTransform_.Initialize();

	// フィールドをXZ平面に広げる
	fieldWorldTransform_.scale_ = {20.0f, 0.5f, 20.0f};

	// フィールドを原点に配置
	fieldWorldTransform_.translation_ = {0.0f, -0.5f, 0.0f};

	// ワールド行列を計算
	fieldWorldTransform_.matWorld_ = MakeScaleMatrix(fieldWorldTransform_.scale_) * MakeRotateXMatrix(fieldWorldTransform_.rotation_.x) * MakeRotateYMatrix(fieldWorldTransform_.rotation_.y) *
	                                 MakeRotateZMatrix(fieldWorldTransform_.rotation_.z) * MakeTranslateMatrix(fieldWorldTransform_.translation_);

	// GPUへ転送
	fieldWorldTransform_.TransferMatrix();

	// プレイヤーモデルを読み込む
	playerModel_ = Model::CreateFromOBJ("player", true);

	// プレイヤーを生成・初期化
	player_ = new Player();
	player_->Initialize(playerModel_);
}

void GameScene::Update() 
{
	// マウスカーソルの位置を取得
	Input* input = Input::GetInstance();
	const Vector2& mousePosition = input->GetMousePosition();

	// 画面中央からマウスカーソルへの方向を計算
	const float centerX = 640.0f;
	const float centerY = 360.0f;

	float directionX = mousePosition.x - centerX;
	float directionZ = centerY - mousePosition.y;

	// マウスが画面中央にない場合だけ回転する
	if (directionX * directionX + directionZ * directionZ > 0.0001f)
	{
		// XZ平面上の方向からY軸回転角度を計算
		float rotationY = std::atan2(directionX, directionZ);

		// プレイヤーの向きを設定
		player_->SetRotationY(rotationY);
	}

	// プレイヤーの移動とワールド行列を更新
	player_->Update();

	// プレイヤーの現在位置を取得
	const Vector3& playerPosition = player_->GetPosition();

	// プレイヤーの真上にカメラを配置
	camera_.translation_ = {playerPosition.x, 30.0f, playerPosition.z};

	// カメラの回転角度を設定
	camera_.rotation_ = {1.5707963f, 0.0f, 0.0f};

	// カメラのワールド行列を作成
	Matrix4x4 cameraWorld = MakeRotateXMatrix(camera_.rotation_.x) * MakeRotateYMatrix(camera_.rotation_.y) * MakeRotateZMatrix(camera_.rotation_.z) * MakeTranslateMatrix(camera_.translation_);

	// ビュー行列を計算
	camera_.matView = Inverse(cameraWorld);

	// GPUに転送
	camera_.TransferMatrix();
}

void GameScene::Draw()
{
	// 3Dオブジェクトの描画開始
	Model::PreDraw();

	// フィールドの描画
	fieldModel_->Draw(fieldWorldTransform_, camera_);

	// プレイヤーの描画
	player_->Draw(camera_);

	// 3Dオブジェクトの描画終了
	Model::PostDraw();
}

GameScene::~GameScene() 
{
	// プレイヤーの解放
	delete player_;
	player_ = nullptr;

	// プレイヤーモデルの解放
	delete playerModel_;
	playerModel_ = nullptr;

	// フィールドモデルの解放
	delete fieldModel_;
	fieldModel_ = nullptr;
}