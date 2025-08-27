#include "Cart.h"
#include <math.h>
#include "../Input/Input.h"
#include "../system/Data.h"

//定義関連
static const char MINECART_MODEL_PATH[] =
{ "model/torocco/cart.mv1" };
static const char KEY_MODEL_PATH1[] =
{ "model/field/key_demo1.mv1" };

static const char KEY_MODEL_PATH2[] =
{ "model/field/key_demo2.mv1" };

static const char KEY_MODEL_PATH3[] =
{ "model/field/key3.mv1" };

static const char FLAG_MODEL_PATH[] =
{ "model/field/flag.mv1" };

static const float ROTATE_SPEED = 0.1f;
static const float MOVE_SPEED = 1.0f;


void CCart::HealthExec(int stagenumber)
{
	if (stagenumber != 1)
	{ 
		if (m_fHealth > m_fMaxHealth)
		{
			m_fHealth -= m_fOverHealth_Amount_decrease;//体力は最大体力を超えた場合に、少しづつ体力が減少していく
			if (m_isDamageflag == true)
			{
				m_isDamageflag = false;//その間、ダメージを受けた際のヒットストップが起こらなくなる
			}
		}

		if (m_isDamageflag == true)
		{
			m_fMovecount++;
			
				
			if (m_fMovecount >= m_fHit_Stop)//敵の攻撃を食らった一秒後、ヒットストップを解除
			{
				m_fMovecount = 0.0f;
				m_isDamageflag = false;
			}
		}
		if (m_fHealth < 0.0f)
		{
			m_fHealth = 1.0f;//体力がなくなった後、ムービーのフラグを立てて、ムービーのために一瞬体力を残す
			m_iAnimID = MINECART_STATE_BOMB;
			m_isGameoverCameraflag = true;
		}
	}
	else
	{
		m_fHealth = m_fMaxHealth;//特殊なステージ(チュートリアル、休憩室)以外体力は減少しない
	}
}

void CCart::NormalExec(bool HitField, bool Gimicflag, bool Gimicflag2, bool Gimicflag2_2, bool P_button ,int stagenumber)
{
	CData& data = CData::get_instance();
	m_isHitfield = HitField;
	VECTOR subvec;
	float fspd = 0.6f;
	//ステージの大きさによってトロッコの速度を変更
	switch (stagenumber)
	{
	case 0:
		fspd = 0.6f;
		if (m_isDamageflag == true)
		{
			fspd = m_fWalkSpeed[0];
		}
		if (m_fHealth > m_fMaxHealth)
		{
			fspd = m_fDashSpeed[0];
		}
		break;
	case 2:
		fspd = 0.9f;
		if (m_isDamageflag == true)
		{
			fspd = m_fWalkSpeed[1];
		}
		if (m_fHealth > m_fMaxHealth)
		{
			fspd = m_fDashSpeed[1];
		}
		break;
	default:
		fspd = 0.6f;
		if (m_isDamageflag == true)
		{
			fspd = m_fWalkSpeed[0];
		}
		if (m_fHealth > m_fMaxHealth)
		{
			fspd = m_fDashSpeed[0];
		}
		break;
	}
	

	subvec = VSub(m_vMovepoint[m_iMoveP], m_vPos);

	float fLength = 5000.0f;
	if (m_vPos.y < -fLength)
	{
		if (m_iMoveP != 0)
		{
			m_vPos = m_vMovepoint[m_iMoveP - 1];
			m_vPos.y += 200;
		}
		else
		{
			m_vPos = m_vMovepoint[m_iMoveP];
			m_vPos.y += 200;
		}
	}

	if (m_iMoveP != 6)
	{
		m_fAngle = atan2(subvec.x, subvec.z);
	}
	if (m_vPos.z - 3.0f <= m_vMovepoint[m_iMoveP].z &&
		m_vPos.z + 3.0f >= m_vMovepoint[m_iMoveP].z &&
		m_vPos.x - 3.0f <= m_vMovepoint[m_iMoveP].x &&
		m_vPos.x + 3.0f >= m_vMovepoint[m_iMoveP].x)
	{
		if (m_iMoveP != 6)
		{
			m_iMoveP++;
		}
	}
	if (stagenumber != 1)
	{
		if (m_iAnimID != MINECART_STATE_BOMB)
		{
			if (m_iMoveP != 6)
			{
				switch (stagenumber)
				{
				case 0:
					if (((-100.0f >= m_vPos.z && -105.0f <= m_vPos.z) && m_iMoveP == 4 && Gimicflag == false)||
						((-500.0f >= m_vPos.z && -505.0f <= m_vPos.z) && m_iMoveP == 3 && Gimicflag == false))
					{
						m_isRouteflag = true;
						m_fRoutetime = m_fMaxroutetime;
					}
					else
					{
						// 敵からプレイヤーへのベクトルを求める
						m_vV1.x = m_vPos.x - m_vMovepoint[m_iMoveP].x;
						m_vV1.y = m_vPos.y - m_vMovepoint[m_iMoveP].y;
						m_vV1.z = m_vPos.z - m_vMovepoint[m_iMoveP].z;


						// 上記ベクトルと速度から進行方向のどちら側にプレイヤーがいるか調べる
						float fCrossZ;
						VECTOR vSpd; //敵の移動速度
						vSpd.x = cosf(DEG_TO_RAD(m_vRot.y));
						vSpd.y = sinf(DEG_TO_RAD(m_vRot.y));
						vSpd.z = sinf(DEG_TO_RAD(m_vRot.y));
						fCrossZ = m_vV1.x * vSpd.z - m_vV1.z * vSpd.x;


						// 回転する方向を決める
						if (fCrossZ < 0.0f)
							m_vRot.y += -5.0f;
						else if (fCrossZ >= 0.0f)
							m_vRot.y += 5.0f;
						// 速度を回転させる
						vSpd.x = cosf(DEG_TO_RAD(m_vRot.y));
						vSpd.z = sinf(DEG_TO_RAD(m_vRot.y));
						// 現在座標に速度を加算する
						m_vPos.x += vSpd.x * fspd;
						m_vPos.z += vSpd.z * fspd;
						m_iAnimID = MINECART_STATE_NORMAL;
					}
					break;
				case 2:
					if ((m_iMoveP == 1 && Gimicflag2 == false) || (m_iMoveP == 3 && Gimicflag2_2 == false) || (m_iMoveP == 5 && P_button == false))
					{
						m_isRouteflag = true;
						m_fRoutetime = m_fMaxroutetime;
						//メモ　何らかの説明用テキストを説明するフラグを入れるかも？
					}
					else
					{
						// 敵からプレイヤーへのベクトルを求める
						m_vV1.x = m_vPos.x - m_vMovepoint[m_iMoveP].x;
						m_vV1.y = m_vPos.y - m_vMovepoint[m_iMoveP].y;
						m_vV1.z = m_vPos.z - m_vMovepoint[m_iMoveP].z;


						// 上記ベクトルと速度から進行方向のどちら側にプレイヤーがいるか調べる
						float fCrossZ;
						VECTOR vSpd; //敵の移動速度
						vSpd.x = cosf(DEG_TO_RAD(m_vRot.y));
						vSpd.y = sinf(DEG_TO_RAD(m_vRot.y));
						vSpd.z = sinf(DEG_TO_RAD(m_vRot.y));
						fCrossZ = m_vV1.x * vSpd.z - m_vV1.z * vSpd.x;


						// 回転する方向を決める
						if (fCrossZ < 0.0f)
							m_vRot.y += -5.0f;
						else if (fCrossZ >= 0.0f)
							m_vRot.y += 5.0f;
						// 速度を回転させる
						vSpd.x = cosf(DEG_TO_RAD(m_vRot.y));
						vSpd.z = sinf(DEG_TO_RAD(m_vRot.y));
						// 現在座標に速度を加算する
						m_vPos.x += vSpd.x * fspd;
						m_vPos.z += vSpd.z * fspd;
						m_iAnimID = MINECART_STATE_NORMAL;
						break;
					}
					if (m_iMoveP == 3)
					{
						m_isStage2_movefield2_online_flag = true;
					}
				case 5:
					if (m_isTutorialTargetflag == true)
					{
						// 敵からプレイヤーへのベクトルを求める
						m_vV1.x = m_vPos.x - m_vMovepoint[m_iMoveP].x;
						m_vV1.y = m_vPos.y - m_vMovepoint[m_iMoveP].y;
						m_vV1.z = m_vPos.z - m_vMovepoint[m_iMoveP].z;


						// 上記ベクトルと速度から進行方向のどちら側にプレイヤーがいるか調べる
						float fCrossZ;
						VECTOR vSpd; //敵の移動速度
						vSpd.x = cosf(DEG_TO_RAD(m_vRot.y));
						vSpd.y = sinf(DEG_TO_RAD(m_vRot.y));
						vSpd.z = sinf(DEG_TO_RAD(m_vRot.y));
						fCrossZ = m_vV1.x * vSpd.z - m_vV1.z * vSpd.x;


						// 回転する方向を決める
						if (fCrossZ < 0.0f)
							m_vRot.y += -5.0f;
						else if (fCrossZ >= 0.0f)
							m_vRot.y += 5.0f;
						// 速度を回転させる
						vSpd.x = cosf(DEG_TO_RAD(m_vRot.y));
						vSpd.z = sinf(DEG_TO_RAD(m_vRot.y));
						// 現在座標に速度を加算する
						m_vPos.x += vSpd.x * fspd;
						m_vPos.z += vSpd.z * fspd;
						m_iAnimID = MINECART_STATE_NORMAL;
					}
					break;
				}


			}
			else
			{
				if (CSoundManager::IsPlay(CSoundManager::SOUNDID_BGM_CLEAR) == false)
					CSoundManager::Play(CSoundManager::SOUNDID_BGM_CLEAR, CSoundManager::TYPE_BGM);
				if (m_iMoveP == 6)
				{
					if (stagenumber != 5)
					{
						if (m_isGoalmovieflag == false)
						{
							m_isGoalmovieflag = true;
							if (CSoundManager::IsPlay(CSoundManager::SOUNDID_SE_GETKEY) == false)
								CSoundManager::Play(CSoundManager::SOUNDID_SE_GETKEY, CSoundManager::TYPE_SE);
							m_vPos.x = m_vMovepoint[5].x - 24.3f;
							m_vPos.z = m_vMovepoint[5].z + 39.0f;
							m_vRot.y = -1.18f;
						}

						if (m_fMoviecount <= 120.0f && m_fMoviecount >= 60.0f)
						{
							m_vMovepoint[5].y++;
						}
						else if (m_fMoviecount > 120.0f)
						{
							m_vMovepoint[5].x = m_vClearPoint.x+50.0f;
							if (m_vMovepoint[5].y > m_vClearPoint.y)
							{
								m_vMovepoint[5].y--;
							}

						}
						CEffekseerCtrl::StopAll();
						if (m_fMoviecount < m_fMoveMaxcount && m_isGoalmovieflag == true)
						{
							m_fMoviecount++;
							if (m_fMoviecount >= 3.0f * 60.0f && m_fMoviecount < m_fIrisOutstartTime * 60.0f)
							{
								if (Input::Key::Push(KEY_INPUT_RETURN) || Input::Control::Push(BUTTON_B))//デバッグ用
								{
									m_fMoviecount = m_fIrisOutstartTime * 60.0f;
								}
							}
							if (m_fMoviecount >= m_fIrisOutstartTime * 60.0f)
							{
								data.SetIrisOutflag(true);
							}
						}
						else
						{
							data.SetStageClearFlag(true);
						}
						if (m_isGoalmovieflag)
						{
							m_iAnimID = MINECART_STATE_CLEAR;
						}
					}
				}
			}

		}
	}
	else
	{
		m_iMoveP = 0;

		MV1SetPosition(m_iHndl, m_vDefaultPos);
	}
	if (data.GetStageClearFlag() == true)
	{
		if (Input::Key::Push(KEY_INPUT_RETURN) || Input::Control::Push(BUTTON_B))//デバッグ用
		{
			data.SetStageClearFlag(false);
		}
	}
	if (m_isHitfield == true)
	{
		m_fGspeed = 0.0f;
	}
	if (m_fGspeed >= 15.0f)//一応ステージ外すり抜け＆詰み対策に
	{
		m_fGspeed = 15.0f;
	}
	m_fGspeed += 0.1f;
	m_vPos.y -= (m_fGravity + m_fGspeed);
}

//コンストラクタ
CCart::CCart()
{
	//ひとまず初期化
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&m_vKey_rot, 0, sizeof(VECTOR));
	memset(&m_vRot, 0, sizeof(VECTOR));
	memset(&m_vDefaultPos, 0, sizeof(VECTOR));
	memset(&m_vV1, 0, sizeof(VECTOR));
	m_iHndl = -1;
	m_fRadius = MINECART_RADIUS;
	m_isActive = true;
	m_isDamageflag = false;
	m_fHealth = m_fMaxHealth;
	m_fMovecount = 0.0f;
	m_fGravity = 0.1f;
	m_iMoveP = 0;
	m_fGspeed = 0.0f;
	m_isHitfield = false;
	for (int i = 0; i < 2; i++)
	{
		m_iKey_hndl[i] = -1;
	}
	m_iEfhndl = -1;
	m_iEfnum = -1;
	m_iAnimID = MINECART_STATE_NORMAL;
	m_isGoalmovieflag = false;
}
//デストラクタ
CCart::~CCart()
{
	Delete();
	Exit();
}

//初期化
void CCart::Init()
{
	CData& data = CData::get_instance();
	//ひとまず安全そうな値を入れておく
	Init(VGet(0.0f, 0.0f, 0.0f), VGet(0.0f, 0.0f, 0.0f));
	//ひとまず初期化
	memset(&m_vPos, 0, sizeof(VECTOR));
	m_vPos = { 0.0,0.0,50.0 };
	memset(&m_vRot, 0, sizeof(VECTOR));
	memset(&m_vV1, 0, sizeof(VECTOR));
	m_iFlag_hndl = -1;
	m_iHndl = -1;
	m_fRadius = MINECART_RADIUS;
	m_isActive = true;
	m_isTutorialTargetflag = false;
	m_isDamageflag = false;
	m_fHealth = m_fMaxHealth;
	m_fMovecount = 0.0f;
	m_fGravity = 0.1f;
	m_iMoveP = 0;
	m_fGspeed = 0.0f;
	m_isHitfield = false;
	m_isGameoverCameraflag = false;
	m_iEfhndl = -1;
	m_iEfnum = -1;
	data.SetIrisOutflag(false);
	for (int i = 0; i < 2; i++)
	{
		m_iKey_hndl[i] = -1;
	}
	m_isStage2_movefield2_online_flag = false;
	m_iAnimID = MINECART_STATE_NORMAL;
	m_isBomb_animation_end_flag = false;
	m_isGoalmovieflag = false;
	m_fMoviecount = 0.0f;
	m_isRouteflag = true;
	m_fRoutetime = m_fMaxroutetime;
	m_isPointUpdateflag = false;
	m_fSearchRadius = m_fMaxSearchRadius;
}

//初期化
void CCart::Init(VECTOR vPos, VECTOR vRot)
{
	m_vPos = vPos;
	m_vRot = vRot;
}

//データ関連のロード
void CCart::Load()
{
	if (m_iHndl == -1)
	{
		m_iHndl = MV1LoadModel(MINECART_MODEL_PATH);
	}
	if (m_iKey_hndl[0] == -1)
	{
		m_iKey_hndl[0] = MV1LoadModel(KEY_MODEL_PATH1);
	}
	if (m_iKey_hndl[1] == -1)
	{
		m_iKey_hndl[1] = MV1LoadModel(KEY_MODEL_PATH2);
	}
	//if (m_iKey_hndl[2] == -1)
	//{
	//	m_iKey_hndl[2] = MV1LoadModel(KEY_MODEL_PATH3);
	//}
	if (m_iFlag_hndl == -1)
	{
		m_iFlag_hndl = MV1LoadModel(FLAG_MODEL_PATH);
	}
	m_vPos.y += 20.0f;
	// アニメーションの関連付け
	StartAnimation(m_iHndl, m_iAnimID, 0.25f);
	m_iID[EFFECT_GOAL] = CEffekseerCtrl::LoadData("data/effect2/goal.efk");
	m_iID[EFFECT_DAMAGE] = CEffekseerCtrl::LoadData("data/effect3/cart_damage.efk");
}

//データ関連の破棄
void CCart::Delete()
{
	if (m_iHndl != -1)
	{
		MV1DeleteModel(m_iHndl);
		m_iHndl = -1;
	}
	for(int index=0;index<2;index++)
	if (m_iKey_hndl[index] != -1)
	{
		MV1DeleteModel(m_iKey_hndl[index]);
		m_iKey_hndl[index] = -1;
	}
	if (m_iFlag_hndl != -1)
	{
		MV1DeleteModel(m_iFlag_hndl);
		m_iFlag_hndl = -1;
	}
}
//終了処理
void CCart::Exit()
{
	Init(VGet(0.0f, 0.0f, 0.0f), VGet(0.0f, 0.0f, 0.0f));
	//ひとまず初期化
	memset(&m_vPos, 0, sizeof(VECTOR));
	m_vPos = { 0.0,0.0,50.0 };
	memset(&m_vRot, 0, sizeof(VECTOR));
	memset(&m_vV1, 0, sizeof(VECTOR));
	m_iHndl = -1;
	m_fRadius = MINECART_RADIUS;
	m_isActive = true;
	m_isDamageflag = false;
	m_fHealth = m_fMaxHealth;
	m_fMovecount = 0.0f;
	m_fGravity = 0.1f;
	m_iMoveP = 0;
	m_fGspeed = 0.0f;
	m_isHitfield = false;
	m_isBomb_animation_end_flag = false;
	for (int i = 0; i < 2; i++)
	{
		m_iKey_hndl[i] = -1;
	}
	m_isStage2_movefield2_online_flag = false;
	m_isGameoverCameraflag = false;
	m_iEfhndl = -1;
	m_iEfnum = -1;
	m_isGoalmovieflag = false;
	m_fMoviecount = 0.0f;
	m_isRouteflag = true;
	m_fRoutetime = -1;
	m_isPointUpdateflag = false;
	m_fSearchRadius = -1;

	Delete();
}

void CCart::Step(bool GetHitfield, bool Gimicflag, bool Gimicflag2, bool Gimicflag2_2, bool P_button)
{
	CData& data = CData::get_instance();
	if (m_isRouteflag == true)
	{
		if (m_fRoutetime >= 0.0f)//左上の誘導テキストが表示されているときm_fRoutetimeをマイナス
		{
			m_fRoutetime--;
		}
		else//表示時間が終了したらフラグを切る
		{
			m_isRouteflag = false;
			m_fRoutetime = m_fMaxroutetime;
		}
	}

	if (m_isGoalmovieflag == false)
	{
		if(m_isPointUpdateflag==false)
		switch (data.Getstagenumber())//ステージによって移動地点を設定
		{
		case 0:
			m_vMovepoint[0] = { -570,20,0 };
			m_vMovepoint[1] = { -710,20,-200 };
			m_vMovepoint[2] = { -710,110,-500 };
			m_vMovepoint[3] = { -950,110,-500 };
			m_vMovepoint[4] = { -950,167,-100 };
			m_vMovepoint[5] = { -950,162, 140 };
			break;
		case 2:
			m_vMovepoint[0] = { -1184,0,0 };
			m_vMovepoint[1] = { -2611,0,0 };
			m_vMovepoint[2] = { -3384,0,-200 };
			m_vMovepoint[3] = { -4000,0,-200 };
			m_vMovepoint[4] = { -4347,0,76 };
			m_vMovepoint[5] = { -5382,394, -0.9f };
			break;
		case 5:
			m_vPos = { -1141.5f, 72.0f, 10.0f };
			m_vMovepoint[0] = { -1274.8f,0,-16 };
			m_vMovepoint[1] = { -1394.5f,0,-16 };
			m_vMovepoint[2] = { -1487.3f,0,-16 };
			m_vMovepoint[3] = { -1574.5f,0,-16 };
			m_vMovepoint[4] = { -1638.5f,0,-16 };
			m_vMovepoint[5] = { -1692,152.5f, -16 };
			m_fHealth = m_fMaxHealth / 2;
			break;
		default:
			m_fHealth = m_fMaxHealth / 2;
			break;
		}
		m_vClearPoint = m_vMovepoint[5];
		m_isPointUpdateflag = true;
	}

	if (m_iEfhndl == -1)
	{
		if (m_iMoveP != 6)
		{
			if (data.Getstagenumber() != 5&& data.Getstagenumber() != 1)
			{//チュートリアル以外ではゴール地点にエフェクトを表示（ゴールについた場合、エフェクトを切る）
				m_iEfhndl = CEffekseerCtrl::Request(m_iID[EFFECT_GOAL], m_vMovepoint[5], true);
				m_iEfnum = EFFECT_GOAL;
			}
		}
	}

	NormalExec(GetHitfield,Gimicflag, Gimicflag2, Gimicflag2_2, P_button, data.Getstagenumber());

	if (m_isActive)
	{
		HealthExec(data.Getstagenumber());
	}
	if (m_iBefanimId != m_iAnimID)
		switch (m_iAnimID)
		{
		case MINECART_STATE_NORMAL:
			if (m_iMoveP != 6)
			{
				StartAnimation(m_iHndl, 0, 0.8f);
			}
			break;
		case MINECART_STATE_CLEAR:
			if (m_iMoveP == 6)
			{
				StartAnimation(m_iHndl, 1, 0.4f);
			}
			break;
		case MINECART_STATE_BOMB:
			if (m_iMoveP != 6)
			{
				StartAnimation(m_iHndl, 2, 0.4f);
			}
			break;
		}
	m_iBefanimId = m_iAnimID;

		switch (data.Getstagenumber())
		{
		case 0:
			MV1SetPosition(m_iKey_hndl[0], m_vMovepoint[5]);
			MV1SetScale(m_iKey_hndl[0], VGet(0.15f, 0.15f, 0.15f));
			break;
		case 1:

			break;
		case 2:
			MV1SetPosition(m_iKey_hndl[1], m_vMovepoint[5]);
			MV1SetScale(m_iKey_hndl[1], VGet(0.15f, 0.15f, 0.15f));
			break;
		case 3:
			//MV1SetPosition(m_iKey_hndl[2], m_vMovepoint[5]);
			//MV1SetScale(m_iKey_hndl[2], VGet(0.15f, 0.15f, 0.15f));
		case 5:
			MV1SetPosition(m_iFlag_hndl, m_vMovepoint[5]);
			
			break;
		}
}

void CCart::Update(int stagenumber)
{
	if (m_iEfhndl != -1)
	{
		if (stagenumber != 5 && CEffekseerCtrl::IsActive(m_iEfhndl) == true)
		{
			CEffekseerCtrl::SetPosition(m_iEfhndl, m_vMovepoint[5]);
		}
		if (m_iEfnum == EFFECT_DAMAGE&&CEffekseerCtrl::IsActive(m_iEfhndl)==true)
		{
			CEffekseerCtrl::SetPosition(m_iEfhndl, m_vPos);
		}
	}
	if (m_iMoveP == 6)
	{
		MV1SetRotationXYZ(m_iHndl, m_vRot);
	}
	else
	{
		MV1SetRotationXYZ(m_iHndl, VGet(0.0f, m_fAngle + DX_PI_F, 0.0f));
	}
	MV1SetPosition(m_iHndl, m_vPos);

	UpdateAnimation(m_iHndl);
}

//描画処理
void CCart::Draw(int stagenumber)
{

	if (stagenumber != 1)
	{
		switch (stagenumber)
		{
		case 0:
			MV1DrawModel(m_iKey_hndl[0]);
			MV1SetRotationXYZ(m_iKey_hndl[0], m_vKey_rot);
		
			break;
		case 2:
			MV1DrawModel(m_iKey_hndl[1]);
			MV1SetRotationXYZ(m_iKey_hndl[1], m_vKey_rot);
			break;
		case 3:
			//MV1DrawModel(m_iKey_hndl[2]);
			//MV1SetRotationXYZ(m_iKey_hndl[2], m_vKey_rot);
			break;
		case 5:
			MV1DrawModel(m_iFlag_hndl);
			MV1SetPosition(m_iFlag_hndl, m_vMovepoint[5]);
			break;
		}
		MV1DrawModel(m_iHndl);
		if (m_vKey_rot.y < 6.28f)
		{
			m_vKey_rot.y += 0.12f;
		}
		else
		{
			m_vKey_rot.y = 0.0f;
		}
		if (m_isActive)
		{
			MV1DrawModel(m_iHndl);
			MV1SetScale(m_iHndl, VGet(0.075f, 0.075f, 0.075f));
		}
	}
	CEffekseerCtrl::Draw();
}

void CCart::StartAnimation(int ModelHdl, int AnimeIndex, float AddTime) {
	if (m_iAnimeId != -1) {
		// アニメーション中のm_iAnimeIdをデタッチ
		MV1DetachAnim(ModelHdl, m_iAnimeId);
		m_iAnimeId = -1;
	}

	// 再生させたいアニメーションをアタッチ
	m_iAnimeId = MV1AttachAnim(ModelHdl, AnimeIndex);

	// 再生時間を初期化
	m_fAnim_CurrentTime = 0.0f;
	m_fAnim_AddTime = AddTime;
	m_fAnim_MaxTime = MV1GetAnimTotalTime(ModelHdl, AnimeIndex);
}

void CCart::UpdateAnimation(int ModelHdl) {
	m_fAnim_CurrentTime += m_fAnim_AddTime;
	// アニメーションの再生時間を超える場合は時間を初期化
	if (m_fAnim_CurrentTime > m_fAnim_MaxTime) {
		if (m_iAnimID != MINECART_STATE_BOMB) {
			m_fAnim_CurrentTime = 0.0f;
		}
		else
		{
			m_isBomb_animation_end_flag = true;
			m_isActive = false;
		}
	}
	if (m_fAnim_CurrentTime >= 35.5&& m_iAnimID == MINECART_STATE_BOMB)
	{
		if(CSoundManager::IsPlay(CSoundManager::SOUNDID_SE_BOMB)==false)
		CSoundManager::Play(CSoundManager::SOUNDID_SE_BOMB, CSoundManager::TYPE_SE);
		CSoundManager::Stop(CSoundManager::SOUNDID_SE_BUZZER);
	}
	else if(m_iAnimID == MINECART_STATE_BOMB)
	{
		if (CSoundManager::IsPlay(CSoundManager::SOUNDID_SE_BUZZER) == false)
		CSoundManager::Play(CSoundManager::SOUNDID_SE_BUZZER, CSoundManager::TYPE_SE);
	}


	// アニメーション時間をセット
	MV1SetAttachAnimTime(ModelHdl, m_iAnimeId, m_fAnim_CurrentTime);


}
void CCart::ReflectCollision(VECTOR vAddVec)
{
	// オールゼロなら何もしない
	if (vAddVec.x == 0.0f && vAddVec.y == 0.0f && vAddVec.z == 0.0f) return;

	m_vPos = MV1GetPosition(m_iHndl);
	m_vPos = VAdd(m_vPos, vAddVec);
	MV1SetPosition(m_iHndl, m_vPos);
	m_fGravity = 0.0f;	// とりあえず物体にぶつかったら重力を0に
}
void CCart::EnemyHitCalc(bool Angry, float Atkcooltime, float damage)
{
	if (Angry != true && Atkcooltime <= 0.0f)
	{
		m_fMovecount = 0.0f;
		m_fTakeDamage = damage;
		m_fHealth -= m_fTakeDamage;
		m_isDamageflag = true;
		if (CEffekseerCtrl::IsActive(m_iEfhndl) == true && m_iEfnum == EFFECT_DAMAGE)
		{
			CEffekseerCtrl::Stop(m_iEfhndl);
		}
		m_iEfhndl = CEffekseerCtrl::Request(m_iID[EFFECT_DAMAGE], m_vPos, false);
		m_iEfnum = EFFECT_DAMAGE;

	}
}

void CCart::PlayerHitCalc(float materialnum)
{
	if (m_iAnimID != MINECART_STATE_BOMB)
	{
		if (materialnum >= 1.0f)
		{
			if (Input::Key::Push(KEY_INPUT_F) || Input::Control::Push(BUTTON_B))
			{
				m_fHealth += m_fMaxHealPoint;
				CSoundManager::Play(CSoundManager::SOUNDID_SE_MINECART_HEAL, CSoundManager::TYPE_SE);
			}
		}
	}
}

void CCart::MaterialHitCalc()
{
	if (m_iAnimID != MINECART_STATE_BOMB)
	{
		m_fHealth += m_fMaxHealPoint;
		CSoundManager::Play(CSoundManager::SOUNDID_SE_MINECART_HEAL, CSoundManager::TYPE_SE);
	}
}

void CCart::ShotHitCalc(float takedamage)
{
	m_fMovecount = 0.0f;
		m_fTakeDamage = takedamage;
		m_fHealth -= m_fTakeDamage;
		m_isDamageflag = true;
		if (CEffekseerCtrl::IsActive(m_iEfhndl) == true && m_iEfnum == EFFECT_DAMAGE)
		{
			CEffekseerCtrl::Stop(m_iEfhndl);
		}
		m_iEfhndl = CEffekseerCtrl::Request(m_iID[EFFECT_DAMAGE], m_vPos, false);
		m_iEfnum = EFFECT_DAMAGE;

}

void CCart::TutorialTargetCalc()
{
	m_isTutorialTargetflag = true;
}

