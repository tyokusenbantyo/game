#pragma once

#include <DxLib.h>
#include "../shot/shotmanager.h"
#include "../Input/Input.h"
#include "../Player/Player.h"
#include "../system/SoundManager.h"
class CUI
{
private:

	static const int select_Item_Graph_Num = 2;
	static const int Playing_UI_Num = 2;
	static const int HP_UI_Num = 5;
	//マウス関係------------------------------
	int mousewheelrot;								//現時点でのマウスの回転量
	//UI関係----------------------------------	
	int stringcolor[4];								//素材所持数に応じて所持数の数字の色を変える為の変数
	int SwordPosX,SwordPosY;
	int ItemPosX, ItemPosY;
	int selectposY;
	bool m_ShotMode = false;
	float CartHealth = 0.0f;
	float DownGauge = 0.0f;
	int pal[3];
	int m_materialmode;
	int StartcameraEffectY[2] = { 0,980 };
	int UIpal;
	//ゲーム終了フェード
	bool gameEndFlug = false;					//プレイシーンを終了するフラグ
	int GameEndPal;								//終了する際の暗転のα値

	int UI = 234000;							//アイリスアウト画像の大きさ
	float closetime = 0;						//アイリスアウトする時間							//アイリスアウトに入るフラグ
	
	int routecount;								//どの誘導用テキストを表示するかの値
	bool countchange;							//このフラグがオンになると誘導用テキストが変化
	float route_x;
	float Maxroute_x=500.0f;
	//テキスト関係-----------------------------------------------
	bool tutorialFlug;
	static const int MaxTxt = 36;
	char text[MaxTxt][256];
	int textnum=0;
	int FileHandle;
	int text_x = 100;
	int Randnum = 0;
	int text_y = 800;
	LPCSTR font_path;
	bool Textmode;
	int Graphanim;
	int animflamecount;
	bool animreturnflag;
	int ikeruyokunX,ikeruyokunY;
	int NamePosX,NamePosY ;
	int textboxY;
	int textpal;
	static const int Maxtextflag = 9;
	int textflag[Maxtextflag];
	const int textEndTiming[Maxtextflag] = {6,9,11,13,20,25,28,33,35 };

	//グラフ関係----------------------------------
	enum UI_GRAPH {
		GRAPH_SWORD,
		GRAPH_ITEM,

		GRAPH_PLAYUI,
		GRAPH_PLAYUI_ATK,
		GRAPH_PLAYUI_THROW,
		GRAPH_PLAYUI_DEFENCE,
		GRAPH_PLAYUI_ADS,
		GRAPH_PLAYUI_MATERIAL,
		GRAPH_PLAYUI_WEAPON,

		GRAPH_ITEM_CHOOSE_SLIME,
		GRAPH_ITEM_NOTCHOOSE_SLIME,
		GRAPH_ITEM_SHOOSE_GOBLIN,
		GRAPH_ITEM_NOTCHOOSE_GOBLIN,
		GRAPH_ITEM_SHOOSE_SKULL,
		GRAPH_ITEM_NOTCHOOSE_SKULL,
		GRAPH_ITEM_SHOOSE_ROBO,
		GRAPH_ITEM_NOTCHOOSE_ROBO,

		GRAPH_HP_BOX,
		GRAPH_HP_EMPTY,
		GRAPH_HP_BAR,
		GRAPH_HP_STUN,

		GRAPH_WARNING,
		GRAPH_SELECT,
		GRAPH_IRISOUT,

		GRAPH_NAVI_1,
		GRAPH_NAVI_2,
		GRAPH_NAVI_3,
		GRAPH_NAVI_4,
		GRAPH_TEXT_BOX,

		GRAPH_GOAL,

		GRAPH_NUM
	};

	const char UI_Graph[GRAPH_NUM][256]
	{
		"data/Graph/UI_sword.png",
		"data/Graph/UI_material.png",

		"data/Graph/play_UI.png",
		"data/graph/play_UI_attack.png",
		"data/graph/play_UI_Throw.png",
		"data/graph/play_UI_defence.png",
		"data/graph/play_UI_Ads.png",
		"data/graph/play_UI_Material.png",
		"data/graph/play_UI_Weapon.png",

		"data/graph/UI_material_slime.png",
		"data/graph/UI_material_slime2.png",
		"data/graph/UI_material_Gold.png",
		"data/graph/UI_material_Gold2.png",
		"data/graph/UI_material_Bone.png",
		"data/graph/UI_material_Bone2.png",
		"data/graph/UI_material_Gear.png",
		"data/graph/UI_material_Gear2.png",

		"data/Graph/HPbox.png",
		"data/Graph/HPempty.png",
		"data/Graph/HPber.png",
		"data/Graph/HPstun.png",

		"data/Graph/nomaterial.png",
		"data/Graph/UI_material_select.png",
		"data/Graph/irisout.png",

		"data/Graph/ikeruyokun_1.png",
		"data/Graph/ikeruyokun_2.png",
		"data/Graph/ikeruyokun_3.png",
		"data/Graph/ikeruyokun_2.png",
		"data/Graph/Textbox.png",

		"data/Graph/goal.png",
	};

	enum MISSION_GRAPH
	{

		GRAPH_MISSION_1,
		GRAPH_MISSION_2,
		GRAPH_MISSION_3,

		GRAPH_MISSION_4,
		GRAPH_MISSION_5,
		GRAPH_MISSION_6,

		MISSION_NUM
	};

	const char MISSION_UI_Graph[MISSION_NUM][256]
	{
		"data/Graph/mission1.png",
		"data/Graph/mission5.png",
		"data/Graph/mission2.png",
		
		"data/Graph/mission1.png",
		"data/Graph/mission3.png",
		"data/Graph/mission4.png",
	};

	int m_UIhandle[GRAPH_NUM];

	int m_MissionUIhandle[MISSION_NUM];
public:
	//コンストラクタ・デストラクタ
	CUI();
	~CUI();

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
	void Step(bool ShotMode,
		float cartHealth,
		float Downgauge,
		float healrag,
		int materialmode
	);

	void Update();

	void TextExec();

	void SetIrisOutsize(int IrisOutsize) { UI = IrisOutsize; }
	//描画処理
	void Draw(bool FadeFlug,
		bool routeflag,
		bool Goalmovieflag
	);

	bool GetgameEndFlug() { return gameEndFlug; }
	bool GetTextmode() { return Textmode; }

	void TextFlugCalc(int index,int enemykillnum, float cartHealth);
};