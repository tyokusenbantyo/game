#include "EventCamera.h"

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
EventCamera::EventCamera()
{
	//ひとまず初期化をしておく
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&m_vForcus, 0, sizeof(VECTOR));
}
//デストラクタ
EventCamera::~EventCamera()
{

}
//初期化
void EventCamera::Init()
{
	//ひとまず安全そうな値を入れておく
	m_vPos = VGet(0.0f, 0.0f, 1.0f);
	m_vForcus = VGet(0.0f, 0.0f, 0.0f);
}


//初期化
void EventCamera::Init(VECTOR vPos, float fRot)
{
	m_vPos = vPos;
	m_vForcus.y = fRot + DX_PI_F;
}

//毎フレーム呼ぶ処理
void EventCamera::Step()
{
	//注視点はターゲットの位置を利用する
	m_vForcus =VGet(14.0,16.0,-15.0f);
	m_vPos = VGet(12.5, 11, -44.0f);
	SetCameraPositionAndTargetAndUpVec(m_vPos, m_vForcus, m_vUp);
}


//更新したデータを反映させる
void EventCamera::Update()
{
	//DxLibの方にカメラを更新
	//SetCameraPositionAndAngle(m_vPos, m_vRot.x, m_vRot.y, m_vRot.y);
}