#pragma once
#pragma once

#include <DxLib.h>
#include "../shot/shotmanager.h"
#include "../Input/Input.h"
#include "../Player/Player.h"

constexpr char FIELD_MODEL_PATH[] = { "model/field/titlestage.mv1" };
constexpr char SKY_MODEL_PATH[] = { "model/sky/titletenkyu.mv1" };
constexpr char CHEST_MODEL_PATH[] = { "model/support/chest.mv1" };

class CPause
{
private:
	VECTOR vGroundPos;
	VECTOR vChestPos;
	VECTOR vSkyPos;
	//マウス関係------------------------------
	int mousewheelrot = 0;
	float HandChangeCoolTime = 0.0f;//手に持っている物を変えた後、同フレームでもっているものを変えないためのクールタイム
	//UI関係----------------------------------
	int carsolGraph= -1;
	int secret1G[2] = { -1 };
	int secret2G[2] = { -1 };
	int optionG[2] = { -1 };
	int BtTG[2] = { -1 };
	int iGroundHndl = -1;
	int iSkyHndl = -1;
	int iChestHndl = -1;
	float UI_Centerx = 100, UI_Centery = 800;
	float UI_radius[2] = { 0.0f ,0.0f };
	float UI_rotate = 0.0f;
	float UI_CenterAngle[2] = { -45 ,125 };	//UIの回転角度
	float UI_Length = 60;		//UIの半径
	float addX[2];
	float addY[2];
	float GraphSize[2] = { 180.0f,140.0f };
	bool m_ShotMode = false;
	float materialnum = 0.0f;
	int plusx = 100, plusy = 900, minx = 300, miny = 1000;
	float DrawTime = 30.0f;
	float CartHealth = 0.0f;
	float UICartHealth = 50000.0f;
	float DownGauge = 0.0f;
	float HealTime = 0.0f;
	bool pauseflag = false;
	bool pausecameraflag = false;
	int pal = 0;
	int endpal = 0;
	int Mousex, Mousey = { 0 };
	int menupal = 0;
	bool textflag = false;
	//アニメーション関連----------------------
	float Anim_CurrentTime = 0.0f;		//現時点のアニメーション時間	
	float Anim_AddTime = 0.0f;			//アニメーション加算時間
	float Anim_MaxTime = 0.0f;			//使用中のアニメーションの時間
	int AnimeId = -1;
	int animID = 0;				//あにめID
	int befanimId = -1;				//1フレーム前のあにめID
	bool BtTflag = false;			//タイトルに戻るフラグ
	bool endpalflag;
	int cardcolor[4] = { 0 };
	int EndPageChoose = -1;
	int BefEndPageChoose = -1;
	
	bool choose[4] = {false};

public:
	//コンストラクタ・デストラクタ
	CPause();
	~CPause();

	//初期化
	// @vPos  :座標
	// @vRot  :回転角度
	void Init();
	//データ関係のロード
	void Load();
	//データ関係の破棄
	void Delete();
	//終了処理
	void Exit();
	//毎フレーム呼ぶ処理
	void Step();

	void Update();

	void StartAnimation(int ModelHdl, int AnimeIndex, float AddTime);

	void UpdateAnimation(int ModelHdl);

	void PauseExec();

	void OptionExec();

	bool GetPauseExec() { return pauseflag; }

	void selectExec(float minx, float miny, float maxx, float maxy, int Flugnum);

	bool GetPauseCameraExec() { return pausecameraflag; }

	bool GetBtTflag() { return BtTflag; }

	//描画処理
	void Draw();


};