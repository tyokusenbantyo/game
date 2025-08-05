#pragma once
#include <DxLib.h>
#include "../Input/Input.h"
#include "../system/SoundManager.h"


#define MINECART_RADIUS 20.0f	//トロッコのあたり判定

class Title_UI
{
private:
	static const int UICardNum = 4;
	static const int YESNO_Text_num = 2;
	VECTOR m_vPos;				//座標
	VECTOR m_vRot;				//回転角度
	VECTOR v1;
	//タイトルページ関係------------------------------
	int IsTitlepage;
	//UI関係----------------------------------
	int UICardGraph[UICardNum] = { 0 };
	int UIP_any_BGraph = { 0 };
	int carsolGraph = -1;
	int CelecttxtGraph = -1;
	int Mode_bgGraph = -1;
	int Mode_celectGraph = -1;
	int Mode_txtgraph[UICardNum] = { -1 };
	float Card_Centerx[4] = { 50.0,467.5,885.5,1302.5 }, Card_Centery = 500,Card_Centery2 = 550;
	float UI_radius[4] = { 0.0f };
	float card_posX[4] = { 0 };
	float card_posY[4] = { -367.5f * 4,-367.5f,-367.5f * 2,-367.5f * 3 };
	int UIENDpageGraph = 0;
	int UI_YESGraph[YESNO_Text_num];
	int UI_NOGraph[YESNO_Text_num];
	int addnum[4];
	float UI_CenterAngle[4] = { -45 ,125,45,85 };	//UIの回転角度
	float UI_Length = 10;							//UIの回転半径
	float PaB_x = -990, PaB_y = 0;					//PLESS ANY BUTTON の座標
	float celect_txt_x = 990, celect_txt_y = 0;					//2ページ目の操作説明の座標
	float celect_mode_x = -990, celect_mode_y = 0;					//PLESS ANY BUTTON の座標
	float addX[4];
	float addY[4];
	float PlusAngle;
	bool drawflag = true;							//カードを表示する
	bool chooseflag = false;						//カードを選択したかどうか
	float movemidx[2] = { 676.25,1043.75 };			//選択したカードを中心に持っていく際のカードの左上座標
	float movemidy[2] = { 283.75,606.25 };			//選択したカードを中心に持っていく際のカードの右下座標
	float scr_midx = 860.0f, scr_midy = 490;		//スクリーンの中心座標
	int Graphchoose[4] = { 0,0,0,0 };				//マウスカーソルがあっている画像
	int choosedcard = 0;							//パワーアップしたカードの種類
	int Mousex, Mousey = { 0 };						//マウスの座標
	bool PupTimeStartflag = false;				//パワーアップする時間かどうか
	float GraphSize[2] = { 367.5f,367.5f };		//パワーアップ画像の大きさ
	//ゲームスタートフラグ
	bool NewGameFlug = false;
	bool IscameramoveFixflag = false;
	bool UIdelay = false;		//UIのちらつきを抑えるための1F
	int befchoosecard = -1;
	bool Keyboadmode = false;
	int befmousePosx, befmousePosy;
	int CarsolCard;								//カーソルがあっているカード
	bool Isendpageflag = false;					//ゲームを終了するかどうかのUIを表示するフラグ

	int cardcolor[2] = {0};						//ゲーム終了選択肢の色
	float EndPageChoose = -1;					//ゲーム終了選択UIでどちらを選択したか
	float BefEndPageChoose = -1;
	bool choose[2] = { false };
	bool Backflag;

	int LogoGraph;
	int logopal;
	//ダッシュ関係----------------------------
	float Dash_spd = 0.0f;		//ダッシュ時に追加するトロッコの速度
	//体力関係--------------------------------
	bool m_isActive;			//生存判定
	//サウンド関係----------------------------
	int randomsound;			//SEをランダムで流す抽選用の数字の格納
	//透過関係
	int pal;
	int bg_pal;
public:
	//コンストラクタ・デストラクタ
	Title_UI();
	~Title_UI();

	inline VECTOR GetPosition() { return m_vPos; }
	//Y軸角度
	inline VECTOR GetRotate() { return m_vRot; }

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
	void Step(int Titlepage,bool cameramoveFixflag,bool endpageflag);
	//通常の挙動を集めたもの
	void NormalExec(int Titlepage, bool cameramoveFixflag,bool endpageflag);

	bool GetNewGameFlug() { return NewGameFlug; }
	//ゲームを終了するかどうかを質問するUIが表示されているかどうかのフラグ
	bool GetEndPageflag() { return Isendpageflag; }

	bool GetBackflag() { return Backflag; }
	void Update();
	//当たり判定系-----------------------------------
	//描画処理
	void Draw();
};
