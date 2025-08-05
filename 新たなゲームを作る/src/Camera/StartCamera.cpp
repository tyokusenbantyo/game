#include "StartCamera.h"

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
StartCamera::StartCamera()
{
	//ひとまず初期化をしておく
	m_vPos = { 800.47f, 200.0f, -600.64f };
	m_vForcus = { -710,0,-500 };
}
//デストラクタ
StartCamera::~StartCamera()
{
	fspd = 0.0f;
	fRot = 0.0f;
	fRoty = 0.0f;
	cameranumber = 0;
	posfixedflag = false;
	forcusfixedflag = false;
	cameramoveFixedFlug = false;
	playcameraChangeflag = false;
	Stagecamerachange = false;
}
//初期化
void StartCamera::Init()
{
	//ひとまず初期化をしておく
	Stagecamerachange = false;
	pospoint[0] = { -142.1f,51.7f,-16.1f };
	pospoint[1] = { -1050.0f,262.0f, 140.0f };
	pospoint[2] = { -800.47f ,400.0f , -600.64f };
	pospoint[3] = { -1050.0f,462.0f, 140.0f };

	moveposPoint = { -650.9f, 51.7f ,-16.1f };

	forcuspoint[0] = { -777.9f, 51.7f ,-16.1f};
	forcuspoint[1] = { -950.0f,0.0f,-400.0f };
	forcuspoint[2] = { -950.0f,162.0f, 50.0f };
	forcuspoint[3] = { -950.0f,162.0f, 200.0f };

	forcuspoint[4] = { -710.0f,0.0f,-200.0f };
	forcuspoint[5] = { -950.0f,0.0f,-200.0f };
	forcuspoint[6] = { -650.0f,162.0f, 50.0f };
	forcuspoint[7] = { -650.0f,162.0f, 200.0f };

	m_vPos = pospoint[0];
	m_vForcus = forcuspoint[0];
}

//初期化
void StartCamera::Init(VECTOR vPos, float fRot)
{

}

void StartCamera::Exit()
{
	VECTOR vForcus = { 0.0f,0.0f,0.0f };
	VECTOR m_vUp = { 0.0f,1.0f,0.0f };
	fspd = 0.0f;
	fRot = 0.0f;
	fRoty = 0.0f;
	cameranumber = 0;
	focus_error = 1.0f;
	Pos_error = 1.0f;
	posfixedflag = false;
	forcusfixedflag = false;
	cameramoveFixedFlug = false;
	Stagecamerachange = false;
	playcameraChangeflag = false;
}

//毎フレーム呼ぶ処理
void StartCamera::Step(int Stagenumber)
{
	if (Stagecamerachange == false)
	{
		switch (Stagenumber) {
		case 0:
			m_vPos = pospoint[0];
			m_vForcus = forcuspoint[0];
			break;
		case 2:
			m_vPos = pospoint[2];
			m_vForcus = forcuspoint[4];
			break;
		case 5:
			m_vPos = pospoint[2];
			m_vForcus = forcuspoint[4];
			break;
		default:
			m_vPos = pospoint[2];
			m_vForcus = forcuspoint[4];
			break;
		}
		Stagecamerachange = true;
	}
	switch (Stagenumber) {
	case 0:
		switch (cameranumber)
		{
		case 0:
		{
			PosCamera1Move(moveposPoint, pospoint[0]);
			if (posfixedflag)
			{
				m_vPos = moveposPoint;
			}

			if (posfixedflag == true)
			{
				cameranumber = 1;
				forcusfixedflag = false;
				posfixedflag = false;
				m_vPos = pospoint[1];
				m_vForcus = forcuspoint[2];
			}

			break;
		}
		case 1:
		{
			FocusCamera2Move(forcuspoint[3], forcuspoint[2]);
			if (forcusfixedflag)
			{
				m_vForcus = forcuspoint[3];
			}

			break;
		}
		}
		if ((Input::Mouse::Push(MOUSE_INPUT_RIGHT) || Input::Key::Push(KEY_INPUT_ESCAPE) || Input::Control::Push(BUTTON_B) || Input::Control::Push(BUTTON_START)))
		{
			playcameraChangeflag = true;
		}
		if (posfixedflag && forcusfixedflag)
		{
			cameramoveFixedFlug = true;
		}
		else
		{
			cameramoveFixedFlug = false;
		}
		break;


		case 5:
			switch (cameranumber)
			{
			case 0:
			{
				FocusCamera1Move(forcuspoint[5], forcuspoint[4]);
				if (forcusfixedflag)
				{
					m_vForcus = forcuspoint[1];
				}

				if (forcusfixedflag == true)
				{
					cameranumber = 1;
					forcusfixedflag = false;
					m_vPos = pospoint[3];
					m_vForcus = forcuspoint[6];
				}

				break;
			}
			case 1:
			{
				FocusCamera2Move(forcuspoint[7], forcuspoint[6]);
				if (forcusfixedflag)
				{
					m_vForcus = forcuspoint[7];
				}

				break;
			}
			}
			if ((Input::Mouse::Push(MOUSE_INPUT_RIGHT) || Input::Key::Push(KEY_INPUT_ESCAPE) || Input::Control::Push(BUTTON_B) || Input::Control::Push(BUTTON_START)))
			{
				playcameraChangeflag = true;
			}
			if (posfixedflag && forcusfixedflag)
			{
				cameramoveFixedFlug = true;
			}
			else
			{
				cameramoveFixedFlug = false;
			}
			break;


			default:
				switch (cameranumber)
				{
				case 0:
				{
					FocusCamera1Move(forcuspoint[5], forcuspoint[4]);
					if (forcusfixedflag)
					{
						m_vForcus = forcuspoint[1];
					}

					if (forcusfixedflag == true)
					{
						cameranumber = 1;
						forcusfixedflag = false;
						m_vPos = pospoint[3];
						m_vForcus = forcuspoint[6];
					}

					break;
				}
				case 1:
				{

					FocusCamera2Move(forcuspoint[7], forcuspoint[6]);
					if (forcusfixedflag)
					{
						m_vForcus = forcuspoint[7];
					}

					break;
				}
				}
				if ((Input::Mouse::Push(MOUSE_INPUT_RIGHT) || Input::Key::Push(KEY_INPUT_ESCAPE) || Input::Control::Push(BUTTON_B) || Input::Control::Push(BUTTON_START)))
				{
					playcameraChangeflag = true;
				}
				if (posfixedflag && forcusfixedflag)
				{
					cameramoveFixedFlug = true;
				}
				else
				{
					cameramoveFixedFlug = false;
				}
				break;
	}

	
	SetCameraPositionAndTargetAndUpVec(m_vPos, m_vForcus, m_vUp);
}


//更新したデータを反映させる
void StartCamera::Update()
{
	//DxLibの方にカメラを更新
	//SetCameraPositionAndAngle(m_vPos, m_vRot.x, m_vRot.y, m_vRot.y);
}

//更新したデータを反映させる
void StartCamera::FocusCamera1Move(VECTOR focus1, VECTOR focus2)
{
	if (((m_vForcus.x >= focus1.x + focus_error ||
		m_vForcus.x <= focus1.x - focus_error) ||
		(m_vForcus.y >= focus1.y + focus_error ||
			m_vForcus.y <= focus1.y - focus_error) ||
		(m_vForcus.z >= focus1.z + focus_error ||
			m_vForcus.z <= focus1.z - focus_error)) && forcusfixedflag == false)
	{
		if (m_vForcus.x > focus1.x)
		{
			if ((focus2.x - focus1.x) > 0)
				m_vForcus.x = m_vForcus.x - ((focus2.x - focus1.x) / scenemove);
			else
				m_vForcus.x = m_vForcus.x + ((focus2.x - focus1.x) / scenemove);
		}
		else
		{
			if ((focus2.x - focus1.x) > 0)
				m_vForcus.x = m_vForcus.x + ((focus2.x - focus1.x) / scenemove);
			else
				m_vForcus.x = m_vForcus.x - ((focus2.x - focus1.x) / scenemove);
		}
		if (m_vForcus.y < focus1.y)
		{
			if ((focus2.y - focus1.y) > 0)
				m_vForcus.y = m_vForcus.y - ((focus2.y - focus1.y) / scenemove);
			else
				m_vForcus.y = m_vForcus.y + ((focus2.y - focus1.y) / scenemove);
		}
		else
		{
			if ((focus2.y - focus1.y) > 0)
				m_vForcus.y = m_vForcus.y + ((focus2.y - focus1.y) / scenemove);
			else
				m_vForcus.y = m_vForcus.y - ((focus2.y - focus1.y) / scenemove);
		}
		if (m_vForcus.z > focus1.z)
		{
			if ((focus2.z - focus1.z) > 0)
				m_vForcus.z = m_vForcus.z - ((focus2.z - focus1.z) / scenemove);
			else
				m_vForcus.z = m_vForcus.z + ((focus2.z - focus1.z) / scenemove);
		}
		else
		{
			if ((focus2.z - focus1.z) > 0)
				m_vForcus.z = m_vForcus.z + ((focus2.z - focus1.z) / scenemove);
			else
				m_vForcus.z = m_vForcus.z - ((focus2.z - focus1.z) / scenemove);
		}
	}
	else
	{
		forcusfixedflag = true;
	}
}

//更新したデータを反映させる
void StartCamera::FocusCamera2Move(VECTOR focus1, VECTOR focus2)
{
	if (((m_vForcus.x >= focus1.x + focus_error ||
		m_vForcus.x <= focus1.x - focus_error) ||
		(m_vForcus.y >= focus1.y + focus_error ||
			m_vForcus.y <= focus1.y - focus_error) ||
		(m_vForcus.z >= focus1.z + focus_error ||
			m_vForcus.z <= focus1.z - focus_error)) && forcusfixedflag == false)
	{
		if (m_vForcus.x > focus1.x)
		{
			if((focus2.x - focus1.x)>0)
			m_vForcus.x = m_vForcus.x - ((focus2.x - focus1.x) / scenemove);
			else
			m_vForcus.x = m_vForcus.x + ((focus2.x - focus1.x) / scenemove);
		}
		else
		{
			if ((focus2.x - focus1.x) > 0)
			m_vForcus.x = m_vForcus.x + ((focus2.x - focus1.x) / scenemove);
			else
			m_vForcus.x = m_vForcus.x - ((focus2.x - focus1.x) / scenemove);
		}
		if (m_vForcus.y < focus1.y)
		{
			if ((focus2.y - focus1.y) > 0)
			m_vForcus.y = m_vForcus.y - ((focus2.y - focus1.y) / scenemove);
			else
			m_vForcus.y = m_vForcus.y + ((focus2.y - focus1.y) / scenemove);
		}
		else
		{
			if ((focus2.y - focus1.y) > 0)
			m_vForcus.y = m_vForcus.y + ((focus2.y - focus1.y) / scenemove);
			else
			m_vForcus.y = m_vForcus.y - ((focus2.y - focus1.y) / scenemove);
		}
		if (m_vForcus.z > focus1.z)
		{
			if ((focus2.z - focus1.z)  > 0)
			m_vForcus.z = m_vForcus.z - ((focus2.z - focus1.z) / scenemove);
			else
			m_vForcus.z = m_vForcus.z + ((focus2.z - focus1.z) / scenemove);
		}
		else
		{
			if ((focus2.z - focus1.z) > 0)
			m_vForcus.z = m_vForcus.z + ((focus2.z - focus1.z) / scenemove);
			else
			m_vForcus.z = m_vForcus.z - ((focus2.z - focus1.z) / scenemove);
		}
	}
	else
	{
		forcusfixedflag = true;
		playcameraChangeflag = true;
	}
}

//更新したデータを反映させる
void StartCamera::PosCamera1Move(VECTOR pos1, VECTOR pos2)
{
	if (((m_vPos.x >= pos1.x + focus_error ||
		m_vPos.x <= pos1.x - focus_error) ||
		(m_vPos.y >= pos1.y + focus_error ||
			m_vPos.y <= pos1.y - focus_error) ||
		(m_vPos.z >= pos1.z + focus_error ||
			m_vPos.z <= pos1.z - focus_error)) && posfixedflag == false)
	{
		if (m_vPos.x > pos1.x)
		{
			m_vPos.x = m_vPos.x - ((pos2.x - pos1.x) / scenemove);
		}
		else
		{
			m_vPos.x = m_vPos.x + ((pos2.x - pos1.x) / scenemove);
		}
		if (m_vPos.y < pos1.y)
		{
			m_vPos.y = m_vPos.y - ((pos2.y - pos1.y) / scenemove);
		}
		else
		{
			m_vPos.y = m_vPos.y + ((pos2.y - pos1.y) / scenemove);
		}
		if (m_vPos.z > pos1.z)
		{
			m_vPos.z = m_vPos.z - ((pos2.z - pos1.z) / scenemove);
		}
		else
		{
			m_vPos.z = m_vPos.z + ((pos2.z - pos1.z) / scenemove);
		}
	}
	else
	{
		posfixedflag = true;
	}
}