#include "Player.h"

using namespace KamataEngine;
using namespace KamataEngine::MathUtility;

void Player::Initialize(Model* model)
{
	// 被弾SEを読み込む
	damageSEHandle_ = Audio::GetInstance()->LoadWave("SE/Damage.wav");

	// モデルを受け取る
	model_ = model;

	// ワールド変換の初期化
	worldTransform_.Initialize();

	// HPを初期化
	hp_ = kMaxHP;

	// 無敵時間を初期化
	invincibleTimer_ = 0;

	isSwordStepInvincible_ = false;

	// プレイヤーの初期位置
	worldTransform_.translation_ = {0.0f, 0.0f, 2.0f};

	// ワールド行列を更新
	Update();
}

void Player::Update() 
{
	// 無敵時間を更新
	if (invincibleTimer_ > 0)
	{
		--invincibleTimer_;
	}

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

void Player::Move(const Vector3& movement) 
{
	// プレイヤーの座標に移動量を加算
	worldTransform_.translation_ += movement;
}

void Player::SetRotationY(float rotationY) 
{
	// プレイヤーのY軸回転を設定
	worldTransform_.rotation_.y = rotationY;
}

void Player::OnDamage() 
{
	// HPが0、または無敵時間中ならダメージを受けない
	if (hp_ <= 0 || IsInvincible()) 
	{
		return;
	}

	// HPを1減らす
	--hp_;

	// 生存している場合のみ被弾SEを再生
	if (hp_ > 0)
	{
		Audio::GetInstance()->PlayWave(damageSEHandle_, false, 0.6f);
	}

	// ダメージ後の無敵時間を設定
	invincibleTimer_ = kInvincibleTime;
}

// HPを回復する
void Player::Heal() 
{
	// HPが0の場合は回復しない
	if (hp_ <= 0)
	{
		return;
	}

	// 最大HPに達していなければ回復する
	if (hp_ < kMaxHP)
	{
		++hp_;
	}
}

void Player::Reset() 
{
	// HPを最大値に戻す
	hp_ = kMaxHP;

	// 無敵時間をリセット
	invincibleTimer_ = 0;

	isSwordStepInvincible_ = false;

	// プレイヤーを初期位置に戻す
	worldTransform_.translation_ = {0.0f, 0.0f, 0.0f};

	// プレイヤーの向きを初期化
	worldTransform_.rotation_ = {0.0f, 0.0f, 0.0f};

	// ワールド行列を更新
	worldTransform_.matWorld_ = MakeScaleMatrix(worldTransform_.scale_) * MakeRotateXMatrix(worldTransform_.rotation_.x) * MakeRotateYMatrix(worldTransform_.rotation_.y) *
	                            MakeRotateZMatrix(worldTransform_.rotation_.z) * MakeTranslateMatrix(worldTransform_.translation_);

	worldTransform_.TransferMatrix();
}
