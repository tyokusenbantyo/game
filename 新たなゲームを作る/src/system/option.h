#include "../Common.h"
#include "DxLib.h"
#include "../input/Input.h"

#pragma once

class COption
{
private:
	const double ButtonWidth = 100.0;
	const double ButtonHeight = 50.0;
	const VECTOR TypeGraphSize = { 200.0,100.0,0 };
	const VECTOR SoundGraphSize = { 300.0,100.0,0 };
	const VECTOR SoundPinGraphSize = { 30.0,30.0,0 };
	const int Sound_pin_move_Height = (int)(SoundGraphSize.x) - (int)(SoundGraphSize.x)/10;

	
	enum DashPlayType
	{
		KeepKeyDash,//shiftキーを押し続けている間ダッシュ
		PushKeyDash,//shiftキーを一度押すと止まるまでダッシュ
		PushChangeDash,//Shiftキーを押すと歩き中であればダッシュに、ダッシュ中であれば歩きに切り替える

		DashModeNum
	};

	enum FocusPlayType
	{
		KeepKeyFocus,//shiftキーを押し続けている間ダッシュ
		PushKeyFocus,//shiftキーを一度押すと止まるまでダッシュ

		FocusModeNum
	};

	enum Optionkinds
	{
		DashMode,
		FocusMode,
		Option_Close,

		Typenum
	};

	enum OPTION_KIND
	{
		GRAPH_OPTION,
		GRAPH_MOUSECARSOL,
		GRAPH_CROSS,
		GRAPH_DASH_TYPE_FRAME,
		GRAPH_FOCUS_TYPE_FRAME,
		GRAPH_SOUND_SE_PIN,
		GRAPH_SOUND_BGM_PIN,
		GRAPH_SOUND_SE_BAR,
		GRAPH_SOUND_BGM_BAR,

		GRAPH_DASHTYPE_A,
		GRAPH_DASHTYPE_SHOOSE_A,
		GRAPH_DASHTYPE_B,
		GRAPH_DASHTYPE_SHOOSE_B,
		GRAPH_DASHTYPE_C,
		GRAPH_DASHTYPE_SHOOSE_C,

		GRAPH_FOCUSTYPE_A,
		GRAPH_FOCUSTYPE_SHOOSE_A,
		GRAPH_FOCUSTYPE_B,
		GRAPH_FOCUSTYPE_SHOOSE_B,

		GRAPH_NUM
	};

	const char Option_Graph[GRAPH_NUM][256]
	{
		"data/Graph/Option.png",
		"data/Graph/mousecarsol.png",
		"data/Graph/x.png",
		"data/Graph/Type_frame.png",
		"data/Graph/Type_frame.png",
		"data/Graph/sound_pin.png",
		"data/Graph/sound_pin.png",
		"data/Graph/sound_bar.png",
		"data/Graph/sound_bar.png",

		"data/Graph/TYPE_A.png",
		"data/Graph/TYPE_A_2.png",
		"data/Graph/TYPE_B.png",
		"data/Graph/TYPE_B_2.png",
		"data/Graph/TYPE_C.png",
		"data/Graph/TYPE_C_2.png",

		"data/Graph/TYPE_A.png",
		"data/Graph/TYPE_A_2.png",
		"data/Graph/TYPE_B.png",
		"data/Graph/TYPE_B_2.png",
	};

	int Option_GraphHndl[GRAPH_NUM];

	int chooseoption;
	int choosetype;
	bool chooseflag;

	int TypetextGraph[Typenum][DashModeNum];

	bool focusmodetype;		//ADSの切り替えか長押しかfalse = 長押しtrue=切り替え

	bool touchpin_flag[2];		//音量調整用のつまみを掴んでいるかどうか
	int BeforeMousepointX;
	int gaussianScreen;
	int gauss = 0;
	VECTOR SoundbarPos[2];
	VECTOR Dash_TypePos[3];
	VECTOR Focus_TypePos[2];

	const VECTOR CrossPos = { 1550,50,0 };
	const int CrossSize = 96;
	int DashGraphColor[3];
	int FocusGraphColor[2];

	int error = 200;
	int Mousex, Mousey = { 0 };
	float changeSoundNum = 0.0f;
public:
	//コンストラクタ・デストラクタ
	COption();
	~COption();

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

	void Draw();

	bool ButtonExec(double minx, double miny, double maxx, double maxy,int Type,int Optionkind);

	void SEExec(double minx, double miny, double maxx, double maxy);

	void BGMExec(double minx, double miny, double maxx, double maxy);
};
