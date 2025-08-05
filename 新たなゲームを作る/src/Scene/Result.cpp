#include "Result.h"
#include "../system/Data.h"

//コンストラクタ
CResultScene::CResultScene()
{
	m_cSceneID = RESULT_SCENE_INIT;
	
	endflag[0] = false;
	endflag[1] = false;
	endpal = 0;
	pal = 255;
}

//デストラクタ
CResultScene::~CResultScene()
{
	Exit();
}

//毎フレームよぶ処理
int CResultScene::Loop()
{
	CData& data = CData::get_instance();
	int iRet = data.SCENE_RESULT;
	//ここはひとまずswitch分を利用する
	switch (m_cSceneID)
	{
	case RESULT_SCENE_INIT:
		Init();
		m_cSceneID = RESULT_SCENE_LOAD;
		break;
	case RESULT_SCENE_LOAD:
		Load();
		m_cSceneID = RESULT_SCENE_LOOP;
		break;
	case RESULT_SCENE_LOOP:
		Step();
		break;
	case RESULT_SCENE_END:
		Exit();
		m_cSceneID = RESULT_SCENE_INIT;
		iRet = data.SCENE_TITLE;
		break;
	case RESULT_SCENE_RETURN:
		Exit();
		m_cSceneID = RESULT_SCENE_INIT;
		iRet = data.SCENE_PLAY;
		break;
	}

	return iRet;

}

//更新処理
void CResultScene::Draw()
{
	DrawGraph(0, 0, Result_GraphHndl[GRAPH_GAMEOVER], true); 
	DrawExtendGraph(0 - picksize[0], 0 - picksize[0], 1720 + picksize[0], 980 + picksize[0], Result_GraphHndl[GRAPH_SHOOSE_CONTINUE +cardcolor[0]], true);
	DrawExtendGraph(0 - picksize[1], 0 - picksize[1], 1720 + picksize[1], 980 + picksize[1], Result_GraphHndl[GRAPH_SHOOSE_END +cardcolor[1]], true);
	DrawGraph(Mousex, Mousey, Result_GraphHndl[GRAPH_MOUSE_CARSOL], true);
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, pal);
	DrawBox(0, 0, 1720, 980, GetColor(0, 0, 0), true);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, endpal);
	DrawBox(0, 0, 1720, 980, GetColor(0, 0, 0), true);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

//初期化
void CResultScene::Init()
{
	CData& data = CData::get_instance();
	data.SetbefstageNumber(-1);
	Soundflag[0] = false;
	Soundflag[1] = false;
	endflag[0] = false;
	endflag[1] = false;
	endpal = 0;
	pal = 255;
	picksize[0] = 0;
	picksize[1] = 0;
	for (int index = 0; index < GRAPH_NUM; index++)
	{
		Result_GraphHndl[index] = -1;
	}
	
}

//終了処理
void CResultScene::Exit()
{
	Soundflag[0] = false;
	Soundflag[1] = false;
	CSoundManager::StopAll();
	endflag[0] = false;
	endflag[1] = false;
	endpal = 0;
	pal = 255;
	picksize[0] = 0;
	picksize[1] = 0;
	for (int index = 0; index < GRAPH_NUM; index++)
	{
		Result_GraphHndl[index] = -1;
	}
}

//ロード
void CResultScene::Load()
{

	for (int index = 0; index < GRAPH_NUM; index++)
	{
		Result_GraphHndl[index] = LoadGraph(Result_Graph[index]);
	}
}

void CResultScene::Step()
{
	CData& data = CData::get_instance();
	if (pal > 0)
	{
		pal-= 5;
	}
	if ((endflag[0] || endflag[1])&& endpal <255)
	{
		endpal += 5;
	}
	if (endpal >= 255)
	{
		if (endflag[0])
		{
			m_cSceneID = RESULT_SCENE_RETURN;
			data.SetstageRetryflag(true);
		}
		else
		{
			m_cSceneID = RESULT_SCENE_END;
			data.SetstageRetryflag(false);
		}
	}
	if (CSoundManager::IsPlay(CSoundManager::SOUNDID_BGM_GAMEOVER) == false)
	{
		CSoundManager::Play(CSoundManager::SOUNDID_BGM_GAMEOVER, CSoundManager::TYPE_BGM);
	}
	if (Input::Key::Push(KEY_INPUT_W) || Input::Key::Push(KEY_INPUT_UP) ||
		Input::Stick::LPush(STICK_UP) || Input::POV::Push(SWITCH_UP))
	{
		SetMousePoint((MaxSelectBoxX[0] + MinSelectBoxX[0]) / 2, (MaxSelectBoxY[0] + MinSelectBoxY[0]) / 2);

	}
	if (Input::Key::Push(KEY_INPUT_S) || Input::Key::Push(KEY_INPUT_DOWN) ||
		Input::Stick::LPush(STICK_DOWN) || Input::POV::Push(SWITCH_DOWN))
	{
		SetMousePoint((MaxSelectBoxX[1] + MinSelectBoxX[1]) / 2, (MaxSelectBoxY[1] + MinSelectBoxY[1]) / 2);
	}
	for (int index = 0; index < 2; index++)
	{
		ButtonExec(index);
	}
	GetMousePoint(&Mousex, &Mousey);
}

void CResultScene::ButtonExec(int buttonnum)
{
	if (Mousex > MinSelectBoxX[buttonnum] &&
		Mousex < MaxSelectBoxX[buttonnum] &&
		Mousey >MinSelectBoxY[buttonnum] &&
		Mousey < MaxSelectBoxY[buttonnum])//カードにカーソルがあっている状態かどうか
	{
		cardcolor[buttonnum] = 1;
		if (Soundflag[buttonnum] == false)
		{
			Soundflag[buttonnum] = true;
			CSoundManager::Play(CSoundManager::SOUNDID_SE_CHOOSE, CSoundManager::TYPE_SE);
		}
		if ((Input::Mouse::Push(MOUSE_INPUT_LEFT) || Input::Control::Push(BUTTON_A)) && (endflag[0] != true && endflag[1] != true))
		{
			endflag[buttonnum] = true;
			CSoundManager::Play(CSoundManager::SOUNDID_SE_TITLECLICK, CSoundManager::TYPE_SE);
		}
		if (picksize[buttonnum] < 30)
		{
			picksize[buttonnum] += 5;
		}
	}
	else
	{
		if (picksize[buttonnum] > 0)
		{
			picksize[buttonnum] -= 5;
		}
		cardcolor[buttonnum] = 0;
		Soundflag[buttonnum] = false;
	}
}
