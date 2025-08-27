#include "field.h"
#include <math.h>
#include "../input/Input.h"
#include "../system/Data.h"

//定義関連
static const char SUPPROT_MODEL_PATH[] =
{ "model/support/ikeruyokun.mv1" };

//------------------------------
//		コンストラクタ
//------------------------------
CField::CField() 
{
	memset(&m_vStage1_lever_Rot, 0, sizeof(VECTOR));
	memset(&m_vStage2_lever_Rot, 0, sizeof(VECTOR));
	memset(&m_vBridge_Rot, 0, sizeof(VECTOR));
	memset(&m_vTarget_Rot, 0, sizeof(VECTOR));
	for (int  i = 0; i < MAX_STAGE; i++)
	{
		m_iHndl[i]= -1;
		m_iHitboxHndl[i] = -1;
	}
	m_fDrawRadius = GIMIC_DRAWRADIUS;
	m_fRadius = GIMIC_RADIUS;
	m_iBox_hndl[0] = -1;
	m_iBox_hndl[1] = -1;
	m_isHitFlag = false;
	m_isLever_flug = true;
	for (int i = 0; i < MAX_GIMIC; i++)
	{
		m_iEfhndl[i] = -1;
	}
	m_vTutorialPos[0] = { -375.0f, 40.0f, 46.0f };
	m_vTutorialPos[1] = { -133.2f, 40.0f, 74.6f };
	m_vTutorialPos[2] = { -77.0f, 40.0f, -52.0f };
	m_vTutorialPos[3] = { -483.1f, 80.0f, 10.8f };
	m_vTutorialPos[4] = { -945.0f, 100.0f, -78.8f };
	m_vTutorialPos[5] = { -945.0f, 100.0f, 57.0f };
	m_vTutorialPos[6] = { -1020.0f, 100.0f, -57.5f };
	m_vSup_model_pos = { -133.2f, 18.5f, 74.6f };

	m_vGimic2Pos[0] = { -1370.0f,-500.0f,11.18f };
	m_vGimic2Pos[1] = { -1455.0f,-500.0f,11.18f };
	m_vGimic2Pos[2] = { -1540.0f,-500.0f,11.18f };
	m_vGimic2Pos[3] = { -1620.0f,-500.0f,11.18f };
	m_vGimic2Pos[4] = { -1700.0f,-500.0f,11.18f };
	m_vGimic2Pos[5] = { -1780.0f,-500.0f,11.18f };

	m_vMovefield2Pos = { -2950.0f,30.0f,400.4f };

	m_vBridgePos = { -3856.8f,110.0f, -207.6f };

	m_vStage2_leverPos[0] = { -881.0f,85.0f,-660.0f };
	m_vStage2_leverPos[1] = { -881.0f,85.0f,-660.0f };

	m_vStringPos[0] = { -3514.0f,219.0f,-123.98f };
	m_vStringPos[1] = { -3514.0f,219.0f,-283.98f };

	m_vButton_Pos = { -3384,-32,-200 };

	m_vS_Gimic2Pos[0] = { -4547,110,-200 };
	m_vS_Gimic2Pos[1] = { -4677,168,200 };
	m_vS_Gimic2Pos[2] = { -4807,226,-200 };
	m_vS_Gimic2Pos[3] = { -4937,284,200 };
	m_vS_Gimic2Pos[4] = { -5067,342,-200 };

	m_vButton_Pos2[0] = { -4347,110,76 };
	m_vButton_Pos2[1] = { -4347,110,116 };


	m_fRadius2 = GIMIC2_RADIUS;

	m_vTutorialModelPos[0] = { -837,m_fStartgimicposY,0.0 };
	m_vTutorialModelPos[1] = { -1517,m_fStartgimicposY,0 };
	m_vTutorialModelPos[2] = { -1517,m_fStartgimicposY,-10 };

	m_vTutorialPointPos[0] = { -333.0,3.0,-4.0 };
	m_vTutorialPointPos[1] = { -453.0,49.0,-7 };
	m_vTutorialPointPos[2] = { -583.0,48.0,-7 };
	m_vTutorialPointPos[3] = { -902.0,69.0,-13.0 };
	m_vTutorialPointPos[4] = { -1141.5,69.0,-36.0 };

	m_vTutorialModelFinalPos[0] = { -837,-2,0.0 };
	m_vTutorialModelFinalPos[1] = { -1517,4,0 };
	m_vTutorialModelFinalPos[2] = { -1517,110,-10 };
	m_vTarget_Rot = { 0.0,-DX_PI_F / 2,0.0 };
	m_isButtonEnd_flag = false;
	for (int i = 0; i < TUTORIAL_NUM; i++)
	{
		m_fGraphsize[i] = 0;
		m_isTutorial_watchActive[i] = false;
	}
	for (int i = 0; i < MAX_TUTORIAL_GIMIC; i++)
	{
		m_isGimicflag[i] = false;
	}
	m_fTutorial_Radius = TUTORIAL_TEXT_RADIUS;
	m_isMovefield_MoveMode = false;
	m_isBridgefallEnd_flag = false;
	m_isP_Button_flag = false;
	m_fPointRadius = m_fMaxPinRadius;
	m_isButtonbridgeStart_flag = false;
	m_fPinMoveY = 20.0f;
	m_isPinMoveflag = false;
	m_fNextstagetime = m_fMaxm_fNextstagetime;
}


//------------------------------
//		デストラクタ
//------------------------------
CField::~CField()
{
	memset(&m_vTutorialPointPos, -1, sizeof(VECTOR));
	m_fPointRadius = -1;
	for (int i = 0; i < MAX_STAGE; i++)
	{
		if (m_iHndl[i] != -1)
		{

			MV1DeleteModel(m_iHndl[i]);
			m_iHndl[i] = -1;
			MV1TerminateCollInfo(m_iHitboxHndl[i]);//コリジョン情報破棄
			MV1DeleteModel(m_iHitboxHndl[i]);
			m_iHitboxHndl[i] = -1;
		}
		MV1TerminateCollInfo(m_iBox_hndl[0]);//コリジョン情報破棄
		MV1DeleteModel(m_iBox_hndl[0]);
		m_iBox_hndl[0] = -1;
		MV1DeleteModel(m_iBox_hndl[1]);
		m_iBox_hndl[1] = -1;
		for (int i = 0; i < MAX_MOVEFIELD_NUM; i++)
		{
			MV1DeleteModel(m_iMovefield_hndl[i]);
			m_iMovefield_hndl[i] = -1;
		}
		m_iStage2_lever_hndl[0] = -1;
		m_iStage2_lever_hndl[1] = -1;
	}
	MV1DeleteModel(m_iWall_hndl);
	MV1TerminateCollInfo(m_iWall_hndl);//コリジョン情報破棄
	MV1DeleteModel(m_iMovefield_hndl2);
	MV1TerminateCollInfo(m_iMovefield_hndl2);//コリジョン情報破棄

	MV1DeleteModel(m_iBridge_hndl);
	MV1TerminateCollInfo(m_iBridge_hndl);//コリジョン情報破棄
	for (int i = 0; i <2; i++)
	{
		MV1DeleteModel(m_iString_hndl[i]);
	}
	m_isMovefield_MoveMode = false;
	m_isButtonbridgeStart_flag = false;
	for (int i = 0; i < MAX_GIMIC; i++)
	{
		m_iEfhndl[i] = -1;
	}
	for (int i = 0; i < MAX_TUTORIAL_GIMIC; i++)
	{
		m_isGimicflag[i] = false;
	}
}
void CField::Init(int endstage)
{
	CData& data = CData::get_instance();

	memset(&m_vStage1_lever_Rot, 0, sizeof(VECTOR));
	memset(&m_vStage2_lever_Rot, 0, sizeof(VECTOR));
	memset(&m_vStage1_wallpos, 0, sizeof(VECTOR));
	memset(&m_vBridge_Rot, 0, sizeof(VECTOR));
	memset(&m_vTarget_Rot, 0, sizeof(VECTOR));
	for (int i = 0; i < MAX_STAGE; i++)
	{
		m_iHndl[i] = -1;
		m_iHitboxHndl[i] = -1;
	}
	m_fDrawRadius = GIMIC_DRAWRADIUS;
	m_fRadius = GIMIC_RADIUS;
	m_iBox_hndl[0] = -1;
	m_iBox_hndl[1] = -1;
	m_isHitFlag = false;

	if(data.GetstageRetryflag() == false)
	{
		data.Setstagenumber(m_iStartfirststage);
	}
	
	data.SetbefstageNumber(-1);
	for (int i = 0; i < MAX_GIMIC; i++)
	{
		m_iEfhndl[i] = -1;
	}
	m_vGimicPos = { -950,158,-85 };
	m_vTutorialPos[0] = { -375.0f, 40.0f, 46.0f };
	m_vTutorialPos[1] = { -133.2f, 40.0f, 74.6f };
	m_vTutorialPos[2] = { -77.0f, 40.0f, -52.0f };
	m_vTutorialPos[3] = { -483.1f, 80.0f, 10.8f };
	m_vTutorialPos[4] = { -945.0f, 100.0f, -78.8f };
	m_vTutorialPos[5] = { -945.0f, 100.0f, 57.0f };
	m_vTutorialPos[6] = { -1020.0f, 100.0f, -57.5f };
	m_vSup_model_pos = { -133.2f, 18.5f, 74.6f };
	m_vBoxgimicPos = { -950,128,-85 };
	m_vGimic2Pos[0] = { -1370.0f,-500.0f,11.18f };
	m_vGimic2Pos[1] = { -1455.0f,-500.0f,11.18f };
	m_vGimic2Pos[2] = { -1540.0f,-500.0f,11.18f };
	m_vGimic2Pos[3] = { -1620.0f,-500.0f,11.18f };
	m_vGimic2Pos[4] = { -1700.0f,-500.0f,11.18f };
	m_vGimic2Pos[5] = { -1780.0f,-500.0f,11.18f };

	m_vMovefield2Pos = { -2950.0f,30.0f,400.4f };

	m_vBridgePos = { -3856.8f,110.0f, -207.6f };

	m_vStage1_leverPos[0] = { -1036.0f,195.0f,-28.0f };
	m_vStage1_leverPos[1] = { -1036.0f,195.0f,-28.0f };

	m_vStage2_leverPos[0] = { -881.0f,85.0f,-660.0f };
	m_vStage2_leverPos[1] = { -881.0f,85.0f,-660.0f };

	m_vStringPos[0] = { -3514.0f,219.0f,-123.98f };
	m_vStringPos[1] = { -3514.0f,219.0f,-283.98f };

	m_vButton_Pos = { -3384,-32,-200 };

	m_vS_Gimic2Pos[0] = { -4547,110,-200 };
	m_vS_Gimic2Pos[1] = { -4677,168,200 };
	m_vS_Gimic2Pos[2] = { -4807,226,-200 };
	m_vS_Gimic2Pos[3] = { -4937,284,200 };
	m_vS_Gimic2Pos[4] = { -5067,342,-200 };

	m_vButton_Pos2[0] = { -4347,110,76 };
	m_vButton_Pos2[1] = { -4347,110,116 };


	m_fRadius2 = GIMIC2_RADIUS;

	m_vTutorialModelPos[0] = { -837,m_fStartgimicposY,0.0 };
	m_vTutorialModelPos[1] = { -1517,m_fStartgimicposY,0 };
	m_vTutorialModelPos[2] = { -1517,m_fStartgimicposY,-10 };

	m_vTutorialPointPos[0] = { -333.0,3.0,-4.0 };
	m_vTutorialPointPos[1] = { -453.0,49.0,-7 };
	m_vTutorialPointPos[2] = { -583.0,48.0,-7 };
	m_vTutorialPointPos[3] = { -902.0,69.0,-13.0 };
	m_vTutorialPointPos[4] = { -1141.5,69.0,-36.0 };

	m_vTutorialModelFinalPos[0] = { -837,-2,0.0 };
	m_vTutorialModelFinalPos[1] = { -1517,4,0 };
	m_vTutorialModelFinalPos[2] = { -1517,110,-10 };
	m_vTarget_Rot = { 0.0,-DX_PI_F / 2,0.0 };
	m_isButtonEnd_flag = false;
	for (int i = 0; i < TUTORIAL_NUM; i++)
	{
		m_fGraphsize[i] = 0;
		m_isTutorial_watchActive[i] = false;
	}
	for (int i = 0; i < MAX_TUTORIAL_GIMIC; i++)
	{
		m_isGimicflag[i] = false;
	}
	m_fTutorial_Radius = TUTORIAL_TEXT_RADIUS;
	m_isMovefield_MoveMode = false;
	m_isBridgefallEnd_flag = false;
	m_isP_Button_flag = false;
	m_fPointRadius = m_fMaxPinRadius;
	m_isButtonbridgeStart_flag = false;
	m_fPinMoveY = 20.0f;
	m_isPinMoveflag = false;
	
	if (data.GetTutorialflag())
	{
		data.Setstagenumber(STAGE_TUTORIAL);
	}

}
void CField::Exit()
{
	memset(&m_vStage1_wallpos, 0, sizeof(VECTOR));
	MV1DeleteModel(m_iWall_hndl);
	MV1TerminateCollInfo(m_iWall_hndl);//コリジョン情報破棄
	for (int i = 0; i < MAX_STAGE; i++)
	{
		if (m_iHndl[i] != -1)
		{
			MV1TerminateCollInfo(m_iHndl[i]);//コリジョン情報破棄
			MV1DeleteModel(m_iHndl[i]);
			m_iHndl[i] = -1;
		}
		MV1TerminateCollInfo(m_iBox_hndl[0]);//コリジョン情報破棄
		MV1DeleteModel(m_iBox_hndl[0]);
		m_iBox_hndl[0] = -1;
		MV1DeleteModel(m_iBox_hndl[1]);
		m_iBox_hndl[1] = -1;
		for (int i = 0; i < MAX_MOVEFIELD_NUM; i++)
		{
			MV1DeleteModel(m_iMovefield_hndl[i]);
			MV1DeleteModel(m_iHitboxHndl[i]);
			m_iMovefield_hndl[i] = -1;
			m_iHitboxHndl[i] = -1;
		}
		
	}
	for (int i = 0; i < MAX_TUTORIAL_GIMIC; i++)
	{
		if (i != 2)
		{
			MV1TerminateCollInfo(m_iTutorialGimicHndl[i]);//コリジョン情報破棄
		}
		m_isGimicflag[i] = false;
		MV1DeleteModel(m_iTutorialGimicHndl[i]);
		m_iTutorialGimicHndl[i] = -1;
		memset(&m_vTutorialModelPos[i], 0, sizeof(VECTOR));
		memset(&m_vTutorialModelFinalPos[i], 0, sizeof(VECTOR));
	}
	MV1DeleteModel(m_iTutorialmodelhndl);
	m_iTutorialmodelhndl = -1;
	memset(&m_vTarget_Rot, 0, sizeof(VECTOR));
	
	for (int i = 0; i < TUTORIAL_NUM; i++)
	{
		m_isPinUpdateflag[i] = false;
	}
	m_isHitFlag = false;
	m_isNextstageflag = false;		
	SetFogEnable(false);
	m_fRadius = GIMIC_RADIUS;
	m_isGimicActive = false;
	m_isPinMoveflag = false;
	m_fDrawRadius = GIMIC_DRAWRADIUS;
	m_isGimicActive2 = false;
	for (int i = 0; i < TUTORIAL_NUM; i++)
	{
		m_fGraphsize[i] = -1;
		m_isTutorial_watchActive[i] = false;
		DeleteGraph(m_iTutorialGraphHndl[i]);
		m_iTutorialGraphHndl[i] = -1;
	}

	m_isMovefield_MoveMode = false;
	m_isBridgefall_flag[0] = false;
	m_isBridgefall_flag[1] = false;
	m_isBridgefallEnd_flag = false;
	m_isButtonEnd_flag = false;
	m_fPinMoveY = 20.0f;
	memset(&m_vBridge_Rot, 0, sizeof(VECTOR));
	for (int i = 0; i < MAX_GIMIC; i++)
	{
		m_iEfhndl[i] = -1;
	}
	m_iEfnum = -1;
	m_isWatchIsActive = false;
	
}
//------------------------------
//		データ読み込み
//------------------------------
void	CField::LoadData()
{
	CData& data = CData::get_instance();
	//コリジョン情報構築
	switch (data.Getstagenumber())
	{
	case STAGE_1:
		m_iHndl[0] = MV1LoadModel("model/field/stage.mv1");
		m_iHitboxHndl[0] = MV1LoadModel("model/field/stage.mv1");
		MV1SetupCollInfo(m_iHitboxHndl[0]);
		m_iBox_hndl[0] = MV1LoadModel("model/field/Slope_object.mv1");
		MV1SetupCollInfo(m_iBox_hndl[0]);
		m_iBox_hndl[1] = MV1LoadModel("model/field/SlopeLine_object.mv1");
		m_iStage1_lever_hndl[0] = MV1LoadModel("model/field/lever.mv1");
		m_iStage1_lever_hndl[1] = MV1LoadModel("model/field/lever_stand.mv1");
		m_iWall_hndl = MV1LoadModel("model/field/stage1_wall.mv1");
		break;
	case STAGE_SAFE_ZONE:
		m_iHndl[1] = MV1LoadModel("model/field/Powerup_stage.mv1");
		m_iHitboxHndl[1] = MV1LoadModel("model/field/Powerup_stage.mv1");
		MV1SetupCollInfo(m_iHitboxHndl[1]);
		break;
	case STAGE_2:
		m_iHndl[2] = MV1LoadModel("model/field/stage2.mv1");
		m_iHitboxHndl[2] = MV1LoadModel("model/field/stage2_hitbox.mv1");
		MV1SetupCollInfo(m_iHitboxHndl[2]);
		m_iStage2_lever_hndl[0] = MV1LoadModel("model/field/lever.mv1");
		m_iStage2_lever_hndl[1] = MV1LoadModel("model/field/lever_stand.mv1");
		for (int i = 0; i < MAX_MOVEFIELD_NUM; i++)
		{
			m_iMovefield_hndl[i] = MV1LoadModel("model/field/stage2_movefield.mv1");
			MV1SetupCollInfo(m_iMovefield_hndl[i]);
		}
		m_iMovefield_hndl2 = MV1LoadModel("model/field/stage2_movefield2.mv1");

		m_iString_hndl[0] = MV1LoadModel("model/field/stage2_string.mv1");
		m_iString_hndl[1] = MV1LoadModel("model/field/stage2_string.mv1");

		m_iBridge_hndl = MV1LoadModel("model/field/stage2_bridge.mv1");

		m_iButton_hndl = MV1LoadModel("model/field/cart_button.mv1");

		m_iButton_hndl2[0] = MV1LoadModel("model/field/cart_button.mv1");
		m_iButton_hndl2[1] = MV1LoadModel("model/field/player_button.mv1");

		for (int i = 0; i < MAX_SLIDEMOVEFIELD_NUM; i++)
		{
			m_iS_Movefield_hndl[i] = MV1LoadModel("model/field/stage2_movefield_slide.mv1");
			MV1SetupCollInfo(m_iS_Movefield_hndl[i]);
		}
		break;
	case STAGE_3:
		m_iHndl[3] = MV1LoadModel("model/field/stage.mv1");
		m_iHitboxHndl[3] = MV1LoadModel("model/field/stage.mv1");
		MV1SetupCollInfo(m_iHitboxHndl[3]);
		break;
	case STAGE_4:
		m_iHndl[4] = MV1LoadModel("model/field/finalstage_demo.mv1");
		m_iHitboxHndl[4] = MV1LoadModel("model/field/finalstage_demo.mv1");
		MV1SetupCollInfo(m_iHitboxHndl[4]);
		break;
	case STAGE_TUTORIAL:
		m_iHndl[5] = MV1LoadModel("model/field/tutorial.mv1");
		m_iHitboxHndl[5] = MV1LoadModel("model/field/tutorial_hitbox.mv1");
		m_iTutorialGimicHndl[0] = MV1LoadModel("model/field/tutorial_gimic1.mv1");
		m_iTutorialGimicHndl[1] = MV1LoadModel("model/field/tutorial_gimic2.mv1");
		m_iTutorialGimicHndl[2] = MV1LoadModel("model/enemy/mato.mv1");
		m_iTutorialmodelhndl = MV1LoadModel(SUPPROT_MODEL_PATH);
		MV1SetupCollInfo(m_iHitboxHndl[5]);
		break;
	}
		
	for (int index = 0; index < GRAPH_NUM; index++)
	{
		m_iStageGraphhndl[index] = LoadGraph(m_cStagegraph[index]);
	}

	for (int index = 0; index < TUTORIAL_NUM; index++)
	{
		m_iTutorialGraphHndl[index] = LoadGraph(m_cTutorial_graph[index]);
	}

	memset(&m_vStage1_lever_Rot, 0, sizeof(VECTOR));
	memset(&m_vStage2_lever_Rot, 0, sizeof(VECTOR));

	m_iID = CEffekseerCtrl::LoadData("data/effect/gimic.efk");
	
}


//------------------------------
//		描画処理
//------------------------------
void	CField::Draw( bool stage2_m_field_flag, int stage2_movepos)
{
	CData& data = CData::get_instance();
	data.SetbefstageNumber(data.Getstagenumber());

	if (data.Getstagenumber() != STAGE_SAFE_ZONE && data.Getstagenumber() != STAGE_TUTORIAL)
	{
		m_iPrevstagetime = data.Getstagenumber();
	}
	if (data.GetStageClearFlag() == true)//デバッグ用
	{
		if (data.Getstagenumber() != STAGE_3)
			data.Setstagenumber(STAGE_SAFE_ZONE);
	}

	if (data.Getstagenumber() == STAGE_SAFE_ZONE && (CheckHitKey(KEY_INPUT_RETURN) || Input::Control::Push(BUTTON_B)))//デバッグ用
	{
		m_isNextstageflag = true;
	}
	if (m_isNextstageflag == true)
	{
		m_fNextstagetime--;
	}
	if (m_fNextstagetime < 0.0f)
	{
		switch (m_iPrevstagetime)
		{
		case STAGE_1:
			data.Setstagenumber(STAGE_2);
			break;
		case STAGE_2:
			data.Setstagenumber(STAGE_3);
			break;
		case STAGE_3:
			data.Setstagenumber(STAGE_4);
			break;
		default:
			data.Setstagenumber(STAGE_1);
			break;
		}
		m_isNextstageflag = false;
		m_fNextstagetime = m_fMaxm_fNextstagetime;
	}
	
	if (data.GetbefstageNumber() != data.Getstagenumber())
	{
		LoadData();
	}
	MV1DrawModel(m_iHndl[data.Getstagenumber()]);
	switch (data.Getstagenumber())
	{
	case STAGE_1:
		SetFogEnable(TRUE);
		SetFogColor(m_iFogcolor, m_iFogcolor, m_iFogcolor);
		// フォグの開始距離を０、終了距離を１５００にする
		SetFogStartEnd(0.0f, m_fFogscale);
		MV1DrawModel(m_iWall_hndl);
		MV1SetPosition(m_iWall_hndl, m_vStage1_wallpos);
		MV1DrawModel(m_iBox_hndl[0]);
		MV1SetPosition(m_iBox_hndl[0], m_vBoxgimicPos);
		if (m_isGimicActive == true)
		{
			if (m_vStage1_wallpos.y > -200)
			{
				m_vStage1_wallpos.y-=2;
			}
			if (m_vBoxgimicPos.y < m_vGimicPos.y)
			{
				m_vBoxgimicPos.y++;
			}
			MV1SetupCollInfo(m_iWall_hndl);
			MV1SetupCollInfo(m_iBox_hndl[0]);
			if (CEffekseerCtrl::IsActive(m_iEfhndl[0]))
			{
				CEffekseerCtrl::Stop(m_iEfhndl[0]);
			}
			if (m_vStage1_lever_Rot[1].x <= 1.57f)
			{
				m_vStage1_lever_Rot[1].x += 0.1f;
			}
			else
			{
				m_isLever_flug = true;
			}
		}
		else
		{
			if (m_vStage1_wallpos.y < 0)
			{
				m_vStage1_wallpos.y+=2;
			}
			if (m_vBoxgimicPos.y > 110)
			{
				m_vBoxgimicPos.y--;
			}
			if (m_vStage1_lever_Rot[1].x >= 0.0f)
			{
				m_vStage1_lever_Rot[1].x -= 0.1f;
			}
			else
			{
				m_isLever_flug = true;
			}
			MV1DrawModel(m_iBox_hndl[1]);
			MV1SetPosition(m_iBox_hndl[1], m_vGimicPos);
		}
		if (m_isWatchIsActive == true)
		{
			if (data.Getstagenumber() == STAGE_1 && m_isGimicActive == false)
			{
					if (m_iEfnum != EFFECT_GIMIC)
					{
						m_iEfhndl[0] = CEffekseerCtrl::Request(m_iID, m_vStage1_leverPos[0], true);
						m_iEfnum = EFFECT_GIMIC;
					}
			}
		}
		if (m_iEfhndl[0] != -1)
		{
			if (CEffekseerCtrl::IsActive(m_iEfhndl[0]) == true)
			{
				CEffekseerCtrl::SetPosition(m_iEfhndl[0], m_vStage1_leverPos[0]);
			}
		}
		for (int i = 0; i < 2; i++)
		{
			MV1DrawModel(m_iStage1_lever_hndl[i]);
			MV1SetPosition(m_iStage1_lever_hndl[i], m_vStage1_leverPos[i]);
		}
		MV1SetRotationXYZ(m_iStage1_lever_hndl[0], m_vStage1_lever_Rot[1]);
		break;
	case STAGE_2:
		SetFogEnable(FALSE);
		//最初のレバーを切り替えるギミック------------------------------------------
		if (m_isGimicActive2 == true)
		{
			if (CEffekseerCtrl::IsActive(m_iEfhndl[1]) == true)
			{
				CEffekseerCtrl::Stop(m_iEfhndl[1]);
			}
			if (m_vStage2_lever_Rot[1].x <= 1.57f)
			{
				m_vStage2_lever_Rot[1].x += 0.2f;
			}
			if (m_vGimic2Pos[0].y < 0.0f)
			{
				m_vGimic2Pos[0].y += 3.0f;
			}
			else
			{
				m_vGimic2Pos[0].y = 0.0f;
			}
			for (int i = 1; i < MAX_MOVEFIELD_NUM; i++)
			{
				if (m_vGimic2Pos[i - 1].y > -450.0f)
				{
					if (m_vGimic2Pos[i].y < 0.0f)
						m_vGimic2Pos[i].y += 3.0f;
					else
					{
						m_vGimic2Pos[i].y = 0.0f;
					}
				}
			}
		}
		else
		{
			if (m_iEfhndl[1] == -1)
			{
				m_iEfhndl[1] = CEffekseerCtrl::Request(m_iID, m_vStage2_leverPos[0], true);
				m_iEfnum = EFFECT_GIMIC;
			}
			if (m_vGimic2Pos[0].y > -500.0f)
			{
				m_vGimic2Pos[0].y -= 3.0f;
			}
			else
			{
				m_vGimic2Pos[0].y = -500.0f;
			}
			for (int i = 1; i < MAX_MOVEFIELD_NUM; i++)
			{
				if (m_vGimic2Pos[i - 1].y < -50.0f)
				{
					if (m_vGimic2Pos[i].y > -500.0f)
						m_vGimic2Pos[i].y -= 3.0f;
					else
					{
						m_vGimic2Pos[i].y = -500.0f;
					}
				}
			}
		}
		//------------------------------------------------------------------------------------
		if ((stage2_movepos == 5 || stage2_movepos == 6 )&& m_isP_Button_flag)
		{
			m_isButtonbridgeStart_flag = true;
		}
		for (int i = 0; i < MAX_MOVEFIELD_NUM; i++)
		{
			MV1DrawModel(m_iMovefield_hndl[i]);
			MV1SetPosition(m_iMovefield_hndl[i], m_vGimic2Pos[i]);
			MV1SetupCollInfo(m_iMovefield_hndl[i]);
		}
		for (int i = 0; i < MAX_SLIDEMOVEFIELD_NUM; i++)
		{
			MV1DrawModel(m_iS_Movefield_hndl[i]);
			MV1SetPosition(m_iS_Movefield_hndl[i], m_vS_Gimic2Pos[i]);
			MV1SetupCollInfo(m_iS_Movefield_hndl[i]);
		}
		for (int i = 0; i < 2; i++)
		{
			MV1DrawModel(m_iStage2_lever_hndl[i]);
			MV1SetPosition(m_iStage2_lever_hndl[i], m_vStage2_leverPos[i]);
		}
		if (stage2_m_field_flag == true)
		{
			if (m_isMovefield_MoveMode == false)
			{
				m_vMovefield2Pos.y--;
				if (m_vMovefield2Pos.y < -40.0f)
				{
					m_isMovefield_MoveMode = true;
				}
			}
			else
			{
				m_vMovefield2Pos.y++;
				if (m_vMovefield2Pos.y > 150.0f)
				{
					m_isMovefield_MoveMode = false;
				}
			}
			if (m_iEfhndl[2] == -1)
			{
				m_iEfhndl[2] = CEffekseerCtrl::Request(m_iID, m_vStringPos[0], true);
				m_iEfnum = EFFECT_GIMIC;
			}
			if (m_iEfhndl[3] == -1)
			{
				m_iEfhndl[3] = CEffekseerCtrl::Request(m_iID, m_vStringPos[1], true);
				m_iEfnum = EFFECT_GIMIC;
			}
			
		}
		MV1DrawModel(m_iButton_hndl);
		MV1SetPosition(m_iButton_hndl, m_vButton_Pos);

		if (m_isBridgefall_flag[0] == true&& m_isBridgefall_flag[1] == true)
		{
			if(m_vBridge_Rot.z > -0.48f)
				m_vBridge_Rot.z-=0.04f;
			else
			{
				m_vBridge_Rot.z = -0.48f;
				m_isBridgefallEnd_flag = true;
			}
		}

		if (m_isButtonbridgeStart_flag == true)
		{
			for (int i = 0; i < MAX_SLIDEMOVEFIELD_NUM; i++)
			{
				if (m_vS_Gimic2Pos[i].z < -1)
					m_vS_Gimic2Pos[i].z += 2;
				if (m_vS_Gimic2Pos[i].z > -1)
					m_vS_Gimic2Pos[i].z -= 2;

				if (m_vS_Gimic2Pos[i].z >= -2 && m_vS_Gimic2Pos[i].z <= 0 )
				{
					m_vS_Gimic2Pos[i].z = -1;
					m_isButtonEnd_flag = true;
				}
			}
		}

		MV1DrawModel(m_iBridge_hndl);
		MV1SetPosition(m_iBridge_hndl, m_vBridgePos);
		MV1SetupCollInfo(m_iBridge_hndl);
		for (int i = 0; i < 2; i++)
		{
			MV1DrawModel(m_iString_hndl[i]);
			MV1SetPosition(m_iString_hndl[i], m_vStringPos[i]);
		}
		MV1DrawModel(m_iMovefield_hndl2);
		MV1SetPosition(m_iMovefield_hndl2, m_vMovefield2Pos);
		MV1SetupCollInfo(m_iMovefield_hndl2);

		MV1DrawModel(m_iButton_hndl2[0]);
		MV1DrawModel(m_iButton_hndl2[1]);

		MV1SetPosition(m_iButton_hndl2[0], m_vButton_Pos2[0]);
		MV1SetPosition(m_iButton_hndl2[1], m_vButton_Pos2[1]);

		MV1SetRotationXYZ(m_iStage2_lever_hndl[0], m_vStage2_lever_Rot[1]);
		MV1SetRotationXYZ(m_iBridge_hndl, m_vBridge_Rot);
		
		break;
	case STAGE_TUTORIAL:
		SetFogEnable(FALSE);
		MV1DrawModel(m_iTutorialmodelhndl);
		MV1SetPosition(m_iTutorialmodelhndl, m_vSup_model_pos);
		MV1SetScale(m_iTutorialmodelhndl, VGet(0.025f, 0.025f, 0.025f));
		m_vTutorialPointPos[5] = m_vPlayerPos;
		m_vTutorialPointPos[6] = m_vPlayerPos;
		m_vTutorialPointPos[7] = m_vPlayerPos;
		m_vTutorialPos[7] = { m_vCartPos.x,m_vCartPos.y+25.0f,m_vCartPos.z };

		for (int index = 0; index < MAX_TUTORIAL_GIMIC; index++)
		{
			if (m_isGimicflag[index])
			{
				if (m_vTutorialModelPos[index].y < m_vTutorialModelFinalPos[index].y)
				{
					m_vTutorialModelPos[index].y++;
					MV1SetupCollInfo(m_iTutorialGimicHndl[index]);
				}
			}
			else
			{
				if (m_vTutorialModelPos[index].y > m_fStartgimicposY)
				{
					m_vTutorialModelPos[index].y -= 10;
					MV1SetupCollInfo(m_iTutorialGimicHndl[index]);
				}
			}
		}
		
		for (int i = 0; i < MAX_TUTORIAL_GIMIC; i++)
		{
			MV1DrawModel(m_iTutorialGimicHndl[i]);
			MV1SetPosition(m_iTutorialGimicHndl[i], m_vTutorialModelPos[i]);
		}
		MV1SetScale(m_iTutorialGimicHndl[2], VGet(0.25f, 0.25f, 0.25f));
		MV1SetRotationXYZ(m_iTutorialGimicHndl[2], m_vTarget_Rot);
		for (int i = 0; i < TUTORIAL_NUM; i++)
		{
			DrawBillboard3D(m_vTutorialPos[i], 0.5f, 0.5f, m_fGraphsize[i], 0.0f, m_iTutorialGraphHndl[i], true, false);
		}
		for (int index = 0; index < TUTORIAL_NUM; index++)
		{
			if (m_isPinUpdateflag[index] == false)
			{
				if (m_isPinMoveflag == false)
				{
					if (m_fPinMoveY < 25.0f)
					{
						m_fPinMoveY +=0.5;
					}
					else
					{
						m_isPinMoveflag = true;
					}
				}
				else
				{
					if (m_fPinMoveY > 15.0f)
					{
						m_fPinMoveY -=0.5;
					}
					else
					{
						m_isPinMoveflag = false;
					}
				}
				if(index!= 5&& index != 6&&index != 7)
				DrawBillboard3D({ m_vTutorialPointPos[index].x,m_vTutorialPointPos[index].y + m_fPinMoveY,m_vTutorialPointPos[index].z }, 0.5f, 0.5f, 20.0f, 0.0f, m_iStageGraphhndl[GRAPH_PIN], true, false);
				
				break;
			}
		}
		if (m_isGimicflag[2] == true&& m_isGimicflag[1] == false)
		{
			if (m_isPinMoveflag == false)
			{
				if (m_fPinMoveY < 25.0f)
				{
					m_fPinMoveY += 0.5f;
				}
				else
				{
					m_isPinMoveflag = true;
				}
			}
			else
			{
				if (m_fPinMoveY > 15.0f)
				{
					m_fPinMoveY -= 0.5f;
				}
				else
				{
					m_isPinMoveflag = false;
				}
			}
				DrawBillboard3D({ m_vTutorialModelFinalPos[2].x,m_vTutorialModelFinalPos[2].y + m_fPinMoveY,m_vTutorialModelFinalPos[2].z }, 0.5f, 0.5f, 20.0f, 0.0f, m_iStageGraphhndl[GRAPH_PIN], true, false);
		}
		break;
	default:
		SetFogEnable(FALSE);
		break;
	}
	for (int i = 0; i < TUTORIAL_NUM; i++)
	{
		if (m_isTutorial_watchActive[i])
		{
			if (m_fGraphsize[i] < 40.0f)
				m_fGraphsize[i] += 4.0f;

			if (m_fGraphsize[i] >= 40.0f)
			{
				m_fGraphsize[i] = 40.0f;
			}

		}
		else if(m_isTutorial_watchActive[i]==false)
		{
			if (m_fGraphsize[i] > 0.0f)
				m_fGraphsize[i] -= 4.0f;

			if (m_fGraphsize[i] < 0.0f)
			{
				m_fGraphsize[i] = 0.0f;
			}
		}
	}
	
	
	
	CEffekseerCtrl::Draw();
}
	
//------------------------------
//      更新処理
//------------------------------
VECTOR CField::HitCheck(VECTOR vCenter, float fRadius)
{
	CData& data = CData::get_instance();
	VECTOR vOut = { 0.0f,0.0f,0.0f }; //物体が背景にめり込んだ距離
	m_isHitFlag = false;
	//ステージ全体
	MV1_COLL_RESULT_POLY_DIM res; //当たり判定結果格納構造体
	//ステージ1
	MV1_COLL_RESULT_POLY_DIM obj; //当たり判定結果格納構造体
	MV1_COLL_RESULT_POLY_DIM wall; //当たり判定結果格納構造体
	//ステージ2
	MV1_COLL_RESULT_POLY_DIM obj2[6]; //当たり判定結果格納構造体
	MV1_COLL_RESULT_POLY_DIM obj2_2; //当たり判定結果格納構造体
	MV1_COLL_RESULT_POLY_DIM brg2_2; //当たり判定結果格納構造体
	MV1_COLL_RESULT_POLY_DIM obj2_3[5]; //当たり判定結果格納構造体
	//チュートリアル
	MV1_COLL_RESULT_POLY_DIM obj5[3];

	res = MV1CollCheck_Sphere(m_iHitboxHndl[data.Getstagenumber()], -1, vCenter, fRadius);//当たり判定格納
	
	obj = MV1CollCheck_Sphere(m_iBox_hndl[0], -1, vCenter, fRadius);//当たり判定格納

	wall = MV1CollCheck_Sphere(m_iWall_hndl, -1, vCenter, fRadius);//当たり判定格納

	for (int i = 0; i < MAX_MOVEFIELD_NUM; i++)
	{
		obj2[i] = MV1CollCheck_Sphere(m_iMovefield_hndl[i], -1, vCenter, fRadius);//当たり判定格納
	}
	obj2_2 = MV1CollCheck_Sphere(m_iMovefield_hndl2 , -1, vCenter, fRadius);//当たり判定格納
	brg2_2 = MV1CollCheck_Sphere(m_iBridge_hndl, -1, vCenter, fRadius);//当たり判定格納
	for (int i = 0; i < MAX_SLIDEMOVEFIELD_NUM; i++)
	{
		obj2_3[i] = MV1CollCheck_Sphere(m_iS_Movefield_hndl[i], -1, vCenter, fRadius);//当たり判定格納
	}
	for (int i = 0; i < MAX_TUTORIAL_GIMIC; i++)
	{
		if (i != 2)
		{
			obj5[i] = MV1CollCheck_Sphere(m_iTutorialGimicHndl[i], -1, vCenter, fRadius);//当たり判定格納
		}
	}
	//ヒットしていればフラグをtrueに
	vOut = HitExec(res, vCenter, fRadius, vOut);

		//ヒットしていればフラグをtrueに
		if (m_isGimicActive == true)
		{
			vOut = HitExec(obj, vCenter, fRadius, vOut);
		}
		else
		{
			vOut = HitExec(wall, vCenter, fRadius, vOut);
		}
		
		//ヒットしていればフラグをtrueに
		for (int i = 0; i < MAX_MOVEFIELD_NUM; i++)
		{
			vOut = HitExec(obj2[i], vCenter, fRadius, vOut);
		}

		vOut = HitExec(obj2_2, vCenter, fRadius, vOut);

		vOut = HitExec(brg2_2, vCenter, fRadius, vOut);
		for (int i = 0; i < MAX_SLIDEMOVEFIELD_NUM; i++)
		{
			vOut = HitExec(obj2_3[i], vCenter, fRadius, vOut);
		}
		//コリジョンデータを廃棄
		MV1CollResultPolyDimTerminate(res);
		MV1CollResultPolyDimTerminate(wall);
		MV1CollResultPolyDimTerminate(obj);
		for (int i = 0; i < MAX_MOVEFIELD_NUM; i++)
		{
			MV1CollResultPolyDimTerminate(obj2[i]);
		}
		MV1CollResultPolyDimTerminate(obj2_2);
		MV1CollResultPolyDimTerminate(brg2_2);
		for (int i = 0; i < MAX_SLIDEMOVEFIELD_NUM; i++)
		{
			MV1CollResultPolyDimTerminate(obj2_3[i]);
		}
		for (int i = 0; i < MAX_TUTORIAL_GIMIC; i++)
		{
			if (i != 2)
			{
				vOut = HitExec(obj5[i], vCenter, fRadius, vOut);
			
			}
		}
		for (int i = 0; i < MAX_TUTORIAL_GIMIC; i++)
		{
			if (i != 2)
			{
				//コリジョンデータを廃棄
				MV1CollResultPolyDimTerminate(obj5[i]);
			}
		}


	return vOut;
}
VECTOR  CField::HitExec(MV1_COLL_RESULT_POLY_DIM res, VECTOR vCenter, float fRadius, VECTOR vOut)
{
	if (res.HitNum != 0) {

		for (int i = 0; i < res.HitNum; i++)
		{
			//球の中心と最近点の座標の最短距離を計算
			//vOut.y = fRadius - vCenter.y- res.Dim->HitPosition.y;
			VECTOR vSub = VSub(res.Dim[i].HitPosition, vCenter);

			//めり込んだ距離を計算
			float len = VSize(vSub);
			len = fRadius - len;


			if (res.Dim[i].Normal.y <= 0.5f)
			{
				res.Dim[i].Normal.y = -1.0f;
			}
			if (res.Dim[i].Normal.x >= 0.01f && res.Dim[i].Normal.x <= 0.6f)
			{
				res.Dim[i].Normal.x = 0.0f;
			}
			if (res.Dim[i].Normal.x <= -0.01f && res.Dim[i].Normal.x >= -0.6f)
			{
				res.Dim[i].Normal.x = 0.0f;
			}
			if (res.Dim[i].Normal.z >= 0.01f && res.Dim[i].Normal.z <= 0.6f)
			{
				res.Dim[i].Normal.z = 0.0f;
			}
			if (res.Dim[i].Normal.z <= -0.01f && res.Dim[i].Normal.z >= -0.6f)
			{
				res.Dim[i].Normal.z = 0.0f;
			}
			//法線ベクトルと計算する
			VECTOR vans = VScale(res.Dim[i].Normal, len);

			vOut = VAdd(vOut, vans);

			m_isHitFlag = true;
		}
	}
	return vOut;
}

void  CField::MaterialHitCalc()
{
	if (m_isLever_flug)
	{
		switch (m_isGimicActive)
		{
		case true:
			m_isGimicActive = false;
			m_isLever_flug = false;
			break;
		case false:
			m_isGimicActive = true;
			m_isLever_flug = false; 
			break;
		}
	}
	CSoundManager::Play(CSoundManager::SOUNDID_SE_POWERUP2, CSoundManager::TYPE_SE);
}
//ギミックに対する攻撃ヒット後処理
void  CField::AttackHitCalc()
{
	if (m_isGimicActive2 == false)
	{
		m_isGimicActive2 = true;
		CSoundManager::Play(CSoundManager::SOUNDID_SE_SWITCH, CSoundManager::TYPE_SE);
	}
	
}

void  CField::GimicHitCalc()
{
	if (m_isWatchIsActive == false)
	{
		m_isWatchIsActive = true;
	}
}

void  CField::NotGimicHitCalc()
{
	if (m_isWatchIsActive == true)
	{
		m_isWatchIsActive = false;
	}
}


void  CField::Gimic2_String1_HitCalc()
{
	if (m_iString_hndl[0] != -1)
	{
		MV1DeleteModel(m_iString_hndl[0]);
		m_iString_hndl[0] = -1;
		m_isBridgefall_flag[0] = true;
		if (CEffekseerCtrl::IsActive(m_iEfhndl[3]))
		{
			CEffekseerCtrl::Stop(m_iEfhndl[2]);
		}
		CSoundManager::Play(CSoundManager::SOUNDID_SE_ATTACK_HIT, CSoundManager::TYPE_SE);
	}
}

void  CField::Gimic2_String2_HitCalc()
{
	if (m_iString_hndl[1] != -1)
	{
		MV1DeleteModel(m_iString_hndl[1]);
		m_iString_hndl[1] = -1;
		if (CEffekseerCtrl::IsActive(m_iEfhndl[3]))
		{
			CEffekseerCtrl::Stop(m_iEfhndl[3]);
		}
		m_isBridgefall_flag[1] = true;
		CSoundManager::Play(CSoundManager::SOUNDID_SE_ATTACK_HIT, CSoundManager::TYPE_SE);
	}
}

void  CField::P_Button_PushCalc()
{
	m_isP_Button_flag = true;
}

void  CField::P_Button_NotPushCalc()
{
	m_isP_Button_flag = false;
}

void CField::TutorialPointHitcalc(int index, int enemykillnum, bool shotmode, float cartHealth)
{
	bool skipflag = false;
	for (int flagindex = 0; flagindex < TUTORIAL_NUM; flagindex++)
	{
		if (index == flagindex && m_isPinUpdateflag[index] == false)
		{
			for (int Pinindex = 0; Pinindex < flagindex; Pinindex++)
			{
				if (m_isPinUpdateflag[Pinindex] == false)
				{
					skipflag = true;
					break;
				}
			}
			if (skipflag == false)
			{
				if (index != 5 && index != 6 && index != 7)
				{
					m_isPinUpdateflag[index] = true;
				}
				else if(index == 5 && enemykillnum>=3)
				{
					m_isPinUpdateflag[index] = true;
				}
				else if (index == 6 && shotmode == true)
				{
					m_isPinUpdateflag[index] = true;
				}
				else if (index == 7 && cartHealth >= 50000.0f)
				{
					m_isPinUpdateflag[index] = true;
					m_isGimicflag[2] = true;
				}
				if (index == 2)
				{
					m_isGimicflag[0] = true;
				}
				break;
			}

		}
	}
}

void  CField::Tutorial_HitCalc(int iID)
{
	if (m_isTutorial_watchActive[iID] == false)
	{
		m_isTutorial_watchActive[iID] = true;
	}
}

void  CField::Tutorial_NotHitCalc(int iID)
{
	if (m_isTutorial_watchActive[iID] == true)
	{
		m_isTutorial_watchActive[iID] = false;
	}
}

void CField::TargetHitCalc()
{
	m_isGimicflag[1] = true;
	MV1DeleteModel(m_iTutorialGimicHndl[2]);
	m_iTutorialGimicHndl[2] = -1;
}