#pragma once
#include <DxLib.h>
#include "../system/SoundManager.h"
#include "../Attack/Attack.h"
#include "../shot/shotmanager.h"
#include "../system/effekseer.h"
#include "../enemy/EnemyBase.h"

#define ENEMYRADIUS3 20.0f//敵の当たり判定
#define GETPOINT 5.0f//倒した際に得られるポイント
#define SEARCHRADIUS3 150.0f//敵がプレイヤーをターゲッティングし続ける距離
#define ENEMYDAMAGE3 600.0f//敵の攻撃力
#define INTEREST_DISTANCE3 150.0f //プレイヤーをターゲッティングが外れる距離

constexpr char WEAPON_MODEL_PATH[] = { "model/enemy/mob3_weapon.mv1" };

class CEnemy3 :public EnemyBase
{
private:
	ShotManager cShotManager;
	const float Mintake_Money = 200.0f;		//倒した際にプレイヤーに与えられる最低金額
	const int take_Random_Money = 60;		//倒した際にプレイヤーに与えられる金額からランダムでプラスされる金額

	//モデル関係------------------------------
	int weapon_hndl;			//武器のハンドル
	//アタック関係----------------------------
	float Shotmaxcount = 142.0;
	VECTOR shotrot;//攻撃の向き

	//0:attack 1:lock on 2:search

	int frame;								//貼り付けるオブジェクトに指定するボーンの値
	MATRIX weapon_pos;						//武器の座標
public:
	//コンストラクタ・デストラクタ
	CEnemy3();
	~CEnemy3();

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

	void ShotExec(ShotManager& cShotManager);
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

	//攻撃モーション範囲にプレイヤーが入った時の処理
	void SearchPlayerHitCalc();

	void StartAnimation(int ModelHdl, int AnimeIndex, float AddTime);
	void UpdateAnimation(int ModelHdl);
};