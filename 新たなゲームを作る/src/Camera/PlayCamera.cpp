#include "PlayCamera.h"
#include "math.h"
#include "../Calc/calc.h"
#include "../Common.h"
#include "../system/Data.h"

//コンストラクタ
CPlayCamera::CPlayCamera()
{
	//ひとまず初期化をしておく
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&m_vForcus, 0, sizeof(VECTOR));
	memset(&m_vUp, 0, sizeof(VECTOR));
	//ひとまず安全そうな値を入れておく
	cameraRot = { 0,0,0 };
	sens = 180.0f;
	movex = 0.0f, movey = 0.0f;
	mousex = 0,mousey = 0;
	
}
//デストラクタ
CPlayCamera::~CPlayCamera()
{

}
//初期化
void CPlayCamera::Init()
{
	CData& data = CData::get_instance();
	cameraRot = { 0,0,0 };
	sens = 180.0f;
	movex = 0.0f, movey = 0.0f;
	mousex = 0, mousey = 0;
	mousex = -1;
	mousey = -1;//マウスの現在地
	SetMousePoint(MidScreenPosX, MidScreenPosY);
	defaultStartcameraPos = true;
	if (data.Getstagenumber() == 1)
	{
		data.SetStartCameraFlag(false);
	}
	else
	{
		data.SetStartCameraFlag(true);
	}
}


//初期化
void CPlayCamera::Init(VECTOR vPos, VECTOR vForcus, VECTOR vUp)
{
	m_vPos = vPos;
	m_vForcus = vForcus;
	m_vUp = vUp;
	Init();
}

//初期化
void CPlayCamera::Exit()
{
	CData& data = CData::get_instance();
	memset(&m_vForcus, 0, sizeof(VECTOR));
	cameraRot = { 0,0,0 };
	movex = 0.0f, movey = 0.0f;
	mousex = 0, mousey = 0;
	
	defaultStartcameraPos = true;
	vCameraPos = { 0.0f, 10.0f, -15.0f };	// カメラの位置
	vForcusPos = { 0.0f, 10.0f, 10.0f };	// カメラの注視点
	SetMousePoint(MidScreenPosX, MidScreenPosY);
}

//ニア、ファーをセット
void CPlayCamera::SetNearFar(float fNear,float fFar)
{
	SetCameraNearFar(fNear, fFar);
}
//毎フレーム呼ぶ処理
void CPlayCamera::Step(VECTOR vForcus)
{
	CData& data = CData::get_instance();
	DINPUT_JOYSTATE control;
	GetJoypadDirectInputState(DX_INPUT_PAD1, &control);
	//行列でのカメラ移動----------------
	vForcus.y += 15;
	//マウスを中心位置に戻す
	if (data.GetStartCameraFlag() == true)
	{
		SetMousePoint(MidScreenPosX, MidScreenPosY);

	}
	else
	{
		cameraRot.y += control.Z / 10000.0f;
		cameraRot.x += control.Rz / -10000.0f;
	}
	Calc::GetMouseNum(&mousex, &mousey);

	if (data.GetStartCameraFlag() == true)
	{

		if ((cameraRot.y >= 1.48 + error ||
			cameraRot.y <= 1.48 - error))
		{
			if (mousex < 250)
			{
				mousex = mousex - ((MidScreenPosX - 250) / (int)scenemove);
			}
			else
			{
				mousex = mousex + ((MidScreenPosX - 250) / (int)scenemove);
			}
			if (mousey > MidScreenPosY)
			{
				mousey = mousey - ((490 - MidScreenPosY) / (int)scenemove);
			}
			else
			{
				mousey = mousey + ((490 - MidScreenPosY) / (int)scenemove);
			}
			if ((Input::Mouse::Push(MOUSE_INPUT_RIGHT) || Input::Key::Push(KEY_INPUT_ESCAPE) || Input::Control::Push(BUTTON_B) || Input::Control::Push(BUTTON_START)))
			{
				data.SetStartCameraFlag(false);
				cameraRot.y = 1.48f;
			}
		}
		else
		{
			data.SetStartCameraFlag(false);
		}

		if (defaultStartcameraPos)
		{
			mousey = MidScreenPosY;
			mousex = MidScreenPosX;
			defaultStartcameraPos = false;
		}
	}
	if (m_textmode == false|| data.GetStartCameraFlag() == true)
	{
		movex = (float)mousex;
		if (movex != 0)
		{
			cameraRot.y += movex / sens;

		}

		movey = (float)mousey;
		if (movey != 0)
		{
			cameraRot.x -= movey / sens;
		}

		//一回カメラが回った後に元の数値に戻す
		if (cameraRot.y > Maxspin || cameraRot.y < -Maxspin)
		{
			cameraRot.y = 0.0f;
		}
		if (cameraRot.x > cameraMaxrotX)
		{
			cameraRot.x = cameraMaxrotX;
		}
		if (cameraRot.x < cameraMinrotX)
		{
			cameraRot.x = cameraMinrotX;
		}

		// 行列計算
		MATRIX Cameramatrix = MGetTranslate(VScale(vForcus, -1.0f));//原点に戻す
		MATRIX PosMat = MGetTranslate(vForcus);//元の位置に戻す
		MATRIX YRot = MGetRotY(cameraRot.y);
		MATRIX XRot = MGetRotX(cameraRot.x);

		//動作させたい順番で掛け算していい
		Cameramatrix = MMult(Cameramatrix, MGetTranslate({ 0,0,-40 }));
		Cameramatrix = MMult(Cameramatrix, XRot);
		Cameramatrix = MMult(Cameramatrix, YRot);
		Cameramatrix = MMult(Cameramatrix, PosMat);

		//行列の座標返還
		m_vPos = VTransform(vForcus, Cameramatrix);


		SetCameraPositionAndTargetAndUpVec(m_vPos, vForcus, m_vUp);
	}
	Update();
}


//更新したデータを反映させる
void CPlayCamera::Update()
{
	//DxLibの方にカメラを更新
	
}

void CPlayCamera::Draw()
{
}