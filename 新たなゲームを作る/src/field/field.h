#pragma once
#include <DxLib.h>
#include "../system/SoundManager.h"
#include "../system/effekseer.h"


#define MAX_STAGE 6
#define MAX_GIMIC 4
#define GIMIC_RADIUS 25.0f
#define GIMIC_DRAWRADIUS 250.0f

#define MAX_TUTORIAL_GIMIC 3
#define TUTORIAL_TEXT_RADIUS 160.0f
#define GIMIC2_RADIUS 20.0f


#define MAX_MOVEFIELD_NUM 6

#define MAX_SLIDEMOVEFIELD_NUM 5



class CField {
private:
	enum tagGimicEffect
	{
		EFFECT_GIMIC,


		GIMIC_EFFECTNUM
	};

	enum tagStageNum
	{
		STAGE_1,
		STAGE_SAFE_ZONE,
		STAGE_2,
		STAGE_3,
		STAGE_4,
		STAGE_TUTORIAL,

		STAGE_NUM
	};

	const int m_iStartfirststage = STAGE_1;		//ゲーム開始時のステージ
	const int m_iFogcolor = 150;				//霧のカラー
	const float m_fFogscale = 700.0f;			//霧の濃さ
	const float m_fMaxPinRadius = 8.0f;			//ピンの当たり判定大きさ
	const float m_fMaxm_fNextstagetime = 300.0f;	//セーフゾーンから次のステージに移行するまでの最大時間

	enum Tutorial_KIND							//チュートリアルの総数
	{
		TUTORIAL_JUMP,							//ジャンプのチュートリアル		
		TUTORIAL_MOVE,							//移動のチュートリアル		
		TUTORIAL_VIEW,							//視点移動のチュートリアル		
		TUTORIAL_DASH,							//ダッシュのチュートリアル		
		TUTORIAL_ATTACK,						//攻撃のチュートリアル		
		TUTORIAL_Guard,							//ガードのチュートリアル		
		TUTORIAL_CHANGE,						//武器切り替えのチュートリアル		
		TUTORIAL_REPAIR,						//修繕のチュートリアル		

		TUTORIAL_NUM							//チュートリアルの総数
	};

	const char m_cTutorial_graph[TUTORIAL_NUM][256]//チュートリアルの画像
	{
		"data/Graph/tutorial_jump.png",			//ジャンプのチュートリアル画像
		"data/Graph/tutorial_move.png",			//移動のチュートリアル画像		
		"data/Graph/tutorial_view.png",			//視点移動のチュートリアル画像
		"data/Graph/tutorial_dash.png",			//ダッシュのチュートリアル画像		
		"data/Graph/tutorial_Attack.png",		//攻撃のチュートリアル画像		
		"data/Graph/tutorial_Guard.png",		//ガードのチュートリアル画像
		"data/Graph/tutorial_change.png",		//武器切り替えのチュートリアル画像	
		"data/Graph/tutorial_repair.png",		//修繕のチュートリアル画像
	};

	enum StageGraph_KIND						//チュートリアルの総数
	{
		GRAPH_PIN,								//ピンの画像

		GRAPH_NUM								//画像の総数
	};

	const char m_cStagegraph[GRAPH_NUM][256]	//ステージで使用する画像
	{
		"data/Graph/pin.png"					//ピンの画像
	};

	int m_iStageGraphhndl[GRAPH_NUM];			//ステージで使用する画像ハンドル
		
	int	m_iHndl[MAX_STAGE];						//ステージのモデルハンドル

	int m_iHitboxHndl[MAX_STAGE];				//ステージの当たり判定モデルハンドル
	bool m_isHitFlag;							//ステージに当たったがどうか
	float m_fNextstagetime;
	
	bool m_isNextstageflag = false;				//次のステージに移行するフラグ
	int m_iPrevstagetime;						//次のステージがどれか参照するための変数

	//ギミック用-------------------------------
	//ステージ1--------------------------------------------------------------
	float m_fRadius;							//ギミックによる当たり判定の半径
	float m_fDrawRadius;						//ギミックの説明などが描画される半径
	int m_iBox_hndl[2];							//ゲーム内のギミックの箱のモデルハンドル
	int m_iWall_hndl;							//ゲーム内のギミックの壁のモデルハンドル
	bool m_isGimicActive = false;				//ギミックのオンオフフラグ			
	bool m_isLever_flug;						//レバーのオンオフフラグ			
	bool m_isWatchIsActive = false;				//ギミック説明が見えている状態かどうか
	int m_iStage1_lever_hndl[2];				//ステージ1のレバーのモデルハンドル		

	VECTOR m_vStage1_leverPos[2];				//ステージ1のレバーの位置
	VECTOR m_vStage1_lever_Rot[2];				//ステージ1のレバーの角度
	VECTOR m_vStage1_wallpos;					//ステージ1のギミック壁の位置
	VECTOR m_vGimicPos;							//ステージ1のギミックの位置
	VECTOR m_vBoxgimicPos;						//ステージ1のギミックの箱の位置
	//ステージ2--------------------------------------------------------------
	//レバーギミック
	int m_iMovefield_hndl[MAX_MOVEFIELD_NUM];	//一つ目の動く床のハンドル
	bool m_isGimicActive2 = false;				//ギミックのオンオフフラグ
	VECTOR m_vGimic2Pos[MAX_MOVEFIELD_NUM];		//ステージ2のギミックの位置
	float m_fRadius2;							//ステージ2のギミックの当たり判定の半径	
	int m_iStage2_lever_hndl[2];				//ステージ2のレバーのモデルハンドル		
	VECTOR m_vStage2_leverPos[2];				//ステージ2のレバーの位置
	VECTOR m_vStage2_lever_Rot[2];				//ステージ2のレバーの角度

	int m_iEfhndl[MAX_GIMIC] = { -1 };			//エフェクトハンドル
	int m_iEfnum = -1;							//エフェクト番号
	int m_iID =  -1;							//エフェクトID

	//架け橋ギミック
	//必要なもの　動く床モデル.判定、紐モデル.判定、橋モデル.判定、動く床の起動するフラグ.判定
	int m_iMovefield_hndl2;						//動く床のモデルハンドル
	int m_iString_hndl[2];						//紐のモデルハンドル
	int m_iBridge_hndl;							//橋のモデルハンドル
	int m_iButton_hndl;							//ボタンのモデルハンドル
	
	VECTOR m_vBridge_Rot;						//橋の角度
	VECTOR m_vMovefield2Pos;					//動く床２の位置
	VECTOR m_vBridgePos;						//橋の位置
	VECTOR m_vStringPos[2];						//橋の位置
	VECTOR m_vButton_Pos;						//ボタンの位置
	//ステージ2最後のギミック
	int m_iButton_hndl2[2];						//ボタンのモデルハンドル
	int m_iS_Movefield_hndl[MAX_SLIDEMOVEFIELD_NUM];//横移動する床のモデルハンドル

	VECTOR m_vButton_Pos2[2];					//ボタンの位置
	VECTOR m_vS_Gimic2Pos[MAX_SLIDEMOVEFIELD_NUM];//横移動する床の位置
	
	
	bool m_isP_Button_flag;						//プレイヤーがボタンを押しているフラグ
	bool m_isMovefield_MoveMode;					
	bool m_isBridgefall_flag[2];				//紐を切ったらtrueになるフラグ
	bool m_isBridgefallEnd_flag;				//つり橋が降下し終わったフラグ
	bool m_isButtonbridgeStart_flag;			//橋を動かすフラグ		
	bool m_isButtonEnd_flag;					//動く床の上下を切り替えるフラグ		
	//チュートリアル用----------------------------------------------------------
	float m_fGraphsize[TUTORIAL_NUM];			//画像サイズ
	int m_iTutorialGraphHndl[TUTORIAL_NUM];		//画像ハンドル
	VECTOR m_vTutorialPos[TUTORIAL_NUM];		//チュートリアル画像の位置
	bool m_isTutorial_watchActive[TUTORIAL_NUM];//チュートリアル画像が表示される範囲に入っているか
	float m_fTutorial_Radius;					//チュートリアル画像が表示される範囲の半径

	int m_iTutorialGimicHndl[MAX_TUTORIAL_GIMIC];//チュートリアルギミックのモデルハンドル
	VECTOR m_vTutorialModelPos[MAX_TUTORIAL_GIMIC];//チュートリアルギミックの位置
	VECTOR m_vTutorialModelFinalPos[MAX_TUTORIAL_GIMIC];//チュートリアルギミックの最終位置
	bool m_isGimicflag[MAX_TUTORIAL_GIMIC];		//チュートリアルギミックの起動フラグ
	VECTOR m_vTarget_Rot;						//チュートリアルの的の当たり判定の半径
	const float m_fStartgimicposY = -160.0f;	//開始時のギミック位置		
	int m_iTutorialmodelhndl;					//チュートリアル中のNPCモデルハンドル		
	VECTOR m_vSup_model_pos;					//チュートリアル中のNPCの座標		
	VECTOR m_vPlayerPos;						//チュートリアル中のプレイヤーの座標
	VECTOR m_vCartPos;							//チュートリアル中のカートの座標
	float m_fPointRadius;						//チュートリアルピンの当たり判定の半径
	float m_fPinMoveY;							//チュートリアルピンの上下動作する値
	bool m_isPinMoveflag;						//チュートリアルピンの上下動作を切り替えるフラグ
	int m_iPinPoint;							//チュートリアルピンの上下動作を切り替えるフラグ
	const float m_fTargetradius = 25.0f;		//的の半径

public:
	CField();
	~CField();

	bool m_isPinUpdateflag[TUTORIAL_NUM];		//ピンの位置を更新するフラグ
	VECTOR m_vTutorialPointPos[TUTORIAL_NUM];	//ピンの位置
	//ヒット後処理--------------------------------------------
	//素材のヒット後処理
	void MaterialHitCalc();
	//ギミックに対する攻撃ヒット後処理
	void AttackHitCalc();
	//ギミックの開設が表示される判定
	void GimicHitCalc();
	//ギミックの開設が非表示になる判定
	void NotGimicHitCalc();
	//チュートリアルの的のヒット後判定
	void TargetHitCalc();
	//チュートリアル看板が表示される判定
	void Tutorial_HitCalc(int iID);
	//チュートリアル看板が非表示になる判定
	void Tutorial_NotHitCalc(int iID);

	void Gimic2_String1_HitCalc();

	void Gimic2_String2_HitCalc();

	void P_Button_PushCalc();

	void  P_Button_NotPushCalc();
	//-----------------------------------------------------
	float GetTEXT_Radius() { return m_fTutorial_Radius; }

	void HitTextPosition(VECTOR& vPos,int iID) { vPos = m_vTutorialPos[iID]; }
	//当たり判定用のposition取得
	void HitPosition(VECTOR& vPos) { vPos = m_vGimicPos; }

	void HitleverPosition(VECTOR& vPos) { vPos = m_vStage1_leverPos[0]; }

	void HitPosition2(VECTOR& vPos) { vPos = m_vStage2_leverPos[0]; }

	void HitStringPosition1(VECTOR& vPos) { vPos = m_vStringPos[0]; }

	void HitStringPosition2(VECTOR& vPos) { vPos = m_vStringPos[1]; }

	void HitP_ButtonPosition2(VECTOR& vPos) { vPos = m_vButton_Pos2[1]; }

	void HitTutorialPosition(VECTOR& vPos, int iID) { vPos = m_vTutorialPointPos[iID]; }

	float GetRadius(void) { return m_fRadius; }

	float GetRadius2(void) { return m_fRadius2; }

	float GetPoint_Radius(void) { return m_fPointRadius; }

	VECTOR GetPosition(void) { return m_vGimicPos; }

	VECTOR GetTutorialTargetPos(void) { return m_vTutorialModelPos[2]; }

	float Gettargetradius(void) { return m_fTargetradius; }

	bool GetPointflag(int iID) { return m_isGimicflag[iID]; }

	float Getm_fDrawRadius(void) { return m_fDrawRadius; }
	
	 void	Init( int iEndstage);

	 void	Exit();

	 void	LoadData();

	 void	Draw(bool stage2_m_field_flag ,int stage2_movepos);

	VECTOR HitCheck(VECTOR vCenter, float fRadius);

	void TutorialPointHitcalc(int index, int enemykillnum,bool shotmode,float cartHealth);

	bool GetHitFlag() { return m_isHitFlag; }

	bool GetGimicActive() { return m_isGimicActive; }

	bool GetGimicActive2() { return m_isGimicActive2; }

	bool GetGimicActive2_2() { return m_isBridgefallEnd_flag; }

	bool GeButtonEnd_flag() { return m_isButtonEnd_flag; }

	void SetPlayerPos(VECTOR Playerpos) { m_vPlayerPos = Playerpos; }

	void SetCartPos(VECTOR Cartpos) { m_vCartPos = Cartpos; }

	int GetTUTORIAL_NUM() { return TUTORIAL_NUM; }

	VECTOR HitExec(MV1_COLL_RESULT_POLY_DIM res, VECTOR vCenter, float fRadius,VECTOR vOut);
};
