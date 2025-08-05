
#pragma once
#include "Attack.h"


class AttackManager
{
private:
	//プレイヤーのアタック
	CAttack cPlayerAttack;
	int m_iHndl = -1;
public:
	//コンストラクタ・デストラクタ
	AttackManager();
	~AttackManager();

	//初期化
	void Init();
	//データロード
	void Load();
	//終了処理
	void Exit();
	//繰り返し行う処理
	void Step(bool DashAttackflag,VECTOR PlayerPos,bool ThrowAttackflag);
	//描画処理
	void Draw();

	//プレイヤーのアタックリクエスト
	void RequestPlayerAttack(const VECTOR& vPos,const VECTOR &atkrot);
	//剣投げ判定取得
	bool GetThrowAttack() { return cPlayerAttack.IsThorwAttackActive(); }
	//当たり判定取得
	VECTOR GetHitPos() { return cPlayerAttack.HitPosition(); }
	//ダメージ取得
	float GetDamage() { return cPlayerAttack.GetDamage(); }
	//プレイヤーのアタック情報取得
	CAttack& GetPlayerAttack() { return cPlayerAttack; }//メモ　ここを忘れずに使うこと
};
