#pragma once
#include"PlayCamera.h"
#include "DebugCamera.h"
#include "EventCamera.h"
#include "TitleCamera.h"
#include "PauseCamera.h"
#include "StartCamera.h"
#include "GameoverCamera.h"
#include "ClearCamera.h"

class CCameraManager
{
public:
	//カメラのタイプ

	enum tagCAMERA_ID
	{
		CAMERA_ID_PLAY,		//ゲーム中のカメラ
		CAMERA_ID_DEBUG,	//デバッグ用カメラ
		CAMERA_ID_EVENT,	//イベント用カメラ
		CAMERA_ID_TITLE,	//タイトル用カメラ
		CAMERA_ID_PAUSE,	//ポーズ用カメラ
		CAMERA_ID_START,	//ステージ開始用カメラ
		CAMERA_ID_GAMEOVER,	//ゲームオーバー時のカメラ
		CAMERA_ID_CLEAR,	//クリア時のカメラ

		CAMERA_ID_NUM
	};
private:
	CPlayCamera m_cPlayerCam;			//プレイヤーカメラ
	DebugCamera m_cDebugcam;
	EventCamera m_cEventCam;
	TitleCamera m_cTitleCam;
	CPauseCamera m_cPauseCam;
	StartCamera m_cStartCam;
	CGameoverCamera m_cGameoverCam;
	ClearCamera m_cClearCam;

	tagCAMERA_ID m_CurrentCameraID;		//現在のカメラID
public:
	//コンストラクタ・デストラクタ
	CCameraManager();
	~CCameraManager();

	//初期化
	//@vPos		:視点
	//@vForcus	:注視点
	//@vUp		:上方向

	void Init();
	void Init(VECTOR vPos, VECTOR vForcus, VECTOR vUp);
	
	//更新処理
	void Step(VECTOR vForcus, 
		bool titleendpageflag,
		bool pauseflag,
		bool gameovercameraflag,
		VECTOR CartPos,
		VECTOR KeyPos,
		bool Goalmoiveflag,
		int titlepage);

	//描画処理
	void Draw();
	//カメラのニア・ファー設定
	void SetNearFar(float fNear, float fFar);
	//カメラタイプ変更
	void ChangeCamera(tagCAMERA_ID ID) { m_CurrentCameraID = ID; }
	//現在のカメラタイプ取得
	tagCAMERA_ID GetCameraID() { return m_CurrentCameraID; }

	VECTOR GetCameraRotY() { return m_cPlayerCam.SetCameraRot(); }
	
	bool GetCameramovefixFlug() { return m_cTitleCam.GetCameraFixedFlug(); };

	void SetTextmode(bool textmode) { m_cPlayerCam.SetTxtmode(textmode); }
	//終了処理
	void Exit();

};



