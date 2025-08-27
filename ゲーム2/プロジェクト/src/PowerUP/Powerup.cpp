#include "Powerup.h"
#include <math.h>
#include "../system/Data.h"

//定義関連
static const char SUPPROT_MODEL_PATH[] =
{ "model/support/ikeruyokun.mv1" };
static const char TITLE_SUPPORT_MODEL_PATH[] = { "model/support/Title_ikeruyokun.mv1" };
static const float ROTATE_SPEED = 0.1f;
static const float MOVE_SPEED = 1.0f;


void CPowerUp::HealthExec()
{
	CData& data = CData::get_instance();
	switch (data.GetPlayerLevel(CARD_HEALTH))
	{
	case 0:
		PowerUpcost[0] = 1000;
		break;
	case 1:
		PowerUpcost[0] = 2000;
		break;
	case 2:
		PowerUpcost[0] = 3000;
		break;
	case 3:
		PowerUpcost[0] = 4000;
		break;
	}
}

void CPowerUp::PowerExec()
{
	CData& data = CData::get_instance();
	switch (data.GetPlayerLevel(CARD_POWER))
	{
	case 0:
		PowerUpcost[1] = 1000;
		break;
	case 1:
		PowerUpcost[1] = 2000;
		break;
	case 2:
		PowerUpcost[1] = 3000;
		break;
	case 3:
		PowerUpcost[1] = 4000;
		break;
	}
}

void  CPowerUp::SpeedExec()
{
	CData& data = CData::get_instance();
	switch (data.GetPlayerLevel(CARD_SPEED))
	{
	case 0:
		PowerUpcost[2] = 1000;
		break;
	case 1:
		PowerUpcost[2] = 2000;
		break;
	case 2:
		PowerUpcost[2] = 3000;
		break;
	case 3:
		PowerUpcost[2] = 4000;
		break;
	}
}

void CPowerUp::MaterialExec()
{
	CData& data = CData::get_instance();
	switch (data.GetPlayerLevel(CARD_MATERIAL))
	{
	case 0:
		PowerUpcost[3] = 1000;
		break;
	case 1:
		PowerUpcost[3] = 2000;
		//確率素材取得料up
		break;
	case 2:
		PowerUpcost[3] = 3000;
		//素材の吸収
		//確率素材取得料確率up
		break;
	case 3:
		PowerUpcost[3] = 4000;
		//投擲素材の再回収
		//確率素材取得料確率up
		break;
	}
}

void CPowerUp::MoneyExec()
{
	CData& data = CData::get_instance();
	if (MoneyUseflag == true)
	{
		data.SetMoney(data.GetMoney() - PowerUpcost[choosedcard]);

		MoneyUseflag = false;
	}
}

void CPowerUp::NormalExec(int stagenumber)
{
	CData& data = CData::get_instance();
	if (stagenumber == 1)
	{
		if (chooseflag == false)
		{
			choosedcard = -1;
		}
		if (Input::Key::Push(KEY_INPUT_RETURN)|| Input::Control::Push(BUTTON_B))
		{
			CSoundManager::Play(CSoundManager::SOUNDID_SE_FIXED, CSoundManager::TYPE_SE);
			PupTimeStartflag = false;
			chooseflag = false;
			textflag = false;
		}
		if (PupTimeStartflag == false)
		{
			for (int cardindex = 0; cardindex < 4; cardindex++)
			{
				addnum[cardindex] = GetRand(4) + 1;
				card_posY[cardindex] = -367.5f * (float)addnum[cardindex];
				for (int card = 0; card < 4; card++)
				{
					if (card != cardindex)
						if (card_posY[card] == card_posY[cardindex])
						{
							cardindex--;
						}
				}
			}
		}
		if (data.GetStageClearFlag() == true)//クリアしたらパワーアップUIを表示
		{
			PupTimeStartflag = true;
			drawflag = true;
		}
		if (PupTimeStartflag == true && chooseflag == false)//パワーアップを選んでいない状態
		{
			GetMousePoint(&Mousex, &Mousey);
			for (int i = 0; i < 4; i++)
			{
				UI_radius[i] = UI_CenterAngle[i] * DX_PI_F / 180.0f;

				addX[i] = (float)cos(UI_radius[i]) * UI_Length;
				addY[i] = (float)sin(UI_radius[i]) * UI_Length;
			}
			for (int cardindex = 0; cardindex < 4; cardindex++)
			{
				card_posX[cardindex] = Card_Centerx[cardindex];
				if (drawflag == true)
				{
					if (card_posY[cardindex] <= Card_Centery - 2)
					{
						card_posY[cardindex] += (Card_Centery - card_posY[cardindex]) / 7;
					}
					else
					{
						drawflag = false;
					}
				}
				else
				{
					card_posY[cardindex] = Card_Centery + addY[cardindex];
				}
				PlusAngle = -1.0;
				UI_CenterAngle[cardindex] -= PlusAngle;	//角度更新

			}
		}
		if (drawflag == false)
		{
			for (int cardindex = 0; cardindex < 4; cardindex++)
			{

				if (Mousex > card_posX[cardindex] - Graphchoose[cardindex] &&
					Mousex < (card_posX[cardindex] + GraphSize[0]) - 1 + Graphchoose[cardindex] &&
					Mousey > card_posY[cardindex] - Graphchoose[cardindex] &&
					Mousey < (card_posY[cardindex] + GraphSize[1]) - 1 + Graphchoose[cardindex])
				{
					if (Graphchoose[cardindex] < 50)
					{
						Graphchoose[cardindex] += 10;
					}
					lastchoosecard = cardindex;
					textflag = true;
					if (Input::Mouse::Push(MOUSE_INPUT_LEFT)||Input::Control::Push(BUTTON_A))//カードを選んだ
					{
						if (chooseflag == false)//まだカードを選んでいなければ実行
						{
							choosedcard = cardindex;
							
							if (PowerUpcost[choosedcard] <= data.GetMoney())
							{
								chooseflag = true;
								MoneyUseflag = true;
								textflag = false;
							}
							else
							{
								choosedcard = -1;
								CSoundManager::Play(CSoundManager::SOUNDID_SE_MISS, CSoundManager::TYPE_SE);

							}

						}
					}
				}
				else
				{
					if (Graphchoose[cardindex] > 0)
					{
						Graphchoose[cardindex] -= 10;
					}
					
				}

			}
		}
		if (chooseflag == true)
		{
			if (card_posX[choosedcard] >= movemidx[0] - 1 &&
				card_posX[choosedcard] <= movemidx[0] + 1 &&
				card_posY[choosedcard] >= movemidy[0] - 1 &&
				card_posY[choosedcard] <= movemidy[0] + 1)
			{

				if (data.GetPlayerLevel(choosedcard) < 3)
					data.SetPlayerLevel(data.GetPlayerLevel(choosedcard) + 1, choosedcard);

				CSoundManager::Play(CSoundManager::SOUNDID_SE_POWERUP1, CSoundManager::TYPE_SE);
				CSoundManager::Play(CSoundManager::SOUNDID_SE_POWERUP2, CSoundManager::TYPE_SE);
				CSoundManager::Play(CSoundManager::SOUNDID_SE_POWERUP3, CSoundManager::TYPE_SE);
				PupTimeStartflag = false;
				chooseflag = false;
				drawflag = true;
			}
			else//選んだカードを中心まで寄せる
			{
				if (card_posX[choosedcard] != movemidx[0])
				{
					card_posX[choosedcard] += (movemidx[0] - card_posX[choosedcard]) / 5;
				}
				if (card_posY[choosedcard] != movemidy[0])
				{
					card_posY[choosedcard] += (movemidy[0] - card_posY[choosedcard]) / 5;
				}
			}
		}
	}
}

void CPowerUp::DollExec(int stagenumber)
{
	CData& data = CData::get_instance();
	if (CData::Instance()->Getstagenumber() == 1)
	{
	subvec = VSub(m_vplayerPos, m_vPos);

	Angle = (float)atan2(subvec.x, subvec.z);
	
		if (changeanimcount < 600.0f)
		{
			changeanimcount++;
		}
		else
		{
			changeanimcount = 0.0f;
			animID = 1;
		}
		if (data.GetStageClearFlag() ==false)
		{
			animID = 2;
		}
	}
	
	if (befanimId != animID)
		switch (animID)
	{
	case 0:
		StartAnimation(m_iHndl, 0, 0.4f);
		break;
	case 1:
		StartAnimation(m_iHndl, 1, 0.4f);
		break;
	case 2:
		StartAnimation(m_iHndl, 2, 0.4f);
		break;
	case 3:
		StartAnimation(m_iHndl, 3, 0.4f);
		break;
	}
	befanimId = animID;
}

//コンストラクタ
CPowerUp::CPowerUp()
{

}
//デストラクタ
CPowerUp::~CPowerUp()
{
	Delete();
	Exit();
}

//初期化
void CPowerUp::Init()
{
	//ひとまず安全そうな値を入れておく
	Init(VGet(0.0f, 0.0f, 0.0f), VGet(0.0f, 0.0f, 0.0f));
}

//初期化
void CPowerUp::Init(VECTOR vPos, VECTOR vRot)
{
	m_vPos = {40.0f,18.0f,28.0f};
	m_vRot = { 0.0f,13.4f,0.0f };
	vSupportPos = { 15.0f,18.0f,20.0f };
	m_isActive = true;
	m_iHndl = -1;
	animID = 0;
	changeanimcount = 0;
	lastchoosecard = -1;
	choosedcard  = 0;
	textflag = false;
	prevMoney = 0;
	textnum = 0;
	textMoney = 0;
	MoneyNum = 0;
	Loadingcount = 0;
	Now_Graph_num = 0;
	MoneyUseflag = false;
	for (int index = 0; index < 4; index++)
	{
		pal[index] = 255;
	}
}

//データ関連のロード
void CPowerUp::Load()
{
	if (m_iHndl == -1)
	{
		m_iHndl = MV1LoadModel(SUPPROT_MODEL_PATH);
	}

	for (int cardindex = 0; cardindex < CARD_NUM; cardindex++)
	{
		for (int levelindex = 0; levelindex < CARD_LEVEL_NUM; levelindex++)
		{
			m_Levelhandle[cardindex][levelindex] = LoadGraph(PowerUpCard_Graph[cardindex][levelindex]);
		}
	}

	for (int cardindex = 0; cardindex < CARD_NUM; cardindex++)
	{
		for (int levelindex = 0; levelindex < CARD_LEVEL_NUM-1; levelindex++)
		{
			m_Leveltexthandle[cardindex][levelindex] = LoadGraph(PowerUptext_Graph[cardindex][levelindex]);
		}
	}

	for (int UI_index = 0; UI_index < UI_NUM; UI_index++)
	{
		m_PowerUpUIhandle[UI_index] = LoadGraph(PowerUpUI_Graph[UI_index]);
	}

	LoadDivGraph(NumberText_graph,10,10,1,64,64, MoneyNumberHndl);

	// アニメーションの関連付け
	StartAnimation(m_iHndl, animID, 0.4f);
}

void CPowerUp::StartAnimation(int ModelHdl, int AnimeIndex, float AddTime) {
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

void CPowerUp::UpdateAnimation(int ModelHdl) {
	Anim_CurrentTime += Anim_AddTime;
	// アニメーションの再生時間を超える場合は時間を初期化
	if (Anim_CurrentTime > Anim_MaxTime) {
		
			Anim_CurrentTime = 0.0f;
			if (animID == 1|| animID == 3)
			{
				animID = 0;
			}
	}

	// アニメーション時間をセット
	MV1SetAttachAnimTime(ModelHdl, AnimeId, Anim_CurrentTime);
}
//データ関連の破棄
void CPowerUp::Delete()
{
	MV1DeleteModel(iSupportHndl);
	iSupportHndl = -1;

	for (int cardindex = 0; cardindex < CARD_NUM; cardindex++)
	{
		for (int levelindex = 0; levelindex < CARD_LEVEL_NUM; levelindex++)
		{
			DeleteGraph(m_Levelhandle[cardindex][levelindex]);
			m_Levelhandle[cardindex][levelindex] = -1;
		}
	}

	for (int cardindex = 0; cardindex < CARD_NUM; cardindex++)
	{
		for (int levelindex = 0; levelindex < CARD_LEVEL_NUM-1; levelindex++)
		{
			DeleteGraph(m_Leveltexthandle[cardindex][levelindex]);
			m_Leveltexthandle[cardindex][levelindex] = -1;
		}
	}
	for (int UI_index = 0; UI_index < UI_NUM - 1; UI_index++)
	{
		DeleteGraph(m_PowerUpUIhandle[UI_index]);
		m_PowerUpUIhandle[UI_index] = -1;
	}
}
//終了処理
void CPowerUp::Exit()
{
	m_vPos = { 40.0f,18.0f,28.0f };
	m_vRot = { 0.0f,13.4f,0.0f };
	m_isActive = true;
	m_iHndl = -1;
	animID = 0;
	changeanimcount = 0;
	lastchoosecard = -1;
	choosedcard = 0;
	MoneyUseflag = false;
	textflag = false;
	for (int index = 0; index < 4; index++)
	{
		pal[index] = 255;
	}
	
	prevMoney = 0;
	textnum = 0;
	textMoney = 0;
	MoneyNum = 0;
	Loadingcount = 0;
	Now_Graph_num = 0;

	Delete();
}

void CPowerUp::Step(VECTOR playerpos)
{
	CData& data = CData::get_instance();
	for (int index = 0; index < 4; index++)
	{
		if (PowerUpcost[index] > data.GetMoney())
		{
			pal[index] = 100;
		}
		else
		{
			pal[index] = 255;
		}
	}
	m_vplayerPos = playerpos;
	HealthExec();
	PowerExec();
	MaterialExec();
	SpeedExec();
	NormalExec(data.Getstagenumber());
	DollExec(data.Getstagenumber());
	Update();

}

void CPowerUp::Update()
{
	CData& data = CData::get_instance();
	MV1SetPosition(m_iHndl, m_vPos);
	if (data.GetStageClearFlag() == true)
	{
		MV1SetRotationXYZ(m_iHndl, m_vRot);
	}
	else
	{
		MV1SetRotationXYZ(m_iHndl, VGet(0.0f, Angle + DX_PI_F, 0.0f));
	}
	MV1SetScale(m_iHndl, VGet(0.025f, 0.025f, 0.025f));
	// アニメーション設定
	UpdateAnimation(m_iHndl);
	
	if (CheckHandleASyncLoad(iSupportHndl) == FALSE)
	{
		MV1SetPosition(iSupportHndl, vSupportPos);
		MV1SetScale(iSupportHndl, VGet(0.025f, 0.025f, 0.025f));

	}
}

//描画処理
void CPowerUp::Draw()
{
	CData& data = CData::get_instance();
	if (data.Getstagenumber() == 1)
	{
		for (int index = 0; index < CARD_NUM; index++)
		{
			if (lastchoosecard == index)
			{
				if (Input::Key::Push(KEY_INPUT_A) || Input::Key::Push(KEY_INPUT_LEFT) ||
					Input::Stick::LPush(STICK_LEFT) || Input::POV::Push(SWITCH_LEFT))
				{
					if (index - 1 < 0)
					{
						SetMousePoint(Carsol_Pos[CARD_NUM-1].x, Carsol_Pos[CARD_NUM - 1].y);
					}
					else
					{
						SetMousePoint(Carsol_Pos[index - 1].x, Carsol_Pos[index - 1].y);
					}
				}
				if (Input::Key::Push(KEY_INPUT_D) || Input::Key::Push(KEY_INPUT_RIGHT) ||
					Input::Stick::LPush(STICK_RIGHT) || Input::POV::Push(SWITCH_RIGHT))
				{
					if (index + 1 <= CARD_NUM)
					{
						SetMousePoint(Carsol_Pos[0].x, Carsol_Pos[0].y);
					}
					else
					{
						SetMousePoint(Carsol_Pos[index + 1].x, Carsol_Pos[index + 1].y);
					}
				}
				break;
			}
			if (index == -1)//カードを選択していない
			{
				if (Input::Key::Push(KEY_INPUT_MOVE) ||
					Input::Stick::LPush(STICK_MOVE) ||
					Input::POV::Push(SWITCH_LEFT) ||
					Input::POV::Push(SWITCH_RIGHT)//かつ、その状態で左右の入力をした場合、
					)
				{
					SetMousePoint(230, 200);//カード1にカーソルが合うようにする
				}
			}
		}

		MV1DrawModel(m_iHndl);
		DrawGraph(0, 0, m_PowerUpUIhandle[UI_CELECT_TEXT_GRAPH], true);

		if (PupTimeStartflag == true)
		{
			data.SetIrisOutflag(false);
			if (choosedcard != -1)
			{
				DrawExtendGraph((int)card_posX[choosedcard], (int)card_posY[choosedcard], (int)(card_posX[choosedcard] + GraphSize[0]) - 1, (int)(card_posY[choosedcard] + GraphSize[1]) - 1, m_Levelhandle[choosedcard][data.GetPlayerLevel(choosedcard)], TRUE);
			}
			else
			{
				for (int cardindex = 0; cardindex < CARD_NUM; cardindex++)
				{
					SetDrawBlendMode(DX_BLENDMODE_ALPHA, pal[cardindex]);
					DrawExtendGraph((int)(card_posX[cardindex] - Graphchoose[cardindex]), (int)(card_posY[cardindex] - Graphchoose[cardindex]), (int)(card_posX[cardindex] + GraphSize[0]) - 1 + Graphchoose[cardindex], (int)(card_posY[cardindex] + GraphSize[1]) - 1 + Graphchoose[cardindex], m_Levelhandle[cardindex][data.GetPlayerLevel(cardindex)], TRUE);
					SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
				}
			}
			if (textflag)
			{
				int Money = 0;
				DrawGraph(0, 0, m_PowerUpUIhandle[UI_TEXT_BAR], true);
				Money = (int)data.GetMoney();
				MoneyNum = 0;
				while (Money >= 0)
				{
					prevMoney = Money;
					Money = Money / 10;
					MoneyNum++;
					if (0 == prevMoney == Money)
					{
						break;
					}
				}
				Money = (int)data.GetMoney();
				for (int textindex = 0; MoneyNum > textindex; textindex++)
				{	
					textnum = 10;
					textMoney = Money % textnum;
					Money = Money / textnum;
					DrawGraph((80+ MoneyNum *32)- textindex *32, 600, MoneyNumberHndl[textMoney], true);
				}
				DrawGraph(0, 600, m_PowerUpUIhandle[UI_MONEYGRAPH], true);

				if (data.GetPlayerLevel(lastchoosecard) < 3)
				{
					DrawGraph(0, 0, m_Leveltexthandle[lastchoosecard][data.GetPlayerLevel(lastchoosecard)], true);
				}
			}
			if (m_isActive == true)
			{
				DrawGraph(Mousex, Mousey, m_PowerUpUIhandle[UI_CARSOL], true);
			}
			UI = 234000;
			closetime = 0;
		}
		else
		{
			SetMousePoint(0, 0);
			if (UI >0)
			{
				data.SetIrisOutflag(true);
				DrawExtendGraph((int)(860 - UI * 1.75f), (int)(490 - UI), (int)(860 + UI * 1.75f), (int)(490 + UI), m_PowerUpUIhandle[UI_IRISOUT], TRUE);
				if (closetime < 80.0f)
				{
					closetime++;
				}
				else
				{
					UI -= 2000;
				}
	
			}
			else
			{
				DrawBox(0,0,1720,980,GetColor(0,0,0),true);
				if (CheckHandleASyncLoad(iSupportHndl) == FALSE)
				{
					Loadingcount++;
					if (Loadingcount >= 30)
					{
						if (Now_Graph_num >= 3)
						{
							Now_Graph_num=0;
						}
						else
						{
							Now_Graph_num++;
						}
						Loadingcount = 0;
					}
				}
			}
		}
	
	}
}

