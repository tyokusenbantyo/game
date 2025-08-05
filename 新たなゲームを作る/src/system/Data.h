#pragma once

class CData
{
private:
	//ステージ番号
	int stagenumber;
	int befstageNumber;

	//ステージ開始時の金額
	float StartMoney;
	//現在の所持金
	float Money;

	float SE_size;			//現在のSEの大きさ
	float BGM_size;			//現在のBGMの大きさ
	int DashType;
	int FocusType;

	bool startcameraflag;

	bool Stage_Clear_flag;//ステージをクリアして別ステージに移行するフラグ（ムービー後起動）

	const float Maxsound = 1.0f;

	bool IrisOutflag;

	bool stageRetryflag;

	bool Tutorialflag;

	float LoadingCount;

	int Loading_Graph[4];
	int iSupportHndl;

	bool VolumechangeFlug;

	bool Optionflag;

	bool Endflag;

	enum DashPlayType
	{
		KeepKeyDash,//shiftキーを押し続けている間ダッシュ
		PushKeyDash,//shiftキーを一度押すと止まるまでダッシュ
		PushChangeDash,//Shiftキーを押すと歩き中であればダッシュに、ダッシュ中であれば歩きに切り替える

		DashModeNum
	};

	enum FocusPlayType
	{
		KeepKeyFocus,//shiftキーを押し続けている間ダッシュ
		PushKeyFocus,//shiftキーを一度押すと止まるまでダッシュ

		FocusModeNum
	};
	//レベル関係------------------------------


	int PlayerLevel[4];//0 体力,1 パワー, 2 スピード ,3 素材
public:
	enum tagSCENE {
		SCENE_TITLE,  //タイトル画面
		SCENE_PLAY,	  //ゲーム中
		SCENE_RESULT, //リザルト画面
		SCENE_CLEAR, //クリア画面

		SCENE_NUM
	};

private:
	tagSCENE prevm_eSceneID;

	tagSCENE m_eSceneID;		//シーン保存
public:


	//レベルアップカードの種類
	enum Card_kind {
		CARD_HEALTH,
		CARD_POWER,
		CARD_SPEED,
		CARD_MATERIAL,

		CARD_NUM
	};

	CData(const CData&) = delete;
	CData& operator=(const CData&) = delete;
	CData(CData&&) = delete;
	CData& operator=(CData&&) = delete;

	static CData& get_instance() { return *DataInstance; }

	static void Init()
	{
		if (DataInstance != nullptr)
		{
			return;
		}
		DataInstance = new CData();
	}

	static void Exit()
	{
		if (DataInstance)
		{
			delete DataInstance;

			DataInstance = nullptr;
		}
	}

	void Setstagenumber(int Stagenumber) { stagenumber = Stagenumber; }

	int Getstagenumber() { return stagenumber; }

	void SetbefstageNumber(int BeforeStagenumber) { befstageNumber = BeforeStagenumber; }

	int GetbefstageNumber() { return befstageNumber; }

	//所持金額----------------------------------------------------------------------
	void SetMoney(float money) { Money = money; }

	float GetMoney() { return Money; }
	//ステージ開始時金額-----------------------------------------------------------
	void SetStartMoney(float startmoney) { StartMoney = startmoney; }

	float GetStartMoney() { return StartMoney; }

	//SEサイズ----------------------------------------------------------------------
	void SetSE_size(float se_size) { SE_size = se_size; }

	float GetSE_size() { return SE_size; }
	//BGMサイズ--------------------------------------------------------------------
	void SetBGM_size(float bgm_size) { BGM_size = bgm_size; }

	float GetBGM_size() { return BGM_size; }
	//ダッシュタイプ----------------------------------------------------------------
	void SetDashType(int dashtype) { DashType = dashtype; }

	int GetDashType() { return DashType; }
	//ねらうタイプ------------------------------------------------------------------
	void SetFocusType(int focustype) { FocusType = focustype; }

	int GetFocusType() { return FocusType; }
	//ステージのクリアフラグ---------------------------------------------------------
	void SetStageClearFlag(bool StageClearFlag) { Stage_Clear_flag = StageClearFlag; }

	bool GetStageClearFlag() { return Stage_Clear_flag; }
	//ステージのクリアフラグ---------------------------------------------------------
	void SetStartCameraFlag(bool StartCameraFlag) { startcameraflag = StartCameraFlag; }

	bool GetStartCameraFlag() { return startcameraflag; }

	//ステージのクリアフラグ---------------------------------------------------------
	void SetIrisOutflag(bool StartIrisOutflag) { IrisOutflag = StartIrisOutflag; }

	bool GetIrisOutflag() { return IrisOutflag; }
	//レベル関係---------------------------------------------------------------------
	void SetPlayerLevel(int Playerlevel,int Card_kind) { PlayerLevel[Card_kind] = Playerlevel; }//0 体力,1 パワー, 2 スピード ,3 素材

	int GetPlayerLevel(int Card_kind) { return PlayerLevel[Card_kind]; }//0 体力,1 パワー, 2 スピード ,3 素材
	//チュートリアルを開始するフラグ------------------------------------------------
	bool GetTutorialflag() { return Tutorialflag; }

	void SetTutorialflag(bool tutorialflag) { Tutorialflag = tutorialflag; }

	//ゲームオーバーになったステージを再スタートするフラグ----------------------------
	bool GetstageRetryflag() { return stageRetryflag; }

	void SetstageRetryflag(bool retryflag) { stageRetryflag = retryflag; }
	//ローディングのアニメーションカウント------------------------------------------
	float GetLoadingCount() { return LoadingCount; }

	void SetLoadingCount(float loadingcount) { LoadingCount = loadingcount; }

	int GetLoadGraph(int index) { return Loading_Graph[index]; }

	int GetSupportHndl() { return iSupportHndl; }
	//ローディングのアニメーションカウント------------------------------------------
	bool GetVolumechangeFlug() { return VolumechangeFlug; }

	void SetVolumechangeFlug(bool volumechange) { VolumechangeFlug = volumechange; }
	//シーンID----------------------------------------------------------------------
	tagSCENE Getprevm_eSceneID() { return prevm_eSceneID; }

	void Setprevm_eSceneID(int prevSceneID) { prevm_eSceneID = (tagSCENE)prevSceneID; }

	tagSCENE Getm_eSceneID() { return m_eSceneID; }

	void Setm_eSceneID(int SceneID) { m_eSceneID = (tagSCENE)SceneID; }
	//ゲーム終了フラグ----------------------------------------------------------------------
	bool GetEndflag() { return Endflag; }

	void SetEndflag(bool endflag) { Endflag = endflag; }
	//オプションフラグ----------------------------------------------------------------------
	bool GetOptionflag() { return Optionflag; }

	void SetOptionflag(bool optionflag) { Optionflag = optionflag; }

	//instanceの取得
	static CData* Instance() { return DataInstance; }
private:
	
	CData();
	~CData();

	static CData* DataInstance;
};
