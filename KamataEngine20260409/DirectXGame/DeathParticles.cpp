#include "DeathParticles.h"
#include <cmath>
#include <numbers>

using namespace KamataEngine;
using namespace KamataEngine::MathUtility;

void DeathParticles::Initialize(Model* model, const Vector3& position)
{
	model_ = model;
	timer_ = 0;
	isFinished_ = false;

	// 8方向にパーティクルを配置
	for (int i = 0; i < kParticleCount; ++i)
	{
		worldTransforms_[i].Initialize();

		// 放射状に飛び散る角度
		const float angle = 2.0f * std::numbers::pi_v<float> * static_cast<float>(i) / static_cast<float>(kParticleCount);

		// 移動方向
		directions_[i] = {std::cos(angle), 0.0f, std::sin(angle)};

		// 初期位置
		worldTransforms_[i].translation_ = position;

		// パーティクルをカメラ側に向けるための仮回転
		worldTransforms_[i].rotation_ = {-std::numbers::pi_v<float> / 2.0f, 0.0f, 0.0f};

		// 初期サイズ
		worldTransforms_[i].scale_ = {kStartScale, kStartScale, kStartScale};

		worldTransforms_[i].matWorld_ = MakeScaleMatrix(worldTransforms_[i].scale_) * MakeRotateXMatrix(worldTransforms_[i].rotation_.x) * MakeRotateYMatrix(worldTransforms_[i].rotation_.y) *
		                                MakeRotateZMatrix(worldTransforms_[i].rotation_.z) * MakeTranslateMatrix(worldTransforms_[i].translation_);

		worldTransforms_[i].TransferMatrix();
	}
}

void DeathParticles::Update() 
{
	if (isFinished_)
	{
		return;
	}

	++timer_;

	// 演出の進行度
	const float t = static_cast<float>(timer_) / static_cast<float>(kDuration);

	// サイズを徐々に小さくする
	const float scale = kStartScale * (1.0f - t);

	for (int i = 0; i < kParticleCount; ++i) 
	{
		// 放射状に移動
		worldTransforms_[i].translation_ += directions_[i] * kSpeed;

		// 徐々に縮小
		worldTransforms_[i].scale_ = {scale, scale, scale};

		worldTransforms_[i].matWorld_ = MakeScaleMatrix(worldTransforms_[i].scale_) * MakeRotateXMatrix(worldTransforms_[i].rotation_.x) * MakeRotateYMatrix(worldTransforms_[i].rotation_.y) *
		                                MakeRotateZMatrix(worldTransforms_[i].rotation_.z) * MakeTranslateMatrix(worldTransforms_[i].translation_);

		worldTransforms_[i].TransferMatrix();
	}

	// 演出終了
	if (timer_ >= kDuration)
	{
		isFinished_ = true;
	}
}

void DeathParticles::Draw(const Camera& camera)
{
	if (isFinished_ || model_ == nullptr)
	{
		return;
	}

	for (int i = 0; i < kParticleCount; ++i)
	{
		model_->Draw(worldTransforms_[i], camera);
	}
}