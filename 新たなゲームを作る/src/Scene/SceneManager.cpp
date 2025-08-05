#include "SceneManager.h"
#include "../system/Data.h"

//定義関連-----------------------------------

//-------------------------------------------

//-------------------------------------------
//　コンストラクタ
//-------------------------------------------
SceneManager::SceneManager()
{

	CData::Init();

	scenebase = nullptr;
	iset = 0;
	CSoundManager::Init();
	CSoundManager::LoadAlldata();
}

//-------------------------------------------
//デストラクタ
//-------------------------------------------
SceneManager::~SceneManager()
{
	CData:: Exit();
	CSoundManager::Exit();
}

//-------------------------------------------
//毎フレーム呼ぶ処理
//-------------------------------------------
int SceneManager::Loop()
{

	CData& data = CData::get_instance();
	data.Setprevm_eSceneID(data.Getm_eSceneID());

	if (scenebase == nullptr)
	{
		switch (data.Getm_eSceneID())
		{
		case data.SCENE_TITLE:
			scenebase = new CTitleScene;
			break;
		case data.SCENE_PLAY:
			scenebase = new CPlayScene;
			break;
		case data.SCENE_RESULT:
			scenebase = new CResultScene;
			break;
		case data.SCENE_CLEAR:
			scenebase = new CClearScene;
			break;
		}
	}
	
	int iRet = 0;

	iset = scenebase->Loop();
	scenebase->Draw();

	if (iset != data.Getm_eSceneID())
	{
		data.Setm_eSceneID(iset);
		delete scenebase;
		scenebase = nullptr;
	}
	
	return iRet;
}

//-------------------------------------------
//  更新処理
//-------------------------------------------
void SceneManager::Draw()
{
	//if (prevm_eSceneID == m_eSceneID)
	//{
	//	scenebase->Draw();
	//}
	//prevm_eSceneID = m_eSceneID;
}

bool SceneManager::GetENDFlug()
{
	if (iset == 0)
	{
		CData& data = CData::get_instance();
		return data.GetEndflag();
	}
	else
	{
		return false;
	}
}