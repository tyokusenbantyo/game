#include "SoundManager.h"
#include "Data.h"

int CSoundManager::m_iHndl[SOUNDID_NUM];

//コンストラクタ
CSoundManager::CSoundManager(void)
{
	for (int i = 0; i < SOUNDID_NUM; i++)
	{
		m_iHndl[i] = -1;
	}
}

//デストラクタ
CSoundManager::~CSoundManager(void)
{
	Exit();
}


//初期化
void CSoundManager::Init(void)
{
	for (int i = 0; i < SOUNDID_NUM; i++)
	{
		m_iHndl[i] = -1;
	}
}

//終了管理
void CSoundManager::Exit(void)
{
	for (int i = 0; i < SOUNDID_NUM; i++)
	{
		if (m_iHndl[i] != -1)
		{
			DeleteSoundMem(m_iHndl[i]);
			m_iHndl[i] = -1;
		}
	}
}

//全データ読み込み
bool CSoundManager::LoadAlldata()
{
	bool isRet = true;
	const char pFileName[SOUNDID_NUM][128] =
	{
		"data/sound/Dowel.mp3",
		"data/sound/se_plshot.mp3",
		"data/sound/se_explore.mp3",
		"data/sound/トロッコを殴る1.mp3",
		"data/sound/トロッコを殴る2.mp3",
		"data/sound/トロッコHP減少.mp3",
		"data/sound/トロッコ回復オン.mp3",
		"data/sound/ブースタージャンプ1.mp3",
		"data/sound/小キック.mp3",
		"data/sound/小パンチ.mp3",
		"data/sound/打撃2.mp3",
		"data/sound/倒れる.mp3",
		"data/sound/剣で打ち合う2.mp3",
		"data/sound/弓矢が刺さる.mp3",
		"data/sound/剣の素振り2.mp3",
		"data/sound/ジャンプの着地.mp3",
		"data/sound/革靴で歩く.mp3",
		"data/sound/革靴で走る.mp3",
		"data/sound/ビープ音4.mp3",
		"data/sound/maou_se_system24.mp3",
		"data/sound/鞭を振り回す1.mp3",
		"data/sound/風が吹く1.mp3",
		"data/sound/刀を構える.mp3",
		"data/sound/刀を鞘にしまう2.mp3",
		"data/sound/剣の素振り3.mp3",
		"data/sound/剣の素振り1.mp3",
		"data/sound/雪降る森.mp3",
		"data/sound/ゲージ回復1.mp3",
		"data/sound/ゲージ回復2.mp3",
		"data/sound/ゲージ回復3.mp3",
		"data/sound/システム　決定音.mp3",
		"data/sound/握手.mp3",
		"data/sound/武器を振り回す.mp3",
		"data/sound/静かな森.mp3",
		"data/sound/システム決定音_9_2.mp3",
		"data/sound/キャンセル1.mp3",
		"data/sound/システム決定音_10.mp3",
		"data/sound/close_locker.mp3",
		"data/sound/hit_table1.mp3",
		"data/sound/爆発1.mp3",
		"data/sound/Anime_Motion29-3(High).mp3",
		"data/sound/Anime_Motion29-4(Low).mp3",
		"data/sound/sea.mp3",
		"data/sound/レバーを倒す.mp3",
		"data/sound/bass_buzzer.mp3",
		"data/sound/maou_bgm_piano37.mp3",
		"data/sound/March_for__delightful_future.mp3",
		"data/sound/決定ボタンを押す37.mp3",
		"data/sound/紙のページをめくる音.mp3",
		"data/sound/supportvoice.mp3",

	};

	for (int i = 0; i < SOUNDID_NUM; i++)
	{
		m_iHndl[i] = LoadSoundMem(pFileName[i]);
		//一つでもロード失敗があればフラグをオフに
		if (m_iHndl[i] == -1)isRet = false;
	}

	return isRet;
}


//再生時間取得(ミリ秒)
int CSoundManager::GetSoundTime(tagSoundID iID)
{
	return GetSoundCurrentTime(m_iHndl[iID]);
}
//再生総時間取得(ミリ秒)
int CSoundManager::GetSoundAllTime(tagSoundID iID)
{
	return GetSoundTotalTime(m_iHndl[iID]);
}

bool CSoundManager::IsPlay(tagSoundID iID)
{
	return CheckSoundMem(m_iHndl[iID]) == 1 ? true : false;
}

//再生開始時間設定
void CSoundManager::SetStartFrame(tagSoundID iID, int ms)
{
	//指定IDの周波数を取得して設定
	int iFreq = GetFrequencySoundMem(m_iHndl[iID]) * ms / 1000;
	SetCurrentPositionSoundMem(iFreq, m_iHndl[iID]);
}

//再生音量設定
void CSoundManager::BGMvolumeChange(int iID)
{
	CData& data = CData::get_instance();
	ChangeVolumeSoundMem((int)(255.f * data.GetBGM_size()), m_iHndl[iID]);
}

//音楽再生
int CSoundManager::Play(tagSoundID iID, int SoundType, int iType, bool isStart)
{
	CData& data = CData::get_instance();
	switch (SoundType)
	{
	case TYPE_BGM:
		ChangeVolumeSoundMem((int)(255.f * data.GetBGM_size()), m_iHndl[iID]);
		break;
	case TYPE_SE:
		ChangeVolumeSoundMem((int)(255.f * data.GetSE_size()), m_iHndl[iID]);
		break;
	default:
		break;
	}

	return PlaySoundMem(m_iHndl[iID], iType, isStart);
}

//音楽停止
int CSoundManager::Stop(tagSoundID iID)
{
	return StopSoundMem(m_iHndl[iID]);
}

//全音楽停止
void CSoundManager::StopAll(void)
{
	for (int i = 0; i < SOUNDID_NUM; i++)
		StopSoundMem(m_iHndl[i]);
}