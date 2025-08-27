#include "PauseCamera.h"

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
CPauseCamera::CPauseCamera()
{
	//ひとまず初期化をしておく
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&m_vForcus, 0, sizeof(VECTOR));
}
//デストラクタ
CPauseCamera::~CPauseCamera()
{

}
//初期化
void CPauseCamera::Init()
{
	//ひとまず安全そうな値を入れておく
	//注視点はターゲットの位置を利用する
	m_vForcus = VGet(10000.0f, 10011.0f, 10019.0f);
	m_vPos = VGet(10000.0f, 10001.6f, 10049.0f);

	pospoint[0] = { 10000.0f ,10001.6f ,10049.0f };
	pospoint[1] = { 10000.0f ,10014.9f ,10003.0f };
	forcuspoint[0] = { 10000.0f ,10011.f ,10019.0f };
	forcuspoint[1] = { 10000.0f ,9930.0f ,9973.0f };
}


//初期化
void CPauseCamera::Init(VECTOR vPos, float fRot)
{
	m_vPos = vPos;
	m_vForcus.y = fRot + DX_PI_F;
	
}

//初期化
void CPauseCamera::Exit()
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
void CPauseCamera::Step()
{
	if (CameraMoveRag >= MaxCameraMoveRag)
	{
		if (((m_vForcus.x >= forcuspoint[1].x + error ||
			m_vForcus.x <= forcuspoint[1].x - error) ||
			(m_vForcus.y >= forcuspoint[1].y + error ||
				m_vForcus.y <= forcuspoint[1].y - error) ||
			(m_vForcus.z >= forcuspoint[1].z + error ||
				m_vForcus.z <= forcuspoint[1].z - error)) && forcusfixedflag == false)
		{

			if (m_vForcus.y < forcuspoint[1].y)
			{
				m_vForcus.y = m_vForcus.y + ((forcuspoint[0].y - forcuspoint[1].y) / scenemove);
			}
			else
			{
				m_vForcus.y = m_vForcus.y - ((forcuspoint[0].y - forcuspoint[1].y) / scenemove);
			}

			if (m_vForcus.z < forcuspoint[1].z)
			{
				m_vForcus.z = m_vForcus.z + ((forcuspoint[0].z - forcuspoint[1].z) / scenemove);
			}
			else
			{
				m_vForcus.z = m_vForcus.z - ((forcuspoint[0].z - forcuspoint[1].z) / scenemove);
			}
		}
		else
		{
			forcusfixedflag = true;
		}
		if (forcusfixedflag)
		{
			m_vForcus = forcuspoint[1];

		}
		if (((m_vPos.x >= pospoint[1].x + error ||
			m_vPos.x <= pospoint[1].x - error) ||
			(m_vPos.y >= pospoint[1].y + error ||
				m_vPos.y <= pospoint[1].y - error) ||
			(m_vPos.z >= pospoint[1].z + error ||
				m_vPos.z <= pospoint[1].z - error)) && posfixedflag == false)
		{
			if (m_vPos.y < pospoint[1].y)
			{
				m_vPos.y = m_vPos.y - ((pospoint[0].y - pospoint[1].y) / scenemove);
			}
			else
			{
				m_vPos.y = m_vPos.y + ((pospoint[0].y - pospoint[1].y) / scenemove);
			}

			if (m_vPos.z < pospoint[1].z)
			{
				m_vPos.z = m_vPos.z + ((pospoint[0].z - pospoint[1].z) / scenemove);
			}
			else
			{
				m_vPos.z = m_vPos.z - ((pospoint[0].z - pospoint[1].z) / scenemove);
			}
		}
		else
		{
			posfixedflag = true;

		}
		if (posfixedflag)
		{
			m_vPos = pospoint[1];
		}
	}
	else
	{
		CameraMoveRag++;
	}
	
	if ( Input::Key::Push(KEY_INPUT_ESCAPE)|| Input::Control::Push(BUTTON_START))
	{
		CameraMoveRag = 0.0f;
		posfixedflag = false;
		forcusfixedflag = false;
		m_vPos = pospoint[0];
		m_vForcus = forcuspoint[0];
	}
	
	Update();
}


//更新したデータを反映させる
void CPauseCamera::Update()
{
	
	//DxLibの方にカメラを更新
	SetCameraPositionAndTargetAndUpVec(m_vPos, m_vForcus, m_vUp);
	
}