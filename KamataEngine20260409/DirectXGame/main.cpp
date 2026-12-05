#include "GameScene.h"
#include "TitleScene.h"
#include "HowToPlayScene.h"
#include "Fade.h"
#include "KamataEngine.h"

using namespace KamataEngine;

// シーンの種類
enum class SceneType 
{
	kTitle,     // タイトル画面
	kHowToPlay, // 操作説明画面
	kGame,      // ゲームプレイ画面
};

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) 
{
	// エンジンの初期化
	KamataEngine::Initialize(L"LE2C_32_ヤマモト_マサヒロ");

	// DirectXCommonのインスタンス取得
	DirectXCommon* dxCommon = DirectXCommon::GetInstance();

	// Audioのインスタンス取得
	Audio* audio = Audio::GetInstance();

	#ifdef USE_IMGUI
	// ImGuiManagerのインスタンス取得
	ImGuiManager* imguiManager = ImGuiManager::GetInstance();
    #endif

	// ゲームシーンのインスタンス生成
	GameScene* gameScene = new GameScene();

	// ゲームシーンの初期化
	gameScene->Initialize();

	// タイトルシーンのインスタンス生成
	TitleScene* titleScene = new TitleScene();

	// タイトルシーンの初期化
	titleScene->Initialize();

	// 操作説明シーンのインスタンス生成
	HowToPlayScene* howToPlayScene = new HowToPlayScene();

	// 操作説明シーンの初期化
	howToPlayScene->Initialize();

	// フェードのインスタンス生成
	Fade* fade = new Fade();

	// フェードの初期化
	fade->Initialize();

	// Inputのインスタンス取得
	Input* input = Input::GetInstance();

	// 現在のシーン
	SceneType currentScene = SceneType::kTitle;

	// 遷移先のシーン
	SceneType nextScene = SceneType::kTitle;

	// フェード時間（秒）
	const float kFadeDuration = 0.5f;

	// フェードアウト中か
	bool isFadeOut = false;

	// フェードアウト後にリトライするか
	bool isRetry = false;

	// タイトルBGMの読み込み
	uint32_t titleBGMHandle = audio->LoadWave("BGM/Title.wav");

	// ゲームプレイBGMの読み込み
	uint32_t gameBGMHandle = audio->LoadWave("BGM/GamePlay.wav");

	// プレイヤー死亡SEの読み込み
	uint32_t playerDeathSEHandle = audio->LoadWave("SE/PlayerDeath.wav");

	// 決定SEの読み込み
	uint32_t selectSEHandle = audio->LoadWave("SE/Select.wav");

	// 現在再生中のBGMの再生ハンドル
	uint32_t bgmVoiceHandle = audio->PlayWave(titleBGMHandle, true, 0.3f);

	// BGMが再生中か
	bool isBGMPlaying = true;

	// ゲームオーバー時の音声処理が完了したか
	bool isGameOverSoundPlayed = false;

	// メインループ
	while (true)
	{
		// エンジンの更新
		if (KamataEngine::Update())
		{
			break;
		}

#ifdef USE_IMGUI
		// ImGui受付開始
		imguiManager->Begin();
#endif

		// フェードの更新
		fade->Update();

		// フェードアウトが完了した場合
		if (isFadeOut && fade->IsFinished()) 
		{
			// リトライする場合
			if (isRetry) 
			{
				// ゲーム状態を初期化
				gameScene->ResetGame();

				// リトライフラグをリセット
				isRetry = false;
			}
			// タイトル画面に戻る場合
			else if (nextScene == SceneType::kTitle)
			{
				// ゲーム状態を初期化
				gameScene->ResetGame();

				// タイトル画面のハイスコアを更新
				titleScene->RefreshHighScore();
			}

			// BGMが再生中の場合のみ停止
			if (isBGMPlaying) 
			{
				audio->StopWave(bgmVoiceHandle);
				isBGMPlaying = false;
			}

			// 遷移先に応じてBGMを再生
			if (nextScene == SceneType::kGame) 
			{
				// ゲームプレイBGMを再生
				bgmVoiceHandle = audio->PlayWave(gameBGMHandle, true, 0.3f);
				isBGMPlaying = true;
			}
			else if (nextScene == SceneType::kTitle)
			{
				// タイトルBGMを再生
				bgmVoiceHandle = audio->PlayWave(titleBGMHandle, true, 0.3f);
				isBGMPlaying = true;
			}

			// ゲームオーバー時の音声処理フラグをリセット
			isGameOverSoundPlayed = false;

			// シーンを切り替える
			currentScene = nextScene;

			// フェードアウト終了
			isFadeOut = false;

			// フェードインを開始
			fade->Start(Fade::Status::FadeIn, kFadeDuration);
		}

		// フェード中でなければシーンを更新
		if (!fade->IsFading())
		{
			// 現在のシーンに応じた更新処理
			switch (currentScene) 
			{
			case SceneType::kTitle:

				// タイトルシーンの更新
				titleScene->Update();

				// SPACEキーで操作説明画面へ
				if (input->TriggerKey(DIK_SPACE))
				{
					// 決定SEを再生
					audio->PlayWave(selectSEHandle, false, 0.5f);

					currentScene = SceneType::kHowToPlay;
				}

				break;

			case SceneType::kHowToPlay:

				// 操作説明シーンの更新
				howToPlayScene->Update();

				// SPACEキーでゲームプレイ画面への遷移を開始
				if (input->TriggerKey(DIK_SPACE))
				{
					// 決定SEを再生
					audio->PlayWave(selectSEHandle, false, 0.5f);

					// 遷移先を設定
					nextScene = SceneType::kGame;

					// フェードアウト中にする
					isFadeOut = true;

					// フェードアウトを開始
					fade->Start(Fade::Status::FadeOut, kFadeDuration);
				}

				break;

			case SceneType::kGame:

				// ゲームシーンの更新
				gameScene->Update();

				// ゲームオーバー時の音声処理
				if (gameScene->IsGameOver() && !isGameOverSoundPlayed) 
				{
					// BGMを停止
					if (isBGMPlaying)
					{
						audio->StopWave(bgmVoiceHandle);
						isBGMPlaying = false;
					}

					// プレイヤー死亡SEを再生
					audio->PlayWave(playerDeathSEHandle, false, 0.7f);

					// 音声処理を完了済みにする
					isGameOverSoundPlayed = true;
				}

				// タイトル画面への帰還要求を確認
				if (gameScene->IsBackToTitleRequested())
				{
					// 決定SEを再生
					audio->PlayWave(selectSEHandle, false, 0.5f);

					// 遷移先をタイトル画面に設定
					nextScene = SceneType::kTitle;

					// フェードアウト中にする
					isFadeOut = true;

					// フェードアウトを開始
					fade->Start(Fade::Status::FadeOut, kFadeDuration);
				}
				// リトライ要求を確認
				else if (gameScene->IsRetryRequested())
				{
					// 決定SEを再生
					audio->PlayWave(selectSEHandle, false, 0.5f);

					// 遷移先をゲームシーンに設定
					nextScene = SceneType::kGame;

					// リトライフラグを有効にする
					isRetry = true;

					// フェードアウト中にする
					isFadeOut = true;

					// フェードアウトを開始
					fade->Start(Fade::Status::FadeOut, kFadeDuration);
				}

				break;
			}
		}

#ifdef USE_IMGUI
		// ImGui受付終了
		imguiManager->End();
#endif

		// 描画開始
		dxCommon->PreDraw();

		// 現在のシーンに応じた描画処理
		switch (currentScene) 
		{
		case SceneType::kTitle:

			// タイトルシーンの描画
			titleScene->Draw();

			break;

		case SceneType::kHowToPlay:

			// 操作説明シーンの描画
			howToPlayScene->Draw();

			break;

		case SceneType::kGame:

			// ゲームシーンの描画
			gameScene->Draw();

			break;
		}

#ifdef USE_IMGUI
		// ImGuiの描画
		imguiManager->Draw();
#endif

		 // フェードの描画
		fade->Draw();

		// 描画終了
		dxCommon->PostDraw();
	}

	// ゲームシーンの解放
	delete gameScene;

	// nullptrの代入
	gameScene = nullptr;

	// タイトルシーンの解放
	delete titleScene;
	titleScene = nullptr;

	// 操作説明シーンの解放
	delete howToPlayScene;
	howToPlayScene = nullptr;

	// フェードの解放
	delete fade;
	fade = nullptr;

	// BGMが再生中の場合のみ停止
	if (isBGMPlaying) 
	{
		audio->StopWave(bgmVoiceHandle);
	}

	// エンジンの終了処理
	KamataEngine::Finalize();
	return 0;
}