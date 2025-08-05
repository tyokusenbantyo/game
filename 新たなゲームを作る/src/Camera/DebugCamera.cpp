#include "DebugCamera.h"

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
DebugCamera::DebugCamera()
{
	//ひとまず初期化をしておく
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&m_vForcus, 0, sizeof(VECTOR));
}
//デストラクタ
DebugCamera::~DebugCamera()
{

}
//初期化
void DebugCamera::Init()
{
	//ひとまず安全そうな値を入れておく
	m_vPos = VGet(0.0f, 0.0f, 1.0f);
	m_vForcus = VGet(0.0f, 0.0f, 0.0f);
}


//初期化
void DebugCamera::Init(VECTOR vPos, float fRot)
{
	m_vPos = vPos;
	m_vForcus.y = fRot + DX_PI_F;
}

//毎フレーム呼ぶ処理
void DebugCamera::Step()
{

	if (CheckHitKey(KEY_INPUT_W))
	{
		fspd += CAMERA_LENGTH;
		fRoty = fspd * DX_PI_F / 180.0f;
	}
	else if (CheckHitKey(KEY_INPUT_S))
	{
		fspd += -CAMERA_LENGTH;
		fRoty = fspd * DX_PI_F / 180.0f;
	}
	if (CheckHitKey(KEY_INPUT_A))
	{
		fspd += CAMERA_MOVE_SPEED;
		fRot = fspd * DX_PI_F / 180.0f;
	}
	else if (CheckHitKey(KEY_INPUT_D))
	{
		fspd += -CAMERA_MOVE_SPEED;
		fRot = fspd * DX_PI_F / 180.0f;
	}
	float cUp = 0.0f;
	if (CheckHitKey(KEY_INPUT_UP)&& CheckHitKey(KEY_INPUT_LSHIFT) == 0)
	{
		vForcus.z -= CAMERA_ROTATE_SPEED;
		
	}
	else if (CheckHitKey(KEY_INPUT_UP) && CheckHitKey(KEY_INPUT_LSHIFT) == 1)
	{
		vForcus.y -= CAMERA_ROTATE_SPEED;
	}
	if (CheckHitKey(KEY_INPUT_DOWN) && CheckHitKey(KEY_INPUT_LSHIFT) == 0)
	{
		vForcus.z += CAMERA_ROTATE_SPEED;
		
	}
	else if (CheckHitKey(KEY_INPUT_DOWN) && CheckHitKey(KEY_INPUT_LSHIFT) == 1)
	{
		vForcus.y += CAMERA_ROTATE_SPEED;
	}
	if (CheckHitKey(KEY_INPUT_LEFT))
	{
		vForcus.x -= CAMERA_ROTATE_SPEED;
	}
	else if (CheckHitKey(KEY_INPUT_RIGHT))
	{
		vForcus.x += CAMERA_ROTATE_SPEED;
	}
	//　プレイヤーの原点にいて、Y軸回転が0度であることを前提として考える
	//プレイヤーの回転角度に合わせて上記方向ベクトルを回転させる
	VECTOR vDir;
	VECTOR m_vUp = { 0.0f,1.0f,0.0f };
	vDir.x = sinf(fRot) * CAMERA_LENGTH;
	vDir.z = cosf(fRot) * CAMERA_LENGTH;
	//視点の高さは固定
	vDir.y = (fRoty + DX_PI_F)+CAMERA_OFFSET_Y;
	//注視点（プレイヤー)の位置から計算結果の距離を移動させれば
	//カメラの視点になる
	m_vPos = VAdd(vForcus, vDir);

	//注視点はターゲットの位置を利用する
	m_vForcus = vForcus;
	SetCameraPositionAndTargetAndUpVec(m_vPos, m_vForcus, m_vUp);
}


//更新したデータを反映させる
void DebugCamera::Update()
{
	//DxLibの方にカメラを更新
	//SetCameraPositionAndAngle(m_vPos, m_vRot.x, m_vRot.y, m_vRot.y);
}