#pragma once
#include <DxLib.h>
#include "../system/SoundManager.h"
#include "../Attack/Attack.h"
#include "../system/effekseer.h"
#include "../enemy/EnemyBase.h"

#define ENEMYRADIUS4 25.0f//敵の当たり判定
#define SEARCHRADIUS 30.0f//敵がプレイヤーをターゲッティングし続ける距離
#define ENEMYDAMAGE4 15000.0f//敵の攻撃力
#define GETPOINT 5.0f//倒した際に得られるポイント
#define INTEREST_DISTANCE 250.0f //プレイヤーをターゲッティングが外れる距離



class CEnemy4 :public EnemyBase
{
private:

	const float Mintake_Money = 1000.0f;		//倒した際にプレイヤーに与えられる最低金額
	const int take_Random_Money = 60;			//倒した際にプレイヤーに与えられる金額からランダムでプラスされる金額

	//アタック関係----------------------------
	float Maxboomtime = 300.0f;				//自爆するまでの最大時間
	bool boomcompleteflag = false;
	//アニメーション関連----------------------
	float motionrag = 0.0f;			//ジャンプ以外で落下モーションに入るまでの遅延（下がりの段差による不自然なモーションの挙動を改善するため）
	bool DmotionLoopCancel = false;	//ダメージモーションをループさせないための処理
	int AnimeId = -1;
	int animID = -1;				//あにめID
	//0:Attack 1:walk 2:stop
	int befanimId = -1;				//1フレーム前のあにめID

public:
	//コンストラクタ・デストラクタ
	CEnemy4();
	~CEnemy4();

	//初期化
	void Init();

	//データロード
	void Load(int Enemymodel);
	//終了処理
	void Exit();
	//毎フレーム呼ぶ処理
	void Step();
	//描画処理
	void Draw();


	//トロッコ/プレイヤーへの追従/攻撃
	void NormalExec(VECTOR PlayerPos, VECTOR CartPos, bool PlayerDown, bool GetHitfield);
	//リクエスト
	// vPos :初期座標
	// vSpeed :移動速度(方向ベクトルで）
	//　@return　：true = リクエスト成功false=失敗
	bool RequestEnemy(const VECTOR& vPos, bool tutorialflag);
	//vpos :座標を保存する変数
	void GetPosition(VECTOR& vPos) { vPos = m_vPos; }

	inline VECTOR HitPosition() { return m_vPos; }
	//死んだ場所の座標取得
	inline VECTOR GetDeadPos() { return m_vPos; }
	//半径取得
	float GetRadius(void) { return m_fRadius; }
	//攻撃開始用半径取得
	float GetSearchRadius(void) { return SearchRadius; }

	//与えるダメージ
	float GetDamage() { return dealing_damage; }
	//敵がプレイヤーをターゲッティングしているか
	bool GetEnAngry() { return enemy_angry; }

	bool GetDeadFlug() { return Dead_flag; }

	float GetTake_Money() { return take_money; }



	void StartAnimation(int ModelHdl, int AnimeIndex, float AddTime);
	void UpdateAnimation(int ModelHdl);
	//ヒット時処理系-----------------------------------
	//敵に弾が当たった時の処理
	void PlayerHitCalc();
	//敵に弾が当たった時の処理
	void BulletHitCalc( float damage_taken);
	//敵にトロッコが当たった時の処理
	void CartHitCalc();
	//敵がぷれいやーの攻撃に当たった時の処理
	void AttackHitCalc(CPlayer& cplayer, bool ThrowAttackflag, float damage_taken);
	//攻撃モーション範囲に入った時の処理
	void SearchHitCalc();
};