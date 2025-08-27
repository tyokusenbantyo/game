#pragma once
#include<DxLib.h>
#include "../Input/Input.h"

#define CAMERA_LENGTH (30)
#define CAMERA_OFFSET_Y (-20)
#define FORCUS_OFFSET_Y (20)
#define CAMERA_MIN_Y (-25)
#define CAMERA_MAX_Y (0)

class CPlayCamera
{
private:

	const int MidScreenPosX = 860;
	const int MidScreenPosY = 600;

	const float cameraMinrotX = -4.7f;
	const float cameraMaxrotX = -1.6f;

	VECTOR m_vPos;      //視点
	VECTOR m_vForcus;   //注視点
	VECTOR m_vUp;       //カメラの上方向
	int mousex, mousey;//マウスの現在地
	float movex, movey;//マウスの移動量
	float sens;//マウス感度
	float error = 0.05f;	
	float scenemove = 60.0f * 3.8f;
	bool defaultStartcameraPos;
	bool m_textmode;
public:
	//コンストラクタ・デストラクタ
	CPlayCamera();
	~CPlayCamera();

	// カメラの初期設定
	VECTOR vCameraPos = { 0.0f, 10.0f, -15.0f };	// カメラの位置
	VECTOR vForcusPos = { 0.0f, 10.0f, 10.0f };	// カメラの注視点
	VECTOR cameraRot;

	const float Maxspin = 6.28f;//カメラY軸が一回転した後の値

	//初期化
	//@vPos       : 視点
	//@vForcus    : 注意点
	//@vUp        : 上方向
	void Init();
	void Init(VECTOR vPos, VECTOR vForcus, VECTOR vUp);

	void Exit();
	
	// ニアー、ファーはゲーム中に変更することは少ないのでここで行う
	void SetNearFar(float fNear, float fFar);

	//毎フレーム呼ぶ処理
	// @vForcus     :  プレイヤーの座標
	// @fRot        :  プレイヤーの回転角度
	void Step(VECTOR vForcus);

	void Update();

	VECTOR SetCameraRot() { return cameraRot; }


	void SetTxtmode(bool txtmode) { m_textmode = txtmode; }

	void Draw();
};
