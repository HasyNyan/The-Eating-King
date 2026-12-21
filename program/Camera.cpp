#include"Camera.h"

Camera::Camera()
	:m_position(VGet(0.0f, 10.0f, -20.0f))
	, m_target(VGet(0.0f, 0.0f, 0.0f))
	, m_fov(60.0f)
	, m_nearZ(0.1f)
	, m_farZ(1000.0f) 
{
}

void Camera::Initialize(VECTOR position, VECTOR target)
{
	m_position = position;
	m_target = target;
}

void Camera::Shake(float intensity, float duration)
{
	m_shakeIntensity = intensity;
	m_shakeDuration = duration;
	m_shakeTimer = duration;
}

void Camera::Update() 
{
	if (m_shakeTimer > 0.0f)
	{
		m_shakeTimer -= m_deltaTime;
		if (m_shakeTimer <= 0.0f)
		{
			m_shakeTimer = 0.0f;
			m_shakeOffset = VGet(0.0f, 0.0f, 0.0f);
			return;
		}
		//残り時間の割合で揺れを減衰させる
		float decay = m_shakeTimer / m_shakeDuration;
		float currentPower = m_shakeIntensity * decay;

		//-1.0f ～ 1.0fのランダムな値を生成してオフセットを演出
		float randX = (GetRand(200) - 100) / 100.0f;
		float randY = (GetRand(200) - 100) / 100.0f;

		m_shakeOffset = VGet(randX * currentPower, randY * currentPower, 0.0f);
	}
	else
	{
		m_shakeOffset = VGet(0.0f, 0.0f, 0.0f);
	}


}

void Camera::SetToDxLib()
{
	//描画範囲の設定
	SetCameraNearFar(m_nearZ, m_farZ);
	//視野角の設定
	SetupCamera_Perspective(TO_RADIAN(m_fov));
	//基準位置と注視点の両方にシェイクオフセットを加算して適用
	VECTOR finalPos = VAdd(m_position, m_shakeOffset);
	VECTOR finalTarget = VAdd(m_target, m_shakeOffset);
	SetCameraPositionAndTarget_UpVecY(finalPos, finalTarget);
}