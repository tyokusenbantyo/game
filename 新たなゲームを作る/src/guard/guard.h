#pragma once
#include <DxLib.h>
#include "../Input/Input.h"


#define GUARD_RADIUS 7.0f//プレイヤーのあたり判定

class CGuard
{
private:

	VECTOR m_vPos;		//座標
	VECTOR m_vRot;		//回転角度
	VECTOR m_vSpeed;	//移動速度
	float m_fRadius;
	int m_iHndl;		//モデルハンドル
	VECTOR Guard_Rot;	//防御の向き
	bool m_isActive;//生存判定
	const float Guard_duration = 12.0f;//攻撃持続フレーム
	float Guard_flame = 0.0f;//現在の攻撃フレーム
	float takeDamage = 0.0f;//ウケたダメージ
	bool Damageflug;//ダメージを受けているかどうかの判定（未完成）
	
	//プレイヤーのアタック
//本当はメモリの動的確保が望ましい

public:
	//コンストラクタ・デストラクタ
	CGuard();
	~CGuard();

	inline VECTOR GetPosition() { return m_vPos; }
	//Y軸角度
	inline VECTOR GetRotate() { return m_vRot; }
	//当たり判定用のposition取得
	void HitPosition(VECTOR& vPos) { vPos = m_vPos; }

	// @return : true = 生存 false = 死亡
	bool IsActive() { return m_isActive; }

	float GetRadius(void) { return m_fRadius; }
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
	void Step();

	void NormalExec();

	void Update();

	void HitCalc();

	//プレイヤーのガードリクエスト
	bool RequestPlayerGuard(const VECTOR& vPos, const VECTOR& Grdrot);


	//描画処理
	void Draw();
	//プレイヤーのショット情報取得
	//CGuard& GetPlayerGuard() { return cPlayerGuard; }//メモ　ここを忘れずに使うこと

};
