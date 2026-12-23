#pragma once

//破片１粒分のデータ
struct Particle
{
	VECTOR pos;				//現在の座標
	VECTOR vel;				//現在の速度
	unsigned int color;		//破片の色
	float size;				//サイズ
	float life;				//残りの寿命
	float maxLife;			//発生した瞬間の寿命
};


class ParticleSystem : public BaseObject
{
private :
	//破片を管理する動的配列
	std::vector<Particle>m_particles;

	float m_deltaTime = 0.0f;

	//定数
	static constexpr size_t  MAX_RESERVE_COUNT = 512; //あらかじめ確保する個数
	static constexpr float	 GRAVITY		   = -28.0f;//重力の強さ
	static constexpr float   FLOOR_Y		   = 0.0f; //テーブルの天板の高さ

public:
	ParticleSystem() = default;
	~ParticleSystem()override = default;

	void Initialize() override;
	void Update()	  override;
	void Draw()		  override;

	void SetDeltaTime(float dt) { m_deltaTime = dt; }

	//指定した座標・色で破片をcount個発生させる
	void SpawnBurst(VECTOR origin, unsigned int color, int count = 1);
};