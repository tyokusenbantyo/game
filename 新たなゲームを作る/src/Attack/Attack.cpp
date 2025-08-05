#include "DxLib.h"
#include "Attack.h"
#include "../system/PlayData.h"
CAttack::CAttack()
{
	//ひとまず初期化しておく
	memset(&m_vPos, 0, sizeof(VECTOR));
	m_isActive = false;
	m_fRadius = ATTACK_RADIUS;
	m_fDamage = ATTACK_FIRSTDAMAGE;
	memset(&m_v1, 0, sizeof(VECTOR));
}

//デストラクタ
CAttack::~CAttack()
{
	//本来は必要ないけど、念のため
	Exit();
}

//初期化
void CAttack::Init()
{
	memset(&m_vPos, 0, sizeof(VECTOR));
	m_isActive = false;
	m_isActive2 = false;
	m_isActive3 = false;
	m_isActiveDash = false;
	m_isActiveThrowAttack = false;
	m_fAngle = 0.0f;
	m_iHndl = -1;
	m_fAttackspeed = m_Maxattackspeed;
}

//終了処理
void CAttack::Exit()
{
	//モデルハンドル解放
	if (m_iHndl != -1)
	{
		MV1DeleteModel(m_iHndl);
		m_iHndl = -1;
	}
}

//データロード
void CAttack::Load(int iMdlHndl)
{
	if (m_iHndl == -1)
	{
		m_iHndl = MV1DuplicateModel(iMdlHndl);
		MV1SetScale(m_iHndl, VGet(0.035f, 0.035f, 0.035f));
	}
}

//描画処理
void CAttack::Draw()
{
	
		if (m_isActiveThrowAttack)
		{
			MV1DrawModel(m_iHndl);
		}
		
}

//毎フレーム呼ぶ処理
void CAttack::Step(int PLevel, bool DashAttackflag, VECTOR PlayerPos, bool ThrowAttackflag)
{
	CPlayData& playdata = CPlayData::get_instance();
	m_iAttacklevel = PLevel;
	m_isDashAttackFlug = DashAttackflag;
	m_vPlayer_Pos = PlayerPos;
	m_isThrowAttackFlug = ThrowAttackflag;
	if (m_isActiveThrowAttack == true)
	{
		if (m_fAngle >= -DX_PI_F*2)
		{
			m_fAngle -= 0.4f;
		}
		else
		{
			m_fAngle = 0.0f;
		}
		if (CSoundManager::IsPlay(CSoundManager::SOUNDID_SE_SWORDTHROW) == false)
		{
			CSoundManager::Play(CSoundManager::SOUNDID_SE_SWORDTHROW, CSoundManager::TYPE_SE);
		}

		m_vAttack_Rot.x *= m_fAttackspeed;
		m_vAttack_Rot.z *= m_fAttackspeed;

		if (m_fAttackspeed <= 0.9f)
		{
			m_isReberthflag = true;
		}

		if (m_isReberthflag == false)
		{
			m_fAttackspeed -= 0.2f;
			m_vPos = VAdd(m_vPos, m_vAttack_Rot);
		}
		else
		{

			m_fAttackspeed += 0.007f;
			//プレイヤーから攻撃方向のベクトルを求める
			m_v1.x = m_vPos.x - PlayerPos.x;
			m_v1.y = m_vPos.y - PlayerPos.y;
			m_v1.z = m_vPos.z - PlayerPos.z;


			// 上記ベクトルと速度から進行方向を調べる
			float fCrossZ;
			VECTOR vSpd; //剣の移動速度
			vSpd.x = cosf(DEG_TO_RAD(m_vAttack_Rot.y));
			vSpd.y = sinf(DEG_TO_RAD(m_vAttack_Rot.y));
			vSpd.z = sinf(DEG_TO_RAD(m_vAttack_Rot.y));
			fCrossZ = m_v1.x * vSpd.z - m_v1.z * vSpd.x;
			
			
			if (m_fMoveSword >= 2.0f)
			{
				if (fCrossZ < 0.0f)
					m_vAttack_Rot.y += -15.0f;
				else if (fCrossZ >= 0.0f)
					m_vAttack_Rot.y += 15.0f;
			}
			else
			{
				if (fCrossZ < 0.0f)
					m_vAttack_Rot.y += -10.0f;
				else if (fCrossZ >= 0.0f)
					m_vAttack_Rot.y += 10.0f;
			}
			// 速度を回転させる
			vSpd.x = cosf(DEG_TO_RAD(m_vAttack_Rot.y));
			vSpd.z = sinf(DEG_TO_RAD(m_vAttack_Rot.y));
			vSpd.y = sinf(DEG_TO_RAD(m_vAttack_Rot.y));
			// 現在座標に速度を加算する
				m_vPos.x += vSpd.x * m_fAttackspeed * 3;
				m_vPos.z += vSpd.z * m_fAttackspeed * 3;

				//投げている最中はy軸の移動量を上げる(直前でジャンプなどで剣が取れない場合を避けるため)
				m_fMoveSword += 0.1f;

				//プレイヤーのｙ軸座標を参照し、剣の座標をプレイヤーに追従するように座標変更
				if (m_vPos.y >= PlayerPos.y + (ATTACK_RADIUS/2))
				{
					m_vPos.y -= m_fMoveSword;
				}
				else
				{
					m_vPos.y += m_fMoveSword;
				}
		}
		
		//座標更新
		MV1SetRotationXYZ(m_iHndl, VGet(0.0f, m_fAngle + DX_PI_F, 0.0f));
		MV1SetPosition(m_iHndl, m_vPos);
	}
	if (m_isActiveDash == true)
	{
		m_vPos.x = m_vPlayer_Pos.x + m_vAttack_Rot.x;
		m_vPos.y = m_vPlayer_Pos.y + m_vAttack_Rot.y;
		m_vPos.z = m_vPlayer_Pos.z + m_vAttack_Rot.z;
	}
	if (m_isActive)
	{
		VECTOR ATKVEC;
		ATKVEC.x =  m_vAttack_Rot.x * playdata.GetAttackforwardspeed();
		ATKVEC.y =  m_vAttack_Rot.y * playdata.GetAttackforwardspeed();
		ATKVEC.z =  m_vAttack_Rot.z * playdata.GetAttackforwardspeed();
		m_vPos = VAdd(m_vPos, ATKVEC);
	}
	if (!m_isActive)return;
	m_fattack_flame += 1.0f;
	
	
	//攻撃持続フレームを超えたら消す
	if (m_fattack_flame >= m_attack_duration)
	{
		m_fattack_flame = 0.0f;
		m_isActive = false;
		m_isActive2 = false;
		m_isActive3 = false;
		m_isActiveDash = false;
		m_fAttackspeed = m_Maxattackspeed;
	}
}

//リクエスト
bool CAttack::RequestAttack(const VECTOR& vPos,const VECTOR& atkrot)
{
	CPlayData& playdata = CPlayData::get_instance();
	//三段攻撃
	if (m_isActive && m_iAttacklevel >= 2 && m_isActive2 == true && m_isActive3 == false)
	{
		m_vPos = vPos;
		m_isActive3 = true;
		m_vAttack_Rot = atkrot;
		m_fattack_flame = -40.0f;
		m_fRadius = 25.0f;
		m_vPos = VAdd(m_vPos, atkrot);
		playdata.Setknockback_power(Maxm_fAttackknockback_power[2]);
		return true;
	}
	//二段攻撃
	if (m_isActive && m_isActive2 ==false && m_isActive3 == false)
	{
		m_vPos = vPos;
		m_isActive2 = true;
		m_vAttack_Rot = atkrot;
		m_fattack_flame = 3.0f;
		m_fRadius = 20.0f;
		playdata.Setknockback_power(Maxm_fAttackknockback_power[1]);
		m_vPos = VAdd(m_vPos, atkrot);

		return true;
	}
	//一段攻撃
	if (m_isActive == false && m_isActive2 == false && m_isActive3 == false&& m_isDashAttackFlug && m_isThrowAttackFlug ==false)
	{
		m_vPos = vPos;
		m_isActiveDash = true;
		m_isActive = true;
		m_vAttack_Rot = atkrot;
		m_fattack_flame = 8.0f;
		m_fRadius = 18.0f;
		playdata.Setknockback_power(Maxm_fAttackknockback_power[0]);
		m_vPos = VAdd(m_vPos, atkrot);

		return true;
	}
	//ダッシュ攻撃
	if (m_isActive == false && m_isActive2 == false && m_isActive3 == false && m_isDashAttackFlug ==false && m_isThrowAttackFlug)
	{
		m_vPos = vPos;
		m_isActiveThrowAttack = true;
		m_isActive = true;
		m_vAttack_Rot = atkrot;
		m_fattack_flame = -1000.0f;
		m_fRadius = 22.0f;
		m_vPos = VAdd(m_vPos, atkrot);
		m_isReberthflag = false;
		m_fAttackspeed = m_Maxattackspeed;
		
		return true;
	}

	//すでに攻撃している
	if (m_isActive&& m_isActiveDash && m_isThrowAttackFlug)return false;
	CSoundManager::Play(CSoundManager::SOUNDID_SE_ATTACK, CSoundManager::TYPE_SE);
	m_vPos = vPos;
	m_isActive = true;
	m_vAttack_Rot = atkrot;
	m_fRadius = ATTACK_RADIUS;
	m_vPos = VAdd(m_vPos,atkrot);
	return true;
}

void CAttack::PlayerHitCalc()
{
	if (m_isReberthflag == true)
	{
		if (m_isActiveThrowAttack == true)
		{
			m_isActiveThrowAttack = false;
			m_fMoveSword = 0.0f;
			m_fattack_flame = m_attack_duration;
			if (CSoundManager::IsPlay(CSoundManager::SOUNDID_SE_SWORDTHROW))
			{
				CSoundManager::Stop(CSoundManager::SOUNDID_SE_SWORDTHROW);
			}
		}
	}
}

void CAttack::EnemyHitCalc()
{
	CPlayData& playdata = CPlayData::get_instance();
	
	//1段攻撃
	if (m_isActive && m_isActive2 == false && m_isActive3 == false)
	{
		playdata.Setknockback_power(Maxm_fAttackknockback_power[0]);
		return;
	}
	if (m_isActive2 && m_isActive3 == false)
	{
		playdata.Setknockback_power(Maxm_fAttackknockback_power[2]);
		return;
	}
	//3段攻撃
	if (m_isActive3)
	{
		playdata.Setknockback_power(Maxm_fAttackknockback_power[1]);
		return;
	}
	//ダッシュ攻撃
	if (m_isActive == false && m_isActive2 == false && m_isActive3 == false && m_isDashAttackFlug == false && m_isThrowAttackFlug)
	{
		playdata.Setknockback_power(Maxm_fAttackknockback_power[3]);
		return;
	}

}
