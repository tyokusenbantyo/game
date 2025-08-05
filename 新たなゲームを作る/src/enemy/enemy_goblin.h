#pragma once
#include <DxLib.h>
#include "../system/SoundManager.h"
#include "../Attack/Attack.h"
#include "../system/effekseer.h"
#include "../enemy/EnemyBase.h"

#define ENEMYRADIUS2 13.0f//敵の当たり判定
#define SEARCHRADIUS2 40.0f//敵がプレイヤーをターゲッティングし続ける距離
#define ENEMYDAMAGE2 600.0f//敵の攻撃力
#define INTEREST_DISTANCE2 150.0f //プレイヤーをターゲッティングが外れる距離




class CEnemy2 :public EnemyBase
{
private:

	const float MaxRandommoveTime = 90.0f;		//一定方向に進み続ける最大時間

	enum Mob2Anim
	{
		ENEMY_ATTACK,
		ENEMY_WALK,
		ENEMY_STOP,

		ANIM_NUM
	};

	const float Mintake_Money = 160.0f;		//倒した際にプレイヤーに与えられる最低金額
	const int take_Random_Money = 60;		//倒した際にプレイヤーに与えられる金額からランダムでプラスされる金額

	//アタック関係----------------------------
	float attackcooltime;		//攻撃をした後のクールタイム
	float attackMaxcooltime = 90.0f;		//攻撃をした後のクールタイム
	bool distanceflag;			//敵が攻撃後に、次の攻撃まで間合いを取るようになるフラグ
	bool Discovered_flag;		//敵がトロッコを攻撃するフラグ
	//移動関係--------------------------------
	int RandommoveX;			//X軸へのランダムな移動方向
	int RandommoveZ;			//Z軸へのランダムな移動方向
	VECTOR RandomPos;			//ターゲッティングをしていない場合に敵が目標とするポジション
	float RandommoveTime;		//一定方向に進み続ける時間

	//アニメーション関連----------------------
	//0:Attack 1:walk 2:stop

public:
	//コンストラクタ・デストラクタ
	CEnemy2();
	~CEnemy2();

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

	float GetATKCoolTime() { return attackcooltime; }
	//ヒット時処理系-----------------------------------
	//敵に弾が当たった時の処理
	void BulletHitCalc( float damage_taken);
	//敵にプレイヤーが当たった時の処理
	void PlayerHitCalc();
	//敵にトロッコが当たった時の処理
	void CartHitCalc();
	//敵がぷれいやーの攻撃に当たった時の処理
	void AttackHitCalc(CPlayer& cplayer, bool ThrowAttackflag, float damage_taken);
	//攻撃モーション範囲に入った時の処理
	void SearchHitCalc();

	void StartAnimation(int ModelHdl, int AnimeIndex, float AddTime);

	void UpdateAnimation(int ModelHdl);
};