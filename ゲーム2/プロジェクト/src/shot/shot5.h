#pragma once
#pragma once
#include <DxLib.h>
#include "../system/SoundManager.h"
#include "math.h"

#define GROUND_RADIUS 3.0f			//素材の地面用のあたり判定
#define NPC_RADIUS 12.0f			//素材のNPC用の当たり判定
#define SHOT_Y 14.0f


class CShot5
{
private:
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
	//重力関係----------------------
	float gravity = 0.0f;			//弾の重力
	float GSpeed = 0.0f;			//重力加速度
	bool Hitfield;				//地面に当たっているかどうか
public:
	//コンストラクタ・デストラクタ
	CShot5();
	~CShot5();

	//初期化
	void Init();

	//データロード
	void Load(int iMdlHndl);
	//終了処理
	void Exit();
	//毎フレーム呼ぶ処理
	void Step(bool GetHitfield);
	//描画処理
	void Draw();



	//リクエスト
	// vPos :初期座標
	// vSpeed :移動速度(方向ベクトルで）
	//　@return　：true = リクエスト成功false=失敗
	bool RequestShot(const VECTOR& vPos, const VECTOR& vSpeed, float SE_size);
	//生存判定
	// @return : true = 生存 false = 死亡
	bool IsActive() { return m_isActive; }
	//座標取得
	//vPos:座標取得する変数
	void GetPosition(VECTOR& vPos) { vPos = m_vPos; }

	inline VECTOR HitPosition() { return m_vPos; }
	//地面用の半径取得
	float GetGroundRadius(void) { return m_GroundfRadius; }
	//NPC用の半径取得
	float GetNPCRadius(void) { return m_NPCRadius; }

	bool GetHitField() { return Hitfield; }
	//当たり判定系-----------------------------------
	//地面との当たり判定
	void ReflectCollision(VECTOR vAddVec);

	void HitCalc();

	void PlayerHitCalc(int Materiallevel);
};