#pragma once
#include "KamataEngine.h"
#include "Player.h"
#include "Bullet.h"
#include <list>
#include "Enemy.h"
#include "ArrowEnemy.h"
#include "EnemyArrow.h"
#include "DeathParticles.h"
#include "HealItem.h"
#include "ShieldShockwave.h"
#include "BossEnemy.h"
#include "ShieldEnemy.h"
#include "MagicEnemy.h"
#include "MagicBall.h"

// プレイヤーが使用する武器の種類
enum class WeaponType
{
	kCrossbow, // クロスボウ
	kSword,    // 剣
	kShield,   // 盾
};

// ゲームシーン
class GameScene
{
public:
	// 初期化
	void Initialize();

	// 更新
	void Update();

	// 描画
	void Draw();

	// 終了処理
	~GameScene();

	// タイトル画面に戻る要求があるか取得
	bool IsBackToTitleRequested() const { return isBackToTitleRequested_; }

	// リトライ要求があるか取得
	bool IsRetryRequested() const { return isRetryRequested_; }

	// ゲームオーバー状態か取得
	bool IsGameOver() const;

	// 新しくゲームを開始するための初期化
	void ResetGame() { Retry(); }

private:
	// 真上視点のカメラ
	KamataEngine::Camera camera_;

	// 仮フィールドのモデル
	KamataEngine::Model* fieldModel_ = nullptr;

	// 床タイルの配置枚数
	static constexpr int kFieldTileCountX = 7;
	static constexpr int kFieldTileCountZ = 7;

	// 床タイル1枚の大きさ（仮設定）
	static constexpr float kFieldTileSizeX = 10.0f;
	static constexpr float kFieldTileSizeZ = 10.0f;

	// 床タイルのワールド変換
	KamataEngine::WorldTransform fieldWorldTransforms_[kFieldTileCountZ][kFieldTileCountX];

	// 現在の床配置の中心となるタイル座標
	int fieldCenterTileX_ = 0;
	int fieldCenterTileZ_ = 0;

	// プレイヤーの位置に応じて床を再配置する
	void UpdateFieldTiles();

	// プレイヤーのモデル
	KamataEngine::Model* playerModel_ = nullptr;

	// プレイヤー
	Player* player_ = nullptr;

	// 弾のモデル
	KamataEngine::Model* bulletModel_ = nullptr;

	// 発射された弾を管理するリスト
	std::list<Bullet*> bullets_;

	// 敵のモデル
	KamataEngine::Model* enemyModel_ = nullptr;

	// 複数の敵を管理
	std::list<Enemy*> enemies_;

	// 遠距離型の敵のモデル
	KamataEngine::Model* arrowEnemyModel_ = nullptr;

	// 遠距離型の敵が装備する弓のモデル
	KamataEngine::Model* enemyBowModel_ = nullptr;

	// ボスのモデル
	KamataEngine::Model* bossEnemyModel_ = nullptr;

	// ボスのリスト
	std::list<BossEnemy*> bossEnemies_;

	// 高速・突進型の敵のモデル
	KamataEngine::Model* shieldEnemyModel_ = nullptr;

	// 高速・突進型の敵を管理するリスト
	std::list<ShieldEnemy*> shieldEnemies_;

	// 魔法型の敵の本体モデル
	KamataEngine::Model* magicEnemyModel_ = nullptr;

	// 魔法型の敵が装備する杖のモデル
	KamataEngine::Model* magicLodModel_ = nullptr;

	// 魔法型の敵のリスト
	std::list<MagicEnemy*> magicEnemies_;

	// 魔法弾のモデル
	KamataEngine::Model* magicBallModel_ = nullptr;

	// 魔法弾のリスト
	std::list<MagicBall*> magicBalls_;

	// 複数の遠距離型の敵を管理
	std::list<ArrowEnemy*> arrowEnemies_;

	// 敵が発射した矢を管理
	std::list<EnemyArrow*> enemyArrows_;

	// 撃破した敵の数
	int killCount_ = 0;

	// 現在のスコア
	int score_ = 0;

	// ハイスコア
	int highScore_ = 0;

	// 今回のプレイでハイスコアを更新したか
	bool isNewRecord_ = false;

	// ハイスコアの読み込み
	void LoadHighScore();

	// ハイスコアの保存
	void SaveHighScore();

	// 通常型の敵を倒した際の獲得スコア
	static constexpr int kNormalEnemyScore = 100;

	// 遠距離型の敵を倒した際の獲得スコア
	static constexpr int kArrowEnemyScore = 150;

	// ボスを倒した際の獲得スコア
	static constexpr int kBossEnemyScore = 1000;

	// 高速・突進型の敵の撃破スコア
	static constexpr int kShieldEnemyScore = 125;
	
	// 魔法型の敵の撃破スコア
	static constexpr int kMagicEnemyScore = 250;

	// 生存時間ボーナスの発生間隔（秒）
	static constexpr int kSurvivalBonusInterval = 30;

	// 生存時間ボーナスの基本獲得量
	static constexpr int kSurvivalBonusBase = 100;

	// 獲得済みの生存時間ボーナス回数
	int survivalBonusCount_ = 0;

	// 生存時間の計測用フレーム数
	int survivalFrameCount_ = 0;

	// 1秒あたりのフレーム数
	static constexpr int kFramesPerSecond = 60;

	// 数字モデル（0～9）
	KamataEngine::Model* numberModels_[10] = {nullptr};

	// KILLSの文字モデル
	KamataEngine::Model* killsWordModel_ = nullptr;

	// KILLSの文字モデルのワールド変換
	KamataEngine::WorldTransform killsWordWorldTransform_;

	// TIMEの文字モデル
	KamataEngine::Model* timeWordModel_ = nullptr;

	// TIMEの文字モデルのワールド変換
	KamataEngine::WorldTransform timeWordWorldTransform_;

	// SCOREの文字モデル
	KamataEngine::Model* scoreWordModel_ = nullptr;

	// SCOREの文字モデルのワールド変換
	KamataEngine::WorldTransform scoreWordWorldTransform_;

	// スコアの最大表示桁数
	static constexpr int kScoreDigits = 8;

	// スコアの数字モデルのワールド変換
	KamataEngine::WorldTransform scoreNumberWorldTransforms_[kScoreDigits];

	// コロンのモデル
	KamataEngine::Model* colonModel_ = nullptr;

	// コロンのワールド変換
	KamataEngine::WorldTransform colonWorldTransform_;

	// 生存時間の表示桁数（MM:SS）
	static constexpr int kTimeDigits = 4;

	// 生存時間の数字用ワールド変換
	KamataEngine::WorldTransform timeNumberWorldTransforms_[kTimeDigits];

	// 撃破数の最大表示桁数
	static constexpr int kKillCountDigits = 6;

	// 撃破数の各桁のワールド変換
	KamataEngine::WorldTransform killNumberWorldTransforms_[kKillCountDigits];

	// 敵の出現間隔（フレーム数）
	static constexpr int kEnemySpawnInterval = 15;

	// 敵の出現距離
	static constexpr float kEnemySpawnDistance = 15.0f;

	// 敵の出現タイマー
	int enemySpawnTimer_ = 0;

	// 遠距離型の敵の初期出現間隔（10秒）
	static constexpr int kArrowEnemySpawnInterval = 600;

	// 遠距離型の敵の最短出現間隔（3秒）
	static constexpr int kArrowEnemyMinSpawnInterval = 180;

	// 出現間隔を短縮する量（2秒）
	static constexpr int kArrowEnemySpawnIntervalReduction = 120;

	// 出現頻度が増加する時間間隔（秒）
	static constexpr int kArrowEnemyDifficultyInterval = 30;

	// 遠距離型の敵の出現タイマー
	int arrowEnemySpawnTimer_ = 0;

	// ボスの出現間隔（90秒）
	static constexpr int kBossEnemySpawnInterval = 90 * 60;

	// ボスの出現距離
	static constexpr float kBossEnemySpawnDistance = 20.0f;

	// ボスの出現タイマー
	int bossEnemySpawnTimer_ = 0;

	// ボスの累計出現回数
	int bossSpawnCount_ = 0;

	// 敵の累計HP増加量
	int enemyHPBonus_ = 0;

	// 出現済みの全種類の敵のHPを増加させる
	void IncreaseAllEnemyHP();

	// 高速・突進型の敵の初期出現間隔（15秒）
	static constexpr int kShieldEnemySpawnInterval = 900;

	// 高速・突進型の敵の最短出現間隔（1秒）
	static constexpr int kShieldEnemyMinSpawnInterval = 60;

	// 出現間隔の短縮量（2秒）
	static constexpr int kShieldEnemySpawnIntervalReduction = 120;

	// 難易度が上昇する間隔（30秒）
	static constexpr int kShieldEnemyDifficultyInterval = 30;

	// 高速・突進型の敵の出現タイマー
	int shieldEnemySpawnTimer_ = 0;

	// 魔法型の敵の初期出現間隔（20秒）
	static constexpr int kMagicEnemySpawnInterval = 1200;

	// 魔法型の敵の最短出現間隔（5秒）
	static constexpr int kMagicEnemyMinSpawnInterval = 300;

	// 出現間隔の短縮量（2秒）
	static constexpr int kMagicEnemySpawnIntervalReduction = 120;

	// 難易度上昇間隔（30秒）
	static constexpr int kMagicEnemyDifficultyInterval = 30;

	// 魔法型の敵の出現タイマー
	int magicEnemySpawnTimer_ = 0;

	// 敵とプレイヤーが接触しているか
	bool isPlayerColliding_ = false;

	// 敵撃破パーティクルのモデル
	KamataEngine::Model* deathParticleModel_ = nullptr;

	// 発生中の敵撃破パーティクル
	std::list<DeathParticles*> deathParticles_;

	// 敵撃破パーティクルを生成
	void SpawnDeathParticles(const KamataEngine::Vector3& position);

	// 回復アイテムのモデル
	KamataEngine::Model* healItemModel_ = nullptr;

	// 回復アイテムを管理するリスト
	std::list<HealItem*> healItems_;

	// 回復アイテムのドロップ確率（％）
	static constexpr int kHealItemDropRate = 1;

	// 回復アイテムのドロップ判定
	void TrySpawnHealItem(const KamataEngine::Vector3& position);

	// HPゲージのモデル
	KamataEngine::Model* hpBarModel_ = nullptr;

	// HPゲージの外枠モデル
	KamataEngine::Model* hpBarFrameModel_ = nullptr;

	// HPゲージのワールド変換
	KamataEngine::WorldTransform hpBarWorldTransform_;

	// HPゲージの外枠のワールド変換
	KamataEngine::WorldTransform hpBarFrameWorldTransform_;

	// プレイヤーの最大HP
	static constexpr int kMaxHP = 5;

	// HPゲージの最大時のZ方向のスケール
	static constexpr float kHPBarMaxScaleZ = 50.0f;

	// ゲームオーバー表示用モデル
	KamataEngine::Model* gameOverModel_ = nullptr;

	// ゲームオーバー表示用ワールドトランスフォーム
	KamataEngine::WorldTransform gameOverWorldTransform_;

	// ゲームを初期状態に戻す
	void Retry();

	// タイトル画面に戻る要求フラグ
	bool isBackToTitleRequested_ = false;

	// リトライ要求フラグ
	bool isRetryRequested_ = false;

	// リトライ案内表示用モデル
	KamataEngine::Model* retryModel_ = nullptr;

	// リトライ案内表示用ワールドトランスフォーム
	KamataEngine::WorldTransform retryWorldTransform_;

	// 最終スコアの文字モデル
	KamataEngine::Model* finalScoreWordModel_ = nullptr;

	// 最終スコアの文字のワールド変換
	KamataEngine::WorldTransform finalScoreWordWorldTransform_;

	// 最終スコアの数字の最大桁数
	static constexpr int kFinalScoreDigits = 8;

	// 最終スコアの数字のワールド変換
	KamataEngine::WorldTransform finalScoreNumberWorldTransforms_[kFinalScoreDigits];

	// 最終スコアの数字を格納する配列
	int finalScoreDigits_[kFinalScoreDigits] = {};

	// 最終スコアの表示桁数
	int finalScoreDigitCount_ = 1;

	// ハイスコアの文字モデル
	KamataEngine::Model* highScoreWordModel_ = nullptr;

	// ハイスコアの文字のワールド変換
	KamataEngine::WorldTransform highScoreWordWorldTransform_;

	// ハイスコアの最大表示桁数
	static constexpr int kHighScoreDigits = 8;

	// ハイスコアの数字のワールド変換
	KamataEngine::WorldTransform highScoreNumberWorldTransforms_[kHighScoreDigits];

	// ハイスコアの数字を格納する配列
	int highScoreDigits_[kHighScoreDigits] = {};

	// ハイスコアの表示桁数
	int highScoreDigitCount_ = 1;

	// ハイスコア更新時の文字モデル
	KamataEngine::Model* newRecordModel_ = nullptr;

	// ハイスコア更新時の文字のワールド変換
	KamataEngine::WorldTransform newRecordWorldTransform_;

	// タイトルに戻るための操作案内モデル
	KamataEngine::Model* backTitleWordModel_ = nullptr;

	// タイトルに戻るための操作案内のワールド変換
	KamataEngine::WorldTransform backTitleWordWorldTransform_;

	// ゲームオーバー画面の背景モデル
	KamataEngine::Model* gameOverBackgroundModel_ = nullptr;

	// ゲームオーバー画面の背景のワールド変換
	KamataEngine::WorldTransform gameOverBackgroundWorldTransform_;

	// クロスボウの発射SEのハンドル
	uint32_t shotSEHandle_ = 0;

	// 剣攻撃・盾投擲SEのハンドル
	uint32_t swingSEHandle_ = 0;

	// 武器切り替えSEのハンドル
	uint32_t weaponSelectSEHandle_ = 0;

	// 敵撃破SEのハンドル
	uint32_t enemyDefeatSEHandle_ = 0;

	// 回復アイテム取得SEのハンドル
	uint32_t healSEHandle_ = 0;

	// 現在選択している武器
	WeaponType currentWeapon_ = WeaponType::kCrossbow;

	// クロスボウのモデル
	KamataEngine::Model* crossbowModel_ = nullptr;

	// クロスボウのワールド変換
	KamataEngine::WorldTransform crossbowWorldTransform_;

	// クロスボウの発射間隔
	static constexpr int kCrossbowShotInterval = 20;

	// クロスボウの同時発射数
	static constexpr int kCrossbowBulletCount = 5;

	// クロスボウの矢の拡散角度（15度間隔）
	static constexpr float kCrossbowSpreadAngle = 0.2617994f;

	// クロスボウの発射クールタイム
	int crossbowShotTimer_ = 0;

	// 剣のモデル
	KamataEngine::Model* swordModel_ = nullptr;

	// 剣のワールド変換
	KamataEngine::WorldTransform swordWorldTransform_;

	// 剣の攻撃アニメーション時間
	static constexpr int kSwordAttackDuration = 15;

	// 剣の攻撃アニメーションタイマー
	int swordAttackTimer_ = 0;

	// 剣が攻撃中かどうか
	bool isSwordAttacking_ = false;

	// 剣を逆方向に振るかどうか
	bool isSwordReverseSwing_ = false;

	// 剣の攻撃距離
	static constexpr float kSwordAttackRange = 4.5f;

	// 剣の攻撃範囲の半角（105度）
	static constexpr float kSwordAttackHalfAngle = 1.8325957f;

	// 剣の踏み込み距離
	static constexpr float kSwordStepDistance = 5.0f;

	// 剣の踏み込み攻撃の半径
	static constexpr float kSwordStepAttackRadius = 1.0f;

	// 剣の踏み込み攻撃の当たり判定
	void CheckSwordStepCollision(const KamataEngine::Vector3& startPosition, const KamataEngine::Vector3& endPosition);

	// 剣の踏み込み時間（フレーム）
	static constexpr int kSwordStepDuration = 4;

	// 剣の踏み込み方向
	KamataEngine::Vector3 swordStepDirection_ = {0.0f, 0.0f, 1.0f};

	// 剣の踏み込み経過時間
	int swordStepTimer_ = 0;

	// 盾のモデル
	KamataEngine::Model* shieldModel_ = nullptr;

	// 盾のワールド変換
	KamataEngine::WorldTransform shieldWorldTransform_;

	// 盾の飛行状態
	enum class ShieldState
	{
		kEquipped,  // 装備中
		kFlying,    // 飛行中
		kReturning, // 帰還中
	};

	// 現在の盾の状態
	ShieldState shieldState_ = ShieldState::kEquipped;

	// 盾の飛行方向
	KamataEngine::Vector3 shieldDirection_ = {0.0f, 0.0f, 1.0f};

	// 盾の飛行速度
	static constexpr float kShieldFlySpeed = 0.5f;

	// 盾の帰還速度
	static constexpr float kShieldReturnSpeed = 0.7f;

	// 盾の最大飛行距離
	static constexpr float kShieldMaxDistance = 12.0f;

	// 盾を回収したと判定する距離
	static constexpr float kShieldCatchDistance = 0.5f;

	// 盾を投げた位置
	KamataEngine::Vector3 shieldThrowPosition_ = {0.0f, 0.0f, 0.0f};

	// 盾の飛行中の回転角度
	float shieldSpinAngle_ = 0.0f;

	// 盾の回転速度（1フレームあたりのラジアン）
	static constexpr float kShieldSpinSpeed = 0.2f;

	// 盾の攻撃判定半径
	static constexpr float kShieldAttackRadius = 1.5f;

	// 盾の衝撃波の攻撃判定半径
	static constexpr float kShieldShockwaveRadius = 4.0f;

	// 盾の衝撃波を発生させる
	void SpawnShieldShockwave(const KamataEngine::Vector3& position);

	// 衝撃波用モデル
	KamataEngine::Model* shieldShockwaveModel_ = nullptr;

	// 衝撃波のリスト
	std::list<ShieldShockwave*> shieldShockwaves_;

	// 武器ごとの攻撃力
	static constexpr int kCrossbowDamage = 1;
	static constexpr int kSwordDamage = 3;
	static constexpr int kShieldDamage = 2;
	static constexpr int kShieldShockwaveDamage = 3;

	// 各武器の最大使用回数
	static constexpr int kCrossbowMaxUses = 10;
	static constexpr int kSwordMaxUses = 5;
	static constexpr int kShieldMaxUses = 3;

	// 各武器の現在の使用可能回数
	int crossbowUses_ = kCrossbowMaxUses;
	int swordUses_ = kSwordMaxUses;
	int shieldUses_ = kShieldMaxUses;

	// 各武器の使用回数が1回復するまでの時間
	// 60FPSを基準とする
	static constexpr int kCrossbowRecoveryInterval = 48;
	static constexpr int kSwordRecoveryInterval = 72;
	static constexpr int kShieldRecoveryInterval = 120;

	// 各武器の使用回数の回復タイマー
	int crossbowRecoveryTimer_ = 0;
	int swordRecoveryTimer_ = 0;
	int shieldRecoveryTimer_ = 0;

	// 非装備中の武器の使用回数を回復する
	void UpdateWeaponRecovery();

	// 武器の使用回数確認用UI
	void DrawWeaponDebugUI();

	// 武器UIの表示数
	static constexpr int kWeaponUICount = 3;

	// 武器UIの背景パネルモデル
	KamataEngine::Model* weaponUIBaseModel_ = nullptr;

	// 武器UIの背景パネルのワールド変換
	KamataEngine::WorldTransform weaponUIBaseWorldTransforms_[kWeaponUICount];

	// 武器UIのアイコン用ワールド変換
	KamataEngine::WorldTransform weaponUIIconWorldTransforms_[kWeaponUICount];

	// 武器UIの選択枠モデル
	KamataEngine::Model* weaponUIFrameModel_ = nullptr;

	// 武器UIの選択枠のワールド変換
	KamataEngine::WorldTransform weaponUIFrameWorldTransforms_[kWeaponUICount];

	// 武器UIのキー番号用ワールド変換
	KamataEngine::WorldTransform weaponUIKeyNumberWorldTransforms_[kWeaponUICount];

	// 使用回数の区切り記号モデル
	KamataEngine::Model* slashModel_ = nullptr;

	// 使用回数の最大表示文字数（10/10）
	static constexpr int kWeaponUIUsesMaxChars = 5;

	// 使用回数表示用のワールド変換
	KamataEngine::WorldTransform weaponUIUsesWorldTransforms_[kWeaponUICount][kWeaponUIUsesMaxChars];

	// 表示する文字の番号（0～9は数字、10はスラッシュ）
	int weaponUIUsesCharacters_[kWeaponUICount][kWeaponUIUsesMaxChars] = {};

	// 武器ごとの表示文字数
	int weaponUIUsesCharCounts_[kWeaponUICount] = {};

	// 武器の回復ゲージ用モデル
	KamataEngine::Model* weaponRecoveryBarModel_ = nullptr;

	// 武器の回復ゲージ背景用モデル
	KamataEngine::Model* weaponRecoveryBarBaseModel_ = nullptr;

	// 回復ゲージのワールド変換
	KamataEngine::WorldTransform weaponRecoveryBarWorldTransforms_[kWeaponUICount];

	// 回復ゲージ背景のワールド変換
	KamataEngine::WorldTransform weaponRecoveryBarBaseWorldTransforms_[kWeaponUICount];

	// 武器UIの位置を更新する
	void UpdateWeaponUI();
};