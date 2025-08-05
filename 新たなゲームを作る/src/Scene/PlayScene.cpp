#include "PlayScene.h"
#include "../system/Data.h"
#include "../system/PlayData.h"

//定義関連-----------------------------------------

//-------------------------------------------------


//コンストラクタ
CPlayScene::CPlayScene()
{
	CPlayData::Init();

	//ひとまず初期化にしておく
	pal = 255;
	endpal = 0;
	fade = true;
	time = 0.0f;
	Maxtime = 1800.0f;
	m_cSceneID = PLAY_SCENE_INIT;
	prev_info_reset_flag = false;
}

//デストラクタ
CPlayScene::~CPlayScene()
{
	CPlayData::Exit();
	//本来必要ないはずだけど念のため
	Exit();
}

//毎フレーム呼ぶ処理
int CPlayScene::Loop()
{
	CData& data = CData::get_instance();
	int iRet = data.SCENE_PLAY;
	//ここはひとまずswitch分を利用する
	switch (m_cSceneID)
	{
	case PLAY_SCENE_INIT:
		Init();
		m_cSceneID = PLAY_SCENE_LOAD;
		break;
	case PLAY_SCENE_LOAD:
		Load();
		
		m_cSceneID = PLAY_SCENE_LOOP;
		break;
	case PLAY_SCENE_LOOP:
		Step();
		break;
	case PLAY_SCCENE_END:
		Exit();
		m_cSceneID = PLAY_SCENE_INIT;
		iRet = data.SCENE_RESULT;
		break;
	case PLAY_SCENE_RETURN:
		Exit();
		m_cSceneID = PLAY_SCENE_INIT;
		iRet = data.SCENE_TITLE;
		break;
	case PLAY_SCENE_CLEAR:
		Exit();
		m_cSceneID = PLAY_SCENE_INIT;
		iRet = data.SCENE_CLEAR;
		break;
	}
	
	return iRet;
	
}

//更新処理
void CPlayScene::Draw()
{
	CData& data = CData::get_instance();
	cSky.Draw();
	cField.SetPlayerPos(cPlayer.GetPosition());
	cField.SetCartPos(cCart.GetPosition());
	cField.Draw(cCart.GetStage2movefield2flag(), cCart.GetMoveP());
	cField.HitCheck(cPlayer.GetPosition(),cPlayer.GetRadius());
	cShotManager.Draw(cPlayer.GetUseMaterialmode());
	cPlayer.Draw();
	
	enemymanager.Draw();
	cAttackmanager.Draw();
	cCart.Draw(data.Getstagenumber());
	cMaterialManager.Draw();
	cPowerUp.Draw();
	cUI.Draw(cPlayer.Getfadeflag(),
		cCart.Getrouteflag(),
		cCart.GetGoalmovieflag());
	cEffecseer.Draw();
	cPause.Draw();
	cOption.Draw();
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, pal);
	DrawBox(0, 0, 1720,980, GetColor(0, 0, 0), true);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, endpal);
	DrawBox(0, 0, 1720, 980, GetColor(0, 0, 0), true);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	if (pal >= 255 || endpal >= 255)
	{
		palflag = true;
	}
	else
	{
		palflag = false;
	}
	cLoading.Draw(palflag);
	cCameraManager.Draw();
}

//初期化
void CPlayScene::Init()
{
	CData& data = CData::get_instance();
	data.SetMoney(data.GetStartMoney());
	palflag = false;

	cField.Init(endstage);

	cEffecseer.Init(15, 2000);
	prev_info_reset_flag = false;
	//カメラ初期化
	cCameraManager.Init();
	cCameraManager.SetNearFar(5.0f, 4500.0f);
	//プレイヤー初期化
	cPlayer.Init();

	enemymanager.Init();

	cShotManager.Init();

	cAttackmanager.Init();

	cCart.Init();

	cMaterialManager.Init();

	cSky.Init();
	
	cPowerUp.Init();

	cUI.Init();

	cPause.Init();

	cLoading.Init();
	cOption.Init();

}

//終了処理
void CPlayScene::Exit()
{
	pal = 255;
	endpal = 0;
	fade = true;
	cCameraManager.Exit();
	cPlayer.Exit();
	enemymanager.Exit();
	cShotManager.Exit();
	cAttackmanager.Exit();
	cCart.Exit();
	cMaterialManager.Exit();
	cSky.Exit();
	cPowerUp.Exit();
	cUI.Exit();
	cEffecseer.Exit();
	cField.Exit();
	cPause.Exit();
	cOption.Exit();
	cLoading.Exit();
	CSoundManager::StopAll();
}

//データロード
void CPlayScene::Load()
{
	SetUseASyncLoadFlag(true);
	cBackground.Load();
	cField.LoadData();
	enemymanager.Load();
	cPlayer.Load();
	cShotManager.Load();
	cAttackmanager.Load();
	cCart.Load();
	cMaterialManager.Load();
	cSky.Load();
	cPowerUp.Load();
	cUI.Load();
	cPause.Load();
	cOption.Load();
	cLoading.Load();
	SetUseASyncLoadFlag(false);
}

//毎フレーム呼ぶ処理
void CPlayScene::Step()
{
	CData& data = CData::get_instance();
	if (data.Getstagenumber() != 0 && (data.Getstagenumber() != data.GetbefstageNumber()))
	{
		cUI.SetIrisOutsize(0);
		cCameraManager.Exit();
		cCameraManager.Init();
		cMaterialManager.Exit();
		cMaterialManager.Init();
		cMaterialManager.Load();
		cCart.Exit();
		cCart.Init();
		cCart.Load();
		enemymanager.ResetSpawn();
		data.SetStartMoney(data.GetMoney());
	}
	StageBGMchanger(prev_info_reset_flag, data.Getstagenumber());
	if (prev_info_reset_flag == false)
	{
		endstage = -1;
		prev_info_reset_flag = true;
	}
	//プレイヤー更新処理
	if (((cCameraManager.GetCameraID() == CCameraManager::CAMERA_ID_PLAY) || (cCameraManager.GetCameraID() == CCameraManager::CAMERA_ID_EVENT) || (cCameraManager.GetCameraID() == CCameraManager::CAMERA_ID_GAMEOVER) || (cCameraManager.GetCameraID() == CCameraManager::CAMERA_ID_CLEAR)) && cPause.GetPauseExec() == false)
	{

		cCart.ReflectCollision(cField.HitCheck(cCart.GetPosition(), cCart.GetRadius()));
		if (data.GetStartCameraFlag() == false)
		{
			cCart.Step(cField.GetHitFlag(),
				cField.GetGimicActive(),
				cField.GetGimicActive2(),
				cField.GetGimicActive2_2(),
				cField.GeButtonEnd_flag());
		}
		cCart.Update(data.Getstagenumber());
		if (data.GetStartCameraFlag() == false && cCameraManager.GetCameraID() != CCameraManager::CAMERA_ID_CLEAR)
		{
			enemymanager.Step(cAttackmanager.GetDamage(),
				cPlayer.AttackMoving(),
				cPlayer.GetPosition(),
				cCart,
				cPlayer.IsActive(),
				cField,
				cShotManager,
				cCart.GetPosition(),
				cAttackmanager.GetThrowAttack(),
				cCart.GetMoveP()
			);
		}
	
		cBackground.Update();
		cPlayer.ReflectCollision(cField.HitCheck(cPlayer.GetPosition(), cPlayer.GetRadius()));
		if (cUI.GetTextmode()==false)
		{

			if (data.GetStartCameraFlag() == false)
			{
				cPlayer.Step(cAttackmanager, cCameraManager.GetCameraRotY(), cField.GetHitFlag(), cShotManager, cPowerUp, cCart.GetGoalmovieflag());
			}
			cPlayer.Update(data.Getstagenumber());
		}
		cShotManager.Step(cField);
		
		cAttackmanager.Step(cPlayer.IsDashAttack(),cPlayer.GetPosition(),cPlayer.IsSwordThrowFlug());
		
			cMaterialManager.Step(enemymanager, cField);
		cPowerUp.Step(cPlayer.GetPosition());
		cUI.Step(cPlayer.IsGetShotModeActive(),
			cCart.GetHealth(),
			cPlayer.GetDowngauge(), 
			cPlayer.GetDownHealRag(), 
			cPlayer.GetUseMaterialmode()
			);

		CCollisionManager::CheckHitShotToEnemy(enemymanager, cShotManager,cPlayer);
		CCollisionManager::CheckHitPlayerToEnemy(enemymanager, cPlayer);
		CCollisionManager::CheckHitAttackToEnemy(enemymanager, cAttackmanager, cPlayer);
		CCollisionManager::CheckHitCartTOEnemy(enemymanager,cCart);
		CCollisionManager::CheckHitCartToSrth(enemymanager, cCart);
		CCollisionManager::CheckHitPlayerToSrth(enemymanager, cPlayer);
		CCollisionManager::CheckHitGuardToEnemy(enemymanager,cPlayer);
		CCollisionManager::CheckHitPlayerToMaterial(cMaterialManager, cPlayer);
		CCollisionManager::CheckHitPlayerToCart(cPlayer, cCart);
		CCollisionManager::CheckHitShotToCart(cCart, cShotManager, cPlayer);
		CCollisionManager::CheckHitMagnetToMaterial(cMaterialManager, cPlayer);
		CCollisionManager::CheckHitShotToPlayer(cShotManager, cPlayer,cOption);
		CCollisionManager::CheckHitShotToGuard(cShotManager, cPlayer);
		CCollisionManager::CheckHitPlayerToAttack(cAttackmanager, cPlayer);
		CCollisionManager::CheckHitGimicToShot(cField, cShotManager,cCart);
		CCollisionManager::CheckHitWatchGimicToPlayer(cField, cPlayer,cUI,enemymanager, cCart, data.Getstagenumber());
		CCollisionManager::CheckHitGimicToAttack(cField,cAttackmanager);
		CCollisionManager::CheckHitDiscoveredEnemytoCart(enemymanager,cCart);
		CCollisionManager::CheckHitDiscoveredEnemytoPlayer(enemymanager, cPlayer);
	}
	if (cPlayer.Getfadeflag()==false&&cUI.GetTextmode() == false)
	{
		cPause.Step();
		cOption.Step();
	}
	if(palflag)
	{
		cLoading.Step();
	}
	
	if (data.GetStageClearFlag() && data.Getstagenumber() == 2)
	{
		CSoundManager::StopAll();
		m_cSceneID = PLAY_SCENE_CLEAR;
		befStagenumber = -1;
	}
	
	if ( cPause.GetPauseExec() == false)
	{
		if (fade == true)
		{
			pal -= 15;
		}
		if (pal <= 0)
		{
			fade = false;
		}

		//トロッコが死亡するとフェードが始まる
		if (cCart.IsActive() == false)
		{
			endpal+=5;
		}
		//フェードが完了するとシーン終了
		if (endpal >= 255)
		{
			m_cSceneID = PLAY_SCCENE_END;
			endstage = data.Getstagenumber();
		}
		if (cCart.IsActive() == true)
		{
			if (endstage != -1)
			{
				endstage = -1;
			}
		}
		//カメラ切り替え処理
		if (data.Getstagenumber() != 1)
		{
			if (cCameraManager.GetCameraID() == CCameraManager::CAMERA_ID_EVENT)
			{
					cCameraManager.ChangeCamera(CCameraManager::CAMERA_ID_PLAY);
				
			}
			if (CheckHitKey(KEY_INPUT_C))
				cCameraManager.ChangeCamera(CCameraManager::CAMERA_ID_DEBUG);
			else if (CheckHitKey(KEY_INPUT_V))
				cCameraManager.ChangeCamera(CCameraManager::CAMERA_ID_PLAY);
		}
		else
		{
			cCameraManager.ChangeCamera(CCameraManager::CAMERA_ID_EVENT);
		}
		//カメラ更新処理
		cCameraManager.SetTextmode(cUI.GetTextmode());
		cCameraManager.Step(cPlayer.GetPosition(),  false, false, cCart.GetgameoverCamera_flag(), cCart.GetPosition(),cCart.GetKeyPos(), cCart.GetGoalmovieflag(),-1);
		cSky.Step(cPlayer.GetPosition());
	}
	if (cPause.GetPauseCameraExec() == true)
	{
		cCameraManager.ChangeCamera(CCameraManager::CAMERA_ID_PAUSE);

		cCameraManager.Step(cPlayer.GetPosition(), false, true, cCart.GetgameoverCamera_flag(), cCart.GetPosition(), cCart.GetKeyPos(),cCart.GetGoalmovieflag(),-1);
	}
	if (cPause.GetBtTflag()==true||cUI.GetgameEndFlug())
	{
		CSoundManager::StopAll();
		m_cSceneID = PLAY_SCENE_RETURN;
		befStagenumber = -1;
	}

}

void CPlayScene::StageBGMchanger(bool prev_info_reset_flag, int stagenumber)
{
	CData& data = CData::get_instance();
	if (data.GetVolumechangeFlug())
	{
			for (int bgmnum = 0; bgmnum < CSoundManager::SOUNDID_NUM; bgmnum++)
			{
				CSoundManager::BGMvolumeChange(bgmnum);
			}
	}
	if ((befStagenumber != stagenumber)|| prev_info_reset_flag==false|| cCart.GetGoalmovieflag())
	{
		if (stagenumber != 1)
		{
			if (CSoundManager::IsPlay(CSoundManager::SOUNDID_BGM_SAFESPACE))
			{
				CSoundManager::Stop(CSoundManager::SOUNDID_BGM_SAFESPACE);
			}
			switch (stagenumber)
			{
			case 0:
				if (cCart.GetGoalmovieflag())
				{
					if (CSoundManager::IsPlay(CSoundManager::SOUNDID_BGM_CLEAR) == false)
						CSoundManager::Play(CSoundManager::SOUNDID_BGM_CLEAR, CSoundManager::TYPE_BGM);
					CSoundManager::Stop(CSoundManager::SOUNDID_BGM);
				}
				else
				{
					CSoundManager::Play(CSoundManager::SOUNDID_BGM , CSoundManager::TYPE_BGM, DX_PLAYTYPE_LOOP);
				}
				break;
			case 2:
				if (cCart.GetGoalmovieflag())
				{
					if (CSoundManager::IsPlay(CSoundManager::SOUNDID_BGM_CLEAR) == false)
						CSoundManager::Play(CSoundManager::SOUNDID_BGM_CLEAR, CSoundManager::TYPE_BGM);
					CSoundManager::Stop(CSoundManager::SOUNDID_BGM);
				}
				else
				{
					CSoundManager::Play(CSoundManager::SOUNDID_BGM, CSoundManager::TYPE_BGM, DX_PLAYTYPE_LOOP);
				}
				break;
			case 5:
					CSoundManager::Play(CSoundManager::SOUNDID_BGM_SEA, CSoundManager::TYPE_BGM, DX_PLAYTYPE_LOOP);
				break;
			default:
				if (cCart.GetGoalmovieflag())
				{
					if (CSoundManager::IsPlay(CSoundManager::SOUNDID_BGM_CLEAR) == false)
						CSoundManager::Play(CSoundManager::SOUNDID_BGM_CLEAR, CSoundManager::TYPE_BGM);
					CSoundManager::Stop(CSoundManager::SOUNDID_BGM);
				}
				else
				{
					CSoundManager::Play(CSoundManager::SOUNDID_BGM, DX_PLAYTYPE_LOOP, CSoundManager::TYPE_BGM);
				}
				break;
			}
		}
		else
		{
			if ((befStagenumber != stagenumber) || prev_info_reset_flag == false)
			{
				if (CSoundManager::IsPlay(CSoundManager::SOUNDID_BGM))
				{
					CSoundManager::Stop(CSoundManager::SOUNDID_BGM);
				}
				if (CSoundManager::IsPlay(CSoundManager::SOUNDID_BGM_CLEAR))
				{
					CSoundManager::Stop(CSoundManager::SOUNDID_BGM_CLEAR);
				}
				CSoundManager::Play(CSoundManager::SOUNDID_BGM_SAFESPACE, CSoundManager::TYPE_BGM, DX_PLAYTYPE_LOOP);
			}
		}
	}
	if (CSoundManager::IsPlay(CSoundManager::SOUNDID_BGM))
	{
		int iu = 0;
	}
	befStagenumber = stagenumber;
}