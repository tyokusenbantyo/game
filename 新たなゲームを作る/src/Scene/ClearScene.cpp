#include "ClearScene.h"
#include "../system/Data.h"

//コンストラクタ
CClearScene::CClearScene()
{
	m_cSceneID = RESULT_SCENE_INIT;

	endflag = false;
	endpal = 0;
	pal = 255;
}

//デストラクタ
CClearScene::~CClearScene()
{
	Exit();
}

//毎フレームよぶ処理
int CClearScene::Loop()
{
	CData& data = CData::get_instance();
	int iRet = data.SCENE_CLEAR;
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
	}

	return iRet;

}

//更新処理
void CClearScene::Draw()
{
	DrawGraph(0, 0, clear_graph, true);
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, pal);
	DrawBox(0, 0, 1720, 980, GetColor(0, 0, 0), true);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, endpal);
	DrawBox(0, 0, 1720, 980, GetColor(0, 0, 0), true);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

//初期化
void CClearScene::Init()
{
	clear_graph = -1;
	game_end_graph[0] = -1;
	game_end_graph[1] = -1;
	continue_graph[0] = -1;
	continue_graph[1] = -1;
	Soundflag[0] = false;
	Soundflag[1] = false;
	endflag = false;
	endpal = 0;
	pal = 255;
}

//終了処理
void CClearScene::Exit()
{
	clear_graph = -1;
	game_end_graph[0] = -1;
	game_end_graph[1] = -1;
	continue_graph[0] = -1;
	continue_graph[1] = -1;
	Soundflag[0] = false;
	Soundflag[1] = false;
	CSoundManager::StopAll();
	endflag = false;
	endpal = 0;
	pal = 255;
}

//ロード
void CClearScene::Load()
{
	clear_graph = LoadGraph("data/Graph/endpic.png");
	game_end_graph[0] = LoadGraph("data/Graph/game_end1.png");
	game_end_graph[1] = LoadGraph("data/Graph/game_end2.png");
	continue_graph[0] = LoadGraph("data/Graph/continue1.png");
	continue_graph[1] = LoadGraph("data/Graph/continue2.png");
	carsolGraph = LoadGraph("data/Graph/mousecarsol.png");
}

void CClearScene::Step()
{
	if (pal > 0)
	{
		pal -= 5;
	}
	else
	{
		if ((Input::Mouse::Push(MOUSE_INPUT_LEFT) || Input::Control::Push(BUTTON_A)))
		{
			endflag = true;
			CSoundManager::Play(CSoundManager::SOUNDID_SE_TITLECLICK, CSoundManager::TYPE_SE);
		}
	}
	if ( endflag && endpal < 255)
	{
		endpal += 15;
	}
	if (endpal >= 255)
	{
			m_cSceneID = RESULT_SCENE_END;
			stageRetryflag = false;
	}
	if (CSoundManager::IsPlay(CSoundManager::SOUNDID_BGM_CLEAR) == false)
	{
		CSoundManager::Play(CSoundManager::SOUNDID_BGM_CLEAR, CSoundManager::TYPE_BGM);
	}
		
	
	GetMousePoint(&Mousex, &Mousey);


}

