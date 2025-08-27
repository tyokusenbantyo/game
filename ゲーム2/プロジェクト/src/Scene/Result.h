#pragma once
#include<DxLib.h>
#include "../Player/Player.h"
#include "../Input/Input.h"
#include "../system/SoundManager.h"
#include "../Scene/SceneBase.h"

class CResultScene:public SceneBase
{
private:
	enum tagResult_SCENE {
		RESULT_SCENE_INIT,
		RESULT_SCENE_LOAD,
		RESULT_SCENE_LOOP,
		RESULT_SCENE_END,
		RESULT_SCENE_RETURN,

		RESLUT_SCENE_NUM
	};

	const int MinSelectBoxX[2] = { 485,485 };
	const int MaxSelectBoxX[2] = { 1205,1205 };
	const int MinSelectBoxY[2] = { 545,725 };
	const int MaxSelectBoxY[2] = { 660,840 };

	enum GRAPH_HANDLE
	{
		GRAPH_GAMEOVER,
		GRAPH_SHOOSE_END,
		GRAPH_END,
		GRAPH_SHOOSE_CONTINUE,
		GRAPH_CONTINUE,
		GRAPH_MOUSE_CARSOL,

		GRAPH_NUM
	};

	char Result_Graph[GRAPH_NUM][256]
	{
		"data/Graph/gameover.png",
		"data/Graph/game_end2.png",
		"data/Graph/game_end1.png",
		"data/Graph/continue2.png",
		"data/Graph/continue1.png",
		"data/Graph/mousecarsol.png",
	};
	int Result_GraphHndl[GRAPH_NUM];


	tagResult_SCENE m_cSceneID;		//シーン保存
	int endpal;
	bool endflag[2];
	int Mousex, Mousey;
	int cardcolor[2] = { 0 };
	bool Soundflag[2];


	int picksize[2];
public:
	//コンストラクタ・デストラクタ
	CResultScene();
	~CResultScene();

	void ButtonExec(int buttonnum);
	//繰り返し行う処理
	int Loop();
	//描画処理
	void Draw();
	//初期化
	void Init();
	//終了処理
	void Exit();
	//データロード
	void Load();
	//毎フレーム呼ぶ処理
	void Step();
private:

};