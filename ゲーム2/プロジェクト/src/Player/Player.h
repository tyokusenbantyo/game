#pragma once
#include <DxLib.h>
#include "../shot/shotmanager.h"
#include "../Input/Input.h"
#include "../Camera/PlayCamera.h"
#include "../Attack/Attackmanager.h"
#include "../Attack/Attack.h"
#include "../system/effekseer.h"
#include "../PowerUP/Powerup.h"

#define GUARD_Y 10.0f				//防御判定の高さ
#define PLAYER_RADIUS 5.0f			//プレイヤーのあたり判定
#define MAGNET_RADIUS 60.0f			//素材引き寄せのあたり判定
#define GUARD_DECISION 5.0f			//どれだけプレイヤーの前方に防御判定を押し出すか
#define GUARD_RADIUS 7.0f			//プレイヤーのあたり判定
#define MWHEEL_SENS 1				//マウスホイール感度
#define ATTACK_DECISION 10.0f		//どれだけプレイヤーの前方に攻撃判定を押し出すか
#define ATTACK_DECISION2 12.0f		//どれだけプレイヤーの前方に攻撃判定を押し出すか
#define ATTACK_DECISION3 0.0f		//どれだけプレイヤーの前方に攻撃判定を押し出すか
#define DASHATTACK_DECISION 20.0f	//どれだけプレイヤーの前方に攻撃判定を押し出すか
#define ENEMY_ATTACK_GAUGE 480.0f	//敵に攻撃された場合のダウンゲージが回復するまでの時間
#define PLAYER_KNOCKBACKPOWER 0.3f			//ノックバックする距離
#define PLAYER_KNOCKBACKPOWERY 3.0f			//ノックバックする距離



class CPlayer
{
private:
	enum tagPlayerEffect
	{
		EFFECT_ATTACK1,
		EFFECT_ATTACK2,
		EFFECT_ATTACK3,
		EFFECT_DASHATTACK,
		EFFECT_THORWATTACK,
		

		PLAYER_EFFECTNUM
	};
	enum tagPlayerAnim
	{
		PLAYER_ATTACK,//攻撃
		PLAYER_DOWN,//ダウン
		PLAYER_GETREF,//被弾
		PLAYER_JUMP,//ジャンプ
		PLAYER_GUARD,//ガード
		PLAYER_RUN,//走り
		PLAYER_STOP,//静止
		PLAYER_WALK,//歩き
		PLAYER_ATTACK2,//攻撃二段目
		PLAYER_ATTACK3,//攻撃三段目
		PLAYER_THORW,//投げ
		PLAYER_MWALK,//素材所持時の歩き
		PLAYER_MSTOP,//素材所持時の静止
		PLAYER_MRUN,//素材所持時の走り
		PLAYER_SAFEZONE,//セーフゾーン内時のモーション
		PLAYER_SAFEZONEGO,//セーフゾーン出発時のモーション
		PLAYER_CATCH,//剣をつかむときのモーション
		PLAYER_SWORDTHORW,//剣を投げる時のモーション
		PLAYER_DASHATTACK,//ダッシュ攻撃のモーション
		PLAYER_STAGECLEAR,//クリア時のモーション

		PLAYER_ANIMNUM
	};
	static const int MaxHeal_flagoff_num = 9;
	const int Heal_flagoff_num[MaxHeal_flagoff_num] =
	{ PLAYER_DOWN ,
		PLAYER_JUMP,
		PLAYER_GUARD,
		PLAYER_RUN,
		PLAYER_STOP,
		PLAYER_WALK,
		PLAYER_SAFEZONE ,
		PLAYER_SAFEZONEGO ,
		PLAYER_CATCH
	};
	enum MaterialMode
	{
		Material_Slime,
		Material_Goblin,
		Material_Skull,
		Material_ROBO,

		Max_Mode_num
	};

	enum DashPlayType
	{
		KeepKeyDash,//shiftキーを押し続けている間ダッシュ
		PushKeyDash,//shiftキーを一度押すと止まるまでダッシュ
		PushChangeDash,//Shiftキーを押すと歩き中であればダッシュに、ダッシュ中であれば歩きに切り替える

		DashModeNum
	};

	enum FocusPlayType
	{
		KeepKeyFocus,//shiftキーを押し続けている間ねらう
		PushKeyFocus,//shiftキーを一度押すと離すまでねらう

		FocusModeNum
	};

	const float AttackForwardSpeed[3] = 
	{
		0.05f,
		0.2f,
		0.0f,
	};

	//素材投擲関係---------------------------------------------------------
	const int ShotError = 10;//右クリック未使用時に起こる射撃エラー
	const float MaxHandChangeCoolTime = 10.0f;//武器を切り替えた後、次に武器を変更できるまでのクールタイム最大時間

	//素材レベル関係-------------------------------------------------------
	const int BonusMaterialprobabilityLv1 = 25;		//素材獲得数が2倍になる確率
	const int BonusMaterialprobabilityLv2 = 3;		//素材獲得数が3倍になる確率
	//---------------------------------------------------------------------
	const float MaxSearchRadius = 150.0f;			//敵に視認される半径
	const float MaxGravitySpeed = 15.0f;			//重力加速度の限界値

	const float DashATK_OccurrenceTime = 5.0f;		//ダッシュ攻撃が発生するフレーム
	//攻撃関係-------------------------------------------------------------
	const float MinAttack_CancelTiming = 3.75f;		//攻撃を次段に派生させるために必要な最低時間
	const float MaxSecondAttack_CancelTiming = 10.0f;//攻撃を2段目に派生できる最大時間
	const float MaxThardAttack_CancelTiming = 12.0f;//攻撃を2段目に派生できる最大時間
	const int ThardAttack_MinNeedlevel = 2;//3段攻撃を使うのに必要な最低レベル
	const float MaxDashattackspd2 = 1.5f;
	const int ThrowAttack_MinNeedLevel = 3;//剣投げ攻撃を使うのに必要な最低レベル
	//---------------------------------------------------------------------
	//0:attack 1:Down 2:Getref 3:Guard 4:jump 5:run 6:stop 7:walk 8:attack2 9:attack3 10:throw11:Mwalk12:Mstop13:Mrun14:safezone 15:safezonego 16: catch 
	VECTOR m_vPos;					//座標
	VECTOR m_vRot;					//回転角度
	VECTOR m_vSpeed;				//移動速度
	CPlayCamera cPlaycamera;
	//モデル関係------------------------------
	int m_iHndl;					//モデルハンドル
	int m_swordHndl;				//剣のモデルハンドル
	int m_MaterialHndl[4];				//投げる素材のモデルハンドル
	const int frame = 68;					//フレームの位置を保存する変数
	const int frame2 = 84;
	const int frame3 = 69;
	float m_fRadius;				//当たり判定の半径
	float SearchRadius;			//敵がこちらに攻撃を接近し始める間合い
	MATRIX sw_pos;					//手に持つ剣の位置
	MATRIX sh_pos;					//手に持つ投げる素材の位置

	//ジャンプ関係----------------------------
	bool jumpflag;			//ジャンプをしているかのフラグ
	bool befjumpflag;		//1フレーム前のジャンプをしているかのフラグ
	float gravity;			//重力
	float Gspeed;			//重力加速度
	bool Hitfield;			//地面に当たっているか
	float fall_time;			

	//マウス関係------------------------------
	int mousex, mousey;				//マウスの現在地
	float movex, movey;				//マウスの移動量
	int mousewheelrot;				//マウスホイールの回転量
	float HandChangeCoolTime;		//武器を切り替えた後、次に武器を変更できるまでのクールタイム
	//ダッシュ関係----------------------------
	const float Max_DashSpeed[4] = {-1.0f,-1.2f,-1.4f,-1.6f };
	const float Max_WalkSpeed[4] = { 0.0f,-0.2f,-0.4f,-0.6f };
	float Dash_spd;					//ダッシュ時に追加するプレイヤー0の速度
	float acceleration_spd;			//加速
	VECTOR Dashattackspd;
	float Dashattackspd2;
	bool Dashflag;					//ダッシュしているかどうか
	bool DashAtkcanUseflag;			//ダッシュアタックが出せるかどうか
	float DashattackRag;			//ダッシュアタックが出るまでのラグ
	bool DashAttackcountFlug;		//ダッシュアタックが発生するまでのカウントを行うフラグ
	bool DashAttackm_isActive;		//ダッシュアタックの攻撃判定が出ている最中のフラグ
	//ダウン関係------------------------------
	bool m_isActive;				//生存判定　false=ダウン中　true=行動可能状態
	float Invisible_time;			//無敵時間さん
	float Downgauge;				//ダウンゲージの状況
	float MaxDowngauge;				//最大ダウンゲージ
	int DownCount;					//プレイヤーがダウンした回数
	float DownHealRag;		//ダウンゲージが回復し始めるまでの時間　ゲーム画面では非表示
	bool DownGaugeHeal_flag;		//trueになるとモーション終了まで回復しない

	//投擲関係--------------------------------
	//true = 素材投擲モード false = 攻撃モード
	bool m_shotmode;				//素材を投げるモードか攻撃モードか
	float shotangleX;				//縦軸への射撃角度
	bool changeADS;			//ADS切り替え用の変数false =ADSしていない true = ADSしている

	//アタック関係----------------------------
	VECTOR vPos;					//攻撃位置
	VECTOR Atkrot;					//攻撃の向き
	bool m_attackmoving;	//プレイヤーが攻撃の最中かどうか
	bool befattackmoving;	//1フレーム前の攻撃をしているかのフラグ
	bool DashAttackflag;	//ダッシュ攻撃中であるフラグ
	bool NormalAttackflag;	//通常攻撃中であるフラグ
	float DashAttacktime;	//ダッシュアタックが打てるようになるまでのラグ
	VECTOR Attackspeed;				//攻撃方向
	VECTOR knockbackRot;			//ノックバックする方向
	bool knockbackflag;				//ノックバックするフラグ

	//ガード関連------------------------------
	bool m_guardmoving;	    //プレイヤーが防御の最中かどうか
	VECTOR GurPos;					//座標
	VECTOR Guard_Rot;				//回転角度
	bool GuardActive;		//1防御の生存判定
	float m_fGuardRadius;

	//アニメーション関連----------------------
	float motionrag;			//ジャンプ以外で落下モーションに入るまでの遅延（下がりの段差による不自然なモーションの挙動を改善するため）
	bool DmotionLoopCancel;	//ダメージモーションをループさせないための処理
	float Anim_CurrentTime;		//現時点のアニメーション時間	
	float Anim_AddTime;			//アニメーション加算時間
	float Anim_MaxTime = 0.0f;			//使用中のアニメーションの時間
	int AnimeId ;
	int animID;				//あにめID
	int befanimId;				//1フレーム前のあにめID
	bool changeeventflag;	
	const float AnimSpeed = 0.5f;
	//素材関係--------------------------------
	int usematerialmode = 0;						//0:スライム1:ゴブリン2:骨3:ロボット

	float MaterialHad_Num = 0.0f;			//持っている素材の数
	bool m_UseMaterialNum = false;			//素材を消費したかどうか
	int material_probability = 0;			//素材を2倍入手する確率
	int material_magnification = 0;			//素材の入手倍率
	float magnet_fRadius = 0;				//周囲の素材が引き寄せられる当たり判定の半径
	//エフェクト関係--------------------------------
	int m_iEfhndl = -1;
	int m_iEfnum = -1;
	int iID[PLAYER_EFFECTNUM] = { -1 };

	//剣投げ関係------------------------------------
	bool SwordThrowFlug = false;		//剣投げモーション中のみのフラグ
	bool SwordThrowActiveFlug = false;	//剣投げ中のフラグ
	float SwordThrowRag = 0.0f;			//ダッシュアタックが出るまでのラグ
	VECTOR thorwPos;
	//敵との距離計算
	int Enemynum;
	//ギミック---------------------------------------
	bool gravity_changeflag = false;
	//ゲーム終了フラグ------------------------------
	bool fadeflag = false;
	const float Tutorial_ClearLine[2] = { -2082.0f,436.0f };
public:
	//コンストラクタ・デストラクタ
	CPlayer();
	~CPlayer();

	inline VECTOR GetPosition() { return m_vPos; }
	//Y軸角度
	inline VECTOR GetRotate() { return m_vRot; }
	//当たり判定用のposition取得
	void HitPosition(VECTOR& vPos) { vPos = m_vPos; }

	float GetRadius(void) { return m_fRadius; }

	bool IsGetShotModeActive() { return m_shotmode; }

	float GetHandChangeCoolTime() { return HandChangeCoolTime; }
	//当たり判定用のposition取得
	VECTOR GetGuardPosition() { return GurPos; }

	float GetGuradRadius(void) { return m_fGuardRadius; }

	float GetMaterialHad_Num(void) { return MaterialHad_Num; }

	bool IsGuardActive() { return GuardActive; }

	bool IsDashAttack() { return DashAttackflag; }

	bool IsSwordThrowFlug() { return SwordThrowFlug; }

	float GetSearchRadius() { return SearchRadius; }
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
	void Step( AttackManager& cAttackmanager,
		VECTOR GetCam,
		bool GetHitfield,
		ShotManager& cShotmanager, 
		CPowerUp& cpowerup,
		bool clearmovieflag
	);
	//移動をまとめた処理
	void NormalExec(float getCamRot);
	//ダッシュ速度を返す処理
	void DashSpeedExec();
	//ジャンプをまとめた処理
	void JumpExec(bool GetHitfield);
	//ダウン関係をまとめた処理
	void DownExec(int stagenumber);
	//剣と投擲モードを切り替える処理
	void ModeChangeExec();
	//通常攻撃をまとめた処理
	void S_AttackExec(CAttack& cPlayerAttack, AttackManager& cAttackmanager, VECTOR GetCam);
	//剣を投げる処理
	void S_ThrowAttackExec(CAttack& cPlayerAttack, AttackManager& cAttackmanager, VECTOR GetCam);
	//防御に関する処理
	void GuardExec(CAttack& cPlayerAttack, VECTOR GetCam);
	//投擲に関する処理
	void ShotExec(VECTOR GetCam, ShotManager& cShotmanager, int stagenumber);

	VECTOR ShotAngle(float shotpower);
	//パワーアップステージに関する処理
	void PupStageExec(int stagenumber);

	void Update(int stagenumber);

	void Updateanim();
	//ノックバックの処理
	void KnockBackExec();
	//使用する素材を変更する処理
	void UseMaterialChangeExec();
	//歩き、走りなどのサウンド適応に関するプログラム
	void MoveSoundExec();
	//デバッグコマンド
	void DebugCommand();
	//ステージクリアに関する処理
	void ClearExec(bool celarmovieflag, int stagenumber);

	void StartAnimation(int ModelHdl, int AnimeIndex, float AddTime);

	void UpdateAnimation(int ModelHdl);

	//描画処理
	void Draw();

	int GetAnimID() { return animID; }

	float GetDowngauge() { return Downgauge; }

	float GetDownHealRag() { return DownHealRag; }

	float GetMagnetRadius() { return magnet_fRadius; }

	int GetBefAnimID() { return befanimId; }

	int GetUseMaterialmode() { return usematerialmode; }

	bool Getfadeflag() { return fadeflag; }
	//ダウンしているかしてないか
	//めも　未完成の処理　ダウンゲージの処理を制作する際、このメモを消去して、制作する事
	bool IsActive() { return m_isActive; }
	//攻撃モーションかどうか
	bool AttackMoving() { return m_attackmoving; }
	//素材を所持しているかどうか
	bool MaterialNum() { return MaterialHad_Num; }
	//プレイヤーが防御しているかどうか
	bool RequestPlayerGuard(const VECTOR& vPos, const VECTOR& Grdrot);
	//ヒット後処理系-----------------------------------
	//地面とのヒット後処理
	void ReflectCollision(VECTOR vAddVec);
	//プレイヤーのヒット後処理
	void HitCalc(VECTOR enemypos);
	//素材のヒット後処理
	void MaterialHitCalc(int Material_kinds);
	//トロッコのヒット後処理
	void CartHitCalc();
	//ガードのヒット後処理
	void GuardHitCalc();
	//ガードと玉のヒット後処理
	void GuardShotHitCalc();
	//プレイヤーの攻撃のヒット後処理
	void AttackHitcalc();
	//プレイヤーが投げた球のヒット後処理
	void ReUseMaterialHitCalc(bool MaterialHitfield,int material_kind);
	//プレイヤーが投げた剣のヒット後処理
	void SwordHitCalc();
	//金額処理
	void GetMoneyCalc(float TakeMoney);
};

