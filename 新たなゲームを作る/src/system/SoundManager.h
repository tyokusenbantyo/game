#pragma once
#include "DxLib.h"

//サウンド操作クラス
class CSoundManager
{
public:
	enum tagSoundID {
		SOUNDID_BGM,		//ゲーム中のBGM
		SOUNDID_SE_PLSHOT,	//SE　プレイヤーショット音
		SOUNDID_SE_EXPLORE,	//SE爆発音
		SOUNDID_SE_MINECART_DAMAGE1,
		SOUNDID_SE_MINECART_DAMAGE2,
		SOUNDID_SE_MINECART_LOW_HP,
		SOUNDID_SE_MINECART_HEAL,
		SOUNDID_SE_MINECART_JUMP,
		SOUNDID_SE_ENEMY_ATTACK1,
		SOUNDID_SE_ENEMY_ATTACK2,
		SOUNDID_SE_MATERRIAL_ATTACK,
		SOUNDID_SE_PLAYER_DOWN,
		SOUNDID_SE_PLAYER_GUARD,
		SOUNDID_SE_ATTACK_HIT,
		SOUNDID_SE_ATTACK,
		SOUNDID_SE_JUMP,
		SOUNDID_SE_WALK,
		SOUNDID_SE_DASH,
		SOUNDID_SE_MISS,
		SOUNDID_SE_GET,
		SOUNDID_SE_THROW,
		SOUNDID_SE_WIND,
		SOUNDID_SE_SHOTM,
		SOUNDID_SE_SWORDM,
		SOUNDID_SE_ATTACK2,
		SOUNDID_SE_ATTACK3,
		SOUNDID_BGM_SAFESPACE,
		SOUNDID_SE_POWERUP1,
		SOUNDID_SE_POWERUP2,
		SOUNDID_SE_POWERUP3,
		SOUNDID_SE_FIXED,
		SOUNDID_SE_CATCH,
		SOUNDID_SE_SWORDTHROW,
		SOUNDID_BGM_TITLE,
		SOUNDID_SE_TITLECLICK,
		SOUNDID_SE_CANCEL,
		SOUNDID_SE_CHOOSE,
		SOUNDID_SE_OPEN,
		SOUNDID_SE_FALL,
		SOUNDID_SE_BOMB,
		SOUNDID_SE_WHISTLE1,
		SOUNDID_SE_WHISTLE2,
		SOUNDID_BGM_SEA,
		SOUNDID_SE_SWITCH,
		SOUNDID_SE_BUZZER,
		SOUNDID_BGM_GAMEOVER,
		SOUNDID_BGM_CLEAR,
		SOUNDID_SE_GETKEY,
		SOUNDID_SE_PAGE,
		SOUNDID_SE_VOICE,

		SOUNDID_NUM
	};
	enum SoundType
	{
		TYPE_BGM,
		TYPE_SE,

		TYPE_NUM
	};
private:
	static int m_iHndl[SOUNDID_NUM]; //	サウンドハンドル

public:
	CSoundManager();
	~CSoundManager();

	//初期化
	static void Init();
	//終了処理
	static void Exit();

	//全データ読み込み
	//@return :true = 全ロード成功 false = 一つ以上読み込み失敗
	static bool LoadAlldata();

	//取得関係------------------------------------------------
	//
	//再生時間取得
	//@memo: 圧縮形式の再生データは不可らしい
	static int GetSoundTime(tagSoundID iID);
	//差清掃時間取得(ミリ秒)
	static int GetSoundAllTime(tagSoundID iID);
	//音楽再生判定
	//@[iID]:データ読み込みした際のID番号
	//@return : true = 再生中,false = 停止中
	static bool IsPlay(tagSoundID iID);
	//--------------------------------------------------------
	//設定関係------------------------------------------------
	//再生開始時間設定
	//@[ms] :再生開始時間(ミリ秒)
	//@memo :Play()前に設定し、Play()では途中から再生にしてください
	//		使用時は必ず停止してからにしましょう
	static void SetStartFrame(tagSoundID iID, int ms);

	//再生音量設定
	static void BGMvolumeChange(int iID);
	//--------------------------------------------------------
	//音楽再生関係-------------------------------------------

	//音楽再生
	//@[iID]	:データ読み込みした際のID番号
	//@[iType]	:再生タイプ　DXライプラリと同じです
	//			DX_PLAYTYPE_NORMAL : ノーマル再生
	//			DX_PLAYTYPE_BACK	:バックグラウンド再生
	//			DX_PLAYTYPE＿LOOP　	:ループ再生
	// @[isStart] :true= 最初から再生,false = 途中から再生
	// @return : 0 = 成功,-1 = エラー
	static int Play(tagSoundID iID, int SoundType,int iType = DX_PLAYTYPE_BACK, bool isStart = true);

	//音楽停止
	// @{iID]:データ読み込みした際のID番号
	//@return:0=成功,-1 = エラー
	static int Stop(tagSoundID iID);
	//全音楽停止
	static void StopAll(void);
};