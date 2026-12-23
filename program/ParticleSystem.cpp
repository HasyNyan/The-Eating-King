#include "ParticleSystem.h"

void ParticleSystem::Initialize()
{
	//中身を空に
	m_particles.clear();
	//先に確保をしておくプレイ中に再確保・コピーを防ぐ
	m_particles.reserve(MAX_RESERVE_COUNT);
}

void ParticleSystem::SpawnBurst(VECTOR origin, unsigned int color, int count)
{
	for (int i = 0; i < count; ++i)
	{
		//上限を超えてまでメモリを広げたくない場合の安全装置
		if (m_particles.size() >= MAX_RESERVE_COUNT)
		{
			return;
		}
		Particle p{};
		p.pos = origin;

		//カメラ手前・左右・上方向へランダムに飛び散る初速を作る
		float vx = (GetRand(200) - 100) / 100.0f * 6.0f;
		float vy = (GetRand(100)) / 100.0f * 7.0f + 3.0f;
		float vz = (GetRand(200) - 100) / 100.0f * 6.0f;
		p.vel = VGet(vx, vy, vz);

		p.color = color;
		p.size = 0.22f + (GetRand(10) / 100.0f);
		p.maxLife = 0.55f + (GetRand(35) / 100.0f);
		p.life = p.maxLife;

		//末尾領域に直接置く
		m_particles.emplace_back(p);

	}
}


void ParticleSystem::Update()
{
	size_t i = 0;
	while (i < m_particles.size())
	{
		Particle& p = m_particles[i];

		//寿命を減らす
		p.life -= m_deltaTime;

		//寿命が尽きたら削除する
		if (p.life <= 0.0f)
		{
			//一番後ろの要素をiに上書き
			m_particles[i] = m_particles.back();
			//末尾を捨てる
			m_particles.pop_back();

			//今のiには末尾から持ってきた破片が入ったのでもう一度チェック
			continue;
		}
		//重力を加えて速度と位置を更新
		p.vel.y += GRAVITY * m_deltaTime;
		p.pos = VAdd(p.pos, VScale(p.vel, m_deltaTime));

		//テーブル天板に当たったら軽く跳ね返る
		if (p.pos.y < FLOOR_Y)
		{
			p.pos.y  = FLOOR_Y;
			p.vel.y = -p.vel.y * 0.35f;//跳ね返り係数
			p.vel.x *= 0.7f;		   //摩擦で少し減速
			p.vel.z *= 0.7f;
		}
		//次の破片へ進む
		++i;
	}
}

void ParticleSystem::Draw()
{
	if (!m_isActive || m_particles.empty())return;
	//破片の色が黒くならないよう一時的にライティングOFF
	SetUseLighting(FALSE);

	//描画
	for (const Particle& p : m_particles)
	{
		//残りの寿命に合わせて少しずつ小さくする
		float lifeRatio = p.life / p.maxLife;
		float halfSize = (p.size * lifeRatio) * 0.5f;

		VECTOR minPos = VGet(p.pos.x - halfSize, p.pos.y - halfSize, p.pos.z - halfSize);
		VECTOR maxPos = VGet(p.pos.x + halfSize, p.pos.y + halfSize, p.pos.z + halfSize);

		DrawCube3D(minPos, maxPos, p.color, GetColor(40, 40, 40), TRUE);
	}
	SetUseLighting(TRUE);
}