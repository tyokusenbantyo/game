#pragma once

#include<DxLib.h>
#include "../Player/Player.h"
#include "../Input/Input.h"
#include "../system/SoundManager.h"
#include "../Scene/SceneBase.h"

class CClearScene :public SceneBase
{
private:
	enum tagResult_SCENE {
		RESULT_SCENE_INIT,
		RESULT_SCENE_LOAD,
		RESULT_SCENE_LOOP,
		RESULT_SCENE_END,

		RESLUT_SCENE_NUM
	};

	bool endflag;
	int endpal;
	int Mousex, Mousey;

	tagResult_SCENE m_cSceneID;		//シーン保存
	bool stageRetryflag = false;
	int continue_graph[2];
	int game_end_graph[2];
	int clear_graph;

	int carsolGraph;
	bool Soundflag[2];

public:
	//コンストラクタ・デストラクタ
	CClearScene();
	~CClearScene();

	bool GetstageRetryflag() { return stageRetryflag; }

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