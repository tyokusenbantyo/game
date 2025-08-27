#include "ClearCamera.h"

//カメラの距離
#define CAMERA_LENGTH 30.0f

//視点の高さ
#define CAMERA_OFFSET_Y 10.0f

//注視点の高さ
#define FORCUS_OFFSET_Y 10.0f

//カメラの移動処理
#define CAMERA_MOVE_SPEED 1.0f

//カメラの回転速度
#define CAMERA_ROTATE_SPEED 1.0f

//コンストラクタ
ClearCamera::ClearCamera()
{
	//ひとまず初期化をしておく
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&m_vForcus, 0, sizeof(VECTOR));
}
//デストラクタ
ClearCamera::~ClearCamera()
{

}
//初期化
void ClearCamera::Init()
{
	//ひとまず初期化をしておく
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&m_vForcus, 0, sizeof(VECTOR));
	memset(&startKeyPos, 0, sizeof(VECTOR));
	cameramoveflag = false;
	cameramovetime = 0.0f;
	GetKeyflag = false;
}


//初期化
void ClearCamera::Init(VECTOR vPos, float fRot)
{
	m_vPos = vPos;
	m_vForcus.y = fRot + DX_PI_F;
	
}

//初期化
void ClearCamera::Exit()
{
	fspd = 0.0f;
	fRot = 0.0f;
	fRoty = 0.0f;
	forcusfixedflag = false;
	posfixedflag = false;
	cameraf = true;
	movef = false;
	CameraMoveRag = 0.0f;
	cameramoveflag = false;
	cameramovetime = 0.0f;
	GetKeyflag = false;
}

//毎フレーム呼ぶ処理
void ClearCamera::Step(VECTOR KeyPos)
{
	if (cameramoveflag==false)
	{
		if (GetKeyflag == false)
		{
			m_vForcus = KeyPos;
			m_vForcus.y = KeyPos.y + 30.0f;
			m_vPos.y = KeyPos.y + 30.0f;
			m_vPos.x = m_vForcus.x + 10.0f;
			m_vPos.z = m_vForcus.z;
			GetKeyflag = true;
		}
		cameramovetime++;
		startcamerapos.x = m_vPos.x;
		startcamerapos.y = m_vPos.y;
		startcamerapos.z = m_vPos.z;
		if (cameramovetime > 120.0f)
		{
			cameramoveflag = true;
		}
	}
	else
	{
		GetKeyflag = false;
		if (m_vPos.x <= startcamerapos.x+50.0f)
		{
			m_vPos.x += 0.5f;
		}
	}
	Update();
}


//更新したデータを反映させる
void ClearCamera::Update()
{

	//DxLibの方にカメラを更新
	SetCameraPositionAndTargetAndUpVec(m_vPos, m_vForcus, m_vUp);

}