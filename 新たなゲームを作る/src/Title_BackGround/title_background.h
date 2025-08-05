#pragma once

#include "math.h"
#include <DxLib.h>
#include "../input/Input.h"
class Title_Background
{
private:
	//背景の初期化
	VECTOR vGroundPos;
	VECTOR vPlayerPos;
	VECTOR vSkyPos;
	VECTOR vSwordPos;
	VECTOR vSupportPos;

	VECTOR vSkysterRot;
	int iGroundHndl;
	int iPlayerHndl;
	int iSkyHndl;
	int iSwordHndl;
	int iSupportHndl;
	int SkysterHndl;
	float x, y, z ;
	float rx, ry, rz;
	bool rotateflag = false;
	bool moveflag = true;
	//アニメーション関連----------------------
	float Anim_CurrentTime = 0.0f;		//現時点のアニメーション時間	
	float Anim_AddTime = 0.0f;			//アニメーション加算時間
	float Anim_MaxTime = 0.0f;			//使用中のアニメーションの時間
	int AnimeId = -1;
	int animID = 0;				//あにめID
	int Sup_animID = 0;				//いけるよ君のあにめID
	int befanimId = -1;				//1フレーム前のあにめID
	int Sup_befanimId = -1;				//1フレーム前のいけるよ君のあにめID
	
public:
	Title_Background();
	~Title_Background();
	void Init();
	//データ関係のロード
	void Load();
	//データ関係の破棄
	void Delete();
	//終了処理
	void Exit();

	void Update();

	void StartAnimation(int ModelHdl, int AnimeIndex, float AddTime);

	void UpdateAnimation(int ModelHdl);
	//描画処理
	void Draw();
};