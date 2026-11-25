#include "GameScene.h"
#include <cmath>
#include <random>
#include <numbers>
#include <string>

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

	// クロスボウのモデルを読み込む
	crossbowModel_ = Model::CreateFromOBJ("Crossbow", true);

	// クロスボウのワールド変換を初期化
	crossbowWorldTransform_.Initialize();

	// クロスボウの大きさ
	crossbowWorldTransform_.scale_ = {1.0f, 1.0f, 1.0f};

	// クロスボウの姿勢を調整
	crossbowWorldTransform_.rotation_.x = 0.0f;
	crossbowWorldTransform_.rotation_.y = 0.0f;
	crossbowWorldTransform_.rotation_.z = 0.0f;

	// 剣のモデルを読み込む
	swordModel_ = Model::CreateFromOBJ("Sword", true);

	// 剣のワールド変換を初期化
	swordWorldTransform_.Initialize();

	// 剣の大きさ
	swordWorldTransform_.scale_ = {1.5f, 1.5f, 2.25f};

	// 剣の回転
	swordWorldTransform_.rotation_ = {0.0f, 0.0f, 0.0f};

	// 盾のモデルを読み込む
	shieldModel_ = Model::CreateFromOBJ("Shild", true);

	// 盾のワールド変換を初期化
	shieldWorldTransform_.Initialize();

	// 盾の大きさ
	shieldWorldTransform_.scale_ = {1.0f, 1.0f, 1.0f};

	// 盾の初期回転
	shieldWorldTransform_.rotation_ = {0.0f, 0.0f, 0.0f};

	// HPゲージのモデルを読み込む
	hpBarModel_ = Model::CreateFromOBJ("HP_Bar", true);

	// 数字モデル（0～9）を読み込む
	for (int i = 0; i < 10; ++i) 
	{
		// モデルのフォルダ名を生成
		std::string modelName = std::to_string(i) + "Number";

		// 数字モデルを読み込む
		numberModels_[i] = Model::CreateFromOBJ(modelName, true);
	}

	// KILLSの文字モデルを読み込む
	killsWordModel_ = Model::CreateFromOBJ("KILLSWord", true);

	// TIMEの文字モデルを読み込む
	timeWordModel_ = Model::CreateFromOBJ("TIMEWord", true);

	// SCOREの文字モデルを読み込む
	scoreWordModel_ = Model::CreateFromOBJ("SCOREWord", true);

	// コロンのモデルを読み込む
	colonModel_ = Model::CreateFromOBJ("Colon", true);

	// KILLSの文字モデルのワールド変換を初期化
	killsWordWorldTransform_.Initialize();

	// 撃破数の数字モデルのワールド変換を初期化
	for (int i = 0; i < kKillCountDigits; ++i)
	{
		// ワールド変換を初期化
		killNumberWorldTransforms_[i].Initialize();

		// 数字モデルの大きさ
		killNumberWorldTransforms_[i].scale_ = {1.0f, 1.0f, 1.0f};

		// 数字モデルの向き
		// KILLSWordと同じ回転角度を使用
		killNumberWorldTransforms_[i].rotation_ = {4.7123890f, 3.1415927f, 0.0f};
	}

	// TIMEの文字モデルのワールド変換を初期化
	timeWordWorldTransform_.Initialize();

	// TIMEの文字モデルの大きさ
	timeWordWorldTransform_.scale_ = {1.0f, 1.0f, 1.0f};

	// TIMEの文字モデルの向き
	timeWordWorldTransform_.rotation_ = {4.7123890f, 3.1415927f, 0.0f};

	// コロンのワールド変換を初期化
	colonWorldTransform_.Initialize();

	// コロンの大きさ
	colonWorldTransform_.scale_ = {1.0f, 1.0f, 1.0f};

	// コロンの向き
	colonWorldTransform_.rotation_ = {4.7123890f, 3.1415927f, 0.0f};

	// 生存時間の数字モデルのワールド変換を初期化
	for (int i = 0; i < kTimeDigits; ++i)
	{
		timeNumberWorldTransforms_[i].Initialize();

		// 数字モデルの大きさ
		timeNumberWorldTransforms_[i].scale_ = {1.0f, 1.0f, 1.0f};

		// 数字モデルの向き
		timeNumberWorldTransforms_[i].rotation_ = {4.7123890f, 3.1415927f, 0.0f};
	}

	// SCOREの文字モデルのワールド変換を初期化
	scoreWordWorldTransform_.Initialize();

	// SCOREの文字モデルの大きさ
	scoreWordWorldTransform_.scale_ = {1.0f, 1.0f, 1.0f};

	// SCOREの文字モデルの向き
	scoreWordWorldTransform_.rotation_ = {4.7123890f, 3.1415927f, 0.0f};

	// スコアの数字モデルのワールド変換を初期化
	for (int i = 0; i < kScoreDigits; ++i)
	{
		scoreNumberWorldTransforms_[i].Initialize();

		// 数字モデルの大きさ
		scoreNumberWorldTransforms_[i].scale_ = {0.75f, 0.75f, 0.75f};

		// 数字モデルの向き
		scoreNumberWorldTransforms_[i].rotation_ = {4.7123890f, 3.1415927f, 0.0f};
	}

	// KILLSの文字モデルの大きさ
	killsWordWorldTransform_.scale_ = {1.0f, 1.0f, 1.0f};

	// KILLSの文字モデルの向き
	// 画面上で90度回転させて横向きにする
	killsWordWorldTransform_.rotation_ = {4.7123890f, 3.1415927f , 0.0f};

	// HPゲージの外枠モデルを読み込む
	hpBarFrameModel_ = Model::CreateFromOBJ("HP_Bar_Frame", true);

	// HPゲージのワールド変換を初期化
	hpBarWorldTransform_.Initialize();

	// HPゲージの外枠のワールド変換を初期化
	hpBarFrameWorldTransform_.Initialize();

	// HPゲージの大きさ
	hpBarWorldTransform_.scale_ = {2.5f, 2.5f, 50.0f};

	// 外枠の大きさ
	hpBarFrameWorldTransform_.scale_ = {2.5f, 2.5f, 50.0f};

	// HPバーを画面上で90度回転
	hpBarWorldTransform_.rotation_ = {4.7123890f, 3.1415927f + 1.5707963f, 0.0f};

	// 外枠も同じ角度に回転
	hpBarFrameWorldTransform_.rotation_ = hpBarWorldTransform_.rotation_;

    // ゲームオーバー表示用モデルの読み込み
	gameOverModel_ = Model::CreateFromOBJ("GameOverWord", true);

	// ゲームオーバー表示用ワールドトランスフォームの初期化
	gameOverWorldTransform_.Initialize();

	// モデルの大きさ
	gameOverWorldTransform_.scale_ = {1.0f, 1.0f, 1.0f};

	// Lifeモデルと同じ回転角度を設定
	gameOverWorldTransform_.rotation_.x = 4.7123890f; // 270度
	gameOverWorldTransform_.rotation_.y = 3.1415927f; // 180度
	gameOverWorldTransform_.rotation_.z = 0.0f;       // 0度

	// リトライ案内表示用モデルの読み込み
	retryModel_ = Model::CreateFromOBJ("RetryWord", true);

	// リトライ案内表示用ワールドトランスフォームの初期化
	retryWorldTransform_.Initialize();

	// リトライ案内表示用モデルの大きさ
	retryWorldTransform_.scale_ = {0.59f, 0.59f, 0.59f};

	// GameOverWordと同じ向きにする
	retryWorldTransform_.rotation_.x = 4.7123890f;
	retryWorldTransform_.rotation_.y = 3.1415927f;
	retryWorldTransform_.rotation_.z = 0.0f;

	// 矢のモデルを読み込む
	bulletModel_ = Model::CreateFromOBJ("ArrowBullet", true);

	// 敵のモデルを読み込む
	enemyModel_ = Model::CreateFromOBJ("enemy", true);

	// 遠距離型の敵のモデルを読み込む
	arrowEnemyModel_ = Model::CreateFromOBJ("ArrowEnemy", true);

	// 遠距離型の敵が装備する弓のモデルを読み込む
	enemyBowModel_ = Model::CreateFromOBJ("Arrow", true);

	// 敵撃破パーティクルのモデルを読み込む
	deathParticleModel_ = Model::CreateFromOBJ("DeathParticle", true);

	// 回復アイテムのモデルを読み込む
	healItemModel_ = Model::CreateFromOBJ("Life", true);

	// 衝撃波用モデルの読み込み
	shieldShockwaveModel_ = Model::CreateFromOBJ("ring", true);

	// ボスのモデルを読み込む
	bossEnemyModel_ = Model::CreateFromOBJ("Boss", true);

	// 敵の初期位置
	const Vector3 enemyPositions[] = 
	{
	    {5.0f,  0.0f, 5.0f },
        {-5.0f, 0.0f, 5.0f },
        {0.0f,  0.0f, -5.0f}
    };

	// 敵を3体生成
	for (const Vector3& position : enemyPositions)
	{

		Enemy* enemy = new Enemy();
		enemy->Initialize(enemyModel_, position);

		enemies_.push_back(enemy);
	}

	// 通常型の敵の出現タイマーをリセット
	enemySpawnTimer_ = 0;

	// 遠距離型の敵の出現タイマーをリセット
	arrowEnemySpawnTimer_ = 0;

	// ボスの仮配置（動作確認用）
	BossEnemy* bossEnemy = new BossEnemy();

	bossEnemy->Initialize(bossEnemyModel_, crossbowModel_, {0.0f, 0.0f, 10.0f});

	bossEnemies_.push_back(bossEnemy);

}

void GameScene::Update() 
{
	// ゲームオーバー中の処理
	if (player_->GetHP() <= 0)
	{
		// Rキーを押したらリトライ
		if (Input::GetInstance()->TriggerKey(DIK_R))
		{
			Retry();
		}

		// ゲームオーバー中は通常の更新を行わない
		return;
	}

	// 生存時間の計測
	++survivalFrameCount_;

	// 生存時間ボーナスの発生間隔（フレーム数）
	const int bonusIntervalFrames = kSurvivalBonusInterval * kFramesPerSecond;

	// 一定時間経過したら生存時間ボーナスを加算
	if (survivalFrameCount_ % bonusIntervalFrames == 0) 
	{
		// 生存時間ボーナスの獲得回数を加算
		++survivalBonusCount_;

		// 今回獲得するボーナスを計算
		const int bonusScore = kSurvivalBonusBase * survivalBonusCount_;

		// スコアにボーナスを加算
		score_ += bonusScore;
	}

	// 数字キーで武器を切り替える
	if (Input::GetInstance()->TriggerKey(DIK_1)) 
	{
		// クロスボウ
		currentWeapon_ = WeaponType::kCrossbow;
	}
	else if (Input::GetInstance()->TriggerKey(DIK_2))
	{
		// 剣
		currentWeapon_ = WeaponType::kSword;
	}
	else if (Input::GetInstance()->TriggerKey(DIK_3))
	{
		// 盾
		currentWeapon_ = WeaponType::kShield;
	}

	// クロスボウの発射クールタイムを更新
	if (crossbowShotTimer_ > 0) 
	{
		--crossbowShotTimer_;
	}

	// マウスカーソルの位置を取得
	Input* input = Input::GetInstance();
	const Vector2& mousePosition = input->GetMousePosition();

	// 画面中央からマウスカーソルへの方向を計算
	const float centerX = 640.0f;
	const float centerY = 360.0f;

	float directionX = mousePosition.x - centerX;
	float directionZ = centerY - mousePosition.y;

	// マウス方向からプレイヤーと剣の基本方向を求める
	float swordBaseAngle = player_->GetRotationY();

	if (directionX * directionX + directionZ * directionZ > 0.0001f) 
	{
		swordBaseAngle = std::atan2(directionX, directionZ);

		// プレイヤーをマウス方向へ向ける
		player_->SetRotationY(swordBaseAngle);
	}

	// 剣を選択しているとき、左クリックで攻撃開始
	if (currentWeapon_ == WeaponType::kSword && Input::GetInstance()->IsTriggerMouse(0) && !isSwordAttacking_)
	{
		isSwordAttacking_ = true;
		swordAttackTimer_ = 0;

		// 攻撃開始時の踏み込み方向を記録
		swordStepDirection_ = {std::sin(swordBaseAngle), 0.0f, std::cos(swordBaseAngle)};

		// 踏み込み経過時間をリセット
		swordStepTimer_ = 0;
	}

	// 剣の攻撃アニメーション
	float swordAttackAngle = 0.0f;

	if (isSwordAttacking_)
	{
		// 攻撃の進行度（0.0 ～ 1.0）
		float t = static_cast<float>(swordAttackTimer_) / static_cast<float>(kSwordAttackDuration);

		// 攻撃方向に応じて開始角度と終了角度を切り替える
		const float kStartAngle = isSwordReverseSwing_ ? kSwordAttackHalfAngle : -kSwordAttackHalfAngle;

		const float kEndAngle = isSwordReverseSwing_ ? -kSwordAttackHalfAngle : kSwordAttackHalfAngle;

		// 振り始めは速く、振り終わりは遅くする
		float easedT = 1.0f - (1.0f - t) * (1.0f - t);

		// 開始角度から終了角度まで剣を振る
		swordAttackAngle = kStartAngle + (kEndAngle - kStartAngle) * easedT;

		// アニメーションタイマーを進める
		++swordAttackTimer_;

		// 攻撃終了
		if (swordAttackTimer_ >= kSwordAttackDuration)
		{
			isSwordAttacking_ = false;

			// 次回の攻撃では逆方向に剣を振る
			isSwordReverseSwing_ = !isSwordReverseSwing_;

			swordAttackTimer_ = 0;
		}
	}

	// マウス方向と攻撃アニメーションの回転を合成
	swordWorldTransform_.rotation_.y = swordBaseAngle + swordAttackAngle;

	// 剣の踏み込み処理
	if (isSwordAttacking_ && swordStepTimer_ < kSwordStepDuration) 
	{
		// 移動前の経過割合
		const float previousT = static_cast<float>(swordStepTimer_) / static_cast<float>(kSwordStepDuration);

		// 踏み込み経過時間を進める
		++swordStepTimer_;

		// 移動後の経過割合
		const float currentT = static_cast<float>(swordStepTimer_) / static_cast<float>(kSwordStepDuration);

		// イーズアウトによって徐々に減速させる
		const float previousEase = 1.0f - (1.0f - previousT) * (1.0f - previousT);

		const float currentEase = 1.0f - (1.0f - currentT) * (1.0f - currentT);

		// 今回のフレームで移動する距離
		const float stepDistance = kSwordStepDistance * (currentEase - previousEase);

		// 踏み込み方向へプレイヤーを移動させる
		player_->Move(swordStepDirection_ * stepDistance);
	}

	// プレイヤーの更新
	player_->Update();

	// すべての回復アイテムを更新
	for (HealItem* healItem : healItems_)
	{
		healItem->Update();
	}

	// プレイヤーと回復アイテムの当たり判定
	for (HealItem* healItem : healItems_) 
	{
		// 取得済みのアイテムは判定しない
		if (healItem->IsDead())
		{
			continue;
		}

		// プレイヤーと回復アイテムの位置を取得
		const Vector3& healPlayerPosition = player_->GetPosition();
		const Vector3& healItemPosition = healItem->GetPosition();

		// XZ平面上の距離の2乗を計算
		const float distanceX = healPlayerPosition.x - healItemPosition.x;
		const float distanceZ = healPlayerPosition.z - healItemPosition.z;

		const float distanceSquared = distanceX * distanceX + distanceZ * distanceZ;

		// 当たり判定半径の合計
		const float radius = player_->GetRadius() + healItem->GetRadius();

		// 円同士が重なっていたら取得
		if (distanceSquared <= radius * radius)
		{
			// プレイヤーのHPを1回復
			player_->Heal();

			// 回復アイテムを取得済みにする
			healItem->SetDead();
		}
	}

	// 取得済みの回復アイテムを削除
	for (auto it = healItems_.begin(); it != healItems_.end();)
	{
		if ((*it)->IsDead())
		{
			// 回復アイテムを解放
			delete *it;

			// リストから削除
			it = healItems_.erase(it);
		}
		else
		{
			++it;
		}
	}

	// クロスボウの位置を調整する
	const float crossbowOffsetX = 1.0f;
	const float crossbowOffsetZ = 0.0f;

	// プレイヤーの向きに合わせてオフセットを回転
	float crossbowAngle = crossbowWorldTransform_.rotation_.y;

	float offsetX = crossbowOffsetX * std::cos(crossbowAngle) + crossbowOffsetZ * std::sin(crossbowAngle);

	float offsetZ = -crossbowOffsetX * std::sin(crossbowAngle) + crossbowOffsetZ * std::cos(crossbowAngle);

	// プレイヤーの位置にオフセットを加える
	crossbowWorldTransform_.translation_ =
	{
	    player_->GetPosition().x + offsetX,
	    player_->GetPosition().y,
	    player_->GetPosition().z + offsetZ,
	};

	// マウス方向からクロスボウの向きを求める
	if (directionX * directionX + directionZ * directionZ > 0.0001f) 
	{
		// クロスボウの発射方向をマウス方向に合わせる
		crossbowWorldTransform_.rotation_.y = std::atan2(directionX, directionZ);
	}

	// クロスボウのワールド行列を更新
	crossbowWorldTransform_.matWorld_ = MakeScaleMatrix(crossbowWorldTransform_.scale_) * MakeRotateXMatrix(crossbowWorldTransform_.rotation_.x) *
	                                    MakeRotateYMatrix(crossbowWorldTransform_.rotation_.y) * MakeRotateZMatrix(crossbowWorldTransform_.rotation_.z) *
	                                    MakeTranslateMatrix(crossbowWorldTransform_.translation_);

	// GPUへ転送
	crossbowWorldTransform_.TransferMatrix();

	

	// 剣の位置をプレイヤーの向きに合わせて調整
	const float swordOffsetX = -0.15f;
	const float swordOffsetZ = 0.0f;

	// 剣の回転角度
	float swordAngle = swordWorldTransform_.rotation_.y;

	// オフセットを回転
	float swordX = swordOffsetX * std::cos(swordAngle) + swordOffsetZ * std::sin(swordAngle);

	float swordZ = -swordOffsetX * std::sin(swordAngle) + swordOffsetZ * std::cos(swordAngle);

	// プレイヤーの位置にオフセットを加えるddddd
	swordWorldTransform_.translation_ = {player_->GetPosition().x + swordX, player_->GetPosition().y, player_->GetPosition().z + swordZ};

	// 剣のワールド行列を更新
	swordWorldTransform_.matWorld_ = MakeScaleMatrix(swordWorldTransform_.scale_) * MakeRotateXMatrix(swordWorldTransform_.rotation_.x) * MakeRotateYMatrix(swordWorldTransform_.rotation_.y) *
	                                 MakeRotateZMatrix(swordWorldTransform_.rotation_.z) * MakeTranslateMatrix(swordWorldTransform_.translation_);

	// GPUへ転送
	swordWorldTransform_.TransferMatrix();

	// 盾の装備位置
	const float shieldOffsetX = 0.3f;
	const float shieldOffsetZ = 0.0f;

	// プレイヤーの向き
	const float shieldAngle = player_->GetRotationY();

	// 装備位置のオフセットを回転
	const float shieldX = shieldOffsetX * std::cos(shieldAngle) + shieldOffsetZ * std::sin(shieldAngle);

	const float shieldZ = -shieldOffsetX * std::sin(shieldAngle) + shieldOffsetZ * std::cos(shieldAngle);

	// 盾を装備しているときの位置
	const Vector3 equippedPosition = {player_->GetPosition().x + shieldX, player_->GetPosition().y, player_->GetPosition().z + shieldZ};

	// 盾の状態ごとに処理を切り替える
	switch (shieldState_) 
	{
	case ShieldState::kEquipped:
	{
		// プレイヤーに追従する
		shieldWorldTransform_.translation_ = equippedPosition;

		// 装備中は通常の向きに戻す
		shieldWorldTransform_.rotation_.x = 0.0f;
		shieldWorldTransform_.rotation_.y = shieldAngle;
		shieldWorldTransform_.rotation_.z = 0.0f;

		// 盾を選択しているときだけ投げられる
		if (currentWeapon_ == WeaponType::kShield && input->IsTriggerMouse(0))
		{
			// マウス方向を取得
			Vector3 throwDirection = {directionX, 0.0f, directionZ};

			// マウス方向が有効な場合だけ投げる
			if (Length(throwDirection) > 0.0001f) 
			{
				shieldDirection_ = Normalize(throwDirection);

				// 投げた位置を記録
				shieldThrowPosition_ = shieldWorldTransform_.translation_;

				// 飛行中の回転角度を初期化
				shieldSpinAngle_ = 0.0f;

				// 飛行状態に変更
				shieldState_ = ShieldState::kFlying;
			}
		}

		break;
	}

	case ShieldState::kFlying: 
	{
		// 盾の正面を上に向ける
		shieldWorldTransform_.rotation_.x = -std::numbers::pi_v<float> / 2.0f;

		// 飛行中の回転角度を進める
		shieldSpinAngle_ += kShieldSpinSpeed;

		// Y軸を中心に回転させる
		shieldWorldTransform_.rotation_.y = shieldSpinAngle_;

		// Z軸の回転を初期化
		shieldWorldTransform_.rotation_.z = 0.0f;

		// 投げた方向へ移動
		shieldWorldTransform_.translation_ += shieldDirection_ * kShieldFlySpeed;

		// 投げた位置からの距離を計算
		Vector3 distance = shieldWorldTransform_.translation_ - shieldThrowPosition_;

		// 最大距離に達したら帰還開始
		if (Length(distance) >= kShieldMaxDistance) 
		{
			// 最大飛行距離に到達した位置で衝撃波を発生させる
			SpawnShieldShockwave(shieldWorldTransform_.translation_);
			shieldState_ = ShieldState::kReturning;
		}

		break;
	}

	case ShieldState::kReturning: 
	{
		// 帰還中も盾の正面を上に向ける
		shieldWorldTransform_.rotation_.x = -std::numbers::pi_v<float> / 2.0f;

		// 帰還中も回転させる
		shieldSpinAngle_ += kShieldSpinSpeed;
		shieldWorldTransform_.rotation_.y = shieldSpinAngle_;

		shieldWorldTransform_.rotation_.z = 0.0f;

		// 現在のプレイヤー位置へ戻る
		Vector3 returnDirection = equippedPosition - shieldWorldTransform_.translation_;

		const float returnDistance = Length(returnDirection);

		// 十分近づいたら回収する
		if (returnDistance <= kShieldCatchDistance)
		{
			shieldWorldTransform_.translation_ = equippedPosition;
			shieldState_ = ShieldState::kEquipped;
		}
		else 
		{
			// プレイヤーへ向かって移動
			returnDirection = Normalize(returnDirection);

			// 行き過ぎないように移動量を制限
			const float moveDistance = (returnDistance < kShieldReturnSpeed) ? returnDistance : kShieldReturnSpeed;

			shieldWorldTransform_.translation_ += returnDirection * moveDistance;
		}

		break;
	}
	}

	// 盾のワールド行列を更新
	shieldWorldTransform_.matWorld_ = MakeScaleMatrix(shieldWorldTransform_.scale_) * MakeRotateXMatrix(shieldWorldTransform_.rotation_.x) * MakeRotateYMatrix(shieldWorldTransform_.rotation_.y) *
	                                  MakeRotateZMatrix(shieldWorldTransform_.rotation_.z) * MakeTranslateMatrix(shieldWorldTransform_.translation_);

	// GPUへ転送
	shieldWorldTransform_.TransferMatrix();

	// 盾と敵の当たり判定
	if (shieldState_ != ShieldState::kEquipped) 
	{
		// 盾の現在位置を取得
		const Vector3& shieldPosition = shieldWorldTransform_.translation_;

		// すべての通常型の敵を確認
		for (Enemy* enemy : enemies_) 
		{
			// 倒された敵は判定しない
			if (enemy->IsDead())
			{
				continue;
			}

			// 敵の位置を取得
			const Vector3& enemyPosition = enemy->GetPosition();

			// XZ平面上の距離を計算
			const float distanceX = shieldPosition.x - enemyPosition.x;
			const float distanceZ = shieldPosition.z - enemyPosition.z;

			const float distanceSquared = distanceX * distanceX + distanceZ * distanceZ;

			// 盾と敵の当たり判定半径の合計
			const float radius = kShieldAttackRadius + enemy->GetRadius();

			// 円同士が重なっていたら命中
			if (distanceSquared <= radius * radius) 
			{
				// 敵撃破パーティクルを生成
				SpawnDeathParticles(enemy->GetPosition());

				// 敵を倒す
				enemy->SetDead();

				// 盾は消滅させず、そのまま飛び続ける
			}
		}
		// すべての遠距離型の敵を確認
		for (ArrowEnemy* arrowEnemy : arrowEnemies_) 
		{
			// 倒された敵は判定しない
			if (arrowEnemy->IsDead())
			{
				continue;
			}

			// 遠距離型の敵の位置を取得
			const Vector3& enemyPosition = arrowEnemy->GetPosition();

			// XZ平面上の距離を計算
			const float distanceX = shieldPosition.x - enemyPosition.x;
			const float distanceZ = shieldPosition.z - enemyPosition.z;

			const float distanceSquared = distanceX * distanceX + distanceZ * distanceZ;

			// 盾と遠距離型の敵の当たり判定半径の合計
			const float radius = kShieldAttackRadius + arrowEnemy->GetRadius();

			// 円同士が重なっていたら命中
			if (distanceSquared <= radius * radius)
			{
				// 敵撃破パーティクルを生成
				SpawnDeathParticles(arrowEnemy->GetPosition());

				// 遠距離型の敵を倒す
				arrowEnemy->SetDead();

				// 盾は消滅させず、そのまま飛び続ける
			}
		}
	}

	// HPゲージの位置を更新
	const KamataEngine::Vector3& playerPosition = player_->GetPosition();

	// KILLSの文字モデルを画面上部に配置
	killsWordWorldTransform_.translation_ = 
	{
	    playerPosition.x + 12.5f, // 13.3f → 12.5f
	    4.0f, playerPosition.z + 6.0f
	};

	// KILLSの文字モデルのワールド行列を更新
	killsWordWorldTransform_.matWorld_ = MakeScaleMatrix(killsWordWorldTransform_.scale_) * MakeRotateXMatrix(killsWordWorldTransform_.rotation_.x) *
	                                     MakeRotateYMatrix(killsWordWorldTransform_.rotation_.y) * MakeRotateZMatrix(killsWordWorldTransform_.rotation_.z) *
	                                     MakeTranslateMatrix(killsWordWorldTransform_.translation_);

	// GPUへ転送
	killsWordWorldTransform_.TransferMatrix();

	// 撃破数を各桁に分解して数字モデルの位置を更新
	int displayKillCount = killCount_;

	// 最大6桁に制限
	if (displayKillCount > 999999) 
	{
		displayKillCount = 999999;
	}

	// 数字を表示する基準位置
	const float killNumberRightX = playerPosition.x + 19.0f;
	const float killNumberStartZ = playerPosition.z + 6.0f;

	// 数字同士の間隔
	const float killNumberSpacing = 1.0f;

	// 6桁分の数字を配置
	for (int i = 0; i < kKillCountDigits; ++i) 
	{
		// 各数字の位置
		killNumberWorldTransforms_[i].translation_ = {killNumberRightX - static_cast<float>(kKillCountDigits - 1 - i) * killNumberSpacing, 4.0f, killNumberStartZ};

		// ワールド行列を更新
		killNumberWorldTransforms_[i].matWorld_ = MakeScaleMatrix(killNumberWorldTransforms_[i].scale_) * MakeRotateXMatrix(killNumberWorldTransforms_[i].rotation_.x) *
		                                          MakeRotateYMatrix(killNumberWorldTransforms_[i].rotation_.y) * MakeRotateZMatrix(killNumberWorldTransforms_[i].rotation_.z) *
		                                          MakeTranslateMatrix(killNumberWorldTransforms_[i].translation_);

		// GPUへ転送
		killNumberWorldTransforms_[i].TransferMatrix();
	}

	// TIMEの文字モデルを画面上部に配置
	timeWordWorldTransform_.translation_ = 
	{
	    playerPosition.x + 12.0f, // 13.0f → 12.0f
	    4.0f, playerPosition.z + 3.0f
	};

	// TIMEの文字モデルのワールド行列を更新
	timeWordWorldTransform_.matWorld_ = MakeScaleMatrix(timeWordWorldTransform_.scale_) * MakeRotateXMatrix(timeWordWorldTransform_.rotation_.x) *
	                                    MakeRotateYMatrix(timeWordWorldTransform_.rotation_.y) * MakeRotateZMatrix(timeWordWorldTransform_.rotation_.z) *
	                                    MakeTranslateMatrix(timeWordWorldTransform_.translation_);

	timeWordWorldTransform_.TransferMatrix();

	// 生存時間の数字を配置する基準位置
	const float timeNumberRightX = playerPosition.x + 19.0f;
	const float timeNumberStartZ = playerPosition.z + 3.0f;

	// 数字同士の間隔
	const float timeNumberSpacing = 1.0f;

	// 生存時間の数字4桁を配置
	for (int i = 0; i < kTimeDigits; ++i)
	{	
		// 右端を基準にTIMEの数字を配置
		timeNumberWorldTransforms_[i].translation_ = {timeNumberRightX - static_cast<float>(kTimeDigits - 1 - i) * timeNumberSpacing - ((i < 2) ? 1.0f : 0.0f), 4.0f, timeNumberStartZ};

		// ワールド行列を更新
		timeNumberWorldTransforms_[i].matWorld_ = MakeScaleMatrix(timeNumberWorldTransforms_[i].scale_) * MakeRotateXMatrix(timeNumberWorldTransforms_[i].rotation_.x) *
		                                          MakeRotateYMatrix(timeNumberWorldTransforms_[i].rotation_.y) * MakeRotateZMatrix(timeNumberWorldTransforms_[i].rotation_.z) *
		                                          MakeTranslateMatrix(timeNumberWorldTransforms_[i].translation_);

		timeNumberWorldTransforms_[i].TransferMatrix();
	}

	// 分と秒の間にコロンを配置
	colonWorldTransform_.translation_ = {timeNumberRightX - 2.0f * timeNumberSpacing, 4.0f, timeNumberStartZ};

	// コロンのワールド行列を更新
	colonWorldTransform_.matWorld_ = MakeScaleMatrix(colonWorldTransform_.scale_) * MakeRotateXMatrix(colonWorldTransform_.rotation_.x) * MakeRotateYMatrix(colonWorldTransform_.rotation_.y) *
	                                 MakeRotateZMatrix(colonWorldTransform_.rotation_.z) * MakeTranslateMatrix(colonWorldTransform_.translation_);

	colonWorldTransform_.TransferMatrix();

	// SCOREの文字モデルを画面上部に配置
	scoreWordWorldTransform_.translation_ = {playerPosition.x + 13.0f, 4.0f, playerPosition.z};

	// SCOREの文字モデルのワールド行列を更新
	scoreWordWorldTransform_.matWorld_ = MakeScaleMatrix(scoreWordWorldTransform_.scale_) * MakeRotateXMatrix(scoreWordWorldTransform_.rotation_.x) *
	                                     MakeRotateYMatrix(scoreWordWorldTransform_.rotation_.y) * MakeRotateZMatrix(scoreWordWorldTransform_.rotation_.z) *
	                                     MakeTranslateMatrix(scoreWordWorldTransform_.translation_);

	scoreWordWorldTransform_.TransferMatrix();

	// SCOREの数字の右端位置
	const float scoreNumberRightX = playerPosition.x + 19.0f;
	const float scoreNumberStartZ = playerPosition.z;

	// 表示するスコアを取得
	int displayScore = score_;

	// 最大8桁に制限
	if (displayScore > 99999999) 
	{
		displayScore = 99999999;
	}

	// スコアの桁数を計算
	int scoreDigitCount = 1;
	int tempScore = displayScore;

	while (tempScore >= 10) 
	{
		tempScore /= 10;
		++scoreDigitCount;
	}

	// 桁数に応じて数字の大きさと間隔を変更
	float scoreNumberScale = 0.75f;

	if (scoreDigitCount >= 8)
	{
		scoreNumberScale = 0.30f; 
	}
	else if (scoreDigitCount == 7)
	{
		scoreNumberScale = 0.35f;
	}
	else if (scoreDigitCount == 6)
	{
		scoreNumberScale = 0.45f; 
	}
	else if (scoreDigitCount == 5) 
	{
		scoreNumberScale = 0.55f; 
	}

	// 数字同士の間隔
	const float scoreNumberSpacing = scoreNumberScale;

	// スコアの数字8桁を配置
	for (int i = 0; i < kScoreDigits; ++i)
	{
		// スコアの桁数に応じて数字モデルの大きさを変更
		scoreNumberWorldTransforms_[i].scale_ = {scoreNumberScale, scoreNumberScale, scoreNumberScale};

		// 右端を基準に数字を配置
		scoreNumberWorldTransforms_[i].translation_ = {scoreNumberRightX - static_cast<float>(kScoreDigits - 1 - i) * scoreNumberSpacing, 4.0f, scoreNumberStartZ};

		// ワールド行列を更新
		scoreNumberWorldTransforms_[i].matWorld_ = MakeScaleMatrix(scoreNumberWorldTransforms_[i].scale_) * MakeRotateXMatrix(scoreNumberWorldTransforms_[i].rotation_.x) *
		                                           MakeRotateYMatrix(scoreNumberWorldTransforms_[i].rotation_.y) * MakeRotateZMatrix(scoreNumberWorldTransforms_[i].rotation_.z) *
		                                           MakeTranslateMatrix(scoreNumberWorldTransforms_[i].translation_);

		// GPUへ転送
		scoreNumberWorldTransforms_[i].TransferMatrix();
	}

	// プレイヤーの位置を基準に画面左上付近へ配置
	const Vector3 hpBarPosition = {playerPosition.x - 20.0f, 4.0f, playerPosition.z + 6.0f};

	// 現在のHPを取得
	const int currentHP = player_->GetHP();

	// 最大HPに対する割合を計算
	const float hpRate = static_cast<float>(currentHP) / static_cast<float>(kMaxHP);

	// HPの割合に応じてゲージの長さを変更
	hpBarWorldTransform_.scale_.x = 2.5f;
	hpBarWorldTransform_.scale_.y = 2.5f * hpRate;
	hpBarWorldTransform_.scale_.z = 50.0f;

	// HPゲージの位置
	hpBarWorldTransform_.translation_ = hpBarPosition;

	// HPの減少に応じてゲージの中心を左へ移動
	// 左端を固定したまま右側から縮むようにする
	const float kHPBarShiftX = 2.5f;

	const float hpBarShiftX = (1.0f - hpRate) * kHPBarShiftX;

	hpBarWorldTransform_.translation_.x -= hpBarShiftX;

    // HPバー外枠の位置調整
	const float hpBarFrameOffsetX = 0.0f;
	const float hpBarFrameOffsetZ = -0.25f;

	// 外枠の位置を設定
	hpBarFrameWorldTransform_.translation_ = {hpBarPosition.x + hpBarFrameOffsetX, hpBarPosition.y + 0.01f, hpBarPosition.z + hpBarFrameOffsetZ};

	// HPゲージのワールド行列を更新
	hpBarWorldTransform_.matWorld_ = MakeScaleMatrix(hpBarWorldTransform_.scale_) * MakeRotateXMatrix(hpBarWorldTransform_.rotation_.x) * MakeRotateYMatrix(hpBarWorldTransform_.rotation_.y) *
	                                 MakeRotateZMatrix(hpBarWorldTransform_.rotation_.z) * MakeTranslateMatrix(hpBarWorldTransform_.translation_);

	hpBarWorldTransform_.TransferMatrix();

	// 外枠のワールド行列を更新
	hpBarFrameWorldTransform_.matWorld_ = MakeScaleMatrix(hpBarFrameWorldTransform_.scale_) * MakeRotateXMatrix(hpBarFrameWorldTransform_.rotation_.x) *
	                                      MakeRotateYMatrix(hpBarFrameWorldTransform_.rotation_.y) * MakeRotateZMatrix(hpBarFrameWorldTransform_.rotation_.z) *
	                                      MakeTranslateMatrix(hpBarFrameWorldTransform_.translation_);

	hpBarFrameWorldTransform_.TransferMatrix();

	// 敵の出現タイマーを進める
	enemySpawnTimer_++;

	// 一定時間が経過したら敵を生成
	if (enemySpawnTimer_ >= kEnemySpawnInterval) 
	{
		// タイマーをリセット
		enemySpawnTimer_ = 0;

		// 乱数生成器を用意
		static std::random_device randomDevice;
		static std::mt19937 randomEngine(randomDevice());

		// 0～2πの範囲からランダムな角度を取得
		std::uniform_real_distribution<float> angleDistribution(0.0f, 2.0f * std::numbers::pi_v<float>);

		float angle = angleDistribution(randomEngine);

		// ランダムな角度から出現位置を計算
		Vector3 spawnPosition = {playerPosition.x + std::cos(angle) * kEnemySpawnDistance, 0.0f, playerPosition.z + std::sin(angle) * kEnemySpawnDistance};

		// 敵を生成
		Enemy* enemy = new Enemy();
		enemy->Initialize(enemyModel_, spawnPosition);

		// 敵をリストに追加
		enemies_.push_back(enemy);
	}

	// 現在の生存時間を秒単位で取得
	const int survivalSeconds = survivalFrameCount_ / kFramesPerSecond;

	// 生存時間に応じた難易度段階を計算
	const int arrowEnemyDifficultyLevel = survivalSeconds / kArrowEnemyDifficultyInterval;

	// 現在の遠距離型の敵の出現間隔を計算
	int currentArrowEnemySpawnInterval = kArrowEnemySpawnInterval - arrowEnemyDifficultyLevel * kArrowEnemySpawnIntervalReduction;

	// 出現間隔が短くなりすぎないように制限
	if (currentArrowEnemySpawnInterval < kArrowEnemyMinSpawnInterval)
	{
		currentArrowEnemySpawnInterval = kArrowEnemyMinSpawnInterval;
	}

	// 遠距離型の敵の出現タイマーを進める
	++arrowEnemySpawnTimer_;

	// 現在の出現間隔に達したら遠距離型の敵を生成
	if (arrowEnemySpawnTimer_ >= currentArrowEnemySpawnInterval) 
	{
		// タイマーをリセット
		arrowEnemySpawnTimer_ = 0;

		// 乱数生成器を用意
		static std::random_device randomDevice;
		static std::mt19937 randomEngine(randomDevice());

		// ランダムな出現角度を取得
		std::uniform_real_distribution<float> angleDistribution(0.0f, 2.0f * std::numbers::pi_v<float>);

		const float angle = angleDistribution(randomEngine);

		// プレイヤーを中心とした出現位置を計算
		Vector3 spawnPosition = {playerPosition.x + std::cos(angle) * kEnemySpawnDistance, 0.0f, playerPosition.z + std::sin(angle) * kEnemySpawnDistance};

		// 遠距離型の敵を生成
		ArrowEnemy* arrowEnemy = new ArrowEnemy();

		// 遠距離型の敵を初期化
		arrowEnemy->Initialize(arrowEnemyModel_, enemyBowModel_, spawnPosition);

		// 遠距離型の敵をリストに追加
		arrowEnemies_.push_back(arrowEnemy);
	}

	// すべての敵を更新
	for (Enemy* enemy : enemies_)
	{
		enemy->Update(player_->GetPosition());
	}

	// ボスの更新
	for (BossEnemy* bossEnemy : bossEnemies_)
	{
		bossEnemy->Update(player_->GetPosition());

		// 射撃可能になったら矢を発射
		if (bossEnemy->CanShoot())
		{
			// クロスボウの位置を取得
			Vector3 shootPosition = bossEnemy->GetShootPosition();

			// プレイヤーへの方向を求める
			Vector3 direction = player_->GetPosition() - shootPosition;

			direction.y = 0.0f;

			// 方向ベクトルが有効な場合
			if (Length(direction) > 0.01f) 
			{
				// プレイヤーへの角度を求める
				const float baseAngle = std::atan2(direction.x, direction.z);

				// 発射数
				constexpr int kBossShotCount = 5;

				// 弾の角度間隔（15度）
				constexpr float kBossSpreadAngle = 15.0f * std::numbers::pi_v<float> / 180.0f;

				// 5方向に矢を発射
				for (int i = 0; i < kBossShotCount; ++i) 
				{
					// 中央からの角度の差
					const float angleOffset = static_cast<float>(i - kBossShotCount / 2) * kBossSpreadAngle;

					// 矢の発射角度
					const float shotAngle = baseAngle + angleOffset;

					// 矢の発射方向
					Vector3 shotDirection = {std::sin(shotAngle), 0.0f, std::cos(shotAngle)};

					// 敵の矢を生成
					EnemyArrow* enemyArrow = new EnemyArrow();

					enemyArrow->Initialize(bulletModel_, shootPosition, shotDirection);

					enemyArrows_.push_back(enemyArrow);
				}

				// 攻撃タイマーをリセット
				bossEnemy->ResetAttackTimer();
			}
		}
	}

	// すべての遠距離型の敵を更新
	for (ArrowEnemy* arrowEnemy : arrowEnemies_) 
	{
		// 敵の移動・回転・攻撃タイマーを更新
		arrowEnemy->Update(player_->GetPosition());

		// 矢を発射できる場合
		if (arrowEnemy->CanShoot())
		{
			// 弓の位置を取得
			Vector3 shootPosition = arrowEnemy->GetShootPosition();

			// 弓からプレイヤーへの方向を計算
			Vector3 direction = player_->GetPosition() - shootPosition;

			// XZ平面上を飛ぶようにする
			direction.y = 0.0f;

			// 有効な方向の場合のみ発射
			if (Length(direction) > 0.01f)
			{
				// 敵の矢を生成
				EnemyArrow* enemyArrow = new EnemyArrow();

				// 敵の矢を初期化
				enemyArrow->Initialize(bulletModel_, shootPosition, direction);

				// 敵の矢をリストに追加
				enemyArrows_.push_back(enemyArrow);

				// 攻撃タイマーをリセット
				arrowEnemy->ResetAttackTimer();
			}
		}
	}

	// 敵が発射した矢を更新
	for (EnemyArrow* enemyArrow : enemyArrows_) 
	{
		enemyArrow->Update();
	}

	// 敵の矢とプレイヤーの当たり判定
	for (EnemyArrow* enemyArrow : enemyArrows_) 
	{
		// 消滅した矢は判定しない
		if (enemyArrow->IsDead()) 
		{
			continue;
		}

		// 敵の矢の位置を取得
		const Vector3& arrowPosition = enemyArrow->GetPosition();

		// XZ平面上の距離の2乗を計算
		const float distanceX = playerPosition.x - arrowPosition.x;
		const float distanceZ = playerPosition.z - arrowPosition.z;

		const float distanceSquared = distanceX * distanceX + distanceZ * distanceZ;

		// 当たり判定半径の合計
		const float radius = player_->GetRadius() + enemyArrow->GetRadius();

		// 円同士が重なっていたら命中
		if (distanceSquared <= radius * radius) 
		{
			// プレイヤーにダメージを与える
			player_->OnDamage();

			// 命中した矢を消滅させる
			enemyArrow->SetDead();
		}
	}

	// 消滅した敵の矢を解放
	enemyArrows_.remove_if([](EnemyArrow* enemyArrow) 
		{
		if (enemyArrow->IsDead())
		{
			delete enemyArrow;
			return true;
		}

		return false;
	});

	// プレイヤーの接触フラグをリセット
	isPlayerColliding_ = false;

	// プレイヤーと敵の当たり判定
	for (Enemy* enemy : enemies_)
	{
		// 倒された敵は判定しない
		if (enemy->IsDead()) 
		{
			continue;
		}

		// 敵の位置を取得
		const Vector3& enemyPosition = enemy->GetPosition();

		// XZ平面上の距離の2乗を計算
		float distanceX = playerPosition.x - enemyPosition.x;
		float distanceZ = playerPosition.z - enemyPosition.z;

		float distanceSquared = distanceX * distanceX + distanceZ * distanceZ;

		// 当たり判定半径の合計
		float radius = player_->GetRadius() + enemy->GetRadius();

		// 円同士の当たり判定
		if (distanceSquared <= radius * radius) 
		{
			// 接触フラグを立てる
			isPlayerColliding_ = true;

			// プレイヤーにダメージを与える
			player_->OnDamage();

			break;
		}
	}

	// プレイヤーとボスの当たり判定
	for (BossEnemy* bossEnemy : bossEnemies_)
	{
		// 死亡しているボスは判定しない
		if (bossEnemy->IsDead())
		{
			continue;
		}

		// ボスの位置を取得
		const Vector3& bossPosition = bossEnemy->GetPosition();

		// プレイヤーとボスの距離を求める
		const float distanceX = playerPosition.x - bossPosition.x;

		const float distanceZ = playerPosition.z - bossPosition.z;

		const float distanceSquared = distanceX * distanceX + distanceZ * distanceZ;

		// 当たり判定半径の合計
		const float radius = player_->GetRadius() + bossEnemy->GetRadius();

		// 円同士の当たり判定
		if (distanceSquared <= radius * radius)
		{
			// 接触フラグを立てる
			isPlayerColliding_ = true;

			// プレイヤーにダメージを与える
			player_->OnDamage();

			break;
		}
	}

	// クロスボウ選択中、クールタイムが終了していれば連射可能
	if (currentWeapon_ == WeaponType::kCrossbow && input->IsPressMouse(0) && crossbowShotTimer_ == 0)
	{
		// マウス方向のベクトルを作成
		Vector3 bulletDirection = {directionX, 0.0f, directionZ};

		// マウスが画面中央にない場合のみ発射
		if (Length(bulletDirection) > 0.0001f)
		{
			// 発射方向を正規化
			Vector3 normalizedDirection = Normalize(bulletDirection);

			// 発射位置をプレイヤーの前方に設定
			const float arrowSpawnOffset = 1.5f;

			Vector3 arrowSpawnPosition = player_->GetPosition() + normalizedDirection * arrowSpawnOffset;

			// マウス方向の角度を求める
			const float baseAngle = std::atan2(normalizedDirection.x, normalizedDirection.z);

			// 5方向に矢を発射
			for (int i = 0; i < kCrossbowBulletCount; ++i) 
			{
				// 中央の矢を基準に左右へ角度をずらす
				const int centerIndex = kCrossbowBulletCount / 2;

				const float spreadAngle = static_cast<float>(i - centerIndex) * kCrossbowSpreadAngle;

				// 矢の発射角度
				const float bulletAngle = baseAngle + spreadAngle;

				// 発射角度から方向ベクトルを作成
				Vector3 spreadDirection = {std::sin(bulletAngle), 0.0f, std::cos(bulletAngle)};

				// 弾を生成
				Bullet* bullet = new Bullet();

				// 矢を初期化
				bullet->Initialize(bulletModel_, arrowSpawnPosition, spreadDirection);

				// 弾をリストに追加
				bullets_.push_back(bullet);
			}

			// 次の射撃までクールタイムを設定
			crossbowShotTimer_ = kCrossbowShotInterval;
		}
	}

	// 剣の攻撃判定
	if (currentWeapon_ == WeaponType::kSword && isSwordAttacking_)
	{
		// プレイヤーの位置と向き
		const Vector3& swordPlayerPosition = player_->GetPosition();
		const float playerAngle = player_->GetRotationY();

		// プレイヤーの正面方向
		const Vector3 forward = {std::sin(playerAngle), 0.0f, std::cos(playerAngle)};

		// 攻撃範囲の角度判定に使用する値
		const float cosHalfAngle = std::cos(kSwordAttackHalfAngle);

		// すべての敵を確認
		for (Enemy* enemy : enemies_) 
		{
			// 倒されている敵は判定しない
			if (enemy->IsDead()) 
			{
				continue;
			}

			// プレイヤーから敵への方向
			const Vector3& enemyPosition = enemy->GetPosition();

			const float dx = enemyPosition.x - swordPlayerPosition.x;
			const float dz = enemyPosition.z - swordPlayerPosition.z;

			// 敵までの距離の2乗
			const float distanceSquared = dx * dx + dz * dz;

			// 攻撃距離の外なら判定しない
			const float attackRadius = kSwordAttackRange + enemy->GetRadius();

			if (distanceSquared > attackRadius * attackRadius)
			{
				continue;
			}

			// 敵がプレイヤーとほぼ同じ位置なら命中
			if (distanceSquared <= 0.0001f)
			{
				// 敵撃破パーティクルを生成
				SpawnDeathParticles(enemy->GetPosition());

				// 敵を倒す
				enemy->SetDead();
				continue;
			}

			// 敵への方向を正規化
			const float distance = std::sqrt(distanceSquared);

			const float dirX = dx / distance;
			const float dirZ = dz / distance;

			// 内積で正面方向との角度を判定
			const float dot = forward.x * dirX + forward.z * dirZ;

			            // 扇形の範囲内なら敵を倒す
			if (dot >= cosHalfAngle)
			{
				// 敵撃破パーティクルを生成
				SpawnDeathParticles(enemy->GetPosition());

				// 敵を倒す
				enemy->SetDead();
			}
		}

		// 追加：遠距離型の敵との当たり判定
		for (ArrowEnemy* arrowEnemy : arrowEnemies_) 
		{
			// 倒された敵は判定しない
			if (arrowEnemy->IsDead()) 
			{
				continue;
			}

			// プレイヤーから敵への方向
			const Vector3& enemyPosition = arrowEnemy->GetPosition();

			const float dx = enemyPosition.x - swordPlayerPosition.x;
			const float dz = enemyPosition.z - swordPlayerPosition.z;

			// 敵までの距離の2乗
			const float distanceSquared = dx * dx + dz * dz;

			// 攻撃距離の外なら判定しない
			const float attackRadius = kSwordAttackRange + arrowEnemy->GetRadius();

			if (distanceSquared > attackRadius * attackRadius)
			{
				continue;
			}

			// 敵がプレイヤーとほぼ同じ位置なら命中
			if (distanceSquared <= 0.0001f) 
			{
				SpawnDeathParticles(arrowEnemy->GetPosition());
				arrowEnemy->SetDead();
				continue;
			}

			// 敵への方向を正規化
			const float distance = std::sqrt(distanceSquared);

			const float dirX = dx / distance;
			const float dirZ = dz / distance;

			// 内積で正面方向との角度を判定
			const float dot = forward.x * dirX + forward.z * dirZ;

			// 扇形の範囲内なら敵を倒す
			if (dot >= cosHalfAngle)
			{
				// 敵撃破パーティクルを生成
				SpawnDeathParticles(arrowEnemy->GetPosition());

				// 遠距離型の敵を倒す
				arrowEnemy->SetDead();
			}
		}
	}

	// 弾の更新
	for (Bullet* bullet : bullets_)
	{
		bullet->Update();
	}

	// 弾と敵の当たり判定
	for (Bullet* bullet : bullets_)
	{

		// 消滅済みの弾は判定しない
		if (bullet->IsDead()) 
		{
			continue;
		}

		// すべての敵との当たり判定
		for (Enemy* enemy : enemies_)
		{

			// 倒された敵は判定しない
			if (enemy->IsDead())
			{
				continue;
			}

			// 弾と敵の位置を取得
			const Vector3& bulletPosition = bullet->GetPosition();
			const Vector3& enemyPosition = enemy->GetPosition();

			// XZ平面上の距離を計算
			float distanceX = bulletPosition.x - enemyPosition.x;
			float distanceZ = bulletPosition.z - enemyPosition.z;

			float distanceSquared = distanceX * distanceX + distanceZ * distanceZ;

			// 当たり判定半径の合計
			float radius = bullet->GetRadius() + enemy->GetRadius();

			// 円同士が重なっているか判定
			if (distanceSquared <= radius * radius) 
			{

				// 弾を消滅させる
				bullet->SetDead();

				// 敵撃破パーティクルを生成
				SpawnDeathParticles(enemy->GetPosition());

				// 敵を倒す
				enemy->SetDead();

			    // この弾の判定を終了
				break;
			}
		}

		// 通常型の敵に命中した弾は判定しない
		if (bullet->IsDead()) 
		{
			continue;
		}

		// 遠距離型の敵との当たり判定
		for (ArrowEnemy* arrowEnemy : arrowEnemies_)
		{
			// 倒された敵は判定しない
			if (arrowEnemy->IsDead())
			{
				continue;
			}

			// 弾と遠距離型の敵の位置を取得
			const Vector3& bulletPosition = bullet->GetPosition();
			const Vector3& enemyPosition = arrowEnemy->GetPosition();

			// XZ平面上の距離を計算
			const float distanceX = bulletPosition.x - enemyPosition.x;
			const float distanceZ = bulletPosition.z - enemyPosition.z;

			const float distanceSquared = distanceX * distanceX + distanceZ * distanceZ;

			// 当たり判定半径の合計
			const float radius = bullet->GetRadius() + arrowEnemy->GetRadius();

			// 円同士が重なっていたら命中
			if (distanceSquared <= radius * radius) 
			{
				// 弾を消滅させる
				bullet->SetDead();

				// 敵撃破パーティクルを生成
				SpawnDeathParticles(arrowEnemy->GetPosition());

				// 遠距離型の敵を倒す
				arrowEnemy->SetDead();

				// この弾の判定を終了
				break;
			}
		}

		// 既に命中した弾は判定しない
		if (bullet->IsDead())
		{
			continue;
		}

		// プレイヤーの弾とボスの当たり判定
		for (BossEnemy* bossEnemy : bossEnemies_)
		{
			// 死亡しているボスは判定しない
			if (bossEnemy->IsDead()) 
			{
				continue;
			}

			// 弾とボスの位置を取得
			const Vector3& bulletPosition = bullet->GetPosition();

			const Vector3& bossPosition = bossEnemy->GetPosition();

			// 弾とボスの距離を求める
			const float distanceX = bulletPosition.x - bossPosition.x;

			const float distanceZ = bulletPosition.z - bossPosition.z;

			const float distanceSquared = distanceX * distanceX + distanceZ * distanceZ;

			// 当たり判定半径の合計
			const float radius = bullet->GetRadius() + bossEnemy->GetRadius();

			// 円同士の当たり判定
			if (distanceSquared <= radius * radius)
			{
				// 弾を消滅させる
				bullet->SetDead();

				// ボスにダメージを与える
				bossEnemy->OnDamage(kCrossbowDamage);

				// ボスを倒した場合
				if (bossEnemy->IsDead())
				{
					SpawnDeathParticles(bossEnemy->GetPosition());
				}

				break;
			}
		}
	}

	// 敵撃破パーティクルを更新
	for (DeathParticles* particles : deathParticles_)
	{
		particles->Update();
	}

	// 演出が終了したパーティクルを削除
	for (auto it = deathParticles_.begin(); it != deathParticles_.end();) 
	{
		if ((*it)->IsFinished())
		{
			delete *it;
			it = deathParticles_.erase(it);
		}
		else 
		{
			++it;
		}
	}

	// 衝撃波の更新
	for (ShieldShockwave* shockwave : shieldShockwaves_)
	{
		shockwave->Update();
	}

	// 消滅した衝撃波を削除
	for (auto it = shieldShockwaves_.begin(); it != shieldShockwaves_.end();)
	{
		if ((*it)->IsDead())
		{
			delete *it;
			it = shieldShockwaves_.erase(it);
		}
		else 
		{
			++it;
		}
	}

	// 撃破された敵を削除
	for (auto it = enemies_.begin(); it != enemies_.end();) 
	{
		if ((*it)->IsDead()) 
		{
			// 撃破数を加算
			++killCount_;

			// 撃破スコアを加算
			score_ += kNormalEnemyScore; 

			// 回復アイテムのドロップ判定
			TrySpawnHealItem((*it)->GetPosition());

			delete *it;
			it = enemies_.erase(it);
		}
		else 
		{
			++it;
		}
	}

	// 撃破された遠距離型の敵を削除
	for (auto it = arrowEnemies_.begin(); it != arrowEnemies_.end();) 
	{
		if ((*it)->IsDead()) 
		{
			// 撃破数を加算
			++killCount_;

			// 遠距離型の敵の撃破スコアを加算
			score_ += kArrowEnemyScore;

			// 回復アイテムのドロップ判定（追加）
			TrySpawnHealItem((*it)->GetPosition());

			// 敵を解放
			delete *it;

			// リストから削除
			it = arrowEnemies_.erase(it);
		} 
		else 
		{
			++it;
		}
	}

	// 寿命が尽きた弾を削除
	for (auto it = bullets_.begin(); it != bullets_.end();) 
	{

		if ((*it)->IsDead()) 
		{
			delete *it;
			it = bullets_.erase(it);
		}
		else
		{
			++it;
		}
	}

	// プレイヤーの少し手前側から見下ろす位置にカメラを配置
	camera_.translation_ =
	{
	    playerPosition.x,
	    28.0f,
	    playerPosition.z - 17.0f,
	};

	// カメラを約65度に傾ける
	camera_.rotation_ = {1.1344640f, 0.0f, 0.0f};

	// カメラのワールド行列を作成
	Matrix4x4 cameraWorld = MakeRotateXMatrix(camera_.rotation_.x) * MakeRotateYMatrix(camera_.rotation_.y) * MakeRotateZMatrix(camera_.rotation_.z) * MakeTranslateMatrix(camera_.translation_);

	// ビュー行列を計算
	camera_.matView = Inverse(cameraWorld);

	// GPUに転送
	camera_.TransferMatrix();

	// ゲームオーバー表示用モデルを画面中央付近に配置
	gameOverWorldTransform_.translation_ = 
	{
	    playerPosition.x,
	    2.0f,
	    playerPosition.z - 2.0f,
	};

	// ワールド行列を更新
	gameOverWorldTransform_.matWorld_ = MakeScaleMatrix(gameOverWorldTransform_.scale_) * MakeRotateXMatrix(gameOverWorldTransform_.rotation_.x) *
	                                    MakeRotateYMatrix(gameOverWorldTransform_.rotation_.y) * MakeRotateZMatrix(gameOverWorldTransform_.rotation_.z) *
	                                    MakeTranslateMatrix(gameOverWorldTransform_.translation_);

	gameOverWorldTransform_.TransferMatrix();

	// 描画位置を少し高くして確認
	retryWorldTransform_.translation_ =
	{
	    playerPosition.x,
	    5.0f,
	    playerPosition.z - 5.0f,
	};

	// ワールド行列を更新
	retryWorldTransform_.matWorld_ = MakeScaleMatrix(retryWorldTransform_.scale_) * MakeRotateXMatrix(retryWorldTransform_.rotation_.x) * MakeRotateYMatrix(retryWorldTransform_.rotation_.y) *
	                                 MakeRotateZMatrix(retryWorldTransform_.rotation_.z) * MakeTranslateMatrix(retryWorldTransform_.translation_);

	retryWorldTransform_.TransferMatrix();

}

// 敵撃破パーティクルを生成
void GameScene::SpawnDeathParticles(const Vector3& position)
{
	DeathParticles* particles = new DeathParticles();

	particles->Initialize(deathParticleModel_, position);

	deathParticles_.push_back(particles);

}

// 盾の衝撃波を発生させる
void GameScene::SpawnShieldShockwave(const Vector3& position) 
{
	// 衝撃波のエフェクトを生成
	ShieldShockwave* shockwave = new ShieldShockwave();

	// 衝撃波の初期化
	shockwave->Initialize(shieldShockwaveModel_, position, kShieldShockwaveRadius);

	// 衝撃波をリストに追加
	shieldShockwaves_.push_back(shockwave);

	// 通常型の敵との当たり判定
	for (Enemy* enemy : enemies_) 
	{
		// 撃破済みの敵は判定しない
		if (enemy->IsDead())
		{
			continue;
		}

		const Vector3& enemyPosition = enemy->GetPosition();

		// 衝撃波の中心から敵までの距離の二乗
		const float distanceX = enemyPosition.x - position.x;
		const float distanceZ = enemyPosition.z - position.z;
		const float distanceSquared = distanceX * distanceX + distanceZ * distanceZ;

		// 衝撃波と敵の半径の合計
		const float radius = kShieldShockwaveRadius + enemy->GetRadius();

		// 衝撃波の範囲内にいる場合
		if (distanceSquared <= radius * radius) 
		{
			SpawnDeathParticles(enemy->GetPosition());
			enemy->SetDead();
		}
	}

	// 遠距離型の敵との当たり判定
	for (ArrowEnemy* arrowEnemy : arrowEnemies_) 
	{
		// 撃破済みの敵は判定しない
		if (arrowEnemy->IsDead())
		{
			continue;
		}

		const Vector3& enemyPosition = arrowEnemy->GetPosition();

		// 衝撃波の中心から敵までの距離の二乗
		const float distanceX = enemyPosition.x - position.x;
		const float distanceZ = enemyPosition.z - position.z;
		const float distanceSquared = distanceX * distanceX + distanceZ * distanceZ;

		// 衝撃波と敵の半径の合計
		const float radius = kShieldShockwaveRadius + arrowEnemy->GetRadius();

		// 衝撃波の範囲内にいる場合
		if (distanceSquared <= radius * radius) 
		{
			SpawnDeathParticles(arrowEnemy->GetPosition());
			arrowEnemy->SetDead();
		}
	}
}

// 回復アイテムのドロップ判定
void GameScene::TrySpawnHealItem(const Vector3& position)
{
	// 乱数生成器を用意
	static std::random_device randomDevice;
	static std::mt19937 randomEngine(randomDevice());

	// 1～100の整数をランダムに取得
	std::uniform_int_distribution<int> distribution(1, 100);

	// ドロップ判定
	if (distribution(randomEngine) <= kHealItemDropRate) 
	{
		// 回復アイテムを生成
		HealItem* healItem = new HealItem();

		// 敵が倒された位置に出現させる
		healItem->Initialize(healItemModel_, position);

		// リストに追加
		healItems_.push_back(healItem);
	}
}

void GameScene::Retry()
{
	// プレイヤーの状態をリセット
	player_->Reset();

	// 既存の弾をすべて削除
	for (Bullet* bullet : bullets_) 
	{
		delete bullet;
	}
	bullets_.clear();

	// 既存の敵をすべて削除
	for (Enemy* enemy : enemies_)
	{
		delete enemy;
	}
	enemies_.clear();

	// ボスの解放
	for (BossEnemy* bossEnemy : bossEnemies_)
	{
		delete bossEnemy;
	}
	bossEnemies_.clear();

	// 既存の遠距離型の敵をすべて削除
	for (ArrowEnemy* arrowEnemy : arrowEnemies_) 
	{
		delete arrowEnemy;
	}
	arrowEnemies_.clear();

	// 敵が発射した矢をすべて削除
	for (EnemyArrow* enemyArrow : enemyArrows_)
	{
		delete enemyArrow;
	}
	enemyArrows_.clear();

	// 敵撃破パーティクルをすべて削除
	for (DeathParticles* particles : deathParticles_) 
	{
		delete particles;
	}
	deathParticles_.clear();

	// すべての回復アイテムを削除
	for (HealItem* healItem : healItems_)
	{
		delete healItem;
	}
	healItems_.clear();

	// すべての衝撃波を削除
	for (ShieldShockwave* shockwave : shieldShockwaves_) 
	{
		delete shockwave;
	}
	shieldShockwaves_.clear();

	// 初期配置の敵を再生成
	const Vector3 enemyPositions[] =
	{
	    {5.0f,  0.0f, 5.0f },
	    {-5.0f, 0.0f, 5.0f },
	    {0.0f,  0.0f, -5.0f},
	};

	for (const Vector3& position : enemyPositions)
	{
		Enemy* enemy = new Enemy();
		enemy->Initialize(enemyModel_, position);
		enemies_.push_back(enemy);
	}

	// 通常型の敵の出現タイマーをリセット
	enemySpawnTimer_ = 0;

	// 遠距離型の敵の出現タイマーをリセット
	arrowEnemySpawnTimer_ = 0;

	// プレイヤーの接触フラグをリセット
	isPlayerColliding_ = false;

	// 武器をクロスボウに戻す
	currentWeapon_ = WeaponType::kCrossbow;

	// クロスボウの射撃タイマーをリセット
	crossbowShotTimer_ = 0;

	// 剣の攻撃状態をリセット
	isSwordAttacking_ = false;
	swordAttackTimer_ = 0;

	// 剣を振る方向を初期化
	isSwordReverseSwing_ = false;

	// 盾の状態をリセット
	shieldState_ = ShieldState::kEquipped;
	shieldDirection_ = {0.0f, 0.0f, 1.0f};
	shieldThrowPosition_ = {0.0f, 0.0f, 0.0f};

	// 盾の回転角度をリセット
	shieldSpinAngle_ = 0.0f;

	// 撃破数をリセット
	killCount_ = 0;

	// 生存時間をリセット
	survivalFrameCount_ = 0;

	// スコアをリセット
	score_ = 0;

	// 生存時間ボーナスの獲得回数をリセット
	survivalBonusCount_ = 0;

}

void GameScene::Draw()
{
	// 3Dオブジェクトの描画開始
	Model::PreDraw();

	// フィールドの描画
	fieldModel_->Draw(fieldWorldTransform_, camera_);

	// プレイヤーの描画
	player_->Draw(camera_);

	// クロスボウを選択しているときだけ描画
	if (currentWeapon_ == WeaponType::kCrossbow) 
	{
		crossbowModel_->Draw(crossbowWorldTransform_, camera_);
	}

	// 剣を選択しているときだけ描画
	if (currentWeapon_ == WeaponType::kSword) 
	{
		swordModel_->Draw(swordWorldTransform_, camera_);
	}

	// 盾を選択中、または投擲中なら描画
	if (currentWeapon_ == WeaponType::kShield || shieldState_ != ShieldState::kEquipped) 
	{
		shieldModel_->Draw(shieldWorldTransform_, camera_);
	}

	// 弾を描画
	for (Bullet* bullet : bullets_)
	{
		bullet->Draw(camera_);
	}

	// 敵撃破パーティクルを描画
	for (DeathParticles* particles : deathParticles_) 
	{
		particles->Draw(camera_);
	}

	// すべての敵を描画
	for (Enemy* enemy : enemies_) 
	{
		enemy->Draw(camera_);
	}

	// ボスの描画
	for (BossEnemy* bossEnemy : bossEnemies_) 
	{
		bossEnemy->Draw(camera_);
	}

	// すべての回復アイテムを描画
	for (HealItem* healItem : healItems_)
	{
		healItem->Draw(camera_);
	}

	// 衝撃波の描画
	for (ShieldShockwave* shockwave : shieldShockwaves_) 
	{
		shockwave->Draw(camera_);
	}

	// 遠距離型の敵を描画
	for (ArrowEnemy* arrowEnemy : arrowEnemies_)
	{
		arrowEnemy->Draw(camera_);
	}

	// 敵が発射した矢を描画
	for (EnemyArrow* enemyArrow : enemyArrows_) 
	{
		enemyArrow->Draw(camera_);
	}

	// HPが残っている場合のみゲージを描画
	if (player_->GetHP() > 0)
	{
		hpBarModel_->Draw(hpBarWorldTransform_, camera_);
	}

	// 外枠はHPが0になっても表示する
	hpBarFrameModel_->Draw(hpBarFrameWorldTransform_, camera_);

	// KILLSの文字モデルを描画
	killsWordModel_->Draw(killsWordWorldTransform_, camera_);

	// 表示する撃破数
	int displayKillCount = killCount_;

	// 最大6桁に制限
	if (displayKillCount > 999999)
	{
		displayKillCount = 999999;
	}

	// 撃破数の各桁を取得
	int digits[kKillCountDigits] = {};

	// 右端の桁から数字を取り出す
	for (int i = kKillCountDigits - 1; i >= 0; --i) 
	{
		digits[i] = displayKillCount % 10;
		displayKillCount /= 10;
	}

	// 先頭の不要な0を表示しない
	bool hasStarted = false;

	for (int i = 0; i < kKillCountDigits; ++i)
	{
		// 0以外の数字が出現したら表示を開始
		if (digits[i] != 0) 
		{
			hasStarted = true;
		}

		// 先頭の0は描画しない
		// 最後の1桁だけは必ず表示する
		if (!hasStarted && i != kKillCountDigits - 1) 
		{
			continue;
		}

		// 対応する数字モデルを描画
		numberModels_[digits[i]]->Draw(killNumberWorldTransforms_[i], camera_);
	}

	// TIMEの文字モデルを描画
	timeWordModel_->Draw(timeWordWorldTransform_, camera_);

	// 生存時間を秒数に変換
	const int totalSeconds = survivalFrameCount_ / kFramesPerSecond;

	// 分と秒を計算
	// 表示は最大99分59秒
	const int minutes = (totalSeconds / 60) % 100;
	const int seconds = totalSeconds % 60;

	// MM:SS形式の各桁を取得
	const int timeDigits[kTimeDigits] = {minutes / 10, minutes % 10, seconds / 10, seconds % 10};

	// 生存時間の数字を描画
	for (int i = 0; i < kTimeDigits; ++i) 
	{
		numberModels_[timeDigits[i]]->Draw(timeNumberWorldTransforms_[i], camera_);
	}

	// コロンを描画
	colonModel_->Draw(colonWorldTransform_, camera_);

	// SCOREの文字モデルを描画
	scoreWordModel_->Draw(scoreWordWorldTransform_, camera_);

	// 表示するスコアを取得
	int displayScore = score_;

	// 最大8桁に制限
	if (displayScore > 99999999) 
	{
		displayScore = 99999999;
	}

	// スコアの各桁を格納する配列
	int scoreDigits[kScoreDigits] = {};

	// 右端の桁から数字を取り出す
	for (int i = kScoreDigits - 1; i >= 0; --i) 
	{
		scoreDigits[i] = displayScore % 10;
		displayScore /= 10;
	}

	// 先頭の不要な0を表示しない
	bool scoreStarted = false;

	for (int i = 0; i < kScoreDigits; ++i) 
	{
		// 0以外の数字が出現したら表示を開始
		if (scoreDigits[i] != 0) 
		{
			scoreStarted = true;
		}

		// 先頭の0は描画しない
		// 最後の1桁は必ず表示する
		if (!scoreStarted && i != kScoreDigits - 1)
		{
			continue;
		}

		// 対応する数字モデルを描画
		numberModels_[scoreDigits[i]]->Draw(scoreNumberWorldTransforms_[i], camera_);
	}

	// HPが0ならゲームオーバーとリトライ案内を表示
	if (player_->GetHP() <= 0) 
	{
		gameOverModel_->Draw(gameOverWorldTransform_, camera_);
		retryModel_->Draw(retryWorldTransform_, camera_);
	}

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

	// 弾をすべて削除
	for (Bullet* bullet : bullets_)
	{
		delete bullet;
	}
	bullets_.clear();

	// 敵が発射した矢をすべて解放
	for (EnemyArrow* enemyArrow : enemyArrows_) 
	{
		delete enemyArrow;
	}
	enemyArrows_.clear();

	// 弾のモデルを解放
	delete bulletModel_;
	bulletModel_ = nullptr;

	// すべての敵を削除
	for (Enemy* enemy : enemies_)
	{
		delete enemy;
	}
	enemies_.clear();

	// 敵のモデルを解放
	delete enemyModel_;
	enemyModel_ = nullptr;

	// すべての回復アイテムを解放
	for (HealItem* healItem : healItems_)
	{
		delete healItem;
	}
	healItems_.clear();

	// 回復アイテムのモデルを解放
	delete healItemModel_;

	// すべての衝撃波を解放
	for (ShieldShockwave* shockwave : shieldShockwaves_)
	{
		delete shockwave;
	}
	shieldShockwaves_.clear();

	// 衝撃波用モデルの解放
	delete shieldShockwaveModel_;

	// 遠距離型の敵をすべて解放
	for (ArrowEnemy* arrowEnemy : arrowEnemies_)
	{
		delete arrowEnemy;
	}
	arrowEnemies_.clear();

	// 遠距離型の敵のモデルを解放
	delete arrowEnemyModel_;

	// 敵が装備する弓のモデルを解放
	delete enemyBowModel_;

	// HPゲージのモデルを解放
	delete hpBarModel_;
	hpBarModel_ = nullptr;

	// HPゲージの外枠モデルを解放
	delete hpBarFrameModel_;
	hpBarFrameModel_ = nullptr;

	// ゲームオーバー表示用モデルの解放
	delete gameOverModel_;
	gameOverModel_ = nullptr;

	// リトライ案内表示用モデルの解放
	delete retryModel_;
	retryModel_ = nullptr;

	// クロスボウのモデルを解放
	delete crossbowModel_;
	crossbowModel_ = nullptr;

	// 剣のモデルを解放
	delete swordModel_;
	swordModel_ = nullptr;

	// 盾のモデルを解放
	delete shieldModel_;
	shieldModel_ = nullptr;

	// 敵撃破パーティクルをすべて削除
	for (DeathParticles* particles : deathParticles_)
	{
		delete particles;
	}
	deathParticles_.clear();

	// 敵撃破パーティクルのモデルを解放
	delete deathParticleModel_;
	deathParticleModel_ = nullptr;

	// 数字モデル（0～9）を解放
	for (int i = 0; i < 10; ++i) 
	{
		delete numberModels_[i];
		numberModels_[i] = nullptr;
	}

	// KILLSの文字モデルを解放
	delete killsWordModel_;
	killsWordModel_ = nullptr;

	// TIMEの文字モデルを解放
	delete timeWordModel_;
	timeWordModel_ = nullptr;

	// コロンのモデルを解放
	delete colonModel_;
	colonModel_ = nullptr;

	// SCOREの文字モデルを解放
	delete scoreWordModel_;
	scoreWordModel_ = nullptr;

	// ボスの解放
	for (BossEnemy* bossEnemy : bossEnemies_) 
	{
		delete bossEnemy;
	}
	bossEnemies_.clear();

	// ボスのモデルを解放
	delete bossEnemyModel_;

}