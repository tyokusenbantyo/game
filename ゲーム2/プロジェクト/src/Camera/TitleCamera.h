#pragma once
#include "DxLib.h"
#include"math.h"
#include "../input/Input.h"
class TitleCamera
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
	float scenemove = 60.0f;
	float focus_error = 1.0f;
	float Pos_error = 1.0f;
	bool posfixedflag = false;
	bool forcusfixedflag = false;
	bool cameramoveFixedFlug = false;

	int beftitlepage;			//1フレーム前のタイトルページ
public:
	//コンストラクタ・デストラクタ
	TitleCamera();
	~TitleCamera();

	//初期化
	//@vPos       : 視点
	//@vForcus    : 注意点
	//@vUp        : 上方向
	void Init();
	void Init(VECTOR vPos, float fRot = 0.0f);

	//毎フレーム呼ぶ処理
	// @vForcus     :  プレイヤーの座標
	// @fRot        :  プレイヤーの回転角度
	void Step(bool endpageflag,int titlepage);

	void Update();

	void Exit();

	bool GetCameraFixedFlug() { return cameramoveFixedFlug; }
};