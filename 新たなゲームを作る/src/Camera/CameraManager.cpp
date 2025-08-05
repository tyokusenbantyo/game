#include "CameraManager.h"
#include <DxLib.h>
#include "math.h"
#include "../system/Data.h"

//定義関数
//基本となる視点・注視点・アップベクトル
static const VECTOR DEFAULT_EYE_POS = { 0.0f,10.0f,-20.0f };
static const VECTOR DEFAULT_FORCUS_POS = { 0.0f,-200.0f,0.0f };
static const VECTOR DEFAULT_UP_VEC = { 0.0f,1.0f,0.0f };


//コンストラクタ
CCameraManager::CCameraManager()
{
	//ひとまず初期はゲーム中カメラを
	m_CurrentCameraID = CAMERA_ID_TITLE;
}


//デストラクタ
CCameraManager::~CCameraManager()
{

}
//初期化
void CCameraManager::Init()
{
	m_cPlayerCam.Init(DEFAULT_EYE_POS, DEFAULT_FORCUS_POS, DEFAULT_UP_VEC);
	m_cDebugcam.Init(DEFAULT_EYE_POS);
	m_cEventCam.Init(DEFAULT_EYE_POS);
	m_cTitleCam.Init(DEFAULT_EYE_POS);
	m_cPauseCam.Init();
	m_cStartCam.Init();
	m_cGameoverCam.Init();
	m_cClearCam.Init();
}

//初期化
void CCameraManager::Init(VECTOR vPos, VECTOR vForcus, VECTOR vUp)
{
	m_cPlayerCam.Init(vPos, vForcus, vUp);
}

//終了処理
void CCameraManager::Exit()
{
	m_cPauseCam.Exit();
	m_cTitleCam.Exit();
	m_cPlayerCam.Exit();
	m_cPauseCam.Exit();
	m_cStartCam.Exit();
	m_cGameoverCam.Exit();
	m_cClearCam.Exit();
}

//毎フレーム呼ぶ処理
void CCameraManager::Step(VECTOR vForcus,
	bool titleendpageflag,
	bool pauseflag,
	bool gameovercameraflag,
	VECTOR CartPos,
	VECTOR KeyPos,
	bool Goalmoiveflag,
	int titlepage
)
{
	CData& data = CData::get_instance();
	if (data.Getstagenumber() != 1)
	{
		if (pauseflag == false)
		{
			if (m_cStartCam.GetplaycameraChangeflag() == false)
			{
				m_CurrentCameraID = CAMERA_ID_START;
			}
			else
			{
				if (gameovercameraflag == false&& Goalmoiveflag ==false)
				{
					m_CurrentCameraID = CAMERA_ID_PLAY;
				}
				else if(gameovercameraflag == true)
				{
					m_CurrentCameraID = CAMERA_ID_GAMEOVER;
				}
				else if(Goalmoiveflag == true)
				{
					m_CurrentCameraID = CAMERA_ID_CLEAR;
				}
			}
			
		}
	}
	if (data.Getstagenumber() == 1)
	{
		if (pauseflag == false)
		{
			m_CurrentCameraID = CAMERA_ID_EVENT;
		}
		else
		{
			m_CurrentCameraID = CAMERA_ID_PAUSE;
		}
	}
	if (data.Getstagenumber() == 99)
	{
			m_CurrentCameraID = CAMERA_ID_TITLE;
	}
	//カメラのタイプに合わせて、更新処理を変更する
	switch (m_CurrentCameraID)
	{
	case CAMERA_ID_PLAY:
		m_cPlayerCam.Step(vForcus);
		m_cPlayerCam.Update();
		break;

	case CAMERA_ID_DEBUG:
		m_cDebugcam.Step();
		m_cDebugcam.Update();
		break;
	case CAMERA_ID_EVENT:
		m_cEventCam.Step();
		m_cEventCam.Update();
		break;
	case CAMERA_ID_TITLE:
		m_cTitleCam.Step(titleendpageflag,titlepage);
		m_cTitleCam.Update();
		break;
	case CAMERA_ID_PAUSE:
		m_cPauseCam.Step();
		m_cPauseCam.Update();
		break;
	case CAMERA_ID_START:
		m_cStartCam.Step(data.Getstagenumber());
		m_cStartCam.Update();
		break;
	case CAMERA_ID_GAMEOVER:
		m_cGameoverCam.Step(CartPos);
		m_cGameoverCam.Update();
		break;
	case CAMERA_ID_CLEAR:
		m_cClearCam.Step(KeyPos);
		m_cClearCam.Update();
		break;
	}
}

void CCameraManager::Draw()
{
	m_cPlayerCam.Draw();
}

//カメラのニア・ファー設定
void CCameraManager::SetNearFar(float fNear, float fFar)
{
	SetCameraNearFar(fNear, fFar);
}

