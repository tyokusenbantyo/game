#include "option.h"
#include "../system/Data.h"

//コンストラクタ
COption::COption()
{
	focusmodetype = false;
	for (int index = 0; index < 2; index++)
	{
		touchpin_flag[index] = false;
	}
	for (int index = 0;index < 2;index++)
	{
		memset(&SoundbarPos[index], 0, sizeof(VECTOR));
	}
	for (int index = 0;index < 3;index++)
	{
		memset(&Dash_TypePos[index], 0, sizeof(VECTOR));
	}
	for (int index = 0;index < 2;index++)
	{
		memset(&Focus_TypePos[index], 0, sizeof(VECTOR));
	}
}

COption::~COption()
{
	gaussianScreen = -1;
}

//初期化
void COption::Init()
{
	SoundbarPos[0].x = 780.0;
	SoundbarPos[0].y = 550.0;
	SoundbarPos[1].x = 780.0;
	SoundbarPos[1].y = 690.0;
	Dash_TypePos[0].x = 780.0;
	Dash_TypePos[0].y = 210.0;
	Dash_TypePos[1].x = 980.0;
	Dash_TypePos[1].y = 210.0;
	Dash_TypePos[2].x = 1180.0;
	Dash_TypePos[2].y = 210.0;
	Focus_TypePos[0].x = 780.0;
	Focus_TypePos[0].y = 340.0;
	Focus_TypePos[1].x = 980.0;
	Focus_TypePos[1].y = 340.0;

	chooseflag = false;

	for (int index = 0; index < GRAPH_NUM; index++)
	{
		Option_GraphHndl[index] =-1;
	}
}

void COption::Load()
{
	gaussianScreen = MakeScreen(SCREEN_SIZE_X, SCREEN_SIZE_Y, true);
	for (int index = 0; index < GRAPH_NUM; index++)
	{
		Option_GraphHndl[index] = LoadGraph(Option_Graph[index]);
	}
	TypetextGraph[DashMode][KeepKeyDash] = LoadGraph("data/Graph/Option_Dash_A_txt.png");
	TypetextGraph[DashMode][PushKeyDash] = LoadGraph("data/Graph/Option_Dash_B_txt.png");
	TypetextGraph[DashMode][PushChangeDash] = LoadGraph("data/Graph/Option_Dash_C_txt.png");

	TypetextGraph[FocusMode][KeepKeyFocus] = LoadGraph("data/Graph/Option_Focus_A_txt.png");
	TypetextGraph[FocusMode][PushKeyFocus] = LoadGraph("data/Graph/Option_Focus_B_txt.png");
}

void COption::Draw()
{
	CData& data = CData::get_instance();
	if (data.GetOptionflag() == true)
	{
		GetMousePoint(&Mousex, &Mousey);
		SEExec(SoundbarPos[0].x + (Sound_pin_move_Height * data.GetSE_size()), SoundbarPos[0].y + 34, (SoundbarPos[0].x + (Sound_pin_move_Height * data.GetSE_size()) + SoundPinGraphSize.x), (SoundbarPos[0].y + 34) + SoundPinGraphSize.y);
		BGMExec(SoundbarPos[1].x + (Sound_pin_move_Height * data.GetBGM_size()), SoundbarPos[1].y + 34, (SoundbarPos[1].x + (Sound_pin_move_Height * data.GetBGM_size()) + SoundPinGraphSize.x), (SoundbarPos[1].y + 34) + SoundPinGraphSize.y);
		BeforeMousepointX = Mousex;
		for (int index = 0; index < DashModeNum; index++)
		{
			if (ButtonExec(Dash_TypePos[index].x, Dash_TypePos[index].y, Dash_TypePos[index].x + TypeGraphSize.x, Dash_TypePos[index].y + TypeGraphSize.y,index, DashMode))
			{
				data.SetDashType(index);
			}
		}
		for (int index = 0; index < FocusModeNum; index++)
		{
			if (ButtonExec(Focus_TypePos[index].x, Focus_TypePos[index].y, Focus_TypePos[index].x + TypeGraphSize.x, Focus_TypePos[index].y + TypeGraphSize.y, index, FocusMode))
			{
				data.SetFocusType(index);
			}
		}
		if (ButtonExec(CrossPos.x, CrossPos.y, CrossPos.x + CrossSize, CrossPos.y + CrossSize, 0, Option_Close))
		{
			data.SetOptionflag(false);
		}
		
		DINPUT_JOYSTATE control;
		GetJoypadDirectInputState(DX_INPUT_PAD1, &control);
		if (Input::Stick::LDown(STICK_MOVE))
		{
			Mousex += control.X / 100;
			Mousey += control.Y / 100;
			SetMousePoint(Mousex,Mousey);
		}
		switch (data.GetDashType())
		{
		case KeepKeyDash:
			DashGraphColor[0] = 1;
			DashGraphColor[1] = 0;
			DashGraphColor[2] = 0;
			break;
		case PushKeyDash:
			DashGraphColor[0] = 0;
			DashGraphColor[1] = 1;
			DashGraphColor[2] = 0;
			break;
		case PushChangeDash:
			DashGraphColor[0] = 0;
			DashGraphColor[1] = 0;
			DashGraphColor[2] = 1;
			break;
		}
		switch (data.GetFocusType())
		{
		case KeepKeyFocus:
			FocusGraphColor[0] = 1;
			FocusGraphColor[1] = 0;
			break;
		case PushKeyFocus:
			FocusGraphColor[0] = 0;
			FocusGraphColor[1] = 1;
			break;
		}
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, 200);
		DrawBox(0, 0, 1720, 980, GetColor(0, 0, 0), true);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
		GetDrawScreenGraph(0, 0, SCREEN_SIZE_X, SCREEN_SIZE_Y, gaussianScreen);
		GraphFilter(gaussianScreen, DX_GRAPH_FILTER_DOWN_SCALE, 4);
		GraphFilter(gaussianScreen, DX_GRAPH_FILTER_GAUSS, 8, 100);
		DrawExtendGraph(0, 0, SCREEN_SIZE_X*4, SCREEN_SIZE_Y*4, gaussianScreen, true);
		DrawGraph(0, 0, Option_GraphHndl[GRAPH_OPTION], true);
		DrawGraph((int)(SoundbarPos[0].x), (int)(SoundbarPos[0].y), Option_GraphHndl[GRAPH_SOUND_SE_BAR], true);
		DrawGraph((int)(SoundbarPos[1].x), (int)(SoundbarPos[1].y), Option_GraphHndl[GRAPH_SOUND_BGM_BAR], true);

		DrawRotaGraph((int)(Dash_TypePos[0].x + ButtonWidth), (int)(Dash_TypePos[0].y + ButtonHeight), 1.0, 0.0, Option_GraphHndl[GRAPH_DASHTYPE_A+DashGraphColor[0]], true, false);
		DrawRotaGraph((int)(Dash_TypePos[1].x + ButtonWidth), (int)(Dash_TypePos[1].y + ButtonHeight), 1.0, 0.0, Option_GraphHndl[GRAPH_DASHTYPE_B+DashGraphColor[1]], true, false);
		DrawRotaGraph((int)(Dash_TypePos[2].x + ButtonWidth), (int)(Dash_TypePos[2].y + ButtonHeight), 1.0, 0.0, Option_GraphHndl[GRAPH_DASHTYPE_C+DashGraphColor[2]], true, false);

		DrawRotaGraph((int)(Focus_TypePos[0].x + ButtonWidth), (int)(Focus_TypePos[0].y + ButtonHeight), 1.0, 0.0, Option_GraphHndl[GRAPH_FOCUSTYPE_A+FocusGraphColor[0]], true, false);
		DrawRotaGraph((int)(Focus_TypePos[1].x + ButtonWidth), (int)(Focus_TypePos[1].y + ButtonHeight), 1.0, 0.0, Option_GraphHndl[GRAPH_FOCUSTYPE_B+FocusGraphColor[1]], true, false);

		DrawRotaGraph((int)(Dash_TypePos[data.GetDashType()].x + ButtonWidth), (int)(Dash_TypePos[data.GetDashType()].y + ButtonHeight), 1.05, 0.0, Option_GraphHndl[GRAPH_DASH_TYPE_FRAME], true, false);
		DrawRotaGraph((int)(Focus_TypePos[data.GetFocusType()].x + ButtonWidth), (int)(Focus_TypePos[data.GetFocusType()].y + ButtonHeight), 1.05, 0.0, Option_GraphHndl[GRAPH_FOCUS_TYPE_FRAME], true, false);

		DrawGraph((int)(SoundbarPos[0].x+(Sound_pin_move_Height * data.GetSE_size())), (int)SoundbarPos[0].y + 34, Option_GraphHndl[GRAPH_SOUND_SE_PIN], true);
		DrawGraph((int)(SoundbarPos[1].x + (Sound_pin_move_Height * data.GetBGM_size())), (int)SoundbarPos[1].y + 34, Option_GraphHndl[GRAPH_SOUND_BGM_PIN], true);
		if (chooseflag == true)
		{
			DrawGraph(0, 0, TypetextGraph[chooseoption][choosetype], true);
			chooseflag = false;
		}
		
		DrawGraph(CrossPos.x, CrossPos.y, Option_GraphHndl[GRAPH_CROSS], true);

		DrawGraph(Mousex, Mousey, Option_GraphHndl[GRAPH_MOUSECARSOL], true);
		
	}
	
}
void COption::Delete()
{

}

void COption::Exit()
{
	DeleteGraph(gaussianScreen);
	gaussianScreen = -1;
	for (int index = 0; index < GRAPH_NUM; index++)
	{
		DeleteGraph(Option_GraphHndl[index]);
		Option_GraphHndl[index] = -1;
	}
	chooseflag = false;

}

void COption::Step()
{
	

}

void COption::Update()
{

}

bool COption::ButtonExec(double minx, double miny, double maxx, double maxy, int Type, int Optionkind)
{
	if (Mousex > minx &&
		Mousey > miny &&
		Mousex < maxx &&
		Mousey < maxy)//カードにカーソルがあっている状態かどうか
	{
		if (Optionkind != Option_Close)
		{
			chooseoption = Optionkind;
			choosetype = Type;

			chooseflag = true;
		}
		if ((Input::Mouse::Push(MOUSE_INPUT_LEFT) || Input::Control::Push(BUTTON_A)))
		{
			return true;
		}
	}
	
	return false;
}

void COption::SEExec(double minx, double miny, double maxx, double maxy)
{
	CData& data = CData::get_instance();
	if (Mousex > minx &&
		Mousey > miny &&
		Mousex < maxx &&
		Mousey < maxy)//カードにカーソルがあっている状態かどうか
	{
		if ((Input::Mouse::Keep(MOUSE_INPUT_LEFT) || Input::Control::Keep(BUTTON_A)))
		{
			touchpin_flag[0] = true;
		}
	}
	else
	{
		if (touchpin_flag[0] == true)
		{
			if (SoundbarPos[0].x + (Sound_pin_move_Height * data.GetSE_size()) > Mousex && data.GetSE_size() > 0.0f)
			{
				data.SetSE_size(data.GetSE_size() - 0.1f);
				if (data.GetSE_size() < 0.0f)
				{
					data.SetSE_size(0.0f);
				}
			}
			if (SoundbarPos[0].x + (Sound_pin_move_Height * data.GetSE_size()) < Mousex && data.GetSE_size() < 1.0f)
			{
				data.SetSE_size(data.GetSE_size() + 0.1f);
				if (data.GetSE_size() > 1.0f)
				{
					data.SetSE_size(1.0f);
				}
			}
		}
	}
	if ((Input::Mouse::Release(MOUSE_INPUT_LEFT) || Input::Control::Release(BUTTON_A)))
	{
		touchpin_flag[0] = false;
	}
}

void COption::BGMExec(double minx, double miny, double maxx, double maxy)
{
	CData& data = CData::get_instance();
	if (Mousex > minx &&
		Mousey > miny &&
		Mousex < maxx &&
		Mousey < maxy)//カードにカーソルがあっている状態かどうか
	{
		if ((Input::Mouse::Keep(MOUSE_INPUT_LEFT) || Input::Control::Keep(BUTTON_A)))
		{
			touchpin_flag[1] = true;
		}
	}
	else
	{
		if (touchpin_flag[1] == true)
		{
			if (SoundbarPos[1].x + (Sound_pin_move_Height * data.GetBGM_size()) > Mousex && data.GetBGM_size() > 0.0f)
			{
				data.SetBGM_size(data.GetBGM_size() - 0.1f);
				data.SetVolumechangeFlug(true);
				if (data.GetBGM_size() < 0.0f)
				{
					data.SetBGM_size(0.0f);
				}
			}
			if (SoundbarPos[1].x + (Sound_pin_move_Height * data.GetBGM_size()) < Mousex && data.GetBGM_size() < 1.0f)
			{
				data.SetBGM_size(data.GetBGM_size() + 0.1f);
				data.SetVolumechangeFlug(true);
				if (data.GetBGM_size() > 1.0f)
				{
					data.SetBGM_size(1.0f);
				}
			}
		}
	}
	if ((Input::Mouse::Release(MOUSE_INPUT_LEFT) || Input::Control::Release(BUTTON_A)))
	{
		touchpin_flag[1] = false;
	}
}