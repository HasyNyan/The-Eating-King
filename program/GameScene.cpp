#include "GameScene.h"
#include"ResultScene.h"
#include "SceneManager.h"

void GameScene::Initialize()
{
	m_score = 0;
	m_playerEatenCount = 0;
	//現在のシステム時間を取得
	m_prevTime = GetNowHiPerformanceCount();

	// 3D描画の奥行き判定（Zバッファ）を有効化
	SetUseZBuffer3D(TRUE);
	SetWriteZBuffer3D(TRUE);

	// 3Dモデルが影で真っ黒にならないよう環境光を底上げする
	SetGlobalAmbientLight(GetColorF(0.6f, 0.6f, 0.6f, 1.0f));

	// 背景クリア色をクリーム系に設定
	SetBackgroundColor(220, 205, 180);


	//カメラの生成と初期化
	m_camera = std::make_unique<Camera>();
	m_camera->Initialize(VGet(0.0f, 11.0f, -18.0f), VGet(0.0f, 2.0f, 5.0f));

	//店内のステージの生成
	m_stage = std::make_unique<DinerStage>();
	m_stage->Initialize();

	//テーブルを生成
	m_table = std::make_unique <ContestTable>();
	m_table->Initialize();

	//ハンバーガー生成
	m_burger = std::make_unique<Burger>();
	m_burger -> Initialize();
	m_burger->SetTablePosition(m_table->GetGrabPos(0));
	m_burger->Reset(); //テーブル座標を反映して配膳開始

	//ライバルAIを2体生成
	m_competitors.clear();

	//CPU1
	auto cpu1 = std::make_unique<BurgerCompetitor>();
	cpu1->Initialize();//基底クラスの初期化
	cpu1->Setup("CPU-1(John)", m_table->GetGrabPos(1), 0.35f);
	m_competitors.push_back(std::move(cpu1));

	//CPU2
	auto cpu2 = std::make_unique<BurgerCompetitor>();
	cpu2->Initialize();//基底クラスの初期化
	cpu2->Setup("CPU-2(Mike)",m_table->GetGrabPos(2), 0.50f);
	m_competitors.push_back(std::move(cpu2));

	//CPUの完食数追跡用配列を初期化
	m_prevCpuEatenCounts.assign(m_competitors.size(), 0);

	//60秒タイマーを開始
	m_gameTimer = std::make_unique<GameTimer>();
	m_gameTimer->Start(60.0f);

}

void GameScene::Finalize()
{

}

void GameScene::Update()
{
	//実経過時間の算出
	float deltaTime = CalculateDeltaTime();
	//タイマー更新
	if (UpdateTimer(deltaTime))return;

	if (m_camera) 
	{
		m_camera->SetDeltaTime(deltaTime);
		m_camera->Update();
	}
	if (m_burger)
	{
		m_burger->SetDeltaTime(deltaTime);
		m_burger->Update();
	}
	UpdateCompetitors(deltaTime);

	//プレイヤーの入出力
	HandleInput();
}

float GameScene::CalculateDeltaTime()
{
	//現在のシステム時間を取得し、前フレームとの差分を秒単位に変換
	LONGLONG currentTime = GetNowHiPerformanceCount();
	float deltaTime = static_cast<float>(currentTime - m_prevTime) / 1000000.0f;
	m_prevTime = currentTime;
	//処理落ち・フリーズ対策
	if (deltaTime > 0.1f)deltaTime = 0.1f;
	return deltaTime;
}

bool GameScene::UpdateTimer(float deltaTime)
{
	if (!m_gameTimer)return false;
	m_gameTimer->Update(deltaTime);
	if (m_gameTimer->IsTimeUp())
	{
		m_sceneManager.ChangeScene<ResultScene>(m_score);
		return true;
	}
	return false;
}

void GameScene::UpdateCompetitors(float deltaTime)
{
	for (size_t i = 0; i < m_competitors.size(); ++i)
	{
		auto& competitor = m_competitors[i];
		if (competitor)
		{
			competitor->SetDeltaTime(deltaTime);
			competitor->Update();

			//前フレームより完食数が増えていたら、対象CPUのストックを1個減らす
			int currentEaten = competitor->GetEatenCount();
			if (currentEaten > m_prevCpuEatenCounts[i])
			{
				if (m_table)m_table->ConsumeStock(static_cast<int>(i) + 1);
				m_prevCpuEatenCounts[i] = currentEaten;
			}
		}
	}
}

void GameScene::HandleInput()
{
	if (!m_burger)return;

	//テーブルに置かれている時はSPACEキーで掴んで口元へ運ぶ
	if (m_burger->GetState() == BurgerState::OnTable)
	{
		if (PushHitKey(KEY_INPUT_SPACE))
		{
			m_burger->Grab();
			if (m_table)m_table->ConsumeStock(0);//プレイヤーのストック山から1個減らす
		}
	}
	//食事中の時はZキーで噛む
	else if (m_burger->GetState() == BurgerState::Eating)
	{
		if (PushHitKey(KEY_INPUT_Z))
		{
			TryBiteBurgerByRay();
		}
	}
	
	if (PushHitKey(KEY_INPUT_RETURN))
	{
		m_sceneManager.ChangeScene<ResultScene>(m_score);
	}
}

void GameScene::TryBiteBurgerByRay()
{
	if (!m_camera || !m_burger)return;

	//カメラ位置から注視点へのレイ(方向)を算出
	VECTOR camPos = m_camera->GetPosition();
	VECTOR camTarget = m_camera->GetTarget();
	VECTOR rayDir = VSub(camTarget, camPos);//カメラから注視点への方向

	//半径2の範囲でレイ噛みを実施
	int erasedCount = m_burger->BiteByRay(camPos, rayDir, PLAYER_BITE_RADIUS);
	if (erasedCount > 0)
	{
		//噛んだ瞬間にカメラを軽く揺らす
		m_camera->Shake(0.6f, 0.15f);

		//削れたボクセル数に応じたスコア加算
		int totalVoxels = m_burger->GetInitialVoxelCount();
		if (totalVoxels > 0)
		{
			float ratio = static_cast<float>(erasedCount) / static_cast<float>(totalVoxels);
			int gainedScore = static_cast<int>(std::round(ratio * SCORE_PER_BURGER));
			m_score += (gainedScore > 0) ? gainedScore : 1;//最低1点を保証
		}
		if (m_burger->IsEmpty())
		{
			m_playerEatenCount++;
			m_score += COMPLETE_BONUS;
			m_camera->Shake(1.2f, 0.25f);
			m_burger->Reset();
		}
	}
}
void GameScene::Draw()
{
	//カメラの設定を適用
	if (m_camera)m_camera->SetToDxLib();
	//店内背景描画
	if (m_stage)m_stage->Draw();
	//テーブルモデルの描画
	if (m_table) m_table->Draw();
	//バーガーモデルの描画
	if (m_burger)m_burger->Draw();
	//ライバルAIの更新
	for(auto& competitor : m_competitors)
	{
		if (competitor)competitor->Draw();
	}

	//UI表示
	DrawString(20, 20, "----- EATING CONTEST -----", COLOR_AQUA);
	DrawTimerUI();
	DrawFormatString(20, 80, COLOR_WHITE, "Player : %d Burgers (Score: %d)", m_playerEatenCount,m_score);

	int yOffset = 110;
	for (const auto& competitor : m_competitors)
	{
		if (competitor)
		{
			DrawFormatString(20, yOffset, COLOR_YELLOW, "%s :%d Burgers/ %.0f%% (Score: %d)",
				competitor->GetName().c_str(),
				competitor->GetEatenCount(),
				competitor->GetProgress() * 100.0f,
				competitor->GetScore()
			);
			yOffset += 25;
		}
	}
	//状態に応じた操作ガイド表示
	if (m_burger)
	{
		if (m_burger->GetState() == BurgerState::OnTable)
		{
			DrawString(20, yOffset + 20, "[SPACE]Key : Grab Burger!", COLOR_AQUA);
		}
		else if (m_burger->GetState() == BurgerState::Eating)
		{
			DrawString(20, yOffset + 20, "[Z] Key : Bite Burger", COLOR_WHITE); 
			DrawString(20, yOffset + 40, "Left Drag : Rotate Burger", COLOR_WHITE);
		}
	}
	
	DrawString(20, yOffset + 60, "[ENTER] Key : Finish", COLOR_YELLOW);
}

void GameScene::DrawTimerUI() const
{
	if (!m_gameTimer)return;
	DrawFormatString(20, 50, COLOR_YELLOW, "TIME LEFT : %2d sec", m_gameTimer->GetRemainingSeconds());
}
