#pragma once
#include <DxLib.h>
#include "../system/SoundManager.h"
#include "math.h"

#define ATTACK_Y 10.0f								//攻撃判定の高さ
#define ATTACK_RADIUS 18.0f							//攻撃範囲
#define ATTACK_FIRSTDAMAGE 30.0f					//攻撃力初期値
#define DEG_TO_RAD(a)	((a) * DX_PI_F / 180.0f)	// ラジアン角に変換する式


class CAttack
{
private:
	const float m_attack_duration = 18.0f;			//攻撃持続フレーム
	const float m_Maxattackspeed = 2.0f;			//剣投げ攻撃の速度

	const float Maxm_fAttackknockback_power[4] =
	{
		2.0f,
		10.0f,
		10.0f,
		10.0f,
	};

	VECTOR m_vPos;									//座標
	VECTOR m_vAttack_Rot;							//攻撃の向き
	VECTOR m_vAttack_Spd;							//攻撃の向き
	VECTOR m_vPlayer_Pos;							//プレイヤーの位置
	VECTOR m_v1;									

	float m_fAngle;									//投げた剣のモデルの向き
	int m_iHndl;									//model
	float m_fRadius;								//半径
	bool m_isDashAttackFlug;						//ダッシュ攻撃判定中であるフラグ
	bool m_isActive;								//一段目攻撃生存フラグ
	bool m_isActive2;								//二段目攻撃生存フラグ
	bool m_isActive3;								//三段目攻撃生存フラグ
	bool m_isActiveDash;							//ダッシュ攻撃モーション中であるフラグ
	bool m_isActiveThrowAttack;						//剣投げモーション中フラグ
	float m_fattack_flame = 0.0f;					//現在の攻撃フレーム
	float m_fDamage;								//攻撃ダメージ
	int m_iAttacklevel;								//攻撃レベル
	bool m_isThrowAttackFlug;						//剣投げ攻撃中生存フラグ				
	float m_fAttackspeed;							//剣投げ攻撃の速度
	
	bool m_isReberthflag = false;					//投げた剣がプレイヤーに帰ってくるフラグ
	float m_fMoveSword = 0.0f;						//投げた剣の縦方向のプレイヤーへの追従値			
public:
	//コンストラクタ・デストラクタ
	CAttack();
	~CAttack();

	//初期化
	void Init();

	//データロード
	void Load(int iMdlHndl);
	//終了処理
	void Exit();
	//毎フレーム呼ぶ処理
	void Step(int PLevel, bool DashAttackflag, VECTOR PlayerPos,bool ThrowAttackflag);
	//描画処理
	void Draw();

	void PlayerHitCalc();

	void EnemyHitCalc();
	//リクエスト
	// vPos :初期座標
	// vSpeed :移動速度(方向ベクトルで）
	//　@return　：true = リクエスト成功false=失敗
	bool RequestAttack(const VECTOR& vPos,const VECTOR& atkrot);
	//生存判定
	// @return : true = 生存 false = 死亡
	bool IsActive() { return m_isActive; }

	// @return : true = 生存 false = 死亡
	bool IsThorwAttackActive() { return m_isActiveThrowAttack; }

	// @return : true = 生存 false = 死亡
	bool IsDashAttackActive() { return m_isActiveDash; }
	//座標取得
	//vPos:座標取得する変数
	void GetPosition(VECTOR& vPos) { vPos = m_vPos; }

	//vPos:座標取得する変数
	VECTOR HitPosition() { return m_vPos; }
	//半径取得
	float GetRadius(void) { return m_fRadius; }
	//ダメージ取得
	float GetDamage() { return m_fDamage; }


};