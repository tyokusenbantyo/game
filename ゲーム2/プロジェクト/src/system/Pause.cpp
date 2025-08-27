#include "Pause.h"
#include "../system/Data.h"

//コンストラクタ
CPause::CPause()
{
	Init();
}
//デストラクタ
CPause::~CPause()
{
	Delete();
	Exit();
}

//初期化
void CPause::Init()
{
	//背景の初期化
	vGroundPos = { 10000.0f,10016.0f,10063.0f };
	vChestPos = { 10000.0f,10000.0f,10000.0f };
	vSkyPos = { 10000.0f,10016.0f,10063.0f };
	MV1SetPosition(iGroundHndl, { 91,7,-121 });
	pauseflag = false;
	pausecameraflag = false;
	pal = 0;
	Mousex, Mousey = { 0 };
	menupal = 0;
	textflag = false;
	EndPageChoose = -1;
	BefEndPageChoose = -1;
	endpalflag =false;
	BtTflag = false;
}

void CPause::Load()
{
	carsolGraph = LoadGraph("data/Graph/mousecarsol.png");
	secret1G[0] = LoadGraph("data/Graph/menusecret1_1.png");
	secret1G[1] = LoadGraph("data/Graph/menusecret1_2.png");
	secret2G[0] = LoadGraph("data/Graph/menusecret2_1.png");
	secret2G[1] = LoadGraph("data/Graph/menusecret2_2.png");
	optionG[0] = LoadGraph("data/Graph/menuoption1.png");
	optionG[1] = LoadGraph("data/Graph/menuoption2.png");
	BtTG[0] = LoadGraph("data/Graph/menuBtT1.png");
	BtTG[1] = LoadGraph("data/Graph/menuBtT2.png");

	iChestHndl = MV1LoadModel(CHEST_MODEL_PATH);
	iSkyHndl = MV1LoadModel(SKY_MODEL_PATH);
	iGroundHndl = MV1LoadModel(FIELD_MODEL_PATH);
	
	MV1SetRotationXYZ(iSkyHndl, { 0.0f,1.3f,0.0f });
	MV1SetRotationXYZ(iChestHndl, { 0.0f,3.14f,0.0f });
	MV1SetRotationXYZ(iGroundHndl, { 0.0f,3.14f,0.0f });
	MV1SetScale(iSkyHndl, VGet(0.010f, 0.01f, 0.01f));
	MV1SetScale(iGroundHndl, VGet(0.1f, 0.1f, 0.1f));
	MV1SetScale(iChestHndl, VGet(0.05f, 0.05f, 0.05f));
	// アニメーションの関連付け
	StartAnimation(iChestHndl, animID, 0.25f);
}

//データ関連の破棄
void CPause::Delete()
{
	if (carsolGraph != -1)
	{
		DeleteGraph(carsolGraph);
		carsolGraph = -1;
	}
	if (iChestHndl != -1)
	{
		MV1DeleteModel(iChestHndl);
		iChestHndl = -1;
	}
	if (iSkyHndl != -1)
	{
		MV1DeleteModel(iSkyHndl);
		iSkyHndl = -1;
	}
	if (iGroundHndl != -1)
	{
		MV1DeleteModel(iGroundHndl);
		iGroundHndl = -1;
	}
	for (int index = 0; index < 2; index++)
	{
		DeleteGraph(secret1G[index]);
		DeleteGraph(secret2G[index]);
		DeleteGraph(optionG[index]);
		DeleteGraph(BtTG[index]);
		secret1G[index] = -1;
		secret2G[index] = -1;
		optionG[index] = -1;
		BtTG[index] = -1;
	}
}
//終了処理
void CPause::Exit()
{
	memset(&vGroundPos,-1, sizeof(VECTOR));
	memset(&vChestPos, -1, sizeof(VECTOR));
	memset(&vSkyPos, -1, sizeof(VECTOR));
	pauseflag = false;
	pausecameraflag = false;
	pal = 0;
	Mousex, Mousey = { 0 };
	menupal = 0;
	textflag = false;
	EndPageChoose = -1;
	BefEndPageChoose = -1;
	endpalflag = false;
	endpal = 0;
	BtTflag = false;

	Delete();
}


void CPause::Step()
{
	CData& data = CData::get_instance();
	if (data.GetOptionflag() == false)
	{
		PauseExec();
	}
	else
	{
		OptionExec();
	}
}
void CPause::PauseExec()
{
	selectExec(182, 518, 460, 815, 0);
	selectExec(561, 308, 820, 568, 1);
	selectExec(944, 300, 1200, 550, 2);
	selectExec(1257, 513, 1507, 770, 3);
	if (pauseflag)
	{
		switch (EndPageChoose)
		{
		case 0:
			if (Input::Key::Push(KEY_INPUT_A) || Input::Key::Push(KEY_INPUT_LEFT) ||
				Input::Stick::LPush(STICK_LEFT) || Input::POV::Push(SWITCH_LEFT))
			{
				SetMousePoint(1382, 641);
			}
			if (Input::Key::Push(KEY_INPUT_D) || Input::Key::Push(KEY_INPUT_RIGHT) ||
				Input::Stick::LPush(STICK_RIGHT) || Input::POV::Push(SWITCH_RIGHT))
			{
				SetMousePoint(690, 438);
			}

			break;
		case 1:
			if (Input::Key::Push(KEY_INPUT_A) || Input::Key::Push(KEY_INPUT_LEFT) ||
				Input::Stick::LPush(STICK_LEFT) || Input::POV::Push(SWITCH_LEFT))
			{
				SetMousePoint(321, 666);
			}
			if (Input::Key::Push(KEY_INPUT_D) || Input::Key::Push(KEY_INPUT_RIGHT) ||
				Input::Stick::LPush(STICK_RIGHT) || Input::POV::Push(SWITCH_RIGHT))
			{
				SetMousePoint(1072, 425);
			}
			break;
		case 2:
			if (Input::Key::Push(KEY_INPUT_A) || Input::Key::Push(KEY_INPUT_LEFT) ||
				Input::Stick::LPush(STICK_LEFT) || Input::POV::Push(SWITCH_LEFT))
			{
				SetMousePoint(690, 438);
			}
			if (Input::Key::Push(KEY_INPUT_D) || Input::Key::Push(KEY_INPUT_RIGHT) ||
				Input::Stick::LPush(STICK_RIGHT) || Input::POV::Push(SWITCH_RIGHT))
			{
				SetMousePoint(1382, 641);
			}
			break;
		case 3:
			if (Input::Key::Push(KEY_INPUT_A) || Input::Key::Push(KEY_INPUT_LEFT) ||
				Input::Stick::LPush(STICK_LEFT) || Input::POV::Push(SWITCH_LEFT))
			{
				SetMousePoint(1072, 425);
			}
			if (Input::Key::Push(KEY_INPUT_D) || Input::Key::Push(KEY_INPUT_RIGHT) ||
				Input::Stick::LPush(STICK_RIGHT) || Input::POV::Push(SWITCH_RIGHT))
			{
				SetMousePoint(321, 666);
			}
			break;
		default:
			if (Input::Key::Push(KEY_INPUT_A) || Input::Key::Push(KEY_INPUT_LEFT) ||
				Input::Stick::LPush(STICK_LEFT) || Input::POV::Push(SWITCH_LEFT))
			{
				SetMousePoint(321, 666);
			}
			if (Input::Key::Push(KEY_INPUT_D) || Input::Key::Push(KEY_INPUT_RIGHT) ||
				Input::Stick::LPush(STICK_RIGHT) || Input::POV::Push(SWITCH_RIGHT))
			{
				SetMousePoint(321, 666);
			}
			break;
		}
	}
	if (choose[0] == false && choose[1] == false&& choose[2] == false&& choose[3] == false) 
	{
		EndPageChoose = -1;
	}
	BefEndPageChoose = EndPageChoose;
	if (pauseflag)
	{
		GetMousePoint(&Mousex, &Mousey);
		if (pal < 200)
		{

			pal += 30;
		}
		else if (pal >= 200)
		{
			animID = 0;
			pal = 200;

			pausecameraflag = true;
		}

		if (Input::Key::Push(KEY_INPUT_ESCAPE) || Input::Control::Push(BUTTON_START))
		{
			pauseflag = false;
			menupal = 0;
			textflag = false;
		}
	}
	else
	{
		if (pal > 0)
		{
			animID = -1;
			befanimId = -1;
			pal -= 30;
			pausecameraflag = false;
		}
		if (Input::Key::Push(KEY_INPUT_ESCAPE)|| Input::Control::Push(BUTTON_START))
		{
			pauseflag = true;
		}
	}
	if (endpalflag == true)
	{
		if (endpal < 255)
		{
			endpal += 30;
		}
		else if (endpal >= 255)
		{
			endpal = 255;
			BtTflag = true;
		}
	}
	if (textflag)
	{
		if (menupal < 255)
		{
			menupal += 30;
		}
		else if (menupal >= 255)
		{
			menupal = 255;
		}
	}
	Update();
}

void CPause::Update()
{

	// アニメーション設定
	if (pauseflag)
	{
		UpdateAnimation(iChestHndl);
	}
	MV1SetPosition(iGroundHndl, vGroundPos);
	MV1SetPosition(iChestHndl, vChestPos);
	MV1SetPosition(iSkyHndl, vSkyPos);
	if (befanimId != animID)
		switch (animID)
		{
		case 0:
			StartAnimation(iChestHndl, 0, 0.5f);
			break;
		case 1:
			StartAnimation(iChestHndl, 1, 0.5f);
			break;
		}
	befanimId = animID;
}

void CPause::OptionExec()
{
	CData& data = CData::get_instance();
	if (Input::Key::Push(KEY_INPUT_ESCAPE) || Input::Control::Push(BUTTON_START))
	{
		data.SetOptionflag(false);
	}
}
//描画処理
void CPause::Draw()
{
	if (pauseflag)
	{
		MV1DrawModel(iGroundHndl);
		MV1DrawModel(iChestHndl);
		MV1DrawModel(iSkyHndl);

		SetDrawBlendMode(DX_BLENDMODE_ALPHA, menupal);
		DrawGraph(0, 0, secret1G[cardcolor[0]], true);
		DrawGraph(0, 0, secret2G[cardcolor[1]], true);
		DrawGraph(0, 0, optionG[cardcolor[2]], true);
		DrawGraph(0, 0, BtTG[cardcolor[3]], true);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
		DrawGraph(Mousex, Mousey, carsolGraph, true);
	}
	if (endpalflag == true)
	{
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, endpal);
		DrawBox(0, 0, 1720, 980, GetColor(0, 0, 0), true);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}
}

void CPause::StartAnimation(int ModelHdl, int AnimeIndex, float AddTime) {
	if (AnimeId != -1) {
		// アニメーション中のAnimeIdをデタッチ
		MV1DetachAnim(ModelHdl, AnimeId);
		AnimeId = -1;
	}

	// 再生させたいアニメーションをアタッチ
	AnimeId = MV1AttachAnim(ModelHdl, AnimeIndex);

	// 再生時間を初期化
	Anim_CurrentTime = 0.0f;
	Anim_AddTime = AddTime;
	Anim_MaxTime = MV1GetAnimTotalTime(ModelHdl, AnimeIndex);

}

void CPause::UpdateAnimation(int ModelHdl) {
	Anim_CurrentTime += Anim_AddTime;
	// アニメーションの再生時間を超える場合は時間を初期化
	if (Anim_CurrentTime > Anim_MaxTime) {
		if (animID != 0)
		{
			Anim_CurrentTime = 0.0f;
			
		}
		else if(animID == 0)
		{
			textflag = true;
		}
	}
	if (Anim_CurrentTime == 5)
	{
		CSoundManager::Play(CSoundManager::SOUNDID_SE_FALL, CSoundManager::TYPE_SE);
	}
	if (Anim_CurrentTime == 10)
	{
		CSoundManager::Play(CSoundManager::SOUNDID_SE_OPEN, CSoundManager::TYPE_SE);
	}
	// アニメーション時間をセット
	MV1SetAttachAnimTime(ModelHdl, AnimeId, Anim_CurrentTime);
}


void CPause::selectExec(float minx, float miny, float maxx, float maxy, int Flugnum)
{
	CData& data = CData::get_instance();
		if (textflag)
		{
			if (Mousex > minx &&
				Mousex < maxx &&
				Mousey >miny &&
				Mousey < maxy)//カードにカーソルがあっている状態かどうか
			{
				choose[Flugnum] = true;
				cardcolor[Flugnum] = 1;
				EndPageChoose = Flugnum;
				if (EndPageChoose != BefEndPageChoose)
				{
					CSoundManager::Play(CSoundManager::SOUNDID_SE_CHOOSE, CSoundManager::TYPE_SE);
				}
				if (Input::Mouse::Push(MOUSE_INPUT_LEFT) || Input::Key::Push(KEY_INPUT_SPACE) || Input::Key::Push(KEY_INPUT_RETURN)|| Input::Control::Push(BUTTON_A))//カードを選んだ
				{
					switch (Flugnum)
					{
					case 0: 
						CSoundManager::Play(CSoundManager::SOUNDID_SE_MISS, CSoundManager::TYPE_SE);
						break;
					case 1:
						CSoundManager::Play(CSoundManager::SOUNDID_SE_MISS, CSoundManager::TYPE_SE);
						break;
					case 2:
						CSoundManager::Play(CSoundManager::SOUNDID_SE_CHOOSE, CSoundManager::TYPE_SE);
						data.SetOptionflag(true);
						break;
					case 3:
						CSoundManager::Play(CSoundManager::SOUNDID_SE_FIXED, CSoundManager::TYPE_SE);

						endpalflag = true;
						break;
					default:
						break;
					}


				}
			}
			else
			{
				choose[Flugnum] = false;
				cardcolor[Flugnum] = 0;
			}
		}

		
	
}