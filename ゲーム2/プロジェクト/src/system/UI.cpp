#include "UI.h"
#include <math.h>
#include "../Input/Input.h"
#include "Data.h"
#include "PlayData.h"
//コンストラクタ
CUI::CUI()
{
}
//デストラクタ
CUI::~CUI()
{
	Delete();
	Exit();
}

//初期化
void CUI::Init()
{
	CData& data = CData::get_instance();
	memset(&text, 0, sizeof(char[MaxTxt][256]));
	ItemPosX = 0;
	ItemPosY = 0;
	SwordPosX = 0;
	SwordPosY = 0;
	selectposY = 40;
	for (int index = 0; index < 4; index++)
	{
		stringcolor[0] = 0;
	}
	gameEndFlug = false;
	GameEndPal = 0;
	route_x = Maxroute_x;
	routecount = 0;
	countchange = false;
	for (int i = 0; i < GRAPH_NUM; i++)
	{
		m_UIhandle[i] = -1;
	}
	for (int i = 0; i < MISSION_NUM; i++)
	{
		m_MissionUIhandle[i] = -1;
	}
	textnum = 0;
	FileHandle = -1;
	mousewheelrot = 0;
	Textmode = false;
	Graphanim = 0;
	animflamecount = 0;
	animreturnflag = false;
	textpal = 0;
	textboxY = 50;
	ikeruyokunX = 1220;
	ikeruyokunY = 630;
	NamePosX = 50;
	NamePosY = 770;
	data.SetIrisOutflag(false);
	UIpal = 0;
	tutorialFlug = false;
	for (int i = 0; i < 3; i++)
	{
		pal[i] = 100;
	}
	for (int i = 0; i < Maxtextflag; i++)
	{
		textflag[i] = false;
	}
}

//データ関連のロード
void CUI::Load()
{

	//ファイルを読み込む
	font_path = "data/font/GN-KillGothic-U-KanaNA.ttf";
	if (AddFontResourceEx(font_path, FR_PRIVATE, NULL) > 0) {
	}
	else {
		// フォント読込エラー処理
		MessageBox(NULL, "フォント読込失敗", "", MB_OK);
	}
	ChangeFont("GN-キルゴUかなNA", DX_CHARSET_DEFAULT);

	FileHandle = FileRead_open("data/text/test.txt");
	FileRead_scanf(FileHandle, "%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,]",
		text[0], text[1], text[2], text[3], text[4], text[5], text[6], text[7], text[8], text[9], text[10], text[11], text[12], text[13], text[14], text[15], text[16], text[17], text[18], text[19], text[20], text[21], text[22], text[23], text[24], text[25], text[26], text[27], text[28], text[29], text[30], text[31], text[32], text[33], text[34], text[35] );

	FileRead_close(FileHandle);
	if (RemoveFontResourceEx(font_path, FR_PRIVATE, NULL)) {
	}
	else {
		MessageBox(NULL, "remove failure", "", MB_OK);
	}

	for (int index = 0; index < GRAPH_NUM; index++)
		m_UIhandle[index] = LoadGraph(UI_Graph[index]);

	for (int index = 0; index < MISSION_NUM; index++)
		m_MissionUIhandle[index] = LoadGraph(MISSION_UI_Graph[index]);
	
}

//データ関連の破棄
void CUI::Delete()
{
	memset(&text, 0, sizeof(char[MaxTxt][256]));
	for (int index = 0; index < GRAPH_NUM; index++)
	{
		DeleteGraph(m_UIhandle[index]);
		m_UIhandle[index] = -1;
	}
	for (int index = 0; index < MISSION_NUM; index++)
	{
		DeleteGraph(m_MissionUIhandle[index]);
		m_MissionUIhandle[index] = -1;
	}
}

//終了処理
void CUI::Exit()
{
	CartHealth = -1;
	SwordPosX = -1;
	SwordPosY = -1;
	ItemPosX  = -1, 
	ItemPosY = -1;
	mousewheelrot = -1;
	gameEndFlug = false;
	GameEndPal = -1;
	route_x = -1;
	routecount = -1;
	countchange = false;
	selectposY = -1;
	textnum = -1;
	UIpal = -1;
	FileHandle = -1;
	Textmode = false;
	Graphanim = -1;
	animflamecount = -1; 
	animreturnflag = false;
	textpal = -1;
	textboxY = -1;
	ikeruyokunX = -1;
	ikeruyokunY = -1;
	NamePosX = -1;
	NamePosY = -1;
	for (int i = 0; i < 3; i++)
	{
		pal[i] = -1;
	}
	Delete();
}

void CUI::Step(bool ShotMode,
	float cartHealth, 
	float Downgauge,
	float healrag,
	int materialmode
)
{
	CData& data = CData::get_instance();
	CartHealth = cartHealth;
	m_ShotMode = ShotMode;
	DownGauge = Downgauge;
	m_materialmode = materialmode;
	TextExec();
	mousewheelrot = GetMouseWheelRotVol();

	if (data.Getstagenumber() == 5&& tutorialFlug ==false)
	{
		routecount = 0;
		Textmode = true;
		tutorialFlug = true;
	}
	Update();
}

void CUI::TextExec()
{

}

void CUI::Update()
{
	
}

//描画処理
void CUI::Draw(bool FadeFlug,
	bool routeflag,
	bool Goalmovieflag
	)
{
	CData& data = CData::get_instance();
	CPlayData& playdata = CPlayData::get_instance();
	if (data.GetStartCameraFlag() == true)
	{
		if (data.Getstagenumber() != 1)
		{
			if (StartcameraEffectY[0] <= 100)
			{
				StartcameraEffectY[0] += 5;
			}
			if (StartcameraEffectY[1] >= 880)
			{
				StartcameraEffectY[1] -= 5;
			}
		}
	}
	else
	{
		if (UIpal <= 255.0)
		{
			UIpal+=5;
		}
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, UIpal);
		for (int index = 0; index < 4; index++)
		{
			if (playdata.Getmaterial_num(index) < 1.0f)
			{
				stringcolor[index] = 0;
			}
			else
			{
				stringcolor[index] = 255;
			}
		}
		if (data.Getstagenumber() != 1)
		{
			SetDrawBlendMode(DX_BLENDMODE_ALPHA, 130);
			DrawExtendGraph(0,0,500,190, m_UIhandle[GRAPH_HP_EMPTY], true);
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
			DrawRectGraph(80, 0, 140, 0, (int)(CartHealth / 119.0f), 303, m_UIhandle[GRAPH_HP_BAR], true, false);
			DrawRectGraph(80, 0, 140, 0, (int)(DownGauge / 23.86f), 303, m_UIhandle[GRAPH_HP_STUN], true, false);
			SetDrawBlendMode(DX_BLENDMODE_ALPHA, pal[2]);
			DrawGraph(0, selectposY, m_UIhandle[GRAPH_SELECT], TRUE);

			if (m_materialmode == 0)
				DrawGraph(0, selectposY, m_UIhandle[GRAPH_ITEM_CHOOSE_SLIME], TRUE);
			else
				DrawGraph(0, selectposY, m_UIhandle[GRAPH_ITEM_NOTCHOOSE_SLIME], TRUE);
			if (m_materialmode == 1)
				DrawGraph(0, selectposY, m_UIhandle[GRAPH_ITEM_SHOOSE_GOBLIN], TRUE);
			else
				DrawGraph(0, selectposY, m_UIhandle[GRAPH_ITEM_NOTCHOOSE_GOBLIN], TRUE);
			if (m_materialmode == 2)
				DrawGraph(0, selectposY, m_UIhandle[GRAPH_ITEM_SHOOSE_SKULL], TRUE);
			else
				DrawGraph(0, selectposY, m_UIhandle[GRAPH_ITEM_NOTCHOOSE_SKULL], TRUE);
			if (m_materialmode == 3)
				DrawGraph(0, selectposY, m_UIhandle[GRAPH_ITEM_SHOOSE_ROBO], TRUE);
			else
				DrawGraph(0, selectposY, m_UIhandle[GRAPH_ITEM_NOTCHOOSE_ROBO], TRUE);

			DrawFormatString(1355, 920 + selectposY, GetColor(255, stringcolor[0], stringcolor[0]), "%.0f", playdata.Getmaterial_num(0));
			DrawFormatString(1440, 920 + selectposY, GetColor(255, stringcolor[1], stringcolor[1]), "%.0f", playdata.Getmaterial_num(1));
			DrawFormatString(1525, 920 + selectposY, GetColor(255, stringcolor[2], stringcolor[2]), "%.0f", playdata.Getmaterial_num(2));
			DrawFormatString(1610, 920 + selectposY, GetColor(255, stringcolor[3], stringcolor[3]), "%.0f", playdata.Getmaterial_num(3));
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

			DrawGraph(0, 0, m_UIhandle[GRAPH_PLAYUI], TRUE);
			if (m_ShotMode == false)
			{
				DrawGraph(0, 0, m_UIhandle[GRAPH_PLAYUI_ATK], TRUE);
				DrawGraph(0, 0, m_UIhandle[GRAPH_PLAYUI_DEFENCE], TRUE);
				DrawGraph(0, 0, m_UIhandle[GRAPH_PLAYUI_MATERIAL], TRUE);
			}
			else
			{
				DrawGraph(0, 0, m_UIhandle[GRAPH_PLAYUI_THROW], TRUE);
				DrawGraph(0, 0, m_UIhandle[GRAPH_PLAYUI_ADS], TRUE);
				DrawGraph(0, 0, m_UIhandle[GRAPH_PLAYUI_WEAPON], TRUE);
			}
			if (CSoundManager::IsPlay(CSoundManager::SOUNDID_SE_MISS))
			{
				DrawGraph(0, 0, m_UIhandle[GRAPH_WARNING], true);
			}

			if (m_ShotMode == true)
			{
				if (ItemPosX < 0)
				{
					ItemPosX += 10;
				}
				if (selectposY > 0)
				{
					selectposY -= 10;
				}
				if (SwordPosX > -40)
				{
					SwordPosX -= 10;
				}
				if (pal[0] >= 100)
				{
					pal[0] -= 15;
				}
				if (pal[1] <= 255)
				{
					pal[1] += 15;
				}
				if (pal[2] <= 255)
				{
					pal[2] += 15;
				}


			}
			else
			{
				if (SwordPosX < 0)
				{
					SwordPosX += 10;
				}
				if (ItemPosX > -40)
				{
					ItemPosX -= 10;
				}
				if (selectposY < 40)
				{
					selectposY += 10;
				}
				if (pal[0] <= 255)
				{
					pal[0] += 15;
				}
				if (pal[1] >= 100)
				{
					pal[1] -= 15;
				}
				if (pal[1] >= 100)
				{
					pal[1] -= 15;
				}
				if (pal[2] >= 100)
				{
					pal[2] -= 15;
				}

			}
			SetDrawBlendMode(DX_BLENDMODE_ALPHA, pal[0]);
			DrawGraph(SwordPosX, 0, m_UIhandle[GRAPH_SWORD], TRUE);
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
			SetDrawBlendMode(DX_BLENDMODE_ALPHA, pal[1]);
			DrawGraph(ItemPosX, 0, m_UIhandle[GRAPH_ITEM], TRUE);
			SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
			DrawExtendGraph(0, 0, 500,190 , m_UIhandle[GRAPH_HP_BOX], true);


			if (StartcameraEffectY[0] >= 0)
			{
				StartcameraEffectY[0]-=5;
			}
			if (StartcameraEffectY[1] <= 980)
			{
				StartcameraEffectY[1]+=5;
			}

			if (routeflag == true)
			{
				
				if (route_x >= 0.0f)
				{
					route_x -= 10.0f;
				}
				countchange = true;
			}
			else
			{
				if (countchange)
				{
					switch (data.Getstagenumber())
					{
					case 0:
						if (routecount < 2)
						{
							routecount++;
						}
						break;
					case 2:
						if (routecount < 5)
						{
							routecount++;
						}
						break;
					default:
						break;
					}
					countchange = false;
				}
				if (route_x < Maxroute_x)
				{
					route_x += 10.0f;
				}
			}
			switch(data.Getstagenumber())
			{
			case 0:
					DrawGraph((int)route_x, 0, m_MissionUIhandle[routecount], true);
					break;
			case 2:
					DrawGraph((int)route_x, 0, m_MissionUIhandle[routecount+1], true);
					break;
			default:
						break;
			}
		
		}
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	}
	if (Goalmovieflag&& data.Getstagenumber() != 1)
	{
		DrawGraph(0, 0, m_UIhandle[GRAPH_GOAL], true);
	}
		if (data.GetIrisOutflag())
		{
			if (UI > 0)
			{
				DrawExtendGraph((int)(860 - UI * 1.75f), (int)(490 - UI), (int)(860 + UI * 1.75f), (int)(490 + UI), m_UIhandle[GRAPH_IRISOUT], TRUE);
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
				DrawBox(0, 0, 1720, 980, GetColor(0, 0, 0), true);
			}
		}
		else
		{
			if (UI < 234000)
			{
				DrawExtendGraph((int)(860 - UI * 1.75f), (int)(490 - UI), (int)(860 + UI * 1.75f), (int)(490 + UI), m_UIhandle[GRAPH_IRISOUT], TRUE);
				if (closetime > 80.0f)
				{
					closetime--;
				}
				else
				{
					UI += 2000;
				}

			}
		}
		if (UIpal >= 255.0)
		{
			if (data.Getstagenumber() == 5)
			{
				if (Textmode == true)
				{
					if (textpal < 255)
					{
						textpal += 25;
					}
					if (textboxY > 0)
					{
						textboxY -= 5;
					}
					if (NamePosY > 720)
					{
						NamePosY -= 5;
					}
					if (ikeruyokunY > 580)
					{
						ikeruyokunY -= 5;
					}
					if (text_y > 800)
					{
						text_y -= 5;
					}
				}
				else
				{
					if (textpal > 0)
					{
						textpal -= 25;
					}
					if (textboxY < 50)
					{
						textboxY += 5;
					}
					if (NamePosY < 770)
					{
						NamePosY += 5;
					}
					if (ikeruyokunY < 630)
					{
						ikeruyokunY += 5;
					}
					if (text_y < 850)
					{
						text_y += 5;
					}
				}
				if (textpal > 0)
				{
					SetDrawBlendMode(DX_BLENDMODE_ALPHA, textpal);
					DrawGraph(0, textboxY, m_UIhandle[GRAPH_TEXT_BOX], true);
					SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

					if (Graphanim == GRAPH_NAVI_1)
					{

						Randnum = GetRand(100);
						if (Randnum == 1)
						{
							Graphanim = GRAPH_NAVI_2;
						}
						else
						{
							Graphanim = GRAPH_NAVI_1;
						}
					}
					else
					{
						if (Graphanim == GRAPH_NAVI_2)
						{
							Graphanim = GRAPH_NAVI_3;
						}
						else
						{
							if (Graphanim == GRAPH_NAVI_4)
							{
								Graphanim = GRAPH_NAVI_1;
							}
							if (animflamecount == 5)
							{
								animflamecount = 0;
								Graphanim = GRAPH_NAVI_4;
							}
							else
							{
								animflamecount++;
							}
						}
					}

					SetDrawBlendMode(DX_BLENDMODE_ALPHA, textpal);
					DrawExtendGraph(ikeruyokunX, ikeruyokunY, ikeruyokunX + 400, ikeruyokunY + 400, m_UIhandle[Graphanim], true);
					SetFontSize(52);
					DrawFormatString(NamePosX, NamePosY, GetColor(255, 255, 255), "船長人形", text[textnum]);
					SetFontSize(36);
					DrawFormatString(text_x, text_y, GetColor(255, 255, 255), "%s", text[textnum]);
					SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
					SetFontSize(16);
					if (Input::Mouse::Push(MOUSE_INPUT_LEFT)||Input::Control::Push(BUTTON_A))
					{
						for (int index = 0; index < Maxtextflag; index++)
						{
							if (textnum == textEndTiming[index])
							{
								Textmode = false;
							}
						}
						
						if (textnum < MaxTxt-1&& Textmode)
						{
							textnum++;
							CSoundManager::Play(CSoundManager::SOUNDID_SE_VOICE, CSoundManager::TYPE_SE);
							CSoundManager::Play(CSoundManager::SOUNDID_SE_PAGE, CSoundManager::TYPE_SE);
						}
						
					}


				}
			}
		}
		DrawBox(0, 0, 1720, StartcameraEffectY[0], GetColor(0, 0, 0), true);
	DrawBox(0, StartcameraEffectY[1], 1720, 980, GetColor(0, 0, 0), true);
	if (FadeFlug == true)
	{
		GameEndPal += 2;
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, GameEndPal);
		DrawBox(0, 0, 1720, 980, GetColor(0, 0, 0), true);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
		if (GameEndPal > 255)
		{
			gameEndFlug = true;
		}
	}
}

void CUI::TextFlugCalc(int index, int enemykillnum, float cartHealth)
{
	bool skipflag = false;
	for (int textindex = 0; Maxtextflag > textindex;textindex++)
	{
		if (index == textindex && textflag[index] == false)
		{
			for (int flagindex = 0; flagindex < textindex; flagindex++)
			{
				if (textflag[flagindex] == false)
				{
					skipflag = true;
					break;
				}
			}
			if (skipflag == false)
			{
				if (index != 5&& index != 6 && index != 7)
				{
					textflag[index] = true;
					Textmode = true;
					textnum = textEndTiming[textindex] + 1;
				}
				else if (index == 5&&enemykillnum >= 3)
				{
					textflag[index] = true;
					Textmode = true;
					textnum = textEndTiming[textindex] + 1;
				}
				else if (index == 6 && m_ShotMode == true)
				{
					textflag[index] = true;
					Textmode = true;
					textnum = textEndTiming[textindex] + 1;
				}
				else if (index == 7 && cartHealth >= 50000.0f)
				{
					textflag[index] = true;
					Textmode = true;
					textnum = textEndTiming[textindex] + 1;
				}
				break;
			}
		}
	}
}