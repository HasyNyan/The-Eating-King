#include"ContestTable.h"

ContestTable::~ContestTable()
{
	if (m_tableModelHandle != -1)
	{
		MV1DeleteModel(m_tableModelHandle);
		m_tableModelHandle = -1;
	}
	if (m_burgerModelHandle != -1)
	{
		MV1DeleteModel(m_burgerModelHandle);
		m_burgerModelHandle = -1;
	}
}

void ContestTable::Initialize()
{	
	//テーブルモデルの読み込み
	m_tableModelHandle = MV1LoadModel("Assets/Models/Table/table.mv1");
	if (m_tableModelHandle != -1)
	{
		MV1SetPosition(m_tableModelHandle, m_tablePos);
		MV1SetScale(m_tableModelHandle, VGet(TABLE_SCALE, TABLE_SCALE, TABLE_SCALE));
		MV1SetRotationXYZ(m_tableModelHandle, m_rotation);
	}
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

	//テーブルの描画
	if (m_tableModelHandle != -1)
	{
		MV1DrawModel(m_tableModelHandle);
	}
	//各レーンの山積みバーガーストックを描画
	for (int lane = 0; lane < 3; ++lane)
	{
		DrawBurgerStack(lane);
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

		float offsetX = (col - 1) * spacingX + (laneIndex == 0 ? 5.5f : 0.0f);
		float offsetZ = row * spacingZ;
		float offsetY = layer * spacingY;

		VECTOR pos = VAdd(basePos, VGet(offsetX, offsetY, offsetZ));
		MV1SetPosition(m_burgerModelHandle, pos);
		MV1DrawModel(m_burgerModelHandle);
	}
}
