#pragma once
#include<Dxlib.h>
#include"TitleScene.h"
#include "../Camera/CameraManager.h"
#include "../Title_BackGround/title_background.h"
#include "../system/SoundManager.h"
#include "../system/TitleUI.h"
#include "../system/option.h"
#include "../system/Loading.h"
#include "../Scene/SceneBase.h"

class CTitleScene :public SceneBase
{
private:
	enum tagTITLE_SCENE
	{
		TITLE_SCENE_INIT,
		TITLE_SCENE_LOAD,
		TITLE_SCENE_LOOP,
		TITLE_SCENE_END,

		TITLE_SCENE_NUM
	};

	bool fade;
	bool palflag;

	tagTITLE_SCENE m_cSceneID;
	CCameraManager cCameraManager;	//カメラマネージャ
	Title_Background cT_BackGround;
	Title_UI cT_UI;
	COption cOPtion;
	CLoading cLoading;
	VECTOR defaultCameraPos = { 0,0,0 };
	int titlepagenumber = 0;

	bool onlineflag; 

	bool endpageflag=false;

	float Soundtime;
public:
	//コンストラクタ・デストラクタ
	CTitleScene();
	~CTitleScene();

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

	int GetPageNumber() { return titlepagenumber; }

private:
	

};