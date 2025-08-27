#pragma once
#include <DxLib.h>
#include "../Input/Input.h"
#include "../system/SoundManager.h"
#include "../system/effekseer.h"

#define MINECART_RADIUS 20.0f	//トロッコのあたり判定
#define DEG_TO_RAD(a)	((a) * DX_PI_F / 180.0f)	// ラジアン角に変換する式

class CCart
{
private:
	//プレイヤーの状態
	enum tagCartAnim {
		MINECART_STATE_NORMAL,  //待機・歩き中
		MINECART_STATE_CLEAR,  //クリア
		MINECART_STATE_BOMB,  //爆破

		MINECART_STATE_NUM
	};

	enum tagCartEffect
	{
		EFFECT_GOAL,
		EFFECT_DAMAGE,

		CART_EFFECTNUM
	};
	const float m_fIrisOutstartTime = 10.0f;
	static const int m_iMaxmoveoint = 6;
	const float m_fMaxSearchRadius = 400.0f;			//敵がトロッコを検知する最大範囲
	const float m_fMaxHealPoint = 6000.0f;				//素材による最大回復量
	const float m_fOverHealth_Amount_decrease = 25.0f;	//超過した体力の減少量
	const float m_fHit_Stop = 60.0f;					//ヒットストップ

	VECTOR m_vPos;										//座標
	VECTOR m_vRot;										//回転角度
	VECTOR m_vV1;
	//クリア関係------------------------------
	VECTOR m_vDefaultPos;								//本編以外の時のとろっこのposition
	bool m_isGoalmovieflag;								//ゴールムービーが始まるフラグ
	float m_fMoviecount;								//ゴールムービー間にプラスされるカウント
	//モデル関係------------------------------
	float m_fAngle;										//トロッコのモデルの向き
	float m_fRadius;									//モデルの半径
	float m_fSearchRadius;								//敵がこちらに攻撃を接近し始める間合い
	int m_iHndl;										//モデルハンドル
	int m_iKey_hndl[2];									//ゴールのハンドル
	int m_iFlag_hndl;									//ゴールのハンドル
	VECTOR m_vKey_rot;									//ゴールのアブジェクトの回転
	//ジャンプ・重力関係----------------------
	float m_fGravity;									//重力値
	float m_fGspeed;									//重力加速度
	bool m_isHitfield;									//地面に当たったかどうか
	bool m_isJumpflag;									//ジャンプしたかどうか
	//移動関係--------------------------------
	int m_iMoveP;										//トロッコの目的地を変更する	
	bool m_isPointUpdateflag;							
	VECTOR m_vMovepoint[m_iMaxmoveoint];				//トロッコが通る道の指標となるもの
	VECTOR m_vClearPoint;
	const float m_fWalkSpeed[2] = { 0.6f,1.2f };
	const float m_fDashSpeed[2] = { 2.4f,3.0f };
	//ダッシュ関係----------------------------
	float m_fDash_spd = 0.0f;							//ダッシュ時に追加するトロッコの速度
	//体力関係--------------------------------
	bool m_isActive;									//生存判定
	float m_fHealth;									//トロッコの体力
	float m_fMaxHealth = 50000.0f;						//トロッコの最大体力
	float m_fTakeDamage = 0.0f;							//受けたダメージ
	bool m_isDamageflag;								//ダメージを受けているかどうかの判定（未完成）
	float m_fMovecount;									//動き出すまでのカウント
	float m_fMoveMaxcount = (m_fIrisOutstartTime + 5.0f) * 60.0f;			//動き出すまでのカウント
	//サウンド関係----------------------------
	int m_iRandomsound;									//SEをランダムで流す抽選用の数字の格納
	//ギミック関係----------------------------
	bool m_isStage2_movefield2_online_flag;
	bool m_isTutorialTargetflag = false;
	//アニメーション--------------------------
	float m_fAnim_CurrentTime = 0.0f;					//現時点のアニメーション時間	
	float m_fAnim_AddTime = 0.0f;						//アニメーション加算時間
	float m_fAnim_MaxTime = 0.0f;						//使用中のアニメーションの時間
	int m_iAnimeId = -1;
	int m_iAnimID = -1;									//あにめID
	int m_iBefanimId = -1;								//1フレーム前のあにめID
	bool m_isBomb_animation_end_flag;					//爆破のアニメーションが終わったフラグ
	bool m_isGameoverCameraflag;						//ゲームオーバーしたフラグ
	//エフェクト関係--------------------------------
	int m_iEfhndl = -1;
	int m_iID[CART_EFFECTNUM] = { -1 };
	int m_iEfnum = -1;
	//UI表示に関するフラグ
	bool m_isRouteflag;
	float m_fRoutetime;
	float m_fMaxroutetime = 3.0f * 60.0f;
public:
	//コンストラクタ・デストラクタ
	CCart();
	~CCart();

	inline VECTOR GetPosition() { return m_vPos; }
	//Y軸角度
	inline VECTOR GetRotate() { return m_vRot; }
	//当たり判定用のposition取得
	void HitPosition(VECTOR& vPos) { vPos = m_vPos; }

	float GetRadius(void) { return m_fRadius; }

	float GetHealth() { return m_fHealth; }

	bool GetGoalmovieflag() { return m_isGoalmovieflag; }

	bool GetStage2movefield2flag() { return m_isStage2_movefield2_online_flag; }

	bool Getbomb_animation_end_flag() { return m_isBomb_animation_end_flag; }

	inline VECTOR GetKeyPos() { return m_vMovepoint[5]; }

	inline VECTOR Getmovepoint(int index) { return m_vMovepoint[index]; }
	//移動中継地点の最大数
	int GetMaxMovePos() { return m_iMaxmoveoint; }

	int GetMoveP() { return m_iMoveP; }

	bool GetgameoverCamera_flag() { return m_isGameoverCameraflag; }

	bool Getrouteflag() { return m_isRouteflag; }

	float GetSearchRadius() { return m_fSearchRadius; }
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
	void Step(bool GetHitfield, bool Gimicflag, bool Gimicflag2, bool Gimicflag2_2, bool P_button);
	//体力系の挙動を集めたもの
	void NormalExec(bool HitField, bool Gimicflag, bool Gimicflag2, bool Gimicflag2_2, bool P_button, int stagenumber);
	//体力系の挙動を集めたもの
	void HealthExec(int stagenumber);

	void Update(int stagenumber);

	void StartAnimation(int ModelHdl, int AnimeIndex, float AddTime);

	void UpdateAnimation(int ModelHdl);
	//ヒット時処理系-----------------------------------
	//地面とのヒット時処理
	void ReflectCollision(VECTOR vAddVec);
	//描画処理
	void Draw(int stagenumber);
	//敵にヒットした時の挙動
	void EnemyHitCalc(bool Angry, float Atkcooltime, float damage);
	//攻撃されているかされていないか
	bool IsActive() { return m_isActive; }
	//プレイヤーにヒットした時の挙動
	void PlayerHitCalc(float materialnum);
	//素材にヒットした時の挙動
	void MaterialHitCalc();
	//敵の球にヒットした時の挙動
	void ShotHitCalc(float takedamage);
	//チュートリアルの的にヒットした時の挙動
	void TutorialTargetCalc();
};
