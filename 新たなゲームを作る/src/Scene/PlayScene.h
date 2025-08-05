#pragma once
#include<DxLib.h>

#include "../Camera/CameraManager.h"
#include "../Player/Player.h"
#include "../Background/Background.h"
#include "../shot/shotmanager.h"
#include "../enemy/enemymanager.h"
#include "../Collision/CollisionManager.h"
#include "../system/SoundManager.h"
#include "../Background/sky.h"
#include "../Camera/PlayCamera.h"
#include "../Attack/Attackmanager.h"
#include "../Cart/Cart.h"
#include "../material/MaterialManager.h"
#include "../field/field.h"
#include "../system/UI.h"
#include "../PowerUP/Powerup.h"
#include "../system/effekseer.h"
#include "../system/Pause.h"
#include "../system/option.h"
#include "../system/Loading.h"
#include "../Scene/SceneBase.h"

class CPlayScene :public SceneBase
{
private:
	enum tagPLAY_SCENE {
		PLAY_SCENE_INIT,
		PLAY_SCENE_LOAD,
		PLAY_SCENE_LOOP,
		PLAY_SCCENE_END,
		PLAY_SCENE_RETURN,
		PLAY_SCENE_CLEAR,

		PLAY_SCENE_NUM
	};


	int endpal;
	bool palflag;
	bool fade;

	float time;
	float Maxtime;
	int shrowflame = 0;
	bool enemyHitcheck = false;
	bool shotHitcheck[5] = { false,false,false,false,false };
	bool materialHitcheck = false;
	int befStagenumber = -1;
	int endstage = -1;
	bool prev_info_reset_flag = false;//前回のゲームの情報を破棄するリセットし終えたらtrue

	EnemyManager enemymanager;		//敵マネージャー
	CCameraManager cCameraManager;	//カメラマネージャ
	CPlayer cPlayer;				//プレイヤー処理
	Background cBackground;			//背景処理
	CSky cSky;
	tagPLAY_SCENE m_cSceneID;		//シーン保存
	ShotManager cShotManager;		//ショットマネージャー
	CPlayCamera cPlayCamera;		//プレイカメラ
	AttackManager cAttackmanager;	//アタックマネージャー
	CCart cCart;			//トロッコ処理
	MaterialManager cMaterialManager;			//素材処理
	CUI cUI;						//UI処理
	CPowerUp cPowerUp;
	CEffekseerCtrl cEffecseer;
	CPause cPause;
	COption cOption;
	CLoading cLoading;
	CField cField;
public:
	//コンストラクタ・デストラクタ
	CPlayScene();
	~CPlayScene();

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


	void StageBGMchanger(bool prev_info_reset_flag,int stagenumber);
	
};