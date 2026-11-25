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

private:
	// 真上視点のカメラ
	KamataEngine::Camera camera_;

	// 仮フィールドのモデル
	KamataEngine::Model* fieldModel_ = nullptr;

	// 仮フィールドのワールド変換
	KamataEngine::WorldTransform fieldWorldTransform_;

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

	// 複数の遠距離型の敵を管理
	std::list<ArrowEnemy*> arrowEnemies_;

	// 敵が発射した矢を管理
	std::list<EnemyArrow*> enemyArrows_;

	// 撃破した敵の数
	int killCount_ = 0;

	// 現在のスコア
	int score_ = 0;

	// 通常型の敵を倒した際の獲得スコア
	static constexpr int kNormalEnemyScore = 100;

	// 遠距離型の敵を倒した際の獲得スコア
	static constexpr int kArrowEnemyScore = 150;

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

	// リトライ案内表示用モデル
	KamataEngine::Model* retryModel_ = nullptr;

	// リトライ案内表示用ワールドトランスフォーム
	KamataEngine::WorldTransform retryWorldTransform_;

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

};