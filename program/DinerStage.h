#pragma once

class DinerStage : public BaseObject
{
private:
	//部屋の広さ
	static constexpr float ROOM_HALF_WIDTH = 55.0f;		//左右の壁までの距離
	static constexpr float ROOM_BACK_Z	   = 35.0f;		//奥の壁の位置
	static constexpr float ROOM_FRONT_Z    = -35.0f;	//カメラ背後の壁の位置	
	static constexpr float FLOOR_Y		   = -20.0f;	//床の高さ
	static constexpr float CEILING_Y       = 40.0f;		//天井の高さ

	//パーツごとの描画ヘルパー
	void DrawRoomShell()   const;	//床・壁・天井
	void DrawCheckerTrim() const;	//チェッカー模様の帯
	void DrawMenuBoards()  const;	//正面壁のメニューボード装飾

public:
	DinerStage() = default;
	~DinerStage() override = default;

	void Initialize() override {}
	void Update()	  override {}
	void Draw()		  override;

};