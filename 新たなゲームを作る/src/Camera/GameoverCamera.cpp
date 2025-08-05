#include "GameoverCamera.h"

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
CGameoverCamera::CGameoverCamera()
{
	//ひとまず初期化をしておく
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&m_vForcus, 0, sizeof(VECTOR));
}
//デストラクタ
CGameoverCamera::~CGameoverCamera()
{

}
//初期化
void CGameoverCamera::Init()
{
	//ひとまず初期化をしておく
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&m_vForcus, 0, sizeof(VECTOR));
}


//初期化
void CGameoverCamera::Init(VECTOR vPos, float fRot)
{
	m_vPos = vPos;
	m_vForcus.y = fRot + DX_PI_F;

}

//初期化
void CGameoverCamera::Exit()
{
	m_vForcus = VGet(10000.0f, 10011.0f, 10019.0f);
	m_vPos = VGet(10000.0f, 10001.6f, 10049.0f);
	fspd = 0.0f;
	fRot = 0.0f;
	fRoty = 0.0f;
	forcusfixedflag = false;
	posfixedflag = false;
	cameraf = true;
	movef = false;
	CameraMoveRag = 0.0f;
}

//毎フレーム呼ぶ処理
void CGameoverCamera::Step(VECTOR CartPos)
{
	m_vForcus = CartPos;
	m_vPos.x = m_vForcus.x + 50.0f;
	m_vPos.y = m_vForcus.y + 50.0f;
	m_vPos.z = m_vForcus.z + 50.0f;
	Update();
}


//更新したデータを反映させる
void CGameoverCamera::Update()
{

	//DxLibの方にカメラを更新
	SetCameraPositionAndTargetAndUpVec(m_vPos, m_vForcus, m_vUp);

}