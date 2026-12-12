#include "DinerStage.h"

void DinerStage::Draw()
{
	if (!m_isActive)return;
	// 背景は照明の影で黒くならないよう、ライティングを無効にして明るく描画する
	SetUseLighting(FALSE);

	DrawRoomShell();
	DrawCheckerTrim();
	DrawMenuBoards();

	SetUseLighting(TRUE);
}

void DinerStage::DrawRoomShell() const
{
	//床
	unsigned int floorColor = GetColor(75, 48, 30);
	unsigned int lineColor = GetColor(50, 30, 18);

	DrawCube3D(
		VGet(-ROOM_HALF_WIDTH, FLOOR_Y - 1.0f, ROOM_FRONT_Z),
		VGet(ROOM_HALF_WIDTH, FLOOR_Y, ROOM_BACK_Z),
		floorColor, lineColor, TRUE);

	//天井
	DrawCube3D(
		VGet(-ROOM_HALF_WIDTH, CEILING_Y, ROOM_FRONT_Z),
		VGet(ROOM_HALF_WIDTH, CEILING_Y + 1.0f, ROOM_BACK_Z),
		GetColor(235, 225, 205), GetColor(180, 170, 150), TRUE);

	//壁の基本
	unsigned int upperWallColor = GetColor(245, 232, 205);
	unsigned int lowerWallColor = GetColor(175, 45, 45);
	unsigned int wallEdgeColor = GetColor(120, 30, 30);
	const float wainscotY = 2.0f;//境界線の高さ
	//下半分(赤)
	DrawCube3D(
		VGet(-ROOM_HALF_WIDTH, FLOOR_Y, ROOM_BACK_Z),
		VGet(ROOM_HALF_WIDTH, wainscotY, ROOM_BACK_Z + 1.0f),
		lowerWallColor, wallEdgeColor, TRUE);
	//上半分(クリーム)
	DrawCube3D(
		VGet(-ROOM_HALF_WIDTH, wainscotY, ROOM_BACK_Z),
		VGet(ROOM_HALF_WIDTH, CEILING_Y, ROOM_BACK_Z + 1.0f),
		upperWallColor, GetColor(200, 185, 160), TRUE);

	//左の壁
	DrawCube3D(
		VGet(-ROOM_HALF_WIDTH - 1.0f, FLOOR_Y, ROOM_FRONT_Z),
		VGet(-ROOM_HALF_WIDTH, wainscotY, ROOM_BACK_Z),
		lowerWallColor, wallEdgeColor, TRUE);

	DrawCube3D(
		VGet(-ROOM_HALF_WIDTH - 1.0f, wainscotY, ROOM_FRONT_Z),
		VGet(-ROOM_HALF_WIDTH, CEILING_Y, ROOM_BACK_Z),
		upperWallColor, GetColor(200, 185, 160), TRUE);

	//右の壁
	DrawCube3D(
		VGet(ROOM_HALF_WIDTH       , FLOOR_Y, ROOM_FRONT_Z),
		VGet(ROOM_HALF_WIDTH + 1.0f, wainscotY, ROOM_BACK_Z),
		lowerWallColor, wallEdgeColor, TRUE);

	DrawCube3D(
		VGet(ROOM_HALF_WIDTH, wainscotY, ROOM_FRONT_Z),
		VGet(ROOM_HALF_WIDTH + 1.0f, CEILING_Y, ROOM_BACK_Z),
		upperWallColor, GetColor(200, 185, 160), TRUE);
}

void DinerStage::DrawCheckerTrim()const
{
	//奥の壁の腰壁ライン
	const float tileSize = 1.5f;
	const float startY   = 2.0f;
	const float wallZ = ROOM_BACK_Z - 0.1f;

	unsigned int blackColor = GetColor(30, 30, 35);
	unsigned int whiteColor = GetColor(245, 245, 240);

	int colIndex = 0;
	for (float x = -ROOM_HALF_WIDTH; x < ROOM_HALF_WIDTH; x += tileSize)
	{
		for (int row = 0; row < 2; ++row)
		{
			bool isBlack = ((colIndex + row) % 2 == 0);
			unsigned int col = isBlack ? blackColor : whiteColor;

			float yMin = startY + row * tileSize;
			float yMax = yMin + tileSize;

			DrawCube3D(
				VGet(x, yMin, wallZ - 0.1f),
				VGet(x + tileSize, yMax, wallZ),
				col, GetColor(80, 80, 80), TRUE);
		}
		colIndex++;
	}
}

void DinerStage::DrawMenuBoards()const
{
	//奥の壁にハンバーガーショップ風のメニューボードを3枚並べる
	const float wallZ = ROOM_BACK_Z - 0.2f;
	const float boardWidth = 14.0f;
	const float boardMinY = 11.0f;
	const float boardMaxY = 26.0f;

	float boardCentersX[3] = { -22.0f,0.0f,22.0f };

	for (int i = 0; i < 3; ++i)
	{
		float cx = boardCentersX[i];

		//木製の外枠
		DrawCube3D(
			VGet(cx - boardWidth / 2.0f - 0.6f, boardMinY - 0.6f, wallZ - 0.3f),
			VGet(cx + boardWidth / 2.0f + 0.6f, boardMaxY + 0.6f, wallZ),
			GetColor(110, 65, 30), GetColor(60, 35, 15), TRUE);
		//黒板ボード面
		DrawCube3D(
			VGet(cx - boardWidth / 2.0f, boardMinY, wallZ - 0.4f),
			VGet(cx + boardWidth / 2.0f, boardMaxY, wallZ - 0.25f),
			GetColor(35, 45, 40), GetColor(20, 25, 20), TRUE);
		//ボード内のライン
		DrawCube3D(
			VGet(cx - boardWidth / 2.0f + 1.5f, boardMaxY - 3.0f, wallZ - 0.5f),
			VGet(cx + boardWidth / 2.0f - 1.5f, boardMaxY - 2.0f, wallZ - 0.35f),
			GetColor(230, 170, 50), GetColor(180, 120, 30), TRUE);
	}
}