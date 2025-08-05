#pragma once
#include <iostream>
#include "DxLib.h"
#include "../shot/shotmanager.h"
#include "../Player/Player.h"

#define DEG_TO_RAD(a)	((a) * DX_PI_F / 180.0f)	// ラジアン角に変換する式


constexpr float GRAVITY = 0.1f;		//敵の重力値
constexpr float KNOCKBACKPOWER = 0.2f;			//ノックバックする距離
constexpr float KNOCKBACKPOWERY = 1.0f;			//ノックバックする距離
const float KNOCKBACKPOWER2 = 0.1f;			//ノックバックする距離
const float KNOCKBACKPOWERY2 = 1.0f;			//ノックバックする距離
const float KNOCKBACKDUMMPING = 1.0f;			//ノックバックする距離

constexpr float ENEMYMAXHEALTH[4] = { 50.0f ,80.0f,100.0f,500.0f };
constexpr VECTOR ENEMYMAXSPEED[4] = {0.75f,0.75f,0.75f,
									0.5f, 0.5f, 0.5f,
									0.0f, 0.0f, 0.0f ,
									0.2f,0.2f,0.2f };

constexpr float ENEMY_TUTORIAL_MAXHEALTH[4] = { 50.0f ,80.0f,100.0f,500.0f };
constexpr VECTOR ENEMY_TUTORIAL_MAXSPEED[4] = { 0.0f,0.0f,0.0f,
									0.1f, 0.1f, 0.1f,
									0.0f, 0.0f, 0.0f ,
									0.1f,0.1f,0.1f };

class EnemyBase {
protected:

	float size;
	VECTOR m_vPos;
	VECTOR m_vPlayer_Pos;
	VECTOR m_vCart_Pos;
	VECTOR SpawnPos;
	VECTOR m_vSpeed;
	VECTOR v1;

	//敵番号-----------------------------------
	int Enemy_Kind;
	enum {
		ENEMY_SLIME,
		ENEMY_GOBLIN,
		ENEMY_SKULL,
		ENEMY_ROBO,

		ENEMY_KIND
	};
	//体力関係--------------------------------
	float m_vHealth;			//エネミーの体力
	int damage_prev_anim;		//攻撃を受けたときのプレイヤーのアニメーションナンバー
	bool enemy_hit;				//エネミーがプレイヤーの攻撃モーションに一度ヒットしたかどうか(攻撃が連続で当たらないようにするための処理)
	//モデル関係------------------------------
	int m_iHndl;				//model
	//パラメータ関係------------------------------
	bool m_isActive;			//敵の生存判定
	float m_fRadius;			//敵の半径
	VECTOR m_fRot;				//敵の角度
	float Angle;				//敵のモデルの向き
	//ジャンプ・重力関係----------------------
	float Gspeed = 0.0f;		//敵の重力加速度
	bool GetHitfield;				//地面に当たっているかどうか
	//死亡関係--------------------------------
	bool Dead_flag;				//死亡した瞬間だけtrueになる素材を落とすための変数
	int flame_through;			//数フレームだけ処理を実行させないための変数
	//アタック関係----------------------------
	float SearchRadius;			//攻撃モーションに入る範囲
	float dealing_damage;		//攻撃力（与えるダメージ）
	bool knockbackflag;			//攻撃モーションである= true 攻撃モーションではない = false
	VECTOR knockbackRot;			//ノックバックする方向
	bool attackflag;			//攻撃を始めるフラグ
	//プレイヤーが敵を攻撃したかどうか
	//攻撃した = true 攻撃していない = false
	bool enemy_angry;
	bool Discovered_flag;		//敵がトロッコを攻撃するフラグ
	float attackcooltime;
	//移動関係--------------------------------
	bool moveflag;				//移動と静止を切り替えるフラグ
	float moverag;				//敵がプレイヤーを見失った後、トロッコに向かい始めるまでの静止時間
	//サウンド関係----------------------------
	int randomsound;			//SEをランダムで流す抽選用の数字の格納
	//金関係----------------------------------
	float take_money;			//プレイヤーに与える金	
	//エフェクト関係--------------------------
	int efkID;
	//アニメーション関連----------------------
	float motionrag = 0.0f;			//ジャンプ以外で落下モーションに入るまでの遅延（下がりの段差による不自然なモーションの挙動を改善するため）
	bool DmotionLoopCancel = false;	//ダメージモーションをループさせないための処理
	float Anim_CurrentTime = 0.0f;		//現時点のアニメーション時間	
	float Anim_AddTime = 0.0f;			//アニメーション加算時間
	float Anim_MaxTime = 0.0f;			//使用中のアニメーションの時間
	int AnimeId = -1;					
	int animID = -1;				//あにめID

	int befanimId = -1;				//1フレーム前のあにめID

	bool m_vPlayerActive;
	bool m_vThrowAttackFlug;
	bool m_vAttackMovingflag;

	float Mintake_money;
	int takeRandomMoney;
	bool knockback_flag;

	int Deadnum;
public:

	EnemyBase();
	virtual ~EnemyBase() {};

	virtual void Init() = 0;

	virtual void Step() = 0;

	virtual void Load(int Enemymodel) = 0;

	virtual void Draw() = 0;

	virtual void Exit() = 0;

	virtual void NormalExec(VECTOR PlayerPos,VECTOR CartPos,bool PlayerDown, bool GetHitfield) = 0;

	inline VECTOR HitPosition() { return m_vPos; }
	//半径取得
	float GetRadius(void) { return m_fRadius; }

	float GetTake_Money() { return take_money; }

	//与えるダメージ
	float GetDamage() { return dealing_damage; }

	void ReflectCollision(VECTOR vAddVec);

	 void SetPlayerPos(VECTOR PlayerPos) { m_vPlayer_Pos = PlayerPos; }

	 void SetCartPos(VECTOR CartPos) { m_vCart_Pos = CartPos; }

	 void SetPlayerIsActive(bool PlayerIsActive) { m_vPlayerActive = PlayerIsActive; }

	 void SetThrowAttackFlug(bool ThrowAttackFlug) { m_vThrowAttackFlug = ThrowAttackFlug; }

	 void SetAttackmoving(bool AttackMovingflag) { m_vAttackMovingflag = AttackMovingflag; }

	 int GetStagenumber();

	 void SetHitField(bool hitfield) { GetHitfield = hitfield; }

	 //死んだ場所の座標取得
	 inline VECTOR GetDeadPos() { return m_vPos; }

	 //死亡フラグ
	 bool GetDeadFlug() { return Dead_flag; }

	 void SetIs_Active(int IsActive) { m_isActive = IsActive; }

	 int GetEnemy_kinds() { return Enemy_Kind; }

	 float GetATKCoolTime() { return attackcooltime; }

	 int GetDeadNum() { return Deadnum; }
	 //攻撃開始用半径取得
	 float GetSearchRadius(void) { return SearchRadius; }

	 bool GetIs_Active() { return m_isActive; }

	 //敵がプレイヤーをターゲッティングしているか
	 bool GetEnAngry() { return enemy_angry; }

	 VECTOR Move(VECTOR pos1, VECTOR Pos2);

	 void Damage(float damage_num);

	 //攻撃モーション範囲に入った時の処理
	 virtual void SearchHitCalc()=0;

	 virtual void BulletHitCalc(float damage_taken) = 0;

	 virtual void PlayerHitCalc() = 0;

	 virtual void CartHitCalc() = 0;

	 void DiscoveredExec();

	 virtual void AttackHitCalc(CPlayer& cplayer, bool ThrowAttackflag, float damage_taken) = 0;

	 //リクエスト
	 virtual bool RequestEnemy(const VECTOR& vPos,bool tutorialflag) = 0;

	 VECTOR KnockBack(VECTOR Nkockback, float KnockbackPower, float KnockBackPowerY);

	 

	 void PlayerDiscoveredExec();
};