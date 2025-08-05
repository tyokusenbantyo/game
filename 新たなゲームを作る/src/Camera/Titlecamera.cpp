#include "TitleCamera.h"

//カメラの距離
#define CAMERA_LENGTH 30.0f

//視点の高さ
#define CAMERA_OFFSET_Y 10.0f

//注視点の高さ
#define FORCUS_OFFSET_Y 10.0f

//カメラの移動処理
#define CAMERA_MOVE_SPEED 1.0f

//カメラの回転速度
#define CAMERA_ROTATE_SPEED 1.0f

//コンストラクタ
TitleCamera::TitleCamera()
{
	//ひとまず初期化をしておく
	m_vPos = { 23.47f, -1.44f, 18.64f };
	m_vForcus = { 5.0f,15.0f,-5.0f };
}
//デストラクタ
TitleCamera::~TitleCamera()
{
	 fspd = 0.0f;
	fRot = 0.0f;
	fRoty = 0.0f;
	posfixedflag = false;
	forcusfixedflag = false;
	 cameramoveFixedFlug = false;
}
//初期化
void TitleCamera::Init()
{
	//ひとまず安全そうな値を入れておく
	m_vPos = { 23.47f, -1.44f, 18.64f };
	m_vForcus = { 5.0f,15.0f,-5.0f };

}
//TODO カメラexit

//初期化
void TitleCamera::Init(VECTOR vPos, float fRot)
{
	m_vPos = { 23.47f, -1.44f, 18.64f };
	m_vForcus = { 5.0f,15.0f,-5.0f };
	beftitlepage = 0;
}

void TitleCamera::Exit()
{
	VECTOR vForcus = { 0.0f,0.0f,0.0f };
	VECTOR m_vUp = { 0.0f,1.0f,0.0f };
	fspd = 0.0f;
	fRot = 0.0f;
	fRoty = 0.0f;
	focus_error = 1.0f;
	Pos_error = 1.0f;
	posfixedflag = false;
	forcusfixedflag = false;
	cameramoveFixedFlug = false;
	beftitlepage = 0;
}

//毎フレーム呼ぶ処理
void TitleCamera::Step(bool endpageflag, int titlepage)
{
	if (endpageflag == false)
	{
		if (beftitlepage != titlepage)
		{
			posfixedflag = false;
			forcusfixedflag = false;
		}
	}
	switch (titlepage)
	{
	case 0:
	{
		
		if (((m_vForcus.x >= 5.0f + focus_error ||
			m_vForcus.x <= 5.0f - focus_error) ||
			(m_vForcus.y >= 15.0f + focus_error ||
				m_vForcus.y <= 15.0f - focus_error) ||
			(m_vForcus.z >= -5.0f + focus_error ||
				m_vForcus.z <= -5.0f - focus_error)) && forcusfixedflag == false)
		{
			if (m_vForcus.x < 5.0f)
			{
				m_vForcus.x = m_vForcus.x - ((-87.0f - 5.0f) / scenemove);
			}
			else
			{
				m_vForcus.x = m_vForcus.x + ((-87.0f - 5.0f) / scenemove);
			}
			if (m_vForcus.y < 15.0f)
			{
				m_vForcus.y = m_vForcus.y - ((-4.0f - 15.0f) / scenemove);
			}
			else
			{
				m_vForcus.y = m_vForcus.y + ((-4.0f - 15.0f) / scenemove);
			}
			if (m_vForcus.z > -5.0f)
			{
				m_vForcus.z = m_vForcus.z - ((104.0f - -5.0f) / scenemove);
			}
			else
			{
				m_vForcus.z = m_vForcus.z + ((104.0f - -5.0f) / scenemove);
			}
		}
		else
		{
			forcusfixedflag = true;
		}
		if (forcusfixedflag)
		{
			m_vForcus = { 5.0f,15.0f,-5.0f };
		}
		if (((m_vPos.x >= 23.47f + Pos_error ||
			m_vPos.x <= 23.47f - Pos_error) ||
			(m_vPos.y >= -1.44f + Pos_error ||
				m_vPos.y <= -1.44f - Pos_error) ||
			(m_vPos.z >= 18.64f + Pos_error ||
				m_vPos.z <= 18.64f - Pos_error)) && posfixedflag == false)
		{
			if (m_vPos.x < 23.47f)
			{
				m_vPos.x = m_vPos.x - ((-101.54f - 23.47f) / scenemove);
			}
			else
			{
				m_vPos.x = m_vPos.x + ((-101.54f - 23.47f) / scenemove);
			}
			if (m_vPos.y > -1.44f)
			{

				m_vPos.y = m_vPos.y - ((2.98f - -1.44f) / scenemove);
			}
			else
			{
				m_vPos.y = m_vPos.y + ((2.98f - -1.44f) / scenemove);
			}

			if (m_vPos.z > 18.64f)
			{

				m_vPos.z = m_vPos.z - ((77.76f - 18.64f) / scenemove);
			}
			else
			{
				m_vPos.z = m_vPos.z + ((77.76f - 18.64f) / scenemove);
			}
		}
		else
		{
			posfixedflag = true;
		}
		if (posfixedflag)
		{
			m_vPos = VGet(23.47f, -1.44f, 18.64f);
		}
		//ゲームを終了するかの質問用の画面が表示されていなかった場合
		
		break;
	}
	case 1:
	{
		
		if (((m_vForcus.x >= -87.0f + focus_error ||
			m_vForcus.x <= -87.0f - focus_error) ||
			(m_vForcus.y >= 4.0f + focus_error ||
				m_vForcus.y <= 4.0f - focus_error) ||
			(m_vForcus.z >= 104.0f + focus_error ||
				m_vForcus.z <= 104.0f - focus_error)) && forcusfixedflag == false)
		{
			if (m_vForcus.x > -87.0f)
			{

				m_vForcus.x = m_vForcus.x - ((5.0f - -87.0f) / scenemove);
			}
			else
			{
				m_vForcus.x = m_vForcus.x + ((5.0f - -87.0f) / scenemove);
			}
			if (m_vForcus.y > 4.0f)
			{
				m_vForcus.y = m_vForcus.y - ((15.0f - 4.0f) / scenemove);
			}
			else
			{
				m_vForcus.y = m_vForcus.y + ((15.0f - 4.0f) / scenemove);
			}

			if (m_vForcus.z < 104.0f)
			{
				m_vForcus.z = m_vForcus.z - ((-5.0f - 104.0f) / scenemove);
			}
			else
			{
				m_vForcus.z = m_vForcus.z + ((-5.0f - 104.0f) / scenemove);
			}
		}
		else
		{
			forcusfixedflag = true;
		}
		if (forcusfixedflag)
		{
			m_vForcus = { -87.0f,4.0f,104.0f };
		}
		if (((m_vPos.x >= -101.54f + Pos_error ||
			m_vPos.x <= -101.54f - Pos_error) ||
			(m_vPos.y >= 2.98f + Pos_error ||
				m_vPos.y <= 2.98f - Pos_error) ||
			(m_vPos.z >= 77.76f + Pos_error ||
				m_vPos.z <= 77.76f - Pos_error)) && posfixedflag == false)
		{
			if (m_vPos.x > -101.54f)
			{
				m_vPos.x = m_vPos.x - ((23.47f - -101.54f) / scenemove);
			}
			else
			{
				m_vPos.x = m_vPos.x + ((23.47f - -101.54f) / scenemove);
			}
			if (m_vPos.y < 2.98f)
			{
				m_vPos.y = m_vPos.y - ((-1.44f - 2.98f) / scenemove);
			}
			else
			{
				m_vPos.y = m_vPos.y + ((-1.44f - 2.98f) / scenemove);
			}

			if (m_vPos.z < 77.76f)
			{
				m_vPos.z = m_vPos.z - ((18.64f - 77.76f) / scenemove);
			}
			else
			{
				m_vPos.z = m_vPos.z + ((18.64f - 77.76f) / scenemove);
			}
		}
		else
		{
			posfixedflag = true;

		}
		if (posfixedflag)
		{
			m_vPos = VGet(-101.54f, 2.98f, 77.76f);
		}
		
		break;
	}

	}
	if (posfixedflag && forcusfixedflag)
	{
		cameramoveFixedFlug = true;
	}
	else
	{
		cameramoveFixedFlug = false;
	}
	beftitlepage = titlepage;
	SetCameraPositionAndTargetAndUpVec(m_vPos, m_vForcus, m_vUp);
}


//更新したデータを反映させる
void TitleCamera::Update()
{
	//DxLibの方にカメラを更新
	//SetCameraPositionAndAngle(m_vPos, m_vRot.x, m_vRot.y, m_vRot.y);
}