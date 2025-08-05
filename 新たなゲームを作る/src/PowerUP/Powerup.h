#pragma once
#include <DxLib.h>
#include "../Input/Input.h"
#include "../system/SoundManager.h"


#define MINECART_RADIUS 20.0f	//トロッコのあたり判定

class CPowerUp
{
private:
	//レベルアップカードの種類
	enum Card_kind {
		CARD_HEALTH,
		CARD_POWER,
		CARD_SPEED,
		CARD_MATERIAL,

		CARD_NUM
	};

	const VECTOR Carsol_Pos[CARD_NUM]
	{
		230, 200,0,
		645, 200,0,
		1065, 200,0,
		1480, 200,0,
	};

	enum PowerUpCard_NUM {
		PLAYER_LEVEL1,
		PLAYER_LEVEL2,
		PLAYER_LEVEL3,
		PLAYER_LEVEL4,

		CARD_LEVEL_NUM
	};

	const char PowerUpCard_Graph[CARD_NUM][CARD_LEVEL_NUM][256]
	{
		"data/Graph/Health1.png",
		"data/Graph/Health2.png",
		"data/Graph/Health3.png",
		"data/Graph/Health4.png",

		"data/Graph/Power1.png",
		"data/Graph/Power2.png",
		"data/Graph/Power3.png",
		"data/Graph/Power4.png",

		"data/Graph/Speed1.png",
		"data/Graph/Speed2.png",
		"data/Graph/Speed3.png",
		"data/Graph/Speed4.png",

		"data/Graph/Material1.png",
		"data/Graph/Material2.png",
		"data/Graph/Material3.png",
		"data/Graph/Material4.png"
	};

	enum PowerUpCard_Text_NUM {
		TEXT_LEVEL1,
		TEXT_LEVEL2,
		TEXT_LEVEL3,
		TEXT_LEVEL4,

		TEXT_LEVEL_NUM
	};

	const char PowerUptext_Graph[CARD_NUM][CARD_LEVEL_NUM-1][256]
	{

		"data/Graph/Pup_HL1.png",
		"data/Graph/Pup_HL2.png",
		"data/Graph/Pup_HL3.png",

		"data/Graph/Pup_AL1.png",
		"data/Graph/Pup_AL2.png",
		"data/Graph/Pup_AL3.png",

		"data/Graph/Pup_ML1.png",
		"data/Graph/Pup_ML2.png",
		"data/Graph/Pup_ML3.png",

		"data/Graph/Pup_SL1.png",
		"data/Graph/Pup_SL2.png",
		"data/Graph/Pup_SL3.png",
	};

	enum PowerUpUI_NUM {
		UI_CARSOL,
		UI_TEXT_BAR,
		UI_IRISOUT,
		UI_CELECT_TEXT_GRAPH,
		UI_MONEYGRAPH,

		UI_NUM
	};

	const char PowerUpUI_Graph[UI_NUM][256]
	{
		"data/Graph/mousecarsol.png",
		"data/Graph/Pup_textber.png",
		"data/Graph/irisout.png",
		"data/Graph/celectP_text2.png",
		"data/Graph/money.png",
	};

	const char NumberText_graph[256]
	{
		"data/Graph/num_text_64.png"
	};
	int m_Levelhandle[CARD_NUM][CARD_LEVEL_NUM];

	int m_Leveltexthandle[CARD_NUM][CARD_LEVEL_NUM-1];

	int m_PowerUpUIhandle[UI_NUM];

	VECTOR m_vPos;				//座標
	VECTOR m_vRot;				//回転角度
	VECTOR v1;

	VECTOR vSupportPos;
	//プレイヤー関係------------------------------
	VECTOR m_vplayerPos;
	//モデル関係------------------------------
	float Angle;				//トロッコのモデルの向き
	float m_fRadius;			//モデルの半径
	int m_iHndl;				//モデルハンドル
	VECTOR subvec;
	//UI関係----------------------------------
	float Card_Centerx[4] = {50.0,467.5,885.5,1302.5}, Card_Centery = 100;
	float UI_radius[4] = { 0.0f };
	float card_posX[4] = { 0 };
	float card_posY[4] = { -367.5f*4,-367.5f,-367.5f*2,-367.5f*3 };
	int addnum[4];
	float UI_rotate = 0.0f;
	float UI_CenterAngle[4] = { -45 ,125,45,85 };	//UIの回転角度
	float UI_Length = 10;						//UIの回転半径
	float addX[4];
	float addY[4];
	float PlusAngle;
	bool drawflag = true;						//カードを表示するグラフ
	bool chooseflag = false;					//カードを選択したかどうか
	float movemidx[2] = { 676.25,1043.75 };		//選択したカードを中心に持っていく際のカードの左上座標
	float movemidy[2] = { 283.75,606.25 };		//選択したカードを中心に持っていく際のカードの右下座標
	float scr_midx = 860.0f, scr_midy = 490;	
	int Graphchoose[4] = {0,0,0,0};				//マウスカーソルがあっている画像のサイズを大きくする
	int choosedcard = 0;						//パワーアップしたカードの種類
	int Mousex, Mousey = { 0 };					//マウスの座標
	bool PupTimeStartflag = false;				//パワーアップする時間かどうか
	float GraphSize[2] = { 367.5f,367.5f };		//パワーアップ画像の大きさ
	int UI = 234000;							//アイリスアウト画像の大きさ
	float closetime =0;							//アイリスアウトする時間
	
	int lastchoosecard;							//最後に選択した強化選択
	bool textflag;
	int pal[4] = {-1};
	int textnum;
	//金額関連----------------------------------------------------------------
	float PowerUpcost[4];						//強化に必要とする金額				
	bool MoneyUseflag = false;					//お金を使用したフラグ
	int MoneyNumberHndl[10];					//金額の数値グラフ
	int prevMoney;								//1フレーム前の金額
	int textMoney;								//テキストとして表示するための金額
	int MoneyNum;								//金額の桁数
	//-------------------------------------------------------------------------
	int Loadingcount;
	int Now_Graph_num;
	int iSupportHndl;
	//アニメーション関連----------------------
	float Anim_CurrentTime = 0.0f;				//現時点のアニメーション時間	
	float Anim_AddTime = 0.0f;					//アニメーション加算時間
	float Anim_MaxTime = 0.0f;					//使用中のアニメーションの時間
	int AnimeId = -1;

	float Anim_CurrentTime2 = 0.0f;				//現時点のアニメーション時間	
	float Anim_AddTime2 = 0.0f;					//アニメーション加算時間
	float Anim_MaxTime2 = 0.0f;					//使用中のアニメーションの時間
	int AnimeId2 = -1;
	int animID = -1;							//あにめID
	float changeanimcount = 0.0;
	//0:stop 1:talk 2:bye 3:stand
	int befanimId = -1;							//1フレーム前のあにめID
	int Sup_animID = 1;							//いけるよ君のあにめID
	int Sup_befanimId = -1;						//1フレーム前のいけるよ君のあにめID

	bool motionLoopCancel = false;				//モーションをループさせないための処理
	//ダッシュ関係----------------------------
	float Dash_spd = 0.0f;						//ダッシュ時に追加するトロッコの速度
	//体力関係--------------------------------
	bool m_isActive;							//生存判定
	//サウンド関係----------------------------
	int randomsound;							//SEをランダムで流す抽選用の数字の格納
public:
	//コンストラクタ・デストラクタ
	CPowerUp();
	~CPowerUp();

	inline VECTOR GetPosition() { return m_vPos; }
	//Y軸角度
	inline VECTOR GetRotate() { return m_vRot; }
	//当たり判定用のposition取得
	void HitPosition(VECTOR& vPos) { vPos = m_vPos; }

	float GetRadius(void) { return m_fRadius; }

	float Getm_isActive() { return m_isActive; }
	//初期化
	// @vPos  :座標
	// @vRot  :回転角度
	void Init();
	void Init(VECTOR vPos, VECTOR vRot);
	//データ関係のロード
	void Load();
	//データ関係の破棄
	void Delete();
	//終了処理
	void Exit();
	//毎フレーム呼ぶ処理
	void Step(VECTOR playerpos);
	//通常の挙動を集めたもの
	void NormalExec(int stagenumber);
	void DollExec(int stagenuber);
	//体力レベルの変更処理
	void HealthExec();
	//攻撃レベルの変更処理
	void PowerExec();
	//素材レベルの変更処理
	void MaterialExec();
	//速度レベルの変更処理
	void  SpeedExec();
	//所持金の変更処理
	void MoneyExec();

	void StartAnimation(int ModelHdl, int AnimeIndex, float AddTime);

	void UpdateAnimation(int ModelHdl);

	void Update();


	//当たり判定系-----------------------------------
	//描画処理
	void Draw();
};
