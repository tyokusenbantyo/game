#pragma once
#include "DxLib.h"
#include "../enemy/enemymanager.h"

#define MATERIALRADIUS 12.0f//素材の当たり判定

class CMaterialBase {
protected:

	VECTOR m_vPos;
	VECTOR m_vSpeed;
	//レベル関係-------------------------------
	int MaterialLevel = 0;
	//モデル関係------------------------------
	int m_iHndl;						//model
	bool m_isActive;					//素材の生存判定
	float m_fRadius;					//素材の半径
	VECTOR m_fRot;						//素材の角度
	//敵番号-----------------------------------
	int Material_kinds;					//ソザイの種類番号
	enum {
		MATERIAL_SLIME,
		MATERIAL_GOBLIN,
		MATERIAL_SKULL,
		MATERIAL_ROBO,

		MATERIAL_KIND
	};
	//重力関係--------------------------------
	bool baunceflag;					//生成時アイテムが跳ねる演出用フラグ
	float gravity = -0.1f;				//素材の重力値
	float Gspeed = 0.0f;				//素材の重力加速度
	bool GetHitfield;					//地面に当たっているかどうか
public:
	CMaterialBase();
	virtual ~CMaterialBase() {};

	virtual void Init() = 0;

	virtual void Step() = 0;

	virtual void Load(int modelhndl) = 0;

	virtual void Draw() = 0;

	virtual void Exit() = 0;

	//リクエスト
// vPos :初期座標
// vSpeed :移動速度(方向ベクトルで）
//　@return　：true = リクエスト成功false=失敗
	bool RequestMaterial(const VECTOR& vPos, const VECTOR& vSpeed);

	void SetMaterialLevel();

	void SetHitField(bool hitfield) { GetHitfield = hitfield; }

	int GetMaterial_kind() { return Material_kinds; }

	//素材にプレイヤーが当たった時の判定
	void PlayerHitCalc();

	void MagnetHitCalc(VECTOR playerpos);

	bool GetBaunceFlag() { return baunceflag; }
	//生存判定
	// @return : true = 生存 false = 死亡
	bool GetIsActive() { return m_isActive; }

	VECTOR GetPosition() { return m_vPos; }
	//vpos :座標を保存する変数
	void SetPosition(VECTOR& vPos) { vPos = m_vPos; }
	
	//半径取得
	float GetRadius(void) { return m_fRadius; }
	//当たり判定系-----------------------------------
	void ReflectCollision(VECTOR vAddVec);
};