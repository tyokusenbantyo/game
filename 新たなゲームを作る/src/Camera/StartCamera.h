#pragma once
#include "DxLib.h"
#include"math.h"
#include "../input/Input.h"
class StartCamera
{
private:
	VECTOR m_vPos;      //視点
	VECTOR m_vForcus;   //注視点
	VECTOR m_vRot;       //カメラの上方向
	VECTOR vForcus = { 0.0f,0.0f,0.0f };
	VECTOR m_vUp = { 0.0f,1.0f,0.0f };
	float fspd = 0.0f;
	float fRot = 0.0f;
	float fRoty = 0.0f;
	int cameranumber = 0;
	float scenemove = 60.0f*3.8f;
	VECTOR pospoint[4] = { 0,0,0 };
	VECTOR moveposPoint = { 0,0,0 };
	VECTOR forcuspoint[8] = { 0,0,0 };
	float focus_error = 1.0f;
	float Pos_error = 1.0f;
	bool posfixedflag = false;
	bool forcusfixedflag = false;
	bool cameramoveFixedFlug = false;
	bool playcameraChangeflag = false;
	bool Stagecamerachange;				//ステージによってカメラを変える
	VECTOR cameraRot;

	const float Maxspin = 6.28f;//カメラY軸が一回転した後の値
public:
	//コンストラクタ・デストラクタ
	StartCamera();
	~StartCamera();

	//初期化
	//@vPos       : 視点
	//@vForcus    : 注意点
	//@vUp        : 上方向
	void Init();
	void Init(VECTOR vPos, float fRot = 0.0f);

	//毎フレーム呼ぶ処理
	// @vForcus     :  プレイヤーの座標
	// @fRot        :  プレイヤーの回転角度
	void Step(int Stagenumber);

	void Update();

	void Exit();

	bool GetCameraFixedFlug() { return cameramoveFixedFlug; }

	bool GetplaycameraChangeflag() { return playcameraChangeflag; }

	void FocusCamera1Move(VECTOR focus1,VECTOR focus2);

	void FocusCamera2Move(VECTOR focus1, VECTOR focus2);

	void PosCamera1Move(VECTOR pos1, VECTOR pos2);
};