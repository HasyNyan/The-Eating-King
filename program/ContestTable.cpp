#include"ContestTable.h"

ContestTable::~ContestTable()
{
	if (m_burgerModelHandle != -1)
	{
		MV1DeleteModel(m_burgerModelHandle);
		m_burgerModelHandle = -1;
	}
}

void ContestTable::Initialize()
{	
	// ストック描画用のバーガーモデル
	if (m_burgerModelHandle == -1)
	{
		m_burgerModelHandle = MV1LoadModel("Assets/Models/hamburger/hambuger.mv1");
	}
	if (m_burgerModelHandle != -1)
	{
		MV1SetScale(m_burgerModelHandle, VGet(BURGER_SCALE, BURGER_SCALE, BURGER_SCALE));
	}
	for (int i = 0; i < 3; ++i)
	{
		m_stockCounts[i] = INITIAL_STOCK_COUNT;
	}
}

void ContestTable::ConsumeStock(int laneIndex)
{
	if (laneIndex < 0 || laneIndex >= 3)return;

	if (m_stockCounts[laneIndex] > 0)
	{
		m_stockCounts[laneIndex]--;
	}
}

void ContestTable::Draw()
{
	if (!m_isActive)return;

	SetUseLighting(FALSE);
	DrawProceduralTable();
	DrawTrays();
	SetUseLighting(TRUE);
	
	//各レーンの山積みバーガーストックを描画
	for (int lane = 0; lane < 3; ++lane)
	{
		DrawBurgerStack(lane);
	}
}

void ContestTable::DrawProceduralTable()const
{
	//天板
	const int plankCount = 6;
	const float totalDepth = TABLE_BACK_Z - TABLE_FRONT_Z;
	const float plankDepth = totalDepth / plankCount;

	for (int i = 0; i < plankCount; i++)
	{
		float zMin = TABLE_FRONT_Z + i * plankDepth;
		float zMax = zMin + plankDepth;

		unsigned int woodColor = (i % 2 == 0)
			? GetColor(168, 118, 72)//明るめのブラウン
			: GetColor(152, 104, 62);//濃いめのブラウン

		DrawCube3D(
			VGet(-TABLE_HALF_WIDTH, -TABLE_THICKNESS, zMin),
			VGet(TABLE_HALF_WIDTH, 0.0f, zMax),
			woodColor, GetColor(95, 62, 35), TRUE);
	}

	//銀色のフチ
	unsigned int trimColor = GetColor(210, 215, 220);
	unsigned int trimEdge  = GetColor(120, 125, 130);
	const float trimThickness = 0.4f;

	//手前のフチ
	DrawCube3D(
		VGet(-TABLE_HALF_WIDTH - trimThickness, -TABLE_THICKNESS, TABLE_FRONT_Z - trimThickness),
		VGet(TABLE_HALF_WIDTH + trimThickness, 0.0f, TABLE_FRONT_Z),
		trimColor, trimEdge, TRUE);

	//奥のフチ
	DrawCube3D(
		VGet(-TABLE_HALF_WIDTH - trimThickness, -TABLE_THICKNESS, TABLE_BACK_Z),
		VGet(TABLE_HALF_WIDTH + trimThickness, 0.0f, TABLE_BACK_Z + trimThickness),
		trimColor, trimEdge, TRUE);

	//テーブルの脚
	unsigned int legColor = GetColor(80, 82, 88);
	unsigned int legEdge  = GetColor(40, 42, 46);
	float legXs[3] = { -TABLE_HALF_WIDTH + 6.0f,0.0f,TABLE_HALF_WIDTH - 6.0f };
	for (float lx : legXs)
	{
		DrawCube3D(
			VGet(lx - 1.5f, FLOOR_Y, 2.0f),
			VGet(lx + 1.5f, -TABLE_THICKNESS, 5.0f),
			legColor, legEdge, TRUE);
	}
}


void ContestTable::DrawTrays()const
{
	//各レーンの「今食べるバーガー」の下にトレイを奥
	unsigned int trayColor = GetColor(195, 45, 45);
	unsigned int trayEdge = GetColor(130, 25, 25);

	for (int lane = 0; lane < 3; ++lane)
	{
		VECTOR grabPos = GetGrabPos(lane);

		//トレイ底面
		DrawCube3D(
			VGet(grabPos.x - 4.2f, 0.0f, grabPos.z - 3.2f),
			VGet(grabPos.x + 4.2f, 0.15f, grabPos.z + 3.2f),
			trayColor, trayEdge, TRUE);

		//トレイ上の白い紙
		DrawCube3D(
			VGet(grabPos.x - 3.6f, 0.15f, grabPos.z - 2.6f),
			VGet(grabPos.x + 3.6f, 0.20f, grabPos.z + 2.6f),
			GetColor(248, 244, 232), GetColor(200, 195, 180), TRUE);
	}
}


void ContestTable::DrawBurgerStack(int laneIndex)const
{
	if (m_burgerModelHandle == -1)return;
	int count = m_stockCounts[laneIndex];
	VECTOR basePos = m_laneBasePos[laneIndex];

	const int cols = 3;
	const int rows = 2;
	const float spacingX = 3.2f;
	const float spacingZ = 3.2f;
	const float spacingY = 2.2f;

	for (int i = 0; i < count; ++i)
	{
		int layer = i / (cols * rows);
		int rem = i	  % (cols * rows);
		int row = rem / cols;	//奥行き列
		int col = rem % cols;	//横列

		float offsetX = (col - 1) * spacingX;
		float offsetZ = row * spacingZ;
		float offsetY = layer * spacingY;

		VECTOR pos = VAdd(basePos, VGet(offsetX, offsetY, offsetZ));
		MV1SetPosition(m_burgerModelHandle, pos);
		MV1DrawModel(m_burgerModelHandle);
	}
}
