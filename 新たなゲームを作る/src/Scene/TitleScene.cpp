#include "TitleScene.h"
#include "../system/Data.h"

CTitleScene::CTitleScene()
{
	//ひとまず初期化にしておく
	pal = 255;
	fade = false;
	onlineflag = true;
	palflag = false;
	m_cSceneID = TITLE_SCENE_INIT;
	Soundtime = 0;

}
CTitleScene::~CTitleScene()
{
	Exit();
}

int CTitleScene::Loop()
{
	CData& data = CData::get_instance();
	int iRet = data.SCENE_TITLE;
	//ここはひとまずswitch分を利用する
	switch (m_cSceneID)
	{
	case TITLE_SCENE_INIT:
		Init();
		m_cSceneID = TITLE_SCENE_LOAD;
		break;
	case TITLE_SCENE_LOAD:
		Load();
		m_cSceneID = TITLE_SCENE_LOOP;
		break;
	case TITLE_SCENE_LOOP:
		Step();
		break;
	case TITLE_SCENE_END:
		Exit();
		m_cSceneID = TITLE_SCENE_INIT;
		iRet = data.SCENE_PLAY;
		break;
	}

	return iRet;
}

//更新処理
void CTitleScene::Draw()
{
	
	cT_BackGround.Draw();
	cCameraManager.Draw();
	cT_UI.Draw();
	cOPtion.Draw();
	if (cT_UI.GetNewGameFlug() == true||onlineflag == true)
	{
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, pal);
		DrawBox(0, 0, 1720, 980, GetColor(0, 0, 0), true);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}
	
	if (pal >= 200)
	{
		palflag = true;
	}
	else
	{
		palflag = false;
	}
	cLoading.Draw(palflag);
}
//初期化
void CTitleScene::Init()
{
	CData& data = CData::get_instance();
	data.SetMoney(0);
	data.SetbefstageNumber(-1);
	data.SetStartMoney(0);
	for (int index = 0; index < data.CARD_NUM; index++)
	{
		data.SetPlayerLevel(0,index);
	}
	data.SetTutorialflag(false);
	data.SetstageRetryflag(false);
	pal = 255;
	fade = false;
	onlineflag = true;
	palflag = false;
	endpageflag = false;

	cCameraManager.Init();
	cCameraManager.SetNearFar(5.0f, 4500.0f);
	cT_BackGround.Init();
	cT_UI.Init();
	cOPtion.Init();
	cLoading.Init();
}

//終了処理
void CTitleScene::Exit()
{
	titlepagenumber = 0;
	pal = 255;
	fade = false;
	onlineflag = true;
	endpageflag = false;

	cCameraManager.Exit();
	cT_BackGround.Exit();
	cT_UI.Exit();
	cOPtion.Exit();
	cLoading.Exit();
}

//データロード
void CTitleScene::Load()
{
	
	cT_BackGround.Load();
	cT_UI.Load();
	cOPtion.Load();
	cLoading.Load();
}

void CTitleScene::Step()
{
	CData& data = CData::get_instance();
	data.Setstagenumber(99);
	if (data.GetStageClearFlag())
	{
		data.SetStageClearFlag(false);
	}
	if (data.GetVolumechangeFlug() == true)
	{
		Soundtime = CSoundManager::GetSoundTime(CSoundManager::SOUNDID_BGM_TITLE);
		CSoundManager::Stop(CSoundManager::SOUNDID_BGM_TITLE);
	}
	if (CSoundManager::IsPlay(CSoundManager::SOUNDID_BGM_TITLE)==false)
	{
		CSoundManager::Play(CSoundManager::SOUNDID_BGM_TITLE, CSoundManager::TYPE_BGM);
	}
	if (data.GetVolumechangeFlug() == true)
	{
		CSoundManager::SetStartFrame(CSoundManager::SOUNDID_BGM_TITLE, Soundtime);
		data.SetVolumechangeFlug(false);
	}
	switch (titlepagenumber)
	{
	case 0:
		if (cT_UI.GetEndPageflag() == false)
		{
			endpageflag = false;
		}
		if (endpageflag == false)
		{
			if (cCameraManager.GetCameramovefixFlug() &&( Input::Key::Down(KEY_INPUT_ESCAPE)|| Input::Control::Push(BUTTON_START)))
			{
				endpageflag = true;
			}
			else if (cCameraManager.GetCameramovefixFlug() && ((Input::Mouse::Push(MOUSE_INPUT_LEFT) || CheckHitKeyAll(DX_CHECKINPUT_KEY) != 0)||
				Input::Control::Push(BUTTON_A) || Input::Control::Push(BUTTON_B) || Input::Control::Push(BUTTON_Y) || Input::Control::Push(BUTTON_X)||
				Input::Control::Push(BUTTON_L1) || Input::Control::Push(BUTTON_R1) || Input::Control::Push(BUTTON_L2) || Input::Control::Push(BUTTON_R2)))
			{
						CSoundManager::Play(CSoundManager::SOUNDID_SE_TITLECLICK, CSoundManager::TYPE_SE);
						titlepagenumber = 1;
			}
		}
		
			break;
	case 1:
		if (data.GetOptionflag()==false)
		{
			if (cCameraManager.GetCameramovefixFlug() && ((Input::Mouse::Push(MOUSE_INPUT_RIGHT) || Input::Key::Push(KEY_INPUT_ESCAPE) || Input::Control::Push(BUTTON_B)|| cT_UI.GetBackflag())))
			{
				CSoundManager::Play(CSoundManager::SOUNDID_SE_CANCEL, CSoundManager::TYPE_SE);
				titlepagenumber = 0;
			}
		}
		break;
	default:
		break;
	}
	if (palflag)
	{
		cLoading.Step();
	}
	
	//TODO クリック判定をここからとり、ほかのものに継承させて制御する
	if (onlineflag)
	{
			pal -= 15;
		if (pal <= 0)
		{

			fade = false;
			onlineflag = false;
		}
	}
	cT_BackGround.Update();
	if (cT_UI.GetNewGameFlug()==true)
	{
		fade = true;
	}
	if (fade == true)
	{
		pal+=15;
	}
	if (pal >= 255)
	{
		CSoundManager::Stop(CSoundManager::SOUNDID_BGM_TITLE);
		fade = false;
		m_cSceneID = TITLE_SCENE_END;
	}
	
	if (CheckHitKey(KEY_INPUT_C))
		cCameraManager.ChangeCamera(CCameraManager::CAMERA_ID_DEBUG);
	else if (CheckHitKey(KEY_INPUT_V))
		cCameraManager.ChangeCamera(CCameraManager::CAMERA_ID_TITLE);
	//カメラ更新処理
	cCameraManager.Step(defaultCameraPos, cT_UI.GetEndPageflag(),false,true,{0,0,0},{0,0,0},false, titlepagenumber);
	cT_UI.Step(titlepagenumber, cCameraManager.GetCameramovefixFlug(), endpageflag);
}