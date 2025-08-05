#include "Data.h"
#include <DxLib.h>

static const char TITLE_SUPPORT_MODEL_PATH[] = { "model/support/Title_ikeruyokun.mv1" };

CData* CData::DataInstance = nullptr;
CData::CData()
{
	stagenumber = -1;
	befstageNumber = -1;

	StartMoney = 0;
	Money = 0;
	for (int index = 0; index < CARD_NUM; index++)
	{
		PlayerLevel[index] = 0;
	}


	SE_size = 1.0f;
	BGM_size = 1.0f;

	LoadingCount = 0;

	DashType = KeepKeyDash;
	FocusType = KeepKeyFocus;

	Stage_Clear_flag = false;

	startcameraflag = true;
	IrisOutflag = false;
	Tutorialflag = false;

	stageRetryflag = false;

	m_eSceneID = SCENE_TITLE;
	prevm_eSceneID = SCENE_TITLE;
	Endflag = false;
	VolumechangeFlug = false;

	Optionflag = false;

	// ”ñ“¯Šú“Ç‚Ýž‚ÝÝ’è‚É•ÏX
	SetUseASyncLoadFlag(TRUE);
	Loading_Graph[0] = LoadGraph("data/Graph/loading1.png");
	Loading_Graph[1] = LoadGraph("data/Graph/loading2.png");
	Loading_Graph[2] = LoadGraph("data/Graph/loading3.png");
	Loading_Graph[3] = LoadGraph("data/Graph/loading4.png");
	iSupportHndl = MV1LoadModel(TITLE_SUPPORT_MODEL_PATH);
	// “¯Šú“Ç‚Ýž‚ÝÝ’è‚É•ÏX
	SetUseASyncLoadFlag(FALSE);

}

CData::~CData()
{
	stagenumber = -1;
	befstageNumber = -1;

	StartMoney = 0;
	Money = 0;

	for (int max = 0; max < 4; max++)
	{
		Loading_Graph[max] = -1;
	}

	LoadingCount = 0;

	for (int index = 0; index < CARD_NUM; index++)
	{
		PlayerLevel[index] = 0;
	}
	
	iSupportHndl = -1;
	Endflag = false;
	m_eSceneID = SCENE_TITLE;
	prevm_eSceneID = SCENE_TITLE;

	MV1DeleteModel(iSupportHndl);
	SE_size = 1.0f;
	BGM_size = 1.0f;

	DashType = KeepKeyDash;
	FocusType = KeepKeyFocus;

	Stage_Clear_flag = false;

	startcameraflag = false;

	IrisOutflag = false;

	stageRetryflag = false;

	Tutorialflag = false;

	VolumechangeFlug = false;

	Optionflag = false;
}
