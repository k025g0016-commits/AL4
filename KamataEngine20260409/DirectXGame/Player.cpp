#include "Player.h"

using namespace KamataEngine;
using namespace KamataEngine::MathUtility;

void Player::Initialize(Model* model)
{
	// モデルを受け取る
	model_ = model;

	// ワールド変換の初期化
	worldTransform_.Initialize();

	// プレイヤーの初期位置
	worldTransform_.translation_ = {0.0f, 0.0f, 2.0f};

	// ワールド行列を更新
	Update();
}

void Player::Update() 
{
	// キーボード入力を取得
	Input* input = Input::GetInstance();

	// 移動方向
	Vector3 move = {0.0f, 0.0f, 0.0f};

	// WASDキーによる移動
	if (input->PushKey(DIK_W)) 
	{
		move.z += 1.0f;
	}
	if (input->PushKey(DIK_S))
	{
		move.z -= 1.0f;
	}
	if (input->PushKey(DIK_A))
	{
		move.x -= 1.0f;
	}
	if (input->PushKey(DIK_D)) 
	{
		move.x += 1.0f;
	}

	// 斜め移動が速くならないように正規化
	if (Length(move) > 0.0f)
	{
		// 正規化したベクトルを代入
		move = Normalize(move);

		// プレイヤーの座標を更新
		worldTransform_.translation_ += move * kMoveSpeed;
	}

	// ワールド行列の計算
	worldTransform_.matWorld_ = MakeScaleMatrix(worldTransform_.scale_) * MakeRotateXMatrix(worldTransform_.rotation_.x) * MakeRotateYMatrix(worldTransform_.rotation_.y) *
	                            MakeRotateZMatrix(worldTransform_.rotation_.z) * MakeTranslateMatrix(worldTransform_.translation_);

	// GPUへ転送
	worldTransform_.TransferMatrix();
}

void Player::Draw(const Camera& camera)
{
	// プレイヤーの描画
	if (model_)
	{
		model_->Draw(worldTransform_, camera);
	}
}

void Player::SetRotationY(float rotationY) 
{
	// プレイヤーのY軸回転を設定
	worldTransform_.rotation_.y = rotationY;
}