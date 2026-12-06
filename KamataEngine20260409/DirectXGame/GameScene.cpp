#include "GameScene.h"
#include <cmath>
#include <random>
#include <numbers>
#include <string>
#ifdef USE_IMGUI
#include <imgui.h>
#endif
#include <fstream>

using namespace KamataEngine;
using namespace KamataEngine::MathUtility;

void GameScene::Initialize() 
{
	// クロスボウの発射SEを読み込む
	shotSEHandle_ = Audio::GetInstance()->LoadWave("SE/Shot.wav");

	// 剣攻撃・盾投擲SEを読み込む
	swingSEHandle_ = Audio::GetInstance()->LoadWave("SE/Swing.wav");

	// 武器切り替えSEを読み込む
	weaponSelectSEHandle_ = Audio::GetInstance()->LoadWave("SE/WeponSelect.wav");

	// 敵撃破SEを読み込む
	enemyDefeatSEHandle_ = Audio::GetInstance()->LoadWave("SE/EnemyDefeat.wav");

	// 回復アイテム取得SEを読み込む
	healSEHandle_ = Audio::GetInstance()->LoadWave("SE/Heal.wav");

	// カメラの初期化
	camera_.Initialize();

	// カメラを真上に配置
	camera_.translation_ = {0.0f, 30.0f, 0.0f};

	// カメラを真下に向ける（逆方向の回転を検証）
	camera_.rotation_ = {1.5707963f, 0.0f, 0.0f};

	// カメラ行列を更新
	camera_.UpdateMatrix();

	// フィールドのモデルを読み込む
	fieldModel_ = Model::CreateFromOBJ("block", true);

	// 床タイルを格子状に配置する
	for (int z = 0; z < kFieldTileCountZ; ++z)
	{
		for (int x = 0; x < kFieldTileCountX; ++x) 
		{
			// 床タイルのワールド変換を取得
			WorldTransform& transform = fieldWorldTransforms_[z][x];

			// ワールド変換を初期化
			transform.Initialize();

			// 床タイルの大きさ
			transform.scale_ = {10.0f, 0.5f, 10.0f};

			// 床タイルの回転
			transform.rotation_ = {0.0f, 0.0f, 0.0f};

			// 原点を中心に床タイルを配置
			transform.translation_ = {static_cast<float>(x - kFieldTileCountX / 2) * kFieldTileSizeX, -0.5f, static_cast<float>(z - kFieldTileCountZ / 2) * kFieldTileSizeZ};

			// ワールド行列を計算
			transform.matWorld_ = MakeScaleMatrix(transform.scale_) * MakeRotateXMatrix(transform.rotation_.x) * MakeRotateYMatrix(transform.rotation_.y) * MakeRotateZMatrix(transform.rotation_.z) *
			                      MakeTranslateMatrix(transform.translation_);

			// GPUへ転送
			transform.TransferMatrix();
		}
	}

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

	// 武器UIの背景パネルモデルを読み込む
	weaponUIBaseModel_ = Model::CreateFromOBJ("WeaponUIBase", true);

	// 武器UIの背景パネルを初期化
	for (int i = 0; i < kWeaponUICount; ++i)
	{
		// ワールド変換を初期化
		weaponUIBaseWorldTransforms_[i].Initialize();

		// 背景パネルの大きさ
		weaponUIBaseWorldTransforms_[i].scale_ = {1.4f, 1.4f, 1.4f};

		// 背景パネルの向き
		weaponUIBaseWorldTransforms_[i].rotation_ = {4.7123890f, 3.1415927f, 0.0f};
	}

	// 武器UIのアイコンを初期化
	for (int i = 0; i < kWeaponUICount; ++i)
	{
		weaponUIIconWorldTransforms_[i].Initialize();
	}

	// クロスボウアイコンの大きさと向き
	weaponUIIconWorldTransforms_[0].scale_ = {1.4f, 1.4f, 1.4f};

	weaponUIIconWorldTransforms_[0].rotation_ = {0.0f, 0.0f, 0.0f};

	// 剣アイコンの大きさと向き
	weaponUIIconWorldTransforms_[1].scale_ = {1.4f, 1.4f, 1.4f};

	weaponUIIconWorldTransforms_[1].rotation_ = {0.0f, 0.7853982f, 1.5707963f};

	// 盾アイコンの大きさと向き
	weaponUIIconWorldTransforms_[2].scale_ = {1.4f, 1.4f, 1.4f};

	weaponUIIconWorldTransforms_[2].rotation_ = {-1.5707963f, 3.1415927f, 0.0f};

	// 武器UIの選択枠モデルを読み込む
	weaponUIFrameModel_ = Model::CreateFromOBJ("WeaponUIFrame", true);

	// 武器UIの選択枠を初期化
	for (int i = 0; i < kWeaponUICount; ++i) 
	{
		weaponUIFrameWorldTransforms_[i].Initialize();

		// 背景パネルと同じ大きさに設定
		weaponUIFrameWorldTransforms_[i].scale_ = {1.4f, 1.4f, 1.4f};

		// 背景パネルと同じ向きに設定
		weaponUIFrameWorldTransforms_[i].rotation_ = {4.7123890f, 3.1415927f, 0.0f};
	}

	// 武器UIのキー番号を初期化
	for (int i = 0; i < kWeaponUICount; ++i) 
	{
		// ワールド変換を初期化
		weaponUIKeyNumberWorldTransforms_[i].Initialize();

		// キー番号の大きさ
		weaponUIKeyNumberWorldTransforms_[i].scale_ = {0.35f, 0.35f, 0.35f};

		// 既存の数字モデルと同じ向きに設定
		weaponUIKeyNumberWorldTransforms_[i].rotation_ = {4.7123890f, 3.1415927f, 0.0f};
	}

	// スラッシュのモデルを読み込む
	slashModel_ = Model::CreateFromOBJ("Slash", true);

	// 武器の使用回数表示を初期化
	for (int i = 0; i < kWeaponUICount; ++i) 
	{
		for (int j = 0; j < kWeaponUIUsesMaxChars; ++j)
		{
			// ワールド変換を初期化
			weaponUIUsesWorldTransforms_[i][j].Initialize();

			// 使用回数の文字の大きさ
			weaponUIUsesWorldTransforms_[i][j].scale_ = {0.25f, 0.25f, 0.25f};

			// 既存の数字モデルと同じ向き
			weaponUIUsesWorldTransforms_[i][j].rotation_ = {4.7123890f, 3.1415927f, 0.0f};
		}
	}

	// 武器の回復ゲージ用モデルを読み込む
	weaponRecoveryBarModel_ = Model::CreateFromOBJ("WeaponRecoveryBar", true);

	// 武器の回復ゲージ背景用モデルを読み込む
	weaponRecoveryBarBaseModel_ = Model::CreateFromOBJ("WeaponRecoveryBarBase", true);

	// 武器ごとの回復ゲージを初期化
	for (int i = 0; i < kWeaponUICount; ++i)
	{
		// 回復ゲージの初期化
		weaponRecoveryBarWorldTransforms_[i].Initialize();

		weaponRecoveryBarWorldTransforms_[i].scale_ = {1.1f, 0.3f, 0.3f};

		weaponRecoveryBarWorldTransforms_[i].rotation_ = {4.7123890f, 3.1415927f, 0.0f};

		// 回復ゲージ背景の初期化
		weaponRecoveryBarBaseWorldTransforms_[i].Initialize();

		weaponRecoveryBarBaseWorldTransforms_[i].scale_ = {1.1f, 0.3f, 0.3f};

		weaponRecoveryBarBaseWorldTransforms_[i].rotation_ = {4.7123890f, 3.1415927f, 0.0f};
	}

	// 武器UIの初期位置を設定
	UpdateWeaponUI();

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
	gameOverWorldTransform_.rotation_.x = 5.1487213f; // 270度
	gameOverWorldTransform_.rotation_.y = 3.1415927f; // 180度
	gameOverWorldTransform_.rotation_.z = 0.0f;       // 0度

	// リトライ案内表示用モデルの読み込み
	retryModel_ = Model::CreateFromOBJ("RetryWord", true);

	// リトライ案内表示用ワールドトランスフォームの初期化
	retryWorldTransform_.Initialize();

	// リトライ案内表示用モデルの大きさ
	retryWorldTransform_.scale_ = {0.59f, 0.59f, 0.59f};

	// GameOverWordと同じ向きにする
	retryWorldTransform_.rotation_.x = 5.1487213f;
	retryWorldTransform_.rotation_.y = 3.1415927f;
	retryWorldTransform_.rotation_.z = 0.0f;

	// 最終スコアの文字モデルを読み込む
	finalScoreWordModel_ = Model::CreateFromOBJ("Final_SCORE_Word", true);

	// 最終スコアの文字のワールド変換を初期化
	finalScoreWordWorldTransform_.Initialize();

	// 最終スコアの文字の大きさ
	finalScoreWordWorldTransform_.scale_ = {1.0f, 1.0f, 1.0f};

	// ゲームオーバーの文字と同じ向きに設定
	finalScoreWordWorldTransform_.rotation_ = {5.1487213f, 3.1415927f, 0.0f};

	// 最終スコアの数字のワールド変換を初期化
	for (int i = 0; i < kFinalScoreDigits; ++i)
	{
		finalScoreNumberWorldTransforms_[i].Initialize();

		// 数字の大きさ
		finalScoreNumberWorldTransforms_[i].scale_ = {1.0f, 1.0f, 1.0f};

		// 背景と平行になるように回転
		finalScoreNumberWorldTransforms_[i].rotation_ = {5.1487213f, 3.1415927f, 0.0f};
	}

	// ハイスコアの文字モデルを読み込む
	highScoreWordModel_ = Model::CreateFromOBJ("HIGH_SCORE_Word", true);

	// ハイスコアの文字のワールド変換を初期化
	highScoreWordWorldTransform_.Initialize();

	// ハイスコアの文字の大きさ
	highScoreWordWorldTransform_.scale_ = {0.65f, 0.65f, 0.65f};

	// 背景と平行になるように回転
	highScoreWordWorldTransform_.rotation_ = {5.1487213f, 3.1415927f, 0.0f};

	// ハイスコアの数字のワールド変換を初期化
	for (int i = 0; i < kHighScoreDigits; ++i) 
	{
		highScoreNumberWorldTransforms_[i].Initialize();

		highScoreNumberWorldTransforms_[i].scale_ = {0.55f, 0.55f, 0.55f};

		highScoreNumberWorldTransforms_[i].rotation_ = {5.1487213f, 3.1415927f, 0.0f};
	}

	// NEW RECORDの文字モデルを読み込む
	newRecordModel_ = Model::CreateFromOBJ("NEW_Record_Word", true);

	// ワールド変換を初期化
	newRecordWorldTransform_.Initialize();

	// 文字の大きさ
	newRecordWorldTransform_.scale_ = {0.5f, 0.5f, 0.5f};

	// 背景と平行になるように回転
	newRecordWorldTransform_.rotation_ = {5.1487213f, 3.1415927f, 0.0f};

	// タイトルに戻るための操作案内モデルを読み込む
	backTitleWordModel_ = Model::CreateFromOBJ("BackTitleWord", true);

	// ワールド変換を初期化
	backTitleWordWorldTransform_.Initialize();

	// 文字の大きさ
	backTitleWordWorldTransform_.scale_ = {0.5f, 0.5f, 0.5f};

	// 背景と平行になるように回転
	backTitleWordWorldTransform_.rotation_ = {5.1487213f, 3.1415927f, 0.0f};

	// ゲームオーバー画面の背景モデルを読み込む
	gameOverBackgroundModel_ = Model::CreateFromOBJ("GameOverBackground", true);

	// 背景のワールド変換を初期化
	gameOverBackgroundWorldTransform_.Initialize();

	// 背景の大きさ
	gameOverBackgroundWorldTransform_.scale_ = {0.8f, 0.8f, 0.8f};

	// 背景の向き
	gameOverBackgroundWorldTransform_.rotation_ = {5.1487213f, 3.1415927f, 0.0f};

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

	// 高速・突進型の敵のモデルを読み込む
	shieldEnemyModel_ = Model::CreateFromOBJ("ShieldEnemy", true);

	// 魔法型の敵のモデルを読み込む
	magicEnemyModel_ = Model::CreateFromOBJ("MagicEnemy", true);

	// 魔法型の敵が装備する杖のモデルを読み込む
	magicLodModel_ = Model::CreateFromOBJ("MagicLod", true);

	// 魔法弾のモデルを読み込む
	magicBallModel_ = Model::CreateFromOBJ("MagicBall", true);

	// 通常型の敵の出現タイマーをリセット
	enemySpawnTimer_ = 0;

	// 遠距離型の敵の出現タイマーをリセット
	arrowEnemySpawnTimer_ = 0;

	// 高速・突進型の敵の出現タイマーを初期化
	shieldEnemySpawnTimer_ = 0;

	// ボスの出現タイマーを初期化
	bossEnemySpawnTimer_ = 0;

	// ボスの累計出現回数を初期化
	bossSpawnCount_ = 0;

	// 敵の累計HP増加量を初期化
	enemyHPBonus_ = 0;

	// 魔法型の敵の出現タイマーを初期化
	magicEnemySpawnTimer_ = 0;

	// 各武器の使用回数を初期化
	crossbowUses_ = kCrossbowMaxUses;
	swordUses_ = kSwordMaxUses;
	shieldUses_ = kShieldMaxUses;

	// 各武器の回復タイマーを初期化
	crossbowRecoveryTimer_ = 0;
	swordRecoveryTimer_ = 0;
	shieldRecoveryTimer_ = 0;

	// ファイルからハイスコアを読み込む
	LoadHighScore();

	// ハイスコア更新フラグを初期化
	isNewRecord_ = false;

}

void GameScene::Update() 
{
	// ゲームオーバー中の処理
	if (player_->GetHP() <= 0) 
	{
		// Tキーを押したらタイトル画面への帰還を要求
		if (Input::GetInstance()->TriggerKey(DIK_T)) 
		{
			isBackToTitleRequested_ = true;
		}
		// Rキーを押したらリトライを要求
		else if (Input::GetInstance()->TriggerKey(DIK_R)) 
		{
			isRetryRequested_ = true;
		}

		// ゲームオーバー中は通常の更新を行わない
		return;
	}

	// 更新前の撃破数を記録
	const int previousKillCount = killCount_;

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

	// 切り替え前の武器を記録
	const WeaponType previousWeapon = currentWeapon_;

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

	// 非装備中の武器の使用回数を回復
	UpdateWeaponRecovery();

	// マウスホイールのスクロール量を取得
	const int32_t wheel = Input::GetInstance()->GetWheel();

	// ホイール下：次の武器に切り替え
	if (wheel < 0) 
	{
		switch (currentWeapon_)
		{
		case WeaponType::kCrossbow:
			currentWeapon_ = WeaponType::kSword;
			break;

		case WeaponType::kSword:
			currentWeapon_ = WeaponType::kShield;
			break;

		case WeaponType::kShield:
			currentWeapon_ = WeaponType::kCrossbow;
			break;
		}
	}
	// ホイール上：前の武器に切り替え
	else if (wheel > 0)
	{
		switch (currentWeapon_)
		{
		case WeaponType::kCrossbow:
			currentWeapon_ = WeaponType::kShield;
			break;

		case WeaponType::kSword:
			currentWeapon_ = WeaponType::kCrossbow;
			break;

		        case WeaponType::kShield:
			currentWeapon_ = WeaponType::kSword;
			break;
		}
	}

	// 武器が切り替わった場合のみSEを再生
	if (previousWeapon != currentWeapon_)
	{
		Audio::GetInstance()->PlayWave(weaponSelectSEHandle_, false, 0.5f);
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

	// 剣を選択中、使用回数が残っていれば攻撃開始
	if (currentWeapon_ == WeaponType::kSword && Input::GetInstance()->IsTriggerMouse(0) && !isSwordAttacking_ && swordUses_ > 0)
	{
		isSwordAttacking_ = true;
		swordAttackTimer_ = 0;

		// 剣の使用回数を1消費
		--swordUses_;

		// 剣攻撃SEを再生
		Audio::GetInstance()->PlayWave(swingSEHandle_, false, 0.6f);

		// 攻撃開始時の踏み込み方向を記録
		swordStepDirection_ = {std::sin(swordBaseAngle), 0.0f, std::cos(swordBaseAngle)};

		// 踏み込み経過時間をリセット
		swordStepTimer_ = 0;

	    // 新しい剣攻撃を開始するので被弾フラグをリセット
		for (Enemy* enemy : enemies_) 
		{
			enemy->SetHitBySword(false);
		}

		for (ArrowEnemy* arrowEnemy : arrowEnemies_)
		{
			arrowEnemy->SetHitBySword(false);
		}

		for (ShieldEnemy* shieldEnemy : shieldEnemies_)
		{
			shieldEnemy->SetHitBySword(false);
		}

		for (MagicEnemy* magicEnemy : magicEnemies_) 
		{
			magicEnemy->SetHitBySword(false);
		}

		for (BossEnemy* bossEnemy : bossEnemies_) 
		{
			bossEnemy->SetHitBySword(false);
		}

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
	// 剣の前進による無敵状態を一度解除
	player_->SetSwordStepInvincible(false);

	// 剣の前進処理
	if (currentWeapon_ == WeaponType::kSword && isSwordAttacking_ && swordStepTimer_ < kSwordStepDuration) 
	{
		// 前進中は無敵状態にする
		player_->SetSwordStepInvincible(true);

		const float previousT = static_cast<float>(swordStepTimer_) / static_cast<float>(kSwordStepDuration);

		++swordStepTimer_;

		const float currentT = static_cast<float>(swordStepTimer_) / static_cast<float>(kSwordStepDuration);

		const float previousEase = 1.0f - (1.0f - previousT) * (1.0f - previousT);

		const float currentEase = 1.0f - (1.0f - currentT) * (1.0f - currentT);

		const float stepDistance = kSwordStepDistance * (currentEase - previousEase);

		// 踏み込み前の位置を記録
		const Vector3 stepStartPosition = player_->GetPosition();

		// プレイヤーを前進させる
		player_->Move(swordStepDirection_ * stepDistance);

		// 踏み込み後の位置を記録
		const Vector3 stepEndPosition = player_->GetPosition();

		// 踏み込み攻撃の当たり判定
		CheckSwordStepCollision(stepStartPosition, stepEndPosition);
	}

	// プレイヤーの更新
	player_->Update();

	// プレイヤーの位置に応じて床を再配置
	UpdateFieldTiles();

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

			// 回復アイテム取得SEを再生
			Audio::GetInstance()->PlayWave(healSEHandle_, false, 0.6f);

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

	// 今回のフレームで盾が移動する状態を記録
	const ShieldState shieldMovementState = shieldState_;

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

	    // 盾を選択中、使用回数が残っていれば投げられる
		if (currentWeapon_ == WeaponType::kShield && input->IsTriggerMouse(0) && shieldUses_ > 0)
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

				// 盾の使用回数を1消費
				--shieldUses_;

				// 盾投擲SEを再生
				Audio::GetInstance()->PlayWave(swingSEHandle_, false, 0.6f);

				// 新しい盾攻撃を開始するので被弾状態をリセット
				for (Enemy* enemy : enemies_)
				{
					enemy->ResetShieldHitFlags();
				}

				for (ArrowEnemy* arrowEnemy : arrowEnemies_)
				{
					arrowEnemy->ResetShieldHitFlags();
				}

				for (ShieldEnemy* shieldEnemy : shieldEnemies_)
				{
					shieldEnemy->ResetShieldHitFlags();
				}

				for (MagicEnemy* magicEnemy : magicEnemies_) 
				{
					magicEnemy->ResetShieldHitFlags();
				}

				for (BossEnemy* bossEnemy : bossEnemies_)
				{
					bossEnemy->ResetShieldHitFlags();
				}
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

			// 往路で既にダメージを与えた敵は判定しない
			if (shieldState_ == ShieldState::kFlying && enemy->IsHitByShieldFlying())
			{
				continue;
			}

			// 帰路で既にダメージを与えた敵は判定しない
			if (shieldState_ == ShieldState::kReturning && enemy->IsHitByShieldReturning())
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
				// 盾の状態に応じて被弾フラグを設定
				if (shieldState_ == ShieldState::kFlying)
				{
					enemy->SetHitByShieldFlying(true);
				} else if (shieldState_ == ShieldState::kReturning) 
				{
					enemy->SetHitByShieldReturning(true);
				}

				// 敵にダメージを与える
				enemy->OnDamage(kShieldDamage);

				// 撃破した場合のみパーティクルを生成
				if (enemy->IsDead())
				{
					SpawnDeathParticles(enemy->GetPosition());
				}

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

			// 往路で既にダメージを与えた敵は判定しない
			if (shieldState_ == ShieldState::kFlying && arrowEnemy->IsHitByShieldFlying())
			{
				continue;
			}

			// 帰路で既にダメージを与えた敵は判定しない
			if (shieldState_ == ShieldState::kReturning && arrowEnemy->IsHitByShieldReturning())
			{
				continue;
			}

			// 敵の位置を取得
			const Vector3& enemyPosition = arrowEnemy->GetPosition();

			// XZ平面上の距離を計算
			const float distanceX = shieldPosition.x - enemyPosition.x;
			const float distanceZ = shieldPosition.z - enemyPosition.z;

			const float distanceSquared = distanceX * distanceX + distanceZ * distanceZ;

			// 当たり判定半径の合計
			const float radius = kShieldAttackRadius + arrowEnemy->GetRadius();

			// 盾が敵に命中した場合
			if (distanceSquared <= radius * radius) 
			{
				// 盾の状態に応じて被弾フラグを設定
				if (shieldState_ == ShieldState::kFlying)
				{
					arrowEnemy->SetHitByShieldFlying(true);
				}
				else if (shieldState_ == ShieldState::kReturning)
				{
					arrowEnemy->SetHitByShieldReturning(true);
				}

				// 敵にダメージを与える
				arrowEnemy->OnDamage(kShieldDamage);

				// 撃破した場合のみパーティクルを生成
				if (arrowEnemy->IsDead())
				{
					SpawnDeathParticles(arrowEnemy->GetPosition());
				}
			}
		}

		// すべてのボスとの当たり判定
		for (BossEnemy* bossEnemy : bossEnemies_) 
		{
			// 倒されたボスは判定しない
			if (bossEnemy->IsDead())
			{
				continue;
			}

			// 往路と復路を判定
			const bool isFlying = shieldMovementState == ShieldState::kFlying;

			const bool isReturning = shieldMovementState == ShieldState::kReturning;

			// 移動していない場合は判定しない
			if (!isFlying && !isReturning)
			{
				continue;
			}

			// 往路で既に被弾している場合
			if (isFlying && bossEnemy->IsHitByShieldFlying()) 
			{
				continue;
			}

			// 復路で既に被弾している場合
			if (isReturning && bossEnemy->IsHitByShieldReturning()) 
			{
				continue;
			}

			// ボスの位置を取得
			const Vector3& bossPosition = bossEnemy->GetPosition();

			// XZ平面上の距離を計算
			const float distanceX = shieldPosition.x - bossPosition.x;

			const float distanceZ = shieldPosition.z - bossPosition.z;

			const float distanceSquared = distanceX * distanceX + distanceZ * distanceZ;

			// 盾とボスの当たり判定半径の合計
			const float radius = kShieldAttackRadius + bossEnemy->GetRadius();

			// 円同士が重なっていたら命中
			if (distanceSquared <= radius * radius)
			{
				// 往路の被弾状態を記録
				if (isFlying) 
				{
					bossEnemy->SetHitByShieldFlying(true);
				}

				// 復路の被弾状態を記録
				if (isReturning)
				{
					bossEnemy->SetHitByShieldReturning(true);
				}

				// ボスにダメージを与える
				bossEnemy->OnDamage(kShieldDamage);

				// ボスを倒した場合
				if (bossEnemy->IsDead()) 
				{
					SpawnDeathParticles(bossEnemy->GetPosition());
				}
			}
		}

		// 盾と高速・突進型の敵との当たり判定
		for (ShieldEnemy* shieldEnemy : shieldEnemies_)
		{
			// 倒された敵は判定しない
			if (shieldEnemy->IsDead())
			{
				continue;
			}

			// 往路で既にダメージを与えた敵は判定しない
			if (shieldState_ == ShieldState::kFlying && shieldEnemy->IsHitByShieldFlying())
			{
				continue;
			}

			// 帰路で既にダメージを与えた敵は判定しない
			if (shieldState_ == ShieldState::kReturning && shieldEnemy->IsHitByShieldReturning())
			{
				continue;
			}

			// 敵の位置を取得
			const Vector3& enemyPosition = shieldEnemy->GetPosition();

			// XZ平面上の距離を計算
			const float distanceX = shieldPosition.x - enemyPosition.x;
			const float distanceZ = shieldPosition.z - enemyPosition.z;

			const float distanceSquared = distanceX * distanceX + distanceZ * distanceZ;

			// 当たり判定半径の合計
			const float radius = kShieldAttackRadius + shieldEnemy->GetRadius();

			// 盾が敵に命中した場合
			if (distanceSquared <= radius * radius)
			{
				// 盾の状態に応じて被弾フラグを設定
				if (shieldState_ == ShieldState::kFlying)
				{
					shieldEnemy->SetHitByShieldFlying(true);
				}
				else if (shieldState_ == ShieldState::kReturning)
				{
					shieldEnemy->SetHitByShieldReturning(true);
				}

				// 敵にダメージを与える
				shieldEnemy->OnDamage(kShieldDamage);

				// 撃破した場合のみパーティクルを生成
				if (shieldEnemy->IsDead())
				{
					SpawnDeathParticles(shieldEnemy->GetPosition());
				}
			}
		}

		// 盾と魔法型の敵の当たり判定
		for (MagicEnemy* magicEnemy : magicEnemies_)
		{
			// 倒された敵は判定しない
			if (magicEnemy->IsDead())
			{
				continue;
			}

			// 往路で既にダメージを与えた敵は判定しない
			if (shieldState_ == ShieldState::kFlying && magicEnemy->IsHitByShieldFlying())
			{
				continue;
			}

			// 帰路で既にダメージを与えた敵は判定しない
			if (shieldState_ == ShieldState::kReturning && magicEnemy->IsHitByShieldReturning()) 
			{
				continue;
			}

			// 敵の位置を取得
			const Vector3& enemyPosition = magicEnemy->GetPosition();

			// XZ平面上の距離を計算
			const float distanceX = shieldPosition.x - enemyPosition.x;
			const float distanceZ = shieldPosition.z - enemyPosition.z;

			const float distanceSquared = distanceX * distanceX + distanceZ * distanceZ;

			// 当たり判定半径の合計
			const float radius = kShieldAttackRadius + magicEnemy->GetRadius();

			// 盾が敵に命中した場合
			if (distanceSquared <= radius * radius)
			{
				// 盾の状態に応じて被弾フラグを設定
				if (shieldState_ == ShieldState::kFlying) 
				{
					magicEnemy->SetHitByShieldFlying(true);
				}
				else if (shieldState_ == ShieldState::kReturning)
				{
					magicEnemy->SetHitByShieldReturning(true);
				}

				// 敵にダメージを与える
				magicEnemy->OnDamage(kShieldDamage);

				// 撃破した場合のみパーティクルを生成
				if (magicEnemy->IsDead())
				{
					SpawnDeathParticles(magicEnemy->GetPosition());
				}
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

	// 現在の生存時間を秒単位で取得
	const int waveSurvivalSeconds = survivalFrameCount_ / 60;

	// 90秒周期で敵の出現頻度を変化させる
	const int waveTime = waveSurvivalSeconds % 90;

	// 出現間隔の倍率
	float spawnIntervalMultiplier = 1.0f;

	if (waveTime >= 80 || (waveSurvivalSeconds >= 90 && waveTime < 10))
	{
		// 激戦：ボス出現の前後10秒間
		spawnIntervalMultiplier = 0.7f;
	}
	else if (waveTime < 40)
	{
		// 小休止
		spawnIntervalMultiplier = 2.5f;
	}
	else 
	{
		// 通常
		spawnIntervalMultiplier = 1.0f;
	}

	// 現在の通常型の敵の出現間隔
	const int currentEnemySpawnInterval = static_cast<int>(kEnemySpawnInterval * spawnIntervalMultiplier);

	// 敵の出現タイマーを進める
	enemySpawnTimer_++;

	// 一定時間が経過したら敵を生成
	if (enemySpawnTimer_ >= currentEnemySpawnInterval)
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

		// 累計HP増加量を適用
		enemy->AddHP(enemyHPBonus_);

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

	// 出現頻度の波を適用
	currentArrowEnemySpawnInterval = static_cast<int>(currentArrowEnemySpawnInterval * spawnIntervalMultiplier);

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

		// 累計HP増加量を適用
		arrowEnemy->AddHP(enemyHPBonus_);

		// 遠距離型の敵をリストに追加
		arrowEnemies_.push_back(arrowEnemy);
	}

	// 高速・突進型の敵の難易度を求める
	const int shieldEnemyDifficultyLevel = survivalSeconds / kShieldEnemyDifficultyInterval;

	// 現在の出現間隔を求める
	int currentShieldEnemySpawnInterval = kShieldEnemySpawnInterval - shieldEnemyDifficultyLevel * kShieldEnemySpawnIntervalReduction;

	// 出現間隔が短くなりすぎないようにする
	if (currentShieldEnemySpawnInterval < kShieldEnemyMinSpawnInterval)
	{
		currentShieldEnemySpawnInterval = kShieldEnemyMinSpawnInterval;
	}

	// 出現頻度の波を適用
	currentShieldEnemySpawnInterval = static_cast<int>(currentShieldEnemySpawnInterval * spawnIntervalMultiplier);

	// 出現タイマーを進める
	++shieldEnemySpawnTimer_;

	// 一定時間ごとに高速・突進型の敵を生成
	if (shieldEnemySpawnTimer_ >= currentShieldEnemySpawnInterval)
	{
		// 出現タイマーをリセット
		shieldEnemySpawnTimer_ = 0;

		// 乱数生成器
		static std::random_device randomDevice;
		static std::mt19937 randomEngine(randomDevice());

		// 出現する方向をランダムに決定
		std::uniform_real_distribution<float> angleDistribution(0.0f, 2.0f * std::numbers::pi_v<float>);

		const float angle = angleDistribution(randomEngine);

		// プレイヤーの周囲に出現させる
		Vector3 spawnPosition = {playerPosition.x + std::cos(angle) * kEnemySpawnDistance, 0.0f, playerPosition.z + std::sin(angle) * kEnemySpawnDistance};

		// 高速・突進型の敵を生成
		ShieldEnemy* shieldEnemy = new ShieldEnemy();

		shieldEnemy->Initialize(shieldEnemyModel_, spawnPosition);

		// 累計HP増加量を適用
		shieldEnemy->AddHP(enemyHPBonus_);

		shieldEnemies_.push_back(shieldEnemy);
	}

	// 魔法型の敵の難易度レベルを求める
	const int magicEnemyDifficultyLevel = survivalSeconds / kMagicEnemyDifficultyInterval;

	// 現在の出現間隔を求める
	int currentMagicEnemySpawnInterval = kMagicEnemySpawnInterval - magicEnemyDifficultyLevel * kMagicEnemySpawnIntervalReduction;

	// 最短出現間隔を下回らないようにする
	if (currentMagicEnemySpawnInterval < kMagicEnemyMinSpawnInterval)
	{
		currentMagicEnemySpawnInterval = kMagicEnemyMinSpawnInterval;
	}

	// 出現頻度の波を適用
	currentMagicEnemySpawnInterval = static_cast<int>(currentMagicEnemySpawnInterval * spawnIntervalMultiplier);

	// 出現タイマーを進める
	++magicEnemySpawnTimer_;

	// 出現間隔に達した場合
	if (magicEnemySpawnTimer_ >= currentMagicEnemySpawnInterval)
	{
		// 出現タイマーをリセット
		magicEnemySpawnTimer_ = 0;

		// 乱数生成器
		static std::random_device randomDevice;
		static std::mt19937 randomEngine(randomDevice());

		// 出現角度をランダムに決める
		std::uniform_real_distribution<float> angleDistribution(0.0f, 2.0f * std::numbers::pi_v<float>);

		const float angle = angleDistribution(randomEngine);

		// プレイヤーの周囲に出現位置を設定
		Vector3 spawnPosition =
		{
		    playerPosition.x + std::cos(angle) * kEnemySpawnDistance,

		    0.0f,

		    playerPosition.z + std::sin(angle) * kEnemySpawnDistance};

		// 魔法型の敵を生成
		MagicEnemy* magicEnemy = new MagicEnemy();

		// 魔法型の敵を初期化
		magicEnemy->Initialize(magicEnemyModel_, magicLodModel_, spawnPosition);

		// 累計HP増加量を適用
		magicEnemy->AddHP(enemyHPBonus_);

		// リストに追加
		magicEnemies_.push_back(magicEnemy);
	}

	// ボスの出現タイマーを更新
	++bossEnemySpawnTimer_;

	// 一定時間が経過したらボスを出現させる
	if (bossEnemySpawnTimer_ >= kBossEnemySpawnInterval) 
	{
		// 出現タイマーをリセット
		bossEnemySpawnTimer_ = 0;

		// ボスの累計出現回数を増やす
		++bossSpawnCount_;

		// 二体目以降のボスが出現する場合
		if (bossSpawnCount_ >= 2)
		{
			// 出現済みの全種類の敵のHPを増加させる
			IncreaseAllEnemyHP();
		}

		// 乱数生成器
		static std::random_device randomDevice;
		static std::mt19937 randomEngine(randomDevice());

		// 出現方向をランダムに決定
		std::uniform_real_distribution<float> angleDistribution(0.0f, 2.0f * std::numbers::pi_v<float>);

		const float angle = angleDistribution(randomEngine);

		// ボスの出現位置を計算
		Vector3 spawnPosition = 
		{
		    playerPosition.x + std::cos(angle) * kBossEnemySpawnDistance,

		    0.0f,

		    playerPosition.z + std::sin(angle) * kBossEnemySpawnDistance};

		// ボスを生成
		BossEnemy* bossEnemy = new BossEnemy();

		bossEnemy->Initialize(bossEnemyModel_, crossbowModel_, spawnPosition);

		// 累計HP増加量を適用
		bossEnemy->AddHP(enemyHPBonus_);

		// ボスのリストに追加
		bossEnemies_.push_back(bossEnemy);
	}

	// すべての敵を更新
	for (Enemy* enemy : enemies_)
	{
		enemy->Update(player_->GetPosition());
	}

	// 高速・突進型の敵を更新
	for (ShieldEnemy* shieldEnemy : shieldEnemies_)
	{
		shieldEnemy->Update(player_->GetPosition());
	}

	// 魔法型の敵を更新
	for (MagicEnemy* magicEnemy : magicEnemies_) 
	{
		magicEnemy->Update(player_->GetPosition());

		// 魔法弾を発射できる場合
		if (magicEnemy->CanShoot()) 
		{
			// 魔法型の敵の位置を取得
			const Vector3 shootPosition = magicEnemy->GetPosition();

			// 発射数
			constexpr int kMagicShotCount = 4;

			// 弾の角度間隔（90度）
			constexpr float kMagicSpreadAngle = std::numbers::pi_v<float> / 2.0f;

			// 十字方向と斜め十字方向を切り替える
			const float baseAngle = magicEnemy->IsDiagonalAttack() ? std::numbers::pi_v<float> / 4.0f : 0.0f;

			// 4方向に魔法弾を発射
			for (int i = 0; i < kMagicShotCount; ++i) 
			{
				// 発射角度を求める
				const float shotAngle = baseAngle + static_cast<float>(i) * kMagicSpreadAngle;

				// 発射方向を求める
				Vector3 shotDirection = {std::sin(shotAngle), 0.0f, std::cos(shotAngle)};

				// 魔法弾を生成
				MagicBall* magicBall = new MagicBall();

				// 魔法弾を初期化
				magicBall->Initialize(magicBallModel_, shootPosition, shotDirection);

				// 魔法弾のリストに追加
				magicBalls_.push_back(magicBall);
			}

			// 攻撃タイマーをリセット
			// 次回の攻撃方向に切り替える
			magicEnemy->ResetAttackTimer();
		}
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

	// 魔法弾を更新
	for (MagicBall* magicBall : magicBalls_)
	{
		magicBall->Update();
	}

	// 魔法弾とプレイヤーの当たり判定
	for (MagicBall* magicBall : magicBalls_)
	{
		// 消滅した魔法弾は判定しない
		if (magicBall->IsDead())
		{
			continue;
		}

		// 魔法弾の位置を取得
		const Vector3& magicBallPosition = magicBall->GetPosition();

		// XZ平面上の距離を計算
		const float distanceX = playerPosition.x - magicBallPosition.x;

		const float distanceZ = playerPosition.z - magicBallPosition.z;

		// 距離の2乗を計算
		const float distanceSquared = distanceX * distanceX + distanceZ * distanceZ;

		// 当たり判定半径の合計
		const float radius = player_->GetRadius() + magicBall->GetRadius();

		// 円同士が重なっていたら命中
		if (distanceSquared <= radius * radius)
		{
			// プレイヤーにダメージを与える
			player_->OnDamage();

			// 命中した魔法弾を消滅させる
			magicBall->SetDead();
		}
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

	// 消滅した魔法弾を削除
	for (auto it = magicBalls_.begin(); it != magicBalls_.end();)
	{
		if ((*it)->IsDead())
		{
			delete *it;
			it = magicBalls_.erase(it);
		} 
		else
		{
			++it;
		}
	}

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

	// プレイヤーと高速・突進型の敵との当たり判定
	for (ShieldEnemy* shieldEnemy : shieldEnemies_) 
	{
		// 倒された敵は判定しない
		if (shieldEnemy->IsDead()) 
		{
			continue;
		}

		// 敵の現在位置を取得
		const Vector3& enemyPosition = shieldEnemy->GetPosition();

		// XZ平面上の距離を計算
		const float distanceX = playerPosition.x - enemyPosition.x;

		const float distanceZ = playerPosition.z - enemyPosition.z;

		const float distanceSquared = distanceX * distanceX + distanceZ * distanceZ;

		// プレイヤーと敵の当たり判定半径の合計
		const float radius = player_->GetRadius() + shieldEnemy->GetRadius();

		// 円同士が重なっていたら接触
		if (distanceSquared <= radius * radius)
		{
			// 接触状態を記録
			isPlayerColliding_ = true;

			// プレイヤーにダメージを与える
			player_->OnDamage();

			break;
		}
	}

	// 魔法型の敵とプレイヤーの当たり判定
	for (MagicEnemy* magicEnemy : magicEnemies_)
	{
		// 撃破済みの敵は判定しない
		if (magicEnemy->IsDead())
		{
			continue;
		}

		// 魔法型の敵の位置を取得
		const Vector3& enemyPosition = magicEnemy->GetPosition();

		// XZ平面上の距離を計算
		const float distanceX = playerPosition.x - enemyPosition.x;

		const float distanceZ = playerPosition.z - enemyPosition.z;

		// 距離の2乗を計算
		const float distanceSquared = distanceX * distanceX + distanceZ * distanceZ;

		// 当たり判定半径の合計
		const float radius = player_->GetRadius() + magicEnemy->GetRadius();

		// 接触している場合
		if (distanceSquared <= radius * radius)
		{
			// 接触フラグを立てる
			isPlayerColliding_ = true;

			// プレイヤーにダメージを与える
			player_->OnDamage();

			break;
		}
	}

	// クロスボウ選択中、使用回数が残っていてクールタイムが終了していれば連射可能
	if (currentWeapon_ == WeaponType::kCrossbow && input->IsPressMouse(0) && crossbowShotTimer_ == 0 && crossbowUses_ > 0)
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

			// クロスボウの使用回数を1消費
			--crossbowUses_;

			// クロスボウの発射SEを再生
			Audio::GetInstance()->PlayWave(shotSEHandle_, false, 0.4f);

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
			// 倒されている敵や今回の剣攻撃で被弾済みの敵は判定しない
			if (enemy->IsDead() || enemy->IsHitBySword())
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
				// 被弾フラグを設定
				enemy->SetHitBySword(true);

				// ダメージを与える
				enemy->OnDamage(kSwordDamage);

				// 撃破した場合のみパーティクルを生成
				if (enemy->IsDead())
				{
					SpawnDeathParticles(enemy->GetPosition());
				}

				continue;
			}

			// 敵への方向を正規化
			const float distance = std::sqrt(distanceSquared);

			const float dirX = dx / distance;
			const float dirZ = dz / distance;

			// 内積で正面方向との角度を判定
			const float dot = forward.x * dirX + forward.z * dirZ;

			// 扇形の範囲内ならダメージを与える
			if (dot >= cosHalfAngle) 
			{
				// 被弾フラグを設定
				enemy->SetHitBySword(true);

				// ダメージを与える
				enemy->OnDamage(kSwordDamage);

				// 撃破した場合のみパーティクルを生成
				if (enemy->IsDead())
				{
					SpawnDeathParticles(enemy->GetPosition());
				}
			}
		}

		// 遠距離型の敵との当たり判定
		for (ArrowEnemy* arrowEnemy : arrowEnemies_) 
		{
			// 倒された敵は判定しない
			if (arrowEnemy->IsDead() || arrowEnemy->IsHitBySword()) 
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
				// 剣による被弾状態を記録
				arrowEnemy->SetHitBySword(true);

				// 敵にダメージを与える
				arrowEnemy->OnDamage(kSwordDamage);

				// 撃破した場合のみパーティクルを生成
				if (arrowEnemy->IsDead()) 
				{
					SpawnDeathParticles(arrowEnemy->GetPosition());
				}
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
				// 剣による被弾状態を記録
				arrowEnemy->SetHitBySword(true);

				// 敵にダメージを与える
				arrowEnemy->OnDamage(kSwordDamage);

				// 撃破した場合のみパーティクルを生成
				if (arrowEnemy->IsDead())
				{
					SpawnDeathParticles(arrowEnemy->GetPosition());
				}
			}
		}

		// 剣とボスの当たり判定
		for (BossEnemy* bossEnemy : bossEnemies_)
		{
			// 死亡済み、または今回の攻撃で被弾済み
			if (bossEnemy->IsDead() || bossEnemy->IsHitBySword()) 
			{
				continue;
			}

			// ボスへの方向を求める
			Vector3 directionToBoss = bossEnemy->GetPosition() - swordPlayerPosition;

			directionToBoss.y = 0.0f;

			// ボスまでの距離
			const float distance = Length(directionToBoss);

			// 攻撃範囲
			const float attackRange = kSwordAttackRange + bossEnemy->GetRadius();

			// 攻撃範囲外なら判定しない
			if (distance > attackRange)
			{
				continue;
			}

			// 攻撃が命中したか
			bool isHit = false;

			// ほぼ同じ位置にいる場合
			if (distance <= 0.01f) 
			{
				isHit = true;
			}
			else
			{
				// 方向ベクトルを正規化
				directionToBoss = Normalize(directionToBoss);

				// 剣の攻撃方向との内積を求める
				const float dot = Dot(forward, directionToBoss);

				// 扇状の攻撃範囲内か判定
				if (dot >= cosHalfAngle)
				{
					isHit = true;
				}
			}

			// 攻撃が命中した場合
			if (isHit) 
			{
				// 今回の攻撃で被弾したことを記録
				bossEnemy->SetHitBySword(true);

				// ボスにダメージを与える
				bossEnemy->OnDamage(kSwordDamage);

				// ボスを倒した場合
				if (bossEnemy->IsDead()) 
				{
					SpawnDeathParticles(bossEnemy->GetPosition());
				}
			}
		}

		// 剣と高速・突進型の敵との当たり判定
		for (ShieldEnemy* shieldEnemy : shieldEnemies_)
		{
			// 倒された敵は判定しない
			if (shieldEnemy->IsDead() || shieldEnemy->IsHitBySword()) 
			{
				continue;
			}

			// プレイヤーから敵への方向を求める
			Vector3 directionToEnemy = shieldEnemy->GetPosition() - swordPlayerPosition;

			// XZ平面上で判定する
			directionToEnemy.y = 0.0f;

			// 敵までの距離を求める
			const float distance = Length(directionToEnemy);

			// 敵の半径を含めた攻撃範囲
			const float attackRange = kSwordAttackRange + shieldEnemy->GetRadius();

			// 攻撃範囲外の敵は判定しない
			if (distance > attackRange) 
			{
				continue;
			}

			bool isHit = false;

			// プレイヤーと敵がほぼ同じ位置にいる場合
			if (distance <= 0.01f)
			{
				isHit = true;
			}
			else 
			{
				// 敵への方向を正規化
				directionToEnemy = Normalize(directionToEnemy);

				// 剣の攻撃方向との内積を求める
				const float dot = Dot(forward, directionToEnemy);

				// 扇形の攻撃範囲内にいるか判定
				if (dot >= cosHalfAngle) 
				{
					isHit = true;
				}
			}

			// 攻撃が命中した場合
			if (isHit) 
			{
				// 剣による被弾状態を記録
				shieldEnemy->SetHitBySword(true);

				// 敵にダメージを与える
				shieldEnemy->OnDamage(kSwordDamage);

				// 撃破した場合のみパーティクルを生成
				if (shieldEnemy->IsDead())
				{
					SpawnDeathParticles(shieldEnemy->GetPosition());
				}
			}
		}

		// 剣の通常攻撃と魔法型の敵の当たり判定
		for (MagicEnemy* magicEnemy : magicEnemies_)
		{
			if (magicEnemy->IsDead() || magicEnemy->IsHitBySword()) 
			{
				continue;
			}

			// プレイヤーから敵への方向
			Vector3 directionToEnemy = magicEnemy->GetPosition() - swordPlayerPosition;

			directionToEnemy.y = 0.0f;

			// 敵までの距離
			const float distance = Length(directionToEnemy);

			// 攻撃範囲
			const float attackRange = kSwordAttackRange + magicEnemy->GetRadius();

			// 攻撃範囲外の場合
			if (distance > attackRange)
			{
				continue;
			}

			bool isHit = false;

			// 敵とほぼ同じ位置にいる場合
			if (distance <= 0.01f)
			{
				isHit = true;
			}
			else 
			{
				// 方向を正規化
				directionToEnemy = Normalize(directionToEnemy);

				// 攻撃方向との内積を求める
				const float dot = Dot(forward, directionToEnemy);

				// 扇形の攻撃範囲内か判定
				if (dot >= cosHalfAngle)
				{
					isHit = true;
				}
			}

			// 命中した場合
			if (isHit)
			{
				// 剣による被弾状態を記録
				magicEnemy->SetHitBySword(true);

				// 敵にダメージを与える
				magicEnemy->OnDamage(kSwordDamage);

				// 撃破した場合のみパーティクルを生成
				if (magicEnemy->IsDead())
				{
					SpawnDeathParticles(magicEnemy->GetPosition());
				}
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

				// 敵にダメージを与える
				enemy->OnDamage(kCrossbowDamage);

				// 撃破した場合のみパーティクルを生成
				if (enemy->IsDead())
				{
					SpawnDeathParticles(enemy->GetPosition());
				}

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

				// 遠距離型の敵にダメージを与える
				arrowEnemy->OnDamage(kCrossbowDamage);

				// 撃破した場合のみパーティクルを生成
				if (arrowEnemy->IsDead())
				{
					SpawnDeathParticles(arrowEnemy->GetPosition());
				}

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

		// 既に消滅した弾は判定しない
		if (bullet->IsDead())
		{
			continue;
		}

		// 弾と高速・突進型の敵との当たり判定
		for (ShieldEnemy* shieldEnemy : shieldEnemies_) 
		{
			// 倒された敵は判定しない
			if (shieldEnemy->IsDead()) 
			{
				continue;
			}

			// 弾と敵の位置を取得
			const Vector3& bulletPosition = bullet->GetPosition();
			const Vector3& enemyPosition = shieldEnemy->GetPosition();

			// XZ平面上の距離を計算
			const float distanceX = bulletPosition.x - enemyPosition.x;
			const float distanceZ = bulletPosition.z - enemyPosition.z;

			const float distanceSquared = distanceX * distanceX + distanceZ * distanceZ;

			// 当たり判定半径の合計
			const float radius = bullet->GetRadius() + shieldEnemy->GetRadius();

			// 円同士が重なっていたら命中
			if (distanceSquared <= radius * radius)
			{
				// 弾を消滅させる
				bullet->SetDead();

				// 高速・突進型の敵にダメージを与える
				shieldEnemy->OnDamage(kCrossbowDamage);

				// 撃破した場合のみパーティクルを生成
				if (shieldEnemy->IsDead()) 
				{
					SpawnDeathParticles(shieldEnemy->GetPosition());
				}

				// この弾の判定を終了
				break;
			}
		}

		// 既に消滅した弾は判定しない
		if (bullet->IsDead()) {
			continue;
		}

		// クロスボウの弾と魔法型の敵の当たり判定
		for (MagicEnemy* magicEnemy : magicEnemies_)
		{
			// 撃破済みの敵は判定しない
			if (magicEnemy->IsDead())
			{
				continue;
			}

			const Vector3& bulletPosition = bullet->GetPosition();

			const Vector3& enemyPosition = magicEnemy->GetPosition();

			// XZ平面上の距離を計算
			const float distanceX = bulletPosition.x - enemyPosition.x;

			const float distanceZ = bulletPosition.z - enemyPosition.z;

			const float distanceSquared = distanceX * distanceX + distanceZ * distanceZ;

			// 当たり判定半径の合計
			const float radius = bullet->GetRadius() + magicEnemy->GetRadius();

			// 命中判定
			if (distanceSquared <= radius * radius)
			{
				// 弾を消滅させる
				bullet->SetDead();

				// 魔法型の敵にダメージを与える
				magicEnemy->OnDamage(kCrossbowDamage);

				// 撃破した場合のみパーティクルを生成
				if (magicEnemy->IsDead()) 
				{
					SpawnDeathParticles(magicEnemy->GetPosition());
				}

				// この弾の判定を終了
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

	// 撃破されたボスを削除
	for (auto it = bossEnemies_.begin(); it != bossEnemies_.end();) 
	{
		if ((*it)->IsDead()) 
		{
			// 撃破数を加算
			++killCount_;

			// ボス撃破スコアを加算
			score_ += kBossEnemyScore;

			// ボスのメモリを解放
			delete *it;

			// リストから削除
			it = bossEnemies_.erase(it);
		}
		else
		{
			++it;
		}
	}

	// 撃破された高速・突進型の敵を削除
	for (auto it = shieldEnemies_.begin(); it != shieldEnemies_.end();) 
	{
		// 敵が倒されている場合
		if ((*it)->IsDead())
		{
			// 撃破数を加算
			++killCount_;

			// スコアを加算
			score_ += kShieldEnemyScore;

			// 回復アイテムのドロップ判定
			TrySpawnHealItem((*it)->GetPosition());

			// 敵のメモリを解放
			delete *it;

			// リストから削除
			it = shieldEnemies_.erase(it);
		}
		else
		{
			// 次の敵へ進む
			++it;
		}
	}

	// 撃破された魔法型の敵を削除
	for (auto it = magicEnemies_.begin(); it != magicEnemies_.end();)
	{
		// 撃破されている場合
		if ((*it)->IsDead()) 
		{
			// 撃破数を加算
			++killCount_;

			// スコアを加算
			score_ += kMagicEnemyScore;

			// 回復アイテムのドロップ判定
			TrySpawnHealItem((*it)->GetPosition());

			// 魔法型の敵を解放
			delete *it;

			// リストから削除
			it = magicEnemies_.erase(it);
		}
		else 
		{
			++it;
		}
	}

	// 敵を撃破した場合にSEを再生
	if (killCount_ > previousKillCount) 
	{
		Audio::GetInstance()->PlayWave(enemyDefeatSEHandle_, false, 0.4f);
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

	// ゲームオーバーの文字を画面中央より上に配置
	gameOverWorldTransform_.translation_ = 
	{
	    playerPosition.x,
	    11.0f,
	    playerPosition.z - 1.5f,
	};

	// ワールド行列を更新
	gameOverWorldTransform_.matWorld_ = MakeScaleMatrix(gameOverWorldTransform_.scale_) * MakeRotateXMatrix(gameOverWorldTransform_.rotation_.x) *
	                                    MakeRotateYMatrix(gameOverWorldTransform_.rotation_.y) * MakeRotateZMatrix(gameOverWorldTransform_.rotation_.z) *
	                                    MakeTranslateMatrix(gameOverWorldTransform_.translation_);

	gameOverWorldTransform_.TransferMatrix();

	// リトライ案内を画面中央より下に配置
	retryWorldTransform_.translation_ = 
	{
	    playerPosition.x,
	    8.5f,
	    playerPosition.z - 8.5f,
	};

	// ワールド行列を更新
	retryWorldTransform_.matWorld_ = MakeScaleMatrix(retryWorldTransform_.scale_) * MakeRotateXMatrix(retryWorldTransform_.rotation_.x) * MakeRotateYMatrix(retryWorldTransform_.rotation_.y) *
	                                 MakeRotateZMatrix(retryWorldTransform_.rotation_.z) * MakeTranslateMatrix(retryWorldTransform_.translation_);

	retryWorldTransform_.TransferMatrix();

	// タイトルに戻るための操作案内を配置
	backTitleWordWorldTransform_.translation_ = {playerPosition.x, 8.0f, playerPosition.z - 11.0f};

	// ワールド行列を更新
	backTitleWordWorldTransform_.matWorld_ = MakeScaleMatrix(backTitleWordWorldTransform_.scale_) * MakeRotateXMatrix(backTitleWordWorldTransform_.rotation_.x) *
	                                         MakeRotateYMatrix(backTitleWordWorldTransform_.rotation_.y) * MakeRotateZMatrix(backTitleWordWorldTransform_.rotation_.z) *
	                                         MakeTranslateMatrix(backTitleWordWorldTransform_.translation_);

	// GPUに転送
	backTitleWordWorldTransform_.TransferMatrix();

	// ゲームオーバー画面の背景を配置
	gameOverBackgroundWorldTransform_.translation_ = 
	{
	    playerPosition.x,
	    8.0f,
	    playerPosition.z - 5.5f,
	};

	// 背景のワールド行列を更新
	gameOverBackgroundWorldTransform_.matWorld_ = MakeScaleMatrix(gameOverBackgroundWorldTransform_.scale_) * MakeRotateXMatrix(gameOverBackgroundWorldTransform_.rotation_.x) *
	                                              MakeRotateYMatrix(gameOverBackgroundWorldTransform_.rotation_.y) * MakeRotateZMatrix(gameOverBackgroundWorldTransform_.rotation_.z) *
	                                              MakeTranslateMatrix(gameOverBackgroundWorldTransform_.translation_);

	gameOverBackgroundWorldTransform_.TransferMatrix();

	// 最終スコアの文字を配置
	finalScoreWordWorldTransform_.translation_ = 
	{
	    playerPosition.x,
	    11.0f,
	    playerPosition.z - 4.5f,
	};

	// 最終スコアの文字のワールド行列を更新
	finalScoreWordWorldTransform_.matWorld_ = MakeScaleMatrix(finalScoreWordWorldTransform_.scale_) * MakeRotateXMatrix(finalScoreWordWorldTransform_.rotation_.x) *
	                                          MakeRotateYMatrix(finalScoreWordWorldTransform_.rotation_.y) * MakeRotateZMatrix(finalScoreWordWorldTransform_.rotation_.z) *
	                                          MakeTranslateMatrix(finalScoreWordWorldTransform_.translation_);

	finalScoreWordWorldTransform_.TransferMatrix();

	// ゲームオーバー時の最終スコアを更新
	if (player_->GetHP() <= 0) 
	{
		// ハイスコアを上回った場合は記録を更新
		if (score_ > highScore_)
		{
			highScore_ = score_;
			isNewRecord_ = true;

			// ハイスコアをファイルに保存
			SaveHighScore();
		}

		// 表示するスコアを8桁以内に制限
		int finalDisplayScore = std::clamp(score_, 0, 99999999);

		// スコアを文字列に変換
		const std::string finalScoreString = std::to_string(finalDisplayScore);

		// 表示する桁数を取得
		finalScoreDigitCount_ = static_cast<int>(finalScoreString.size());

		// 数字の大きさと間隔
		const float finalNumberScale = 0.75f;
		const float finalNumberSpacing = 1.1f;

		// 最終スコアの数字を配置
		for (int i = 0; i < finalScoreDigitCount_; ++i)
		{
			// 文字を数字に変換
			finalScoreDigits_[i] = finalScoreString[i] - '0';

			// ワールド変換を取得
			WorldTransform& transform = finalScoreNumberWorldTransforms_[i];

			// 数字の大きさ
			transform.scale_ = {finalNumberScale, finalNumberScale, finalNumberScale};

			// 中央揃えにするためのX座標の補正
			const float finalScoreOffsetX = (static_cast<float>(i) - static_cast<float>(finalScoreDigitCount_ - 1) * 0.5f) * finalNumberSpacing;

			// FINAL SCOREの文字より下に配置
			transform.translation_ = {playerPosition.x + finalScoreOffsetX, 10.5f, playerPosition.z - 6.0f};

			// ワールド行列を更新
			transform.matWorld_ = MakeScaleMatrix(transform.scale_) * MakeRotateXMatrix(transform.rotation_.x) * MakeRotateYMatrix(transform.rotation_.y) * MakeRotateZMatrix(transform.rotation_.z) *
			                      MakeTranslateMatrix(transform.translation_);

			// GPUに転送
			transform.TransferMatrix();
		}

		// ハイスコアの文字を配置
		highScoreWordWorldTransform_.translation_ = {playerPosition.x - 3.0f, 9.5f, playerPosition.z - 8.0f};

		// ハイスコアの文字のワールド行列を更新
		highScoreWordWorldTransform_.matWorld_ = MakeScaleMatrix(highScoreWordWorldTransform_.scale_) * MakeRotateXMatrix(highScoreWordWorldTransform_.rotation_.x) *
		                                         MakeRotateYMatrix(highScoreWordWorldTransform_.rotation_.y) * MakeRotateZMatrix(highScoreWordWorldTransform_.rotation_.z) *
		                                         MakeTranslateMatrix(highScoreWordWorldTransform_.translation_);

		highScoreWordWorldTransform_.TransferMatrix();

		// ハイスコアを8桁以内に制限
		const int highDisplayScore = std::clamp(highScore_, 0, 99999999);

		// ハイスコアを文字列に変換
		const std::string highScoreString = std::to_string(highDisplayScore);

		// 表示桁数を取得
		highScoreDigitCount_ = static_cast<int>(highScoreString.size());

		// 数字の間隔
		const float highScoreNumberSpacing = 0.8f;

		// ハイスコアの数字を配置
		for (int i = 0; i < highScoreDigitCount_; ++i)
		{
			// 文字を数字に変換
			highScoreDigits_[i] = highScoreString[i] - '0';

			// ワールド変換を取得
			WorldTransform& highScoreTransform = highScoreNumberWorldTransforms_[i];

			// 数字の中央揃え
			const float highScoreOffsetX = (static_cast<float>(i) - static_cast<float>(highScoreDigitCount_ - 1) * 0.5f) * highScoreNumberSpacing;

			// HIGH SCOREの文字の右側に配置
			highScoreTransform.translation_ = {playerPosition.x + 3.0f + highScoreOffsetX, 9.5f, playerPosition.z - 8.0f};

			// ワールド行列を更新
			highScoreTransform.matWorld_ = MakeScaleMatrix(highScoreTransform.scale_) * MakeRotateXMatrix(highScoreTransform.rotation_.x) * MakeRotateYMatrix(highScoreTransform.rotation_.y) *
			                               MakeRotateZMatrix(highScoreTransform.rotation_.z) * MakeTranslateMatrix(highScoreTransform.translation_);

			highScoreTransform.TransferMatrix();
		}

		// ハイスコアを更新した場合
		if (isNewRecord_)
		{
			// NEW RECORDの文字を配置
			newRecordWorldTransform_.translation_ = {playerPosition.x, 8.8f, playerPosition.z - 9.1f};

			// ワールド行列を更新
			newRecordWorldTransform_.matWorld_ = MakeScaleMatrix(newRecordWorldTransform_.scale_) * MakeRotateXMatrix(newRecordWorldTransform_.rotation_.x) *
			                                     MakeRotateYMatrix(newRecordWorldTransform_.rotation_.y) * MakeRotateZMatrix(newRecordWorldTransform_.rotation_.z) *
			                                     MakeTranslateMatrix(newRecordWorldTransform_.translation_);

			newRecordWorldTransform_.TransferMatrix();
		}

	}

    // 武器UIの位置と使用回数を更新
	UpdateWeaponUI();

	// 武器の使用回数確認用UI
//	DrawWeaponDebugUI();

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
			// 衝撃波によるダメージを与える
			enemy->OnDamage(kShieldShockwaveDamage);

			// 撃破した場合のみパーティクルを生成
			if (enemy->IsDead())
			{
				SpawnDeathParticles(enemy->GetPosition());
			}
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
			// 衝撃波によるダメージを与える
			arrowEnemy->OnDamage(kShieldShockwaveDamage);

			// 撃破した場合のみパーティクルを生成
			if (arrowEnemy->IsDead()) 
			{
				SpawnDeathParticles(arrowEnemy->GetPosition());
			}
		}
	}

	// ボスと衝撃波の当たり判定
	for (BossEnemy* bossEnemy : bossEnemies_) 
	{
		// 倒されたボスは判定しない
		if (bossEnemy->IsDead())
		{
			continue;
		}

		// ボスの位置を取得
		const Vector3& bossPosition = bossEnemy->GetPosition();

		// XZ平面上の距離を計算
		const float distanceX = bossPosition.x - position.x;
		const float distanceZ = bossPosition.z - position.z;

		const float distanceSquared = distanceX * distanceX + distanceZ * distanceZ;

		// 衝撃波とボスの当たり判定半径の合計
		const float radius = kShieldShockwaveRadius + bossEnemy->GetRadius();

		// 衝撃波の範囲内にボスが存在する場合
		if (distanceSquared <= radius * radius) 
		{
			// ボスにダメージを与える
			bossEnemy->OnDamage(kShieldShockwaveDamage);

			// ボスを倒した場合
			if (bossEnemy->IsDead()) 
			{
				SpawnDeathParticles(bossEnemy->GetPosition());
			}
		}
	}

	// 衝撃波と高速・突進型の敵との当たり判定
	for (ShieldEnemy* shieldEnemy : shieldEnemies_) 
	{
		// 倒された敵は判定しない
		if (shieldEnemy->IsDead())
		{
			continue;
		}

		// 敵の位置を取得
		const Vector3& enemyPosition = shieldEnemy->GetPosition();

		// 衝撃波の中心から敵までの距離を計算
		const float distanceX = enemyPosition.x - position.x;

		const float distanceZ = enemyPosition.z - position.z;

		const float distanceSquared = distanceX * distanceX + distanceZ * distanceZ;

		// 衝撃波と敵の当たり判定半径の合計
		const float radius = kShieldShockwaveRadius + shieldEnemy->GetRadius();

		// 衝撃波の範囲内にいる場合
		if (distanceSquared <= radius * radius) 
		{
			// 衝撃波によるダメージを与える
			shieldEnemy->OnDamage(kShieldShockwaveDamage);

			// 撃破した場合のみパーティクルを生成
			if (shieldEnemy->IsDead()) 
			{
				SpawnDeathParticles(shieldEnemy->GetPosition());
			}
		}
	}

	// 盾の衝撃波と魔法型の敵の当たり判定
	for (MagicEnemy* magicEnemy : magicEnemies_)
	{
		if (magicEnemy->IsDead())
		{
			continue;
		}

		const Vector3& enemyPosition = magicEnemy->GetPosition();

		const float distanceX = enemyPosition.x - position.x;

		const float distanceZ = enemyPosition.z - position.z;

		const float distanceSquared = distanceX * distanceX + distanceZ * distanceZ;

		const float radius = kShieldShockwaveRadius + magicEnemy->GetRadius();

		if (distanceSquared <= radius * radius)
		{
			// 衝撃波によるダメージを与える
			magicEnemy->OnDamage(kShieldShockwaveDamage);

			// 撃破した場合のみパーティクルを生成
			if (magicEnemy->IsDead()) 
			{
				SpawnDeathParticles(magicEnemy->GetPosition());
			}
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
	// タイトル画面への帰還要求をリセット
	isBackToTitleRequested_ = false;

	// リトライ要求をリセット
	isRetryRequested_ = false;

	player_->Reset();

	// リセット後のプレイヤーの位置に床を再配置
	UpdateFieldTiles();

	// 武器UIの位置を更新
	UpdateWeaponUI();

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

	// 既存の高速・突進型の敵をすべて削除
	for (ShieldEnemy* shieldEnemy : shieldEnemies_)
	{
		delete shieldEnemy;
	}
	shieldEnemies_.clear();

	// 魔法型の敵を削除
	for (MagicEnemy* magicEnemy : magicEnemies_)
	{
		delete magicEnemy;
	}

	magicEnemies_.clear();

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

	// 魔法弾を削除
	for (MagicBall* magicBall : magicBalls_)
	{
		delete magicBall;
	}

	magicBalls_.clear();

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

	// 通常型の敵の出現タイマーをリセット
	enemySpawnTimer_ = 0;

	// 遠距離型の敵の出現タイマーをリセット
	arrowEnemySpawnTimer_ = 0;

	// 高速・突進型の敵の出現タイマーを初期化
	shieldEnemySpawnTimer_ = 0;

	// 魔法型の敵の出現タイマーをリセット
	magicEnemySpawnTimer_ = 0;

	// ボスの出現タイマーをリセット
	bossEnemySpawnTimer_ = 0;

	// ボスの累計出現回数をリセット
	bossSpawnCount_ = 0;

	// 敵の累計HP増加量をリセット
	enemyHPBonus_ = 0;

	// プレイヤーの接触フラグをリセット
	isPlayerColliding_ = false;

	// 武器をクロスボウに戻す
	currentWeapon_ = WeaponType::kCrossbow;

	// 各武器の使用回数を初期化
	crossbowUses_ = kCrossbowMaxUses;
	swordUses_ = kSwordMaxUses;
	shieldUses_ = kShieldMaxUses;

	// 各武器の回復タイマーを初期化
	crossbowRecoveryTimer_ = 0;
	swordRecoveryTimer_ = 0;
	shieldRecoveryTimer_ = 0;

	// 保存されているハイスコアを読み込む
	LoadHighScore();

	// ハイスコア更新フラグを初期化
	isNewRecord_ = false;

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

	// ハイスコア更新フラグを初期化
	isNewRecord_ = false;

	// 生存時間ボーナスの獲得回数をリセット
	survivalBonusCount_ = 0;
}

void GameScene::Draw()
{
	// 3Dオブジェクトの描画開始
	Model::PreDraw();

	// フィールドの描画
	// すべての床タイルを描画
	for (int z = 0; z < kFieldTileCountZ; ++z) 
	{
		for (int x = 0; x < kFieldTileCountX; ++x) 
		{
			fieldModel_->Draw(fieldWorldTransforms_[z][x], camera_);
		}
	}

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

	// 魔法弾を描画
	for (MagicBall* magicBall : magicBalls_) 
	{
		magicBall->Draw(camera_);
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

	// 高速・突進型の敵を描画
	for (ShieldEnemy* shieldEnemy : shieldEnemies_)
	{
		shieldEnemy->Draw(camera_);
	}

	// 魔法型の敵を描画
	for (MagicEnemy* magicEnemy : magicEnemies_) 
	{
		magicEnemy->Draw(camera_);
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

	// 武器UIの背景パネルを描画
	for (int i = 0; i < kWeaponUICount; ++i) 
	{
		weaponUIBaseModel_->Draw(weaponUIBaseWorldTransforms_[i], camera_);
	}

	// クロスボウのアイコンを描画
	crossbowModel_->Draw(weaponUIIconWorldTransforms_[0], camera_);

	// 剣のアイコンを描画
	swordModel_->Draw(weaponUIIconWorldTransforms_[1], camera_);

	// 盾のアイコンを描画
	shieldModel_->Draw(weaponUIIconWorldTransforms_[2], camera_);

	// 選択中の武器に対応する外枠を描画
	switch (currentWeapon_) 
	{
	case WeaponType::kCrossbow:
		weaponUIFrameModel_->Draw(weaponUIFrameWorldTransforms_[0], camera_);
		break;

	case WeaponType::kSword:
		weaponUIFrameModel_->Draw(weaponUIFrameWorldTransforms_[1], camera_);
		break;

	case WeaponType::kShield:
		weaponUIFrameModel_->Draw(weaponUIFrameWorldTransforms_[2], camera_);
		break;
	}

	// 武器UIのキー番号を描画
	for (int i = 0; i < kWeaponUICount; ++i) 
	{
		numberModels_[i + 1]->Draw(weaponUIKeyNumberWorldTransforms_[i], camera_);
	}

	// 武器UIの使用回数を描画
	for (int i = 0; i < kWeaponUICount; ++i) 
	{
		for (int j = 0; j < weaponUIUsesCharCounts_[i]; ++j)
		{
			// 表示する文字を取得
			const int character = weaponUIUsesCharacters_[i][j];

			// スラッシュの場合
			if (character == 10)
			{
				slashModel_->Draw(weaponUIUsesWorldTransforms_[i][j], camera_);
			}
			// 数字の場合
			else 
			{
				numberModels_[character]->Draw(weaponUIUsesWorldTransforms_[i][j], camera_);
			}
		}
	}

	// 武器の回復ゲージ背景を描画
	for (int i = 0; i < kWeaponUICount; ++i)
	{
		weaponRecoveryBarBaseModel_->Draw(weaponRecoveryBarBaseWorldTransforms_[i], camera_);
	}

	// 武器の回復ゲージを描画
	for (int i = 0; i < kWeaponUICount; ++i)
	{
		// 回復進行度が0の場合は描画しない
		if (weaponRecoveryBarWorldTransforms_[i].scale_.x <= 0.0f) 
		{
			continue;
		}

		weaponRecoveryBarModel_->Draw(weaponRecoveryBarWorldTransforms_[i], camera_);
	}

	// HPが0ならゲームオーバー画面を表示
	if (player_->GetHP() <= 0) 
	{
		// 背景を描画
		gameOverBackgroundModel_->Draw(gameOverBackgroundWorldTransform_, camera_);

		// GAME OVERの文字を描画
		gameOverModel_->Draw(gameOverWorldTransform_, camera_);

		// FINAL SCOREの文字を描画
		finalScoreWordModel_->Draw(finalScoreWordWorldTransform_, camera_);

		// 最終スコアの数字を描画
		for (int i = 0; i < finalScoreDigitCount_; ++i)
		{
			numberModels_[finalScoreDigits_[i]]->Draw(finalScoreNumberWorldTransforms_[i], camera_);
		}

		// ハイスコアの文字を描画
		highScoreWordModel_->Draw(highScoreWordWorldTransform_, camera_);

		// ハイスコアの数字を描画
		for (int i = 0; i < highScoreDigitCount_; ++i) 
		{
			numberModels_[highScoreDigits_[i]]->Draw(highScoreNumberWorldTransforms_[i], camera_);
		}

		// ハイスコアを更新した場合のみ表示
		if (isNewRecord_) 
		{
			newRecordModel_->Draw(newRecordWorldTransform_, camera_);
		}

		// リトライ案内を描画
		retryModel_->Draw(retryWorldTransform_, camera_);

		// タイトルに戻るための操作案内を描画
		backTitleWordModel_->Draw(backTitleWordWorldTransform_, camera_);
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

	// 魔法弾を解放
	for (MagicBall* magicBall : magicBalls_)
	{
		delete magicBall;
	}

	magicBalls_.clear();

	// 魔法弾のモデルを解放
	delete magicBallModel_;

	// すべての敵を削除
	for (Enemy* enemy : enemies_)
	{
		delete enemy;
	}
	enemies_.clear();

	// 敵のモデルを解放
	delete enemyModel_;
	enemyModel_ = nullptr;

	// 高速・突進型の敵をすべて解放
	for (ShieldEnemy* shieldEnemy : shieldEnemies_) 
	{
		delete shieldEnemy;
	}
	shieldEnemies_.clear();

	// 高速・突進型の敵のモデルを解放
	delete shieldEnemyModel_;
	shieldEnemyModel_ = nullptr;

	// 魔法型の敵を解放
	for (MagicEnemy* magicEnemy : magicEnemies_)
	{
		delete magicEnemy;
	}

	magicEnemies_.clear();

	// 魔法型の敵のモデルを解放
	delete magicEnemyModel_;

	// 杖のモデルを解放
	delete magicLodModel_;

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

	// 武器UIの背景パネルモデルを解放
	delete weaponUIBaseModel_;
	weaponUIBaseModel_ = nullptr;

	// 武器UIの選択枠モデルを解放
	delete weaponUIFrameModel_;
	weaponUIFrameModel_ = nullptr;

	// スラッシュのモデルを解放
	delete slashModel_;
	slashModel_ = nullptr;

	// 回復ゲージ用モデルを解放
	delete weaponRecoveryBarModel_;
	weaponRecoveryBarModel_ = nullptr;

	// 回復ゲージ背景用モデルを解放
	delete weaponRecoveryBarBaseModel_;
	weaponRecoveryBarBaseModel_ = nullptr;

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

	// 最終スコアの文字モデルを解放
	delete finalScoreWordModel_;

	// ゲームオーバー画面の背景モデルを解放
	delete gameOverBackgroundModel_;

	// ハイスコアの文字モデルを解放
	delete highScoreWordModel_;

	// NEW RECORDの文字モデルを解放
	delete newRecordModel_;

	// タイトルに戻るための操作案内モデルを解放
	delete backTitleWordModel_;

}

void GameScene::CheckSwordStepCollision(const Vector3& startPosition, const Vector3& endPosition)
{
	// 踏み込みの移動方向
	Vector3 stepVector = endPosition - startPosition;
	stepVector.y = 0.0f;

	// 移動距離の2乗
	const float stepLengthSquared = Dot(stepVector, stepVector);

	// 移動していなければ判定しない
	if (stepLengthSquared <= 0.0001f)
	{
		return;
	}

	// 踏み込み経路と敵の当たり判定
	auto isHit = [&](const Vector3& enemyPosition, float enemyRadius) -> bool 
		{
		// 踏み込み開始位置から敵へのベクトル
		Vector3 toEnemy = enemyPosition - startPosition;
		toEnemy.y = 0.0f;

		// 線分上の最近接点を求めるための係数
		float t = Dot(toEnemy, stepVector) / stepLengthSquared;

		// 線分の範囲内に制限
		if (t < 0.0f) 
		{
			t = 0.0f;
		}
		else if (t > 1.0f) 
		{
			t = 1.0f;
		}

		// 踏み込み経路上の最近接点
		const Vector3 closestPoint = startPosition + stepVector * t;

		// 敵と最近接点の距離
		const float dx = enemyPosition.x - closestPoint.x;

		const float dz = enemyPosition.z - closestPoint.z;

		const float distanceSquared = dx * dx + dz * dz;

		// 当たり判定半径の合計
		const float radius = kSwordStepAttackRadius + enemyRadius;

		return distanceSquared <= radius * radius;
	};

	// 通常型の敵との当たり判定
	for (Enemy* enemy : enemies_) 
	{
		// 撃破済み・被弾済みの敵は判定しない
		if (enemy->IsDead() || enemy->IsHitBySword())
		{
			continue;
		}

		if (isHit(enemy->GetPosition(), enemy->GetRadius()))
		{
			// 被弾フラグを設定
			enemy->SetHitBySword(true);

			// ダメージを与える
			enemy->OnDamage(kSwordDamage);

			// 撃破した場合のみパーティクルを生成
			if (enemy->IsDead())
			{
				SpawnDeathParticles(enemy->GetPosition());
			}
		}
	}

	// 遠距離型の敵との当たり判定
	for (ArrowEnemy* arrowEnemy : arrowEnemies_)
	{
		// 撃破済み・被弾済みの敵は判定しない
		if (arrowEnemy->IsDead() || arrowEnemy->IsHitBySword()) 
		{
			continue;
		}

		// 踏み込み攻撃の範囲内にいる場合
		if (isHit(arrowEnemy->GetPosition(), arrowEnemy->GetRadius()))
		{
			arrowEnemy->SetHitBySword(true);
			arrowEnemy->OnDamage(kSwordDamage);

			// 撃破した場合のみパーティクルを生成
			if (arrowEnemy->IsDead())
			{
				SpawnDeathParticles(arrowEnemy->GetPosition());
			}
		}
	}

	// ボスとの当たり判定
	for (BossEnemy* bossEnemy : bossEnemies_)
	{
		// 死亡済み、または今回の攻撃で被弾済み
		if (bossEnemy->IsDead() || bossEnemy->IsHitBySword())
		{
			continue;
		}

		if (isHit(bossEnemy->GetPosition(), bossEnemy->GetRadius())) 
		{
			// 今回の剣攻撃で被弾したことを記録
			bossEnemy->SetHitBySword(true);

			// ボスにダメージを与える
			bossEnemy->OnDamage(kSwordDamage);

			// ボスを倒した場合
			if (bossEnemy->IsDead())
			{
				SpawnDeathParticles(bossEnemy->GetPosition());
			}
		}
	}

	// 踏み込み攻撃と高速・突進型の敵との当たり判定
	// 高速・突進型の敵との当たり判定
	for (ShieldEnemy* shieldEnemy : shieldEnemies_)
	{
		// 撃破済み・被弾済みの敵は判定しない
		if (shieldEnemy->IsDead() || shieldEnemy->IsHitBySword()) 
		{
			continue;
		}

		// 踏み込み攻撃の範囲内にいる場合
		if (isHit(shieldEnemy->GetPosition(), shieldEnemy->GetRadius()))
		{
			shieldEnemy->SetHitBySword(true);
			shieldEnemy->OnDamage(kSwordDamage);

			// 撃破した場合のみパーティクルを生成
			if (shieldEnemy->IsDead()) 
			{
				SpawnDeathParticles(shieldEnemy->GetPosition());
			}
		}
	}

	// 剣の踏み込みと魔法型の敵の当たり判定
	for (MagicEnemy* magicEnemy : magicEnemies_) 
	{
		// 撃破済み・被弾済みの敵は判定しない
		if (magicEnemy->IsDead() || magicEnemy->IsHitBySword())
		{
			continue;
		}

		// 踏み込み攻撃の範囲内にいる場合
		if (isHit(magicEnemy->GetPosition(), magicEnemy->GetRadius()))
		{
			magicEnemy->SetHitBySword(true);
			magicEnemy->OnDamage(kSwordDamage);

			// 撃破した場合のみパーティクルを生成
			if (magicEnemy->IsDead())
			{
				SpawnDeathParticles(magicEnemy->GetPosition());
			}
		}
	}
}

// 非装備中の武器の使用回数を回復する
void GameScene::UpdateWeaponRecovery() 
{
	// クロスボウの回復処理
	if (currentWeapon_ != WeaponType::kCrossbow && crossbowUses_ < kCrossbowMaxUses) 
	{
		++crossbowRecoveryTimer_;

		if (crossbowRecoveryTimer_ >= kCrossbowRecoveryInterval)
		{
			// 使用回数を1回復
			++crossbowUses_;

			// 回復タイマーをリセット
			crossbowRecoveryTimer_ = 0;
		}
	}

	// 剣の回復処理
	if (currentWeapon_ != WeaponType::kSword && swordUses_ < kSwordMaxUses) 
	{
		++swordRecoveryTimer_;

		if (swordRecoveryTimer_ >= kSwordRecoveryInterval)
		{
			// 使用回数を1回復
			++swordUses_;

			// 回復タイマーをリセット
			swordRecoveryTimer_ = 0;
		}
	}

	// 盾の回復処理
	if (currentWeapon_ != WeaponType::kShield && shieldUses_ < kShieldMaxUses)
	{
		++shieldRecoveryTimer_;

		if (shieldRecoveryTimer_ >= kShieldRecoveryInterval) 
		{
			// 使用回数を1回復
			++shieldUses_;

			// 回復タイマーをリセット
			shieldRecoveryTimer_ = 0;
		}
	}
}

// 武器の使用回数確認用UI
void GameScene::DrawWeaponDebugUI()
{
#ifdef USE_IMGUI

	// ImGuiのコンテキストが存在するか確認
	if (ImGui::GetCurrentContext() == nullptr)
	{
		return;
	}

	// ImGuiのフレーム数を確認
	const int imguiFrameCount = ImGui::GetFrameCount();

	// 確認用
	if (imguiFrameCount == 0)
	{
		return;
	}

	ImGui::Begin("Weapon Status");

	// 現在装備している武器を表示
	switch (currentWeapon_)
	{
	case WeaponType::kCrossbow:
		ImGui::Text("Current Weapon : Crossbow");
		break;

	case WeaponType::kSword:
		ImGui::Text("Current Weapon : Sword");
		break;

	case WeaponType::kShield:
		ImGui::Text("Current Weapon : Shield");
		break;
	}

	ImGui::Separator();

	// クロスボウの使用回数
	ImGui::Text("Crossbow : %d / %d", crossbowUses_, kCrossbowMaxUses);

	ImGui::ProgressBar(static_cast<float>(crossbowUses_) / static_cast<float>(kCrossbowMaxUses));

	// クロスボウの回復状況
	ImGui::Text("Recovery");

	ImGui::ProgressBar(static_cast<float>(crossbowRecoveryTimer_) / static_cast<float>(kCrossbowRecoveryInterval));

	if (crossbowUses_ >= kCrossbowMaxUses)
	{
		ImGui::Text("Full");
	} 
	else if (currentWeapon_ == WeaponType::kCrossbow)
	{
		ImGui::Text("Equipped - Recovery Paused");
	}
	else 
	{
		ImGui::Text("Recovering");
	}

	ImGui::Separator();

	// 剣の使用回数
	ImGui::Text("Sword : %d / %d", swordUses_, kSwordMaxUses);

	ImGui::ProgressBar(static_cast<float>(swordUses_) / static_cast<float>(kSwordMaxUses));

	// 剣の回復状況
	ImGui::Text("Recovery");

	ImGui::ProgressBar(static_cast<float>(swordRecoveryTimer_) / static_cast<float>(kSwordRecoveryInterval));

	if (swordUses_ >= kSwordMaxUses)
	{
		ImGui::Text("Full");
	}
	else if (currentWeapon_ == WeaponType::kSword) 
	{
		ImGui::Text("Equipped - Recovery Paused");
	}
	else
	{
		ImGui::Text("Recovering");
	}

	ImGui::Separator();

	// 盾の使用回数
	ImGui::Text("Shield : %d / %d", shieldUses_, kShieldMaxUses);

	ImGui::ProgressBar(static_cast<float>(shieldUses_) / static_cast<float>(kShieldMaxUses));

	// 盾の回復状況
	ImGui::Text("Recovery");

	ImGui::ProgressBar(static_cast<float>(shieldRecoveryTimer_) / static_cast<float>(kShieldRecoveryInterval));

	if (shieldUses_ >= kShieldMaxUses)
	{
		ImGui::Text("Full");
	}
	else if (currentWeapon_ == WeaponType::kShield)
	{
		ImGui::Text("Equipped - Recovery Paused");
	}
	else 
	{
		ImGui::Text("Recovering");
	}

	ImGui::End();

#endif
}

void GameScene::UpdateFieldTiles()
{
	// プレイヤーの現在位置を取得
	const Vector3& position = player_->GetPosition();

	// プレイヤーがいるタイルの座標を計算
	const int centerTileX = static_cast<int>(std::floor((position.x + kFieldTileSizeX * 0.5f) / kFieldTileSizeX));

	const int centerTileZ = static_cast<int>(std::floor((position.z + kFieldTileSizeZ * 0.5f) / kFieldTileSizeZ));

	// 中心タイルが変化していなければ更新しない
	if (centerTileX == fieldCenterTileX_ && centerTileZ == fieldCenterTileZ_)
	{
		return;
	}

	// 中心タイルの座標を更新
	fieldCenterTileX_ = centerTileX;
	fieldCenterTileZ_ = centerTileZ;

	// プレイヤーの周囲に床タイルを再配置
	for (int z = 0; z < kFieldTileCountZ; ++z) 
	{
		for (int x = 0; x < kFieldTileCountX; ++x)
		{
			// 床タイルのワールド変換を取得
			WorldTransform& transform = fieldWorldTransforms_[z][x];

			// タイルの配置座標を計算
			const int tileX = fieldCenterTileX_ + x - kFieldTileCountX / 2;
			const int tileZ = fieldCenterTileZ_ + z - kFieldTileCountZ / 2;

			// 床タイルの位置を更新
			transform.translation_ = {static_cast<float>(tileX) * kFieldTileSizeX, -0.5f, static_cast<float>(tileZ) * kFieldTileSizeZ};

			// ワールド行列を更新
			transform.matWorld_ = MakeScaleMatrix(transform.scale_) * MakeRotateXMatrix(transform.rotation_.x) * MakeRotateYMatrix(transform.rotation_.y) * MakeRotateZMatrix(transform.rotation_.z) *
			                      MakeTranslateMatrix(transform.translation_);

			// GPUへ転送
			transform.TransferMatrix();

		}
	}
}

void GameScene::UpdateWeaponUI()
{
	// プレイヤーの現在位置を取得
	const Vector3& position = player_->GetPosition();

	// 武器UIの配置設定
	const float kWeaponUISpacing = 3.5f;
	const float kWeaponUIHeight = 4.0f;
	const float kWeaponUIOffsetZ = -14.0f;

	// 各武器の現在の使用可能回数
	const int currentUses[kWeaponUICount] = {crossbowUses_, swordUses_, shieldUses_};

	// 各武器の最大使用回数
	const int maxUses[kWeaponUICount] = {kCrossbowMaxUses, kSwordMaxUses, kShieldMaxUses};

	// 3種類の武器UIの位置を更新
	for (int i = 0; i < kWeaponUICount; ++i)
	{
		// 背景パネルのワールド変換を取得
		WorldTransform& transform = weaponUIBaseWorldTransforms_[i];

		// 画面中央を基準とした横方向の位置
		const float offsetX = static_cast<float>(i - 1) * kWeaponUISpacing;

		// プレイヤーの位置を基準に配置
		transform.translation_ = {position.x + offsetX, kWeaponUIHeight, position.z + kWeaponUIOffsetZ};

		// 背景パネルのワールド行列を更新
		transform.matWorld_ = MakeScaleMatrix(transform.scale_) * MakeRotateXMatrix(transform.rotation_.x) * MakeRotateYMatrix(transform.rotation_.y) * MakeRotateZMatrix(transform.rotation_.z) *
		                      MakeTranslateMatrix(transform.translation_);

		// GPUへ転送
		transform.TransferMatrix();

		// 武器アイコンのワールド変換を取得
		WorldTransform& iconTransform = weaponUIIconWorldTransforms_[i];

		// 武器ごとのアイコン位置の調整
		const Vector3 iconOffsets[kWeaponUICount] =
		{
		    {1.5f,  0.5f, -1.4f}, // クロスボウ
		    {0.1f,  0.5f, 0.2f }, // 剣
		    {-0.2f, 0.5f, 0.1f }  // 盾
		};

		// 背景パネルを基準に武器アイコンを配置
		iconTransform.translation_ = transform.translation_ + iconOffsets[i];

		// 武器アイコンのワールド行列を更新
		iconTransform.matWorld_ = MakeScaleMatrix(iconTransform.scale_) * MakeRotateXMatrix(iconTransform.rotation_.x) * MakeRotateYMatrix(iconTransform.rotation_.y) *
		                          MakeRotateZMatrix(iconTransform.rotation_.z) * MakeTranslateMatrix(iconTransform.translation_);

		// GPUへ転送
		iconTransform.TransferMatrix();

		// 選択枠のワールド変換を取得
		WorldTransform& frameTransform = weaponUIFrameWorldTransforms_[i];

		// 背景パネルよりもわずかに高い位置に配置
		frameTransform.translation_ = {transform.translation_.x, transform.translation_.y + 0.1f, transform.translation_.z};

		// 選択枠のワールド行列を更新
		frameTransform.matWorld_ = MakeScaleMatrix(frameTransform.scale_) * MakeRotateXMatrix(frameTransform.rotation_.x) * MakeRotateYMatrix(frameTransform.rotation_.y) *
		                           MakeRotateZMatrix(frameTransform.rotation_.z) * MakeTranslateMatrix(frameTransform.translation_);

		// GPUへ転送
		frameTransform.TransferMatrix();

		// キー番号のワールド変換を取得
		WorldTransform& keyNumberTransform = weaponUIKeyNumberWorldTransforms_[i];

		// 背景パネルの左上に配置
		keyNumberTransform.translation_ = {transform.translation_.x - 1.0f, transform.translation_.y + 0.3f, transform.translation_.z + 1.0f};

		// キー番号のワールド行列を更新
		keyNumberTransform.matWorld_ = MakeScaleMatrix(keyNumberTransform.scale_) * MakeRotateXMatrix(keyNumberTransform.rotation_.x) * MakeRotateYMatrix(keyNumberTransform.rotation_.y) *
		                               MakeRotateZMatrix(keyNumberTransform.rotation_.z) * MakeTranslateMatrix(keyNumberTransform.translation_);

		// GPUへ転送
		keyNumberTransform.TransferMatrix();

		// 使用回数の表示文字数
		int charCount = 0;

		// 現在の使用回数が2桁の場合は十の位を追加
		if (currentUses[i] >= 10)
		{
			weaponUIUsesCharacters_[i][charCount] = currentUses[i] / 10;

			++charCount;
		}

		// 現在の使用回数の一の位を追加
		weaponUIUsesCharacters_[i][charCount] = currentUses[i] % 10;

		++charCount;

		// 区切り記号のスラッシュを追加
		weaponUIUsesCharacters_[i][charCount] = 10;

		++charCount;

		// 最大使用回数が2桁の場合は十の位を追加
		if (maxUses[i] >= 10)
		{
			weaponUIUsesCharacters_[i][charCount] = maxUses[i] / 10;

			++charCount;
		}

		// 最大使用回数の一の位を追加
		weaponUIUsesCharacters_[i][charCount] = maxUses[i] % 10;

		++charCount;

		// 表示する文字数を保存
		weaponUIUsesCharCounts_[i] = charCount;

		// 使用回数の文字間隔
		const float kUsesCharSpacing = 0.45f;

		// 文字列全体が中央になるように開始位置を計算
		const float startOffsetX = -static_cast<float>(charCount - 1) * kUsesCharSpacing * 0.5f;

		// 使用回数の各文字の位置を更新
		for (int j = 0; j < charCount; ++j) 
		{
			WorldTransform& usesTransform = weaponUIUsesWorldTransforms_[i][j];

			// スラッシュかどうかを判定
			const bool isSlash = weaponUIUsesCharacters_[i][j] == 10;

			// スラッシュと数字で回転角度を分ける
			if (isSlash) 
			{
				// スラッシュの大きさを一時的に4倍にする
				usesTransform.scale_ = {1.3f, 1.3f, 1.3f};

				// 最初に一部が見えていた回転角度に戻す
				usesTransform.rotation_ = {4.7123890f, 3.1415927f, 0.0f};
			} 
			else
			{
				// 数字の大きさは維持する
				usesTransform.scale_ = {0.25f, 0.25f, 0.25f};

				usesTransform.rotation_ = {4.7123890f, 3.1415927f, 0.0f};
			}

			// 数字をスラッシュよりも手前に表示
			const float heightOffset = isSlash ? 0.3f : 0.4f;

			// 背景パネルの下部に配置
			usesTransform.translation_ = 
			{
			    transform.translation_.x + startOffsetX + static_cast<float>(j) * kUsesCharSpacing,

			    transform.translation_.y + heightOffset,

			    transform.translation_.z - 0.75f
			};

			// ワールド行列を更新
			usesTransform.matWorld_ = MakeScaleMatrix(usesTransform.scale_) * MakeRotateXMatrix(usesTransform.rotation_.x) * MakeRotateYMatrix(usesTransform.rotation_.y) *
			                          MakeRotateZMatrix(usesTransform.rotation_.z) * MakeTranslateMatrix(usesTransform.translation_);

			// GPUへ転送
			usesTransform.TransferMatrix();

			// 回復ゲージ背景のワールド変換を取得
			WorldTransform& recoveryBarBaseTransform = weaponRecoveryBarBaseWorldTransforms_[i];

			// 背景パネルの最下部に配置
			recoveryBarBaseTransform.translation_ = {transform.translation_.x, transform.translation_.y + 0.6f, transform.translation_.z - 1.2f};

			// ワールド行列を更新
			recoveryBarBaseTransform.matWorld_ = MakeScaleMatrix(recoveryBarBaseTransform.scale_) * MakeRotateXMatrix(recoveryBarBaseTransform.rotation_.x) *
			                                     MakeRotateYMatrix(recoveryBarBaseTransform.rotation_.y) * MakeRotateZMatrix(recoveryBarBaseTransform.rotation_.z) *
			                                     MakeTranslateMatrix(recoveryBarBaseTransform.translation_);

			// GPUへ転送
			recoveryBarBaseTransform.TransferMatrix();

			// 回復ゲージの進行度
			float recoveryRate = 0.0f;

			// 武器ごとの回復進行度を求める
			switch (i)
			{
			case 0:
				// クロスボウ
				if (crossbowUses_ >= kCrossbowMaxUses)
				{
					recoveryRate = 1.0f;
				}
				else 
				{
					recoveryRate = static_cast<float>(crossbowRecoveryTimer_) / static_cast<float>(kCrossbowRecoveryInterval);
				}
				break;

			case 1:
				// 剣
				if (swordUses_ >= kSwordMaxUses)
				{
					recoveryRate = 1.0f;
				}
				else
				{
					recoveryRate = static_cast<float>(swordRecoveryTimer_) / static_cast<float>(kSwordRecoveryInterval);
				}
				break;

			case 2:
				// 盾
				if (shieldUses_ >= kShieldMaxUses) 
				{
					recoveryRate = 1.0f;
				}
				else
				{
					recoveryRate = static_cast<float>(shieldRecoveryTimer_) / static_cast<float>(kShieldRecoveryInterval);
				}
				break;
			}

			// 進行度を0.0～1.0の範囲に制限
			recoveryRate = std::clamp(recoveryRate, 0.0f, 1.0f);

			// 回復ゲージのワールド変換を取得
			WorldTransform& recoveryBarTransform = weaponRecoveryBarWorldTransforms_[i];

			// 回復進行度に応じて横幅を変更
			recoveryBarTransform.scale_ = {recoveryBarBaseTransform.scale_.x * recoveryRate, recoveryBarBaseTransform.scale_.y, recoveryBarBaseTransform.scale_.z};

			// 左端を固定するためのX座標の補正
			const float recoveryBarOffsetX = recoveryBarBaseTransform.scale_.x * (1.0f - recoveryRate);

			// 回復ゲージの位置を設定
			recoveryBarTransform.translation_ = {recoveryBarBaseTransform.translation_.x - recoveryBarOffsetX, recoveryBarBaseTransform.translation_.y + 0.1f, recoveryBarBaseTransform.translation_.z};

			// ワールド行列を更新
			recoveryBarTransform.matWorld_ = MakeScaleMatrix(recoveryBarTransform.scale_) * MakeRotateXMatrix(recoveryBarTransform.rotation_.x) * MakeRotateYMatrix(recoveryBarTransform.rotation_.y) *
			                                 MakeRotateZMatrix(recoveryBarTransform.rotation_.z) * MakeTranslateMatrix(recoveryBarTransform.translation_);

			// GPUへ転送
			recoveryBarTransform.TransferMatrix();
		}
	}
}

// ハイスコアの読み込み
void GameScene::LoadHighScore()
{
	// ハイスコアの初期値
	highScore_ = 0;

	// ファイルを開く
	std::ifstream file("HighScore.txt");

	// ファイルが存在しない場合
	if (!file.is_open()) 
	{
		return;
	}

	// ファイルからスコアを読み込む
	int loadedHighScore = 0;

	// 正常に読み込めた場合
	if (file >> loadedHighScore)
	{
		// 負の数でなければハイスコアに反映
		if (loadedHighScore >= 0)
		{
			highScore_ = loadedHighScore;
		}
	}
}

// ハイスコアの保存
void GameScene::SaveHighScore()
{
	// 保存用のファイルを開く
	std::ofstream file("HighScore.txt");

	// ファイルを開けなかった場合
	if (!file.is_open()) 
	{
		return;
	}

	// ハイスコアを書き込む
	file << highScore_;
}

// ゲームオーバー状態か取得
bool GameScene::IsGameOver() const 
{ 
	return player_->GetHP() <= 0; 
}

// 出現済みの全種類の敵のHPを増加させる
void GameScene::IncreaseAllEnemyHP() 
{
	// 累計HP増加量を増やす
	++enemyHPBonus_;

	// 通常型
	for (Enemy* enemy : enemies_) 
	{
		enemy->AddHP(1);
	}

	// 遠距離型
	for (ArrowEnemy* arrowEnemy : arrowEnemies_)
	{
		arrowEnemy->AddHP(1);
	}

	// 高速・突進型
	for (ShieldEnemy* shieldEnemy : shieldEnemies_)
	{
		shieldEnemy->AddHP(1);
	}

	// 魔法型
	for (MagicEnemy* magicEnemy : magicEnemies_)
	{
		magicEnemy->AddHP(1);
	}

	// ボス
	for (BossEnemy* bossEnemy : bossEnemies_)
	{
		bossEnemy->AddHP(1);
	}
}