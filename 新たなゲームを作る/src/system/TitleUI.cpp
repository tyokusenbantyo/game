#include "TitleUI.h"
#include <math.h>
#include "../system/Data.h"
static const float ROTATE_SPEED = 0.1f;
static const float MOVE_SPEED = 1.0f;


void Title_UI::NormalExec(int Titlepage,bool cameramoveFixflag,bool endpageflag)
{
	CData& data = CData::get_instance();
	if (Titlepage == 0 && cameramoveFixflag == true)
	{
		
		if (PaB_x <= 0 - 2)
		{
			PaB_x += (0 - PaB_x) / 7;
		}
		if (Isendpageflag)
		{
			GetMousePoint(&Mousex, &Mousey);
				if (Mousex > 605 &&
					Mousex < 880 &&
					Mousey >610 &&
					Mousey < 750)//カードにカーソルがあっている状態かどうか
				{
					choose[0] = true;
					EndPageChoose = 0;
					if (EndPageChoose != BefEndPageChoose)
					{
						CSoundManager::Play(CSoundManager::SOUNDID_SE_CHOOSE, CSoundManager::TYPE_SE);
					}
					if (Input::Mouse::Push(MOUSE_INPUT_LEFT) ||
						Input::Key::Push(KEY_INPUT_SPACE) || 
						Input::Key::Push(KEY_INPUT_RETURN)||
						Input::Control::Push(BUTTON_A))//カードを選んだ
					{
						data.SetEndflag(true);
					}
					cardcolor[0] = 1;
				}
				else
				{
					choose[0] = false;
					cardcolor[0] = 0;
				}
				if (Mousex > 925 &&
					Mousex < 1200 &&
					Mousey >610 &&
					Mousey < 750)//カードにカーソルがあっている状態かどうか
				{
					choose[1] = true;
					EndPageChoose = 1;
					if (EndPageChoose != BefEndPageChoose)
					{
						CSoundManager::Play(CSoundManager::SOUNDID_SE_CHOOSE, CSoundManager::TYPE_SE);
					}
					cardcolor[1] = 1;
					if (Input::Mouse::Push(MOUSE_INPUT_LEFT) ||
						Input::Key::Push(KEY_INPUT_SPACE) ||
						Input::Key::Push(KEY_INPUT_RETURN)||
						Input::Control::Push(BUTTON_A))//カードを選んだ
					{
						CSoundManager::Play(CSoundManager::SOUNDID_SE_TITLECLICK, CSoundManager::TYPE_SE);
						Isendpageflag = false;
					}
				}
				else
				{
					choose[1] = false;
					cardcolor[1] = 0;
				}
				if(choose[0]==false&& choose[1]==false){
					EndPageChoose = -1;
				}
				if (Input::Key::Push(KEY_INPUT_A) || Input::Key::Push(KEY_INPUT_LEFT) ||
					Input::Stick::LPush(STICK_LEFT) || Input::POV::Push(SWITCH_LEFT))
				{
					SetMousePoint(742, 680);

				}
				if (Input::Key::Push(KEY_INPUT_D) || Input::Key::Push(KEY_INPUT_RIGHT) ||
					Input::Stick::LPush(STICK_RIGHT) || Input::POV::Push(SWITCH_RIGHT))
				{
					SetMousePoint(1062, 680);
				}
		}
		Backflag = false;
		BefEndPageChoose = EndPageChoose;
	}
	else if(Titlepage == 1)
	{
		if (-990 <= PaB_x)
		{
			PaB_x += (-990 - PaB_x) / 7;
		}
		CarsolCard = -1;
	}
	if (Titlepage == 1&& cameramoveFixflag==true)
	{
		if (data.GetOptionflag() == false)
		{
			if (celect_txt_x >= 0 - 2)
			{
				celect_txt_x += (0 - celect_txt_x) / 7;
			}
			if (celect_mode_x <= 0 - 2)
			{
				celect_mode_x += (0 - celect_mode_x) / 7;
			}
			if (chooseflag == false)
			{
				choosedcard = -1;
			}
			if (PupTimeStartflag == false)
			{
				for (int cardindex = 0; cardindex < 4; cardindex++)//選択肢が出てくる順番がランダムになる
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

			PupTimeStartflag = true;
			drawflag = true;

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
					if (cardindex == 0 || cardindex == 3)
					{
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
					}
					else
					{
						if (drawflag == true)
						{
							if (card_posY[cardindex] <= Card_Centery2 - 2)
							{
								card_posY[cardindex] += (Card_Centery2 - card_posY[cardindex]) / 7;
							}
							else
							{
								drawflag = false;
							}
						}
						else
						{
							card_posY[cardindex] = Card_Centery2 + addY[cardindex];
						}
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
						Mousey < (card_posY[cardindex] + GraphSize[1]) - 1 + Graphchoose[cardindex])//カードにカーソルがあっている状態かどうか
					{
						CarsolCard = cardindex;
						if (Graphchoose[cardindex] < 50)//あっていると拡大
						{
							Graphchoose[cardindex] += 10;
							if (befchoosecard != cardindex)
							{
								CSoundManager::Play(CSoundManager::SOUNDID_SE_CHOOSE, CSoundManager::TYPE_SE);

								befchoosecard = cardindex;
							}
						}
						if (Input::Mouse::Push(MOUSE_INPUT_LEFT) ||
							Input::Key::Push(KEY_INPUT_SPACE) ||
							Input::Key::Push(KEY_INPUT_RETURN) ||
							Input::Control::Push(BUTTON_A)
							)//カードを選んだ
						{
							if (chooseflag == false)
							{
								choosedcard = cardindex;
								chooseflag = true;
							}
							if (CSoundManager::IsPlay(CSoundManager::SOUNDID_SE_FIXED) == false)
							{
								CSoundManager::Stop(CSoundManager::SOUNDID_SE_FIXED);
							}
							CSoundManager::Play(CSoundManager::SOUNDID_SE_FIXED, CSoundManager::TYPE_SE);

						}
					}
					else
					{
						if (Graphchoose[cardindex] > 0)//合っていなければ通常サイズになるまで小さく
						{
							Graphchoose[cardindex] -= 10;
						}
						if (CSoundManager::IsPlay(CSoundManager::SOUNDID_SE_CHOOSE) == false)
						{
							befchoosecard = -1;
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
					switch (choosedcard)
					{
					case 0:
						if (NewGameFlug == false)
							NewGameFlug = true;

						break;
					case 1:
						if (data.GetTutorialflag() == false)
							data.SetTutorialflag(true);
						if (NewGameFlug == false)
							NewGameFlug = true;
						break;
					case 2:
						if (data.GetOptionflag() == false)
							PupTimeStartflag = false;
						chooseflag = false;
						drawflag = true;
							data.SetOptionflag(true);
						break;
					case 3:
						Backflag = true;
						PupTimeStartflag = false;
						chooseflag = false;
						drawflag = true;
						break;
					}

				}
				else//選んだカードを中心迄寄せる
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
			if (Input::Key::Push(KEY_INPUT_A) || Input::Key::Push(KEY_INPUT_D) || Input::Key::Push(KEY_INPUT_LEFT) || Input::Key::Push(KEY_INPUT_RIGHT) ||
				Input::Stick::LPush(STICK_LEFT) || Input::Stick::LPush(STICK_RIGHT) || Input::POV::Push(SWITCH_LEFT) || Input::POV::Push(SWITCH_RIGHT))
			{
				Keyboadmode = true;
				switch (CarsolCard)
				{
				case 0:
					if (Input::Key::Push(KEY_INPUT_A) || Input::Key::Push(KEY_INPUT_LEFT) ||
						Input::Stick::LPush(STICK_LEFT) || Input::POV::Push(SWITCH_LEFT))
					{
						SetMousePoint(1480, 645);
					}
					if (Input::Key::Push(KEY_INPUT_D) || Input::Key::Push(KEY_INPUT_RIGHT) ||
						Input::Stick::LPush(STICK_RIGHT) || Input::POV::Push(SWITCH_RIGHT))
					{
						SetMousePoint(645, 645);
					}
					GetMousePoint(&Mousex, &Mousey);
					befmousePosx = Mousex;
					befmousePosy = Mousey;
					break;
				case 1:
					if (Input::Key::Push(KEY_INPUT_A) || Input::Key::Push(KEY_INPUT_LEFT) ||
						Input::Stick::LPush(STICK_LEFT) || Input::POV::Push(SWITCH_LEFT))
					{
						SetMousePoint(230, 645);
					}
					if (Input::Key::Push(KEY_INPUT_D) || Input::Key::Push(KEY_INPUT_RIGHT) ||
						Input::Stick::LPush(STICK_RIGHT) || Input::POV::Push(SWITCH_RIGHT))
					{
						SetMousePoint(1065, 645);
					}
					GetMousePoint(&Mousex, &Mousey);
					befmousePosx = Mousex;
					befmousePosy = Mousey;
					break;
				case 2:
					if (Input::Key::Push(KEY_INPUT_A) || Input::Key::Push(KEY_INPUT_LEFT) ||
						Input::Stick::LPush(STICK_LEFT) || Input::POV::Push(SWITCH_LEFT))
					{
						SetMousePoint(645, 645);
					}
					if (Input::Key::Push(KEY_INPUT_D) || Input::Key::Push(KEY_INPUT_RIGHT) ||
						Input::Stick::LPush(STICK_RIGHT) || Input::POV::Push(SWITCH_RIGHT))
					{
						SetMousePoint(1480, 645);
					}
					GetMousePoint(&Mousex, &Mousey);
					befmousePosx = Mousex;
					befmousePosy = Mousey;
					break;
				case 3:
					if (Input::Key::Push(KEY_INPUT_A) || Input::Key::Push(KEY_INPUT_LEFT) ||
						Input::Stick::LPush(STICK_LEFT) || Input::POV::Push(SWITCH_LEFT))
					{
						SetMousePoint(1065, 645);
					}
					if (Input::Key::Push(KEY_INPUT_D) || Input::Key::Push(KEY_INPUT_RIGHT) ||
						Input::Stick::LPush(STICK_RIGHT) || Input::POV::Push(SWITCH_RIGHT))
					{
						SetMousePoint(230, 645);
					}
					GetMousePoint(&Mousex, &Mousey);
					befmousePosx = Mousex;
					befmousePosy = Mousey;
					break;
				default:
					if (Input::Key::Push(KEY_INPUT_A) ||
						Input::Key::Push(KEY_INPUT_D) ||
						Input::Key::Push(KEY_INPUT_LEFT) ||
						Input::Key::Push(KEY_INPUT_RIGHT) ||
						Input::Stick::LPush(STICK_LEFT) ||
						Input::Stick::LPush(STICK_RIGHT) ||
						Input::POV::Push(SWITCH_LEFT) ||
						Input::POV::Push(SWITCH_RIGHT)
						)
					{
						SetMousePoint(230, 645);
					}
					GetMousePoint(&Mousex, &Mousey);
					befmousePosx = Mousex;
					befmousePosy = Mousey;
					break;
				}
			}

		}
		else
		{
			if (cameramoveFixflag && (Input::Mouse::Push(MOUSE_INPUT_RIGHT) || Input::Key::Push(KEY_INPUT_ESCAPE) || Input::Control::Push(BUTTON_B)))
			{
				CSoundManager::Play(CSoundManager::SOUNDID_SE_CANCEL, CSoundManager::TYPE_SE);
				data.SetOptionflag(false);
			}
		}

		
	}
	else
	{
		if (990 >= celect_txt_x)
		{
			celect_txt_x += (990 - celect_txt_x) / 7;
		}
		if (-990 <= celect_mode_x)
		{
			celect_mode_x += (-990 - celect_mode_x) / 7;
		}
	}
	if (Titlepage == 0)
	{
		for (int cardindex = 0; cardindex < 4; cardindex++)
		{
			card_posX[cardindex] = 0 ;
			
		}
		PupTimeStartflag = false;
		chooseflag = false;
		drawflag = true;
		card_posY[0] = -367.5f * 4;
		card_posY[1] = -367.5f;
		card_posY[2] = -367.5f * 2;
		card_posY[3] = -367.5f * 3;
	}
	if (Keyboadmode == true && (befmousePosx != Mousex || befmousePosy != Mousey))
	{
		Keyboadmode = false;
	}
	befmousePosx = Mousex;
	befmousePosy = Mousey;
}
//コンストラクタ
Title_UI::Title_UI()
{

}
//デストラクタ
Title_UI::~Title_UI()
{
	Delete();
	Exit();
}

//初期化
void Title_UI::Init()
{
	//ひとまず安全そうな値を入れておく
	Init(VGet(0.0f, 0.0f, 0.0f), VGet(0.0f, 0.0f, 0.0f));
}

//初期化
void Title_UI::Init(VECTOR vPos, VECTOR vRot)
{
	m_vPos = { 40.0f,18.0f,28.0f };
	m_vRot = { 0.0f,13.4f,0.0f };
	m_isActive = true;
	for (int index = 0; index < 4; index++)
	{
		UICardGraph[index] = -1 ;
	}
	
	IsTitlepage = 0;
	pal = 230;
	bg_pal = 0;
	logopal = 255;
	Backflag = false;
}

//データ関連のロード
void Title_UI::Load()
{
	carsolGraph = LoadGraph("data/Graph/mousecarsol.png");
	UICardGraph[0] = LoadGraph("data/Graph/new_game.png");
	UICardGraph[1] = LoadGraph("data/Graph/Tutorial.png");
	UICardGraph[2] = LoadGraph("data/Graph/Option_button.png");
	UICardGraph[3] = LoadGraph("data/Graph/Back.png");
	UIP_any_BGraph = LoadGraph("data/Graph/PaB.png");
	UIENDpageGraph = LoadGraph("data/Graph/endgame.png");
	UI_YESGraph[0] = LoadGraph("data/Graph/YES1.png");
	UI_YESGraph[1] = LoadGraph("data/Graph/YES2.png");
	UI_NOGraph[0] = LoadGraph("data/Graph/NO1.png");
	UI_NOGraph[1] = LoadGraph("data/Graph/NO2.png");
	CelecttxtGraph = LoadGraph("data/Graph/celect_text.png");
	Mode_bgGraph = LoadGraph("data/Graph/mode_bg1.png");
	Mode_celectGraph = LoadGraph("data/Graph/mode_select.png");
	Mode_txtgraph[0] = LoadGraph("data/Graph/celect_option.png");
	Mode_txtgraph[1] = LoadGraph("data/Graph/celect_newgame.png");
	Mode_txtgraph[2] = LoadGraph("data/Graph/celect_Back.png");
	Mode_txtgraph[3] = LoadGraph("data/Graph/celect_tutorial.png");
	LogoGraph = LoadGraph("data/Graph/titlelogo.png");
}

//データ関連の破棄
void Title_UI::Delete()
{
	for (int index = 0; index < UICardNum; index++)
	{
		DeleteGraph(UICardGraph[index]);
		DeleteGraph(Mode_txtgraph[index]);
		Mode_txtgraph[index] = -1;
		UICardGraph[index] = -1;
	}
	for (int index = 0; index < YESNO_Text_num; index++)
	{
		DeleteGraph(UI_YESGraph[index]);
		DeleteGraph(UI_NOGraph[index]);
		UI_YESGraph[index] = -1;
		UI_NOGraph[index] = -1;
	}
	DeleteGraph(UIP_any_BGraph);
	DeleteGraph(CelecttxtGraph);
	DeleteGraph(carsolGraph);
	DeleteGraph(Mode_bgGraph);
	DeleteGraph(Mode_celectGraph);
	DeleteGraph(LogoGraph);

	LogoGraph = -1;
	UIP_any_BGraph = -1;
	CelecttxtGraph = -1;
	carsolGraph = -1;
	Mode_bgGraph = -1;
	Mode_celectGraph = -1;
	UIENDpageGraph = -1;
}
//終了処理
void Title_UI::Exit()
{
	CData& data = CData::get_instance();
	NewGameFlug = false;
	IscameramoveFixflag = false;
	 UIdelay = false;		//UIのちらつきを抑えるための1F
	 befchoosecard = -1;
	 Keyboadmode = false;
	 befmousePosx, befmousePosy;
	CarsolCard = -1;								//カーソルがあっているカード
	Isendpageflag = false;
	data.SetEndflag(false);
	 for (int index = 0; index < 2; index++)
	 {
		 cardcolor[index] = 0;
	 }
	EndPageChoose = -1;
	BefEndPageChoose = -1;
	for (int index = 0; index < 2; index++)
	{
		choose[index] = false;
	}
	logopal = 255;
	
	bg_pal = 0;
	Backflag = false;

	Delete();
}

void Title_UI::Step(int Titlepage,bool cameramoveFixflag, bool endpageflag)
{
	Isendpageflag = endpageflag;
	IsTitlepage = Titlepage;
	IscameramoveFixflag = cameramoveFixflag;
	NormalExec(Titlepage, cameramoveFixflag, endpageflag);
	Update();
}

void Title_UI::Update()
{
}

//描画処理
void Title_UI::Draw()
{
	DrawGraph((int)PaB_x, (int)PaB_y, UIP_any_BGraph, true);

	SetDrawBlendMode(DX_BLENDMODE_ALPHA, bg_pal);
	DrawGraph(0, 0, Mode_bgGraph, true);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	DrawGraph((int)celect_mode_x, (int)celect_mode_y, Mode_celectGraph, true);
	if (IsTitlepage == 1 && IscameramoveFixflag == true)
	{
		switch (CarsolCard)
		{
		case 0:
			DrawGraph(0, 0, Mode_txtgraph[1], true);
			break;
		case 1:
			DrawGraph(0, 0, Mode_txtgraph[3], true);
			break;
		case 2:
			DrawGraph(0, 0, Mode_txtgraph[0], true);
			break;
		case 3:
			DrawGraph(0, 0, Mode_txtgraph[2], true);
			break;
		default:
			break;
		}

	}
	if (IsTitlepage == 1 && IscameramoveFixflag == true)
	{
		if (bg_pal < 255)
		{
			bg_pal += 20;
		}

		if (UIdelay)
		{
			if (PupTimeStartflag == true)
			{
				switch (choosedcard)
				{
				case 0:


					if (pal > 100)
					{
						pal -= 15;
					}
					SetDrawBlendMode(DX_BLENDMODE_ALPHA, pal);
					DrawExtendGraph((int)(card_posX[1] - Graphchoose[1]), (int)(card_posY[1] - Graphchoose[1]), (int)((card_posX[1] + GraphSize[0]) - 1 + Graphchoose[1]), (int)((card_posY[1] + GraphSize[1]) - 1 + Graphchoose[1]), UICardGraph[1], TRUE);
					DrawExtendGraph((int)(card_posX[2] - Graphchoose[2]), (int)(card_posY[2] - Graphchoose[2]), (int)((card_posX[2] + GraphSize[0]) - 1 + Graphchoose[2]), (int)((card_posY[2] + GraphSize[1]) - 1 + Graphchoose[2]), UICardGraph[2], TRUE);
					DrawExtendGraph((int)(card_posX[3] - Graphchoose[3]), (int)(card_posY[3] - Graphchoose[3]), (int)((card_posX[3] + GraphSize[0]) - 1 + Graphchoose[3]), (int)((card_posY[3] + GraphSize[1]) - 1 + Graphchoose[3]), UICardGraph[3], TRUE);
					SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
					DrawExtendGraph((int)card_posX[0], (int)card_posY[0], (int)(card_posX[0] + GraphSize[0]) - 1, (int)(card_posY[0] + GraphSize[1]) - 1, UICardGraph[0], TRUE);

					break;
				case 1:
					if (pal > 100)
					{
						pal -= 15;
					}
					SetDrawBlendMode(DX_BLENDMODE_ALPHA, pal);
					DrawExtendGraph((int)(card_posX[0] - Graphchoose[0]), (int)(card_posY[0] - Graphchoose[0]), (int)((card_posX[0] + GraphSize[0]) - 1 + Graphchoose[0]), (int)((card_posY[0] + GraphSize[1]) - 1 + Graphchoose[0]), UICardGraph[0], TRUE);
					DrawExtendGraph((int)(card_posX[2] - Graphchoose[2]), (int)(card_posY[2] - Graphchoose[2]), (int)((card_posX[2] + GraphSize[0]) - 1 + Graphchoose[2]), (int)((card_posY[2] + GraphSize[1]) - 1 + Graphchoose[2]), UICardGraph[2], TRUE);
					DrawExtendGraph((int)(card_posX[3] - Graphchoose[3]), (int)(card_posY[3] - Graphchoose[3]), (int)((card_posX[3] + GraphSize[0]) - 1 + Graphchoose[3]), (int)((card_posY[3] + GraphSize[1]) - 1 + Graphchoose[3]), UICardGraph[3], TRUE);
					SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
					DrawExtendGraph((int)card_posX[1], (int)card_posY[1], (int)((card_posX[1] + GraphSize[0]) - 1), (int)((card_posY[1] + GraphSize[1]) - 1), UICardGraph[1], TRUE);
					break;
				case 2:
					if (pal > 100)
					{
						pal -= 15;
					}
					SetDrawBlendMode(DX_BLENDMODE_ALPHA, pal);
					DrawExtendGraph((int)(card_posX[1] - Graphchoose[1]), (int)(card_posY[1] - Graphchoose[1]), (int)(card_posX[1] + GraphSize[0]) - 1 + Graphchoose[1], (int)(card_posY[1] + GraphSize[1]) - 1 + Graphchoose[1], UICardGraph[1], TRUE);
					DrawExtendGraph((int)(card_posX[0] - Graphchoose[0]), (int)(card_posY[0] - Graphchoose[0]), (int)(card_posX[0] + GraphSize[0]) - 1 + Graphchoose[0], (int)(card_posY[0] + GraphSize[1]) - 1 + Graphchoose[0], UICardGraph[0], TRUE);
					DrawExtendGraph((int)(card_posX[3] - Graphchoose[3]), (int)(card_posY[3] - Graphchoose[3]), (int)(card_posX[3] + GraphSize[0]) - 1 + Graphchoose[3], (int)(card_posY[3] + GraphSize[1]) - 1 + Graphchoose[3], UICardGraph[3], TRUE);
					SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
					DrawExtendGraph((int)card_posX[2], (int)card_posY[2], (int)(card_posX[2] + GraphSize[0]) - 1, (int)(card_posY[2] + GraphSize[1]) - 1, UICardGraph[2], TRUE);
					break;
				case 3:
					if (pal > 100)
					{
						pal -= 15;
					}
					SetDrawBlendMode(DX_BLENDMODE_ALPHA, pal);
					DrawExtendGraph((int)(card_posX[1] - Graphchoose[1]), (int)(card_posY[1] - Graphchoose[1]), (int)(card_posX[1] + GraphSize[0]) - 1 + Graphchoose[1], (int)(card_posY[1] + GraphSize[1]) - 1 + Graphchoose[1], UICardGraph[1], TRUE);
					DrawExtendGraph((int)(card_posX[2] - Graphchoose[2]), (int)(card_posY[2] - Graphchoose[2]), (int)(card_posX[2] + GraphSize[0]) - 1 + Graphchoose[2], (int)(card_posY[2] + GraphSize[1]) - 1 + Graphchoose[2], UICardGraph[2], TRUE);
					DrawExtendGraph((int)(card_posX[0] - Graphchoose[0]), (int)(card_posY[0] - Graphchoose[0]), (int)(card_posX[0] + GraphSize[0]) - 1 + Graphchoose[0], (int)(card_posY[0] + GraphSize[1]) - 1 + Graphchoose[0], UICardGraph[0], TRUE);
					SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
					DrawExtendGraph((int)card_posX[3], (int)card_posY[3], (int)(card_posX[3] + GraphSize[0]) - 1, (int)(card_posY[3] + GraphSize[1]) - 1, UICardGraph[3], TRUE);
					break;
				default:
					pal = 230;
					SetDrawBlendMode(DX_BLENDMODE_ALPHA, pal);
					DrawExtendGraph((int)(card_posX[0] - Graphchoose[0]), (int)(card_posY[0] - Graphchoose[0]), (int)(card_posX[0] + GraphSize[0]) - 1 + Graphchoose[0], (int)(card_posY[0] + GraphSize[1]) - 1 + Graphchoose[0], UICardGraph[0], TRUE);
					DrawExtendGraph((int)(card_posX[1] - Graphchoose[1]), (int)(card_posY[1] - Graphchoose[1]), (int)(card_posX[1] + GraphSize[0]) - 1 + Graphchoose[1], (int)(card_posY[1] + GraphSize[1]) - 1 + Graphchoose[1], UICardGraph[1], TRUE);
					DrawExtendGraph((int)(card_posX[2] - Graphchoose[2]), (int)(card_posY[2] - Graphchoose[2]), (int)(card_posX[2] + GraphSize[0]) - 1 + Graphchoose[2], (int)(card_posY[2] + GraphSize[1]) - 1 + Graphchoose[2], UICardGraph[2], TRUE);
					DrawExtendGraph((int)(card_posX[3] - Graphchoose[3]), (int)(card_posY[3] - Graphchoose[3]), (int)(card_posX[3] + GraphSize[0]) - 1 + Graphchoose[3], (int)(card_posY[3] + GraphSize[1]) - 1 + Graphchoose[3], UICardGraph[3], TRUE);
					SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
					break;
				}
			}
		}
		else
		{
			UIdelay = true;

		}
		
	}
	else
	{
		UIdelay = false;
		if (bg_pal > 0)
		{
			bg_pal -= 20;
		}
	}
	if (IsTitlepage == 1)
	{
		if (logopal >= 0)
		{
			logopal -= 20;
		}
	}
	else if (IsTitlepage == 0 && IscameramoveFixflag == true)
	{
		if (logopal <= 255)
		{
			logopal += 20;
		}
	}
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, logopal);
	DrawGraph(0, 0, LogoGraph, true);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	if (Isendpageflag)
	{
		DrawGraph(0, 0, UIENDpageGraph, true);
		DrawGraph(0, 0, UI_YESGraph[cardcolor[0]], true);
		DrawGraph(0, 0, UI_NOGraph[cardcolor[1]], true);
		DrawGraph(Mousex, Mousey, carsolGraph, true);
	}

	DrawGraph((int)celect_txt_x, (int)celect_txt_y, CelecttxtGraph, true);
	if (IsTitlepage == 1 && IscameramoveFixflag == true)
	{
		if (IsTitlepage == 1 && IscameramoveFixflag == true && Keyboadmode == false)
		{
			DrawGraph(Mousex, Mousey, carsolGraph, true);
		}
	}
}
