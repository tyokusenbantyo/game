#pragma once
#include "DxLib.h"
#include"math.h"
#include "../Input/Input.h"

class ClearCamera{
private:
	VECTOR m_vPos;      //視点
	VECTOR m_vForcus;   //注視点
	VECTOR m_vRot;       //カメラの上方向
	VECTOR vForcus = { 10000.0f,10011.0f,10019.0f };
	VECTOR m_vUp = { 0.0f,1.0f,0.0f };
	VECTOR pospoint[2] = { 0,0,0 };
	VECTOR forcuspoint[2] = { 0,0,0 };
	float fspd = 0.0f;
	float fRot = 0.0f;
	float fRoty = 0.0f;
	bool forcusfixedflag = false;
	bool posfixedflag = false;
	float error = 1.0f;
	bool cameraf = true;
	bool movef = false;
	float scenemove = 15.0f;
	float MaxCameraMoveRag = 15.0f;
	float CameraMoveRag = 0.0f;
	bool cameramoveflag;
	float cameramovetime;
	VECTOR startcamerapos;
	bool GetKeyflag;
	VECTOR startKeyPos;
public:
	//コンストラクタ・デストラクタ
	ClearCamera();
	~ClearCamera();

	//初期化
	//@vPos       : 視点
	//@vForcus    : 注意点
	//@vUp        : 上方向
	void Init();
	void Init(VECTOR vPos, float fRot = 0.0f);

	//毎フレーム呼ぶ処理
	// @vForcus     :  プレイヤーの座標
	// @fRot        :  プレイヤーの回転角度
	void Step(VECTOR KeyPos);

	void Update();

	void Exit();
};
