#pragma once

class ContestTable :public BaseObject
{
private:
	//テーブルとストックのレイアウト定数
	static constexpr int INITIAL_STOCK_COUNT = 12;	//1レーンあたりの初期バーガー山積み数
	static constexpr float BURGER_SCALE = 0.1f;
	static constexpr float TABLE_SCALE = 0.3f;

	int m_tableModelHandle = -1;	//テーブル用モデルハンドル
	int m_burgerModelHandle = -1;	//山積みストック描画用の共用バーガーモデル

	VECTOR m_tablePos = VGet(0.0f, -20.0f, 0.0f);
	VECTOR m_rotation = VGet(0.0f, DX_PI_F /2.0f,0.0f);

	//各レーンの残りストック数
	int m_stockCounts[3] = { INITIAL_STOCK_COUNT,INITIAL_STOCK_COUNT,INITIAL_STOCK_COUNT };

	//各レーンの山積み基準座標
	VECTOR m_laneBasePos[3] =
	{
		VGet(  0.0f, 0.0f, 7.0f),	//プレイヤー手前
		VGet(-25.0f, 0.0f, 7.0f),	//CPU1
		VGet( 25.0f, 0.0f, 7.0f)	//CPU2
	};

	//指定レーンの山積みバーガーを描画する関数
	void DrawBurgerStack(int laneIndex) const;

public:
	ContestTable() = default;
	~ContestTable() override;
	
	void Initialize() override;
	void Update() override{}
	void Draw() override;

	//レーン番号
	void ConsumeStock(int laneIndex);


	//山積みストックの手前座標
	VECTOR GetGrabPos(int laneIndex) const
	{
		if (laneIndex < 0 || laneIndex >= 3) return VGet(0.0f, 0.0f, 0.0f);
		// 山積みストックより手前に配置する
		return VAdd(m_laneBasePos[laneIndex], VGet(0.0f, 0.0f, -10.0f));
	}

};