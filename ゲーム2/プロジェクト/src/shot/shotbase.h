#pragma once
#include <iostream>
#include "DxLib.h"
#include "../system/SoundManager.h"

constexpr float SHOTMAXDAMAGE[4] = { 30.0f,35.0f,80.0f,80.0f };
constexpr float ENEMY_SHOTMAXDAMAGE = 200.0f;



class CShotBase {
protected:
	VECTOR m_vPos;						//座標
	VECTOR m_vSpeed;					//移動速度
	//レベル関係------------------------------
	int materiallevel = 0;
	//モデル関係------------------------------
	int m_iHndl;						//モデルハンドル
	float m_GroundfRadius;				//地面用半径
	float m_NPCRadius;					//NPC
	bool m_isActive;					//生存フラグ
	float Remaining_time = 0.0f;		//落ちた素材が残り続ける時間
	float MaxRemaining_time = 0.0f;		//落ちた素材が残り続ける最大時間
	float bulletangle;					//モデルの角度
	//重力関係----------------------
	float gravity = 0.0f;				//弾の重力
	float GSpeed = 0.0f;				//重力加速度
	bool Hitfield;						//地面に当たっているかどうか
	bool GetHitfield;				//地面に当たっているかどうか
	//ダメージ関係------------------
	float Damage;
	//球番号------------------------
	int ShotKind;
	enum Shot_Kinds
	{
		PLAYER_SHOT_SLIME,
		PLAYER_SHOT_GOBLIN,
		PLAYER_SHOT_SKULL,
		PLAYER_SHOT_ROBO,

		ENEMY_SHOT_SKULL,

		ENEMY_KIND
	};
public:
	CShotBase();
	virtual ~CShotBase() {};
	virtual void Init() = 0;

	virtual void Step() = 0;

	virtual void Load(int modelHndl) = 0;

	virtual void Draw() = 0;

	virtual void Exit() = 0;

	void ShotMove();

	void SetHitField(bool hitfield) { GetHitfield = hitfield; }

	bool GetHitField() { return GetHitfield; }
	//生存判定
// @return : true = 生存 false = 死亡
	bool GetIsActive() { return m_isActive; }

	VECTOR GetPosition() { return m_vPos; }
	//vpos :座標を保存する変数
	void SetPosition(VECTOR& vPos) { vPos = m_vPos; }

	int GetShotKind() { return ShotKind; }
	//地面用の半径取得
	float GetGroundRadius(void) { return m_GroundfRadius; }
	//NPC用の半径取得
	float GetNPCRadius(void) { return m_NPCRadius; }

	//与えるダメージ
	float GetDamage() { return Damage; }
	//リクエスト
	// vPos :初期座標
	// vSpeed :移動速度(方向ベクトルで）
	//　@return　：true = リクエスト成功false=失敗
	bool RequestShot(const VECTOR& vPos, const VECTOR& vSpeed, float angle);
	//ヒット後処理系-----------------------------------
	void HitCalc();

	//地面とのヒット後処理
	void ReflectCollision(VECTOR vAddVec);

	virtual void PlayerHitCalc() = 0;
};