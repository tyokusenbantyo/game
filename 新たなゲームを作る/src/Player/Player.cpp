#include "Player.h"
#include <math.h>
#include "../Input/Input.h"
#include "../system/Data.h"
#include "../system/PlayData.h"

//定義関連
static const char PLAYR_MODEL_PATH[] =
{ "model/player/p2.mv1" };
static const char SWORD_MODEL_PATH[] =
{ "model/player/sword.mv1" };
static const char MATERIAL_MODEL_PATH[] =
{ "model/material/Material.mv1" };
static const char MATERIAL2_MODEL_PATH[] =
{ "model/material/Material2.mv1" };

static const char MATERIAL3_MODEL_PATH[] =
{ "model/material/Material3.mv1" };

static const char MATERIAL4_MODEL_PATH[] =
{ "model/material/Material4.mv1" };


static const float ROTATE_SPEED = 0.1f;
static const float MOVE_SPEED = 1.0f;


void CPlayer::NormalExec(float getCamRot)
{
	CData& data = CData::get_instance();
	float fspd = 0.0f;
	DINPUT_JOYSTATE control;
	GetJoypadDirectInputState(DX_INPUT_PAD1, &control);

	if (m_attackmoving == false)//攻撃中は向きと移動を固定
	{
		if (Input::Key::Down(KEY_INPUT_LSHIFT) || Input::Control::Down(BUTTON_L2))//シフトを押したらダッシュに切り替え
		{
			switch (data.GetDashType())
			{
			case KeepKeyDash&&PushKeyDash:
				if (Input::Key::Down(KEY_INPUT_MOVE) ||Input::Stick::LDown(STICK_MOVE))
				{
					Dashflag = true;
				}
				else
				{
					Dashflag = false;
				}
				
				break;
			case PushChangeDash:
				if (Input::Key::Push(KEY_INPUT_LSHIFT) || Input::Control::Push(BUTTON_L2))
				if (Dashflag == false)
				{
					Dashflag = true;
				}
				else
				{
					Dashflag = false;
				}
				break;
			default:
				break;
			}
		}
		else//押してないときは速度のレベルを参照した速度に切り替え
		{
			switch (data.GetDashType())
			{
			case KeepKeyDash:
				Dashflag = false;
				break;
			case PushKeyDash:
				if ((Input::Key::Down(KEY_INPUT_MOVE) &&Input::Stick::LDown(STICK_MOVE))== false)
				{
					Dashflag = false;
				}
				break;
			case PushChangeDash:
				break;
			default:
				break;
			}

		}
		DashSpeedExec();
		if (Input::Key::Down(KEY_INPUT_MOVE)||Input::Stick::LDown(STICK_MOVE))
		{
			if (Dashflag == true)
			{
				if (m_shotmode == false)
					animID = PLAYER_RUN;
				else
					animID = PLAYER_MRUN;
			}
			else
			{
				if (m_shotmode == false)
					animID = PLAYER_WALK;
				else
					animID = PLAYER_MWALK;
			}
		}

		if (m_guardmoving == true)//ガード時は移動速度低下
		{
			Dash_spd = 0.8f;
		}


		//キャラクターの移動
		if (CheckHitKey(KEY_INPUT_A) || Input::Stick::LDown(STICK_LEFT))
		{
			m_vRot.y = getCamRot - cPlaycamera.Maxspin / 4.0f;
			if (CheckHitKey(KEY_INPUT_W) || Input::Stick::LDown(STICK_UP))
			{
				m_vRot.y = getCamRot - cPlaycamera.Maxspin / 5.5f;
			}
			if (CheckHitKey(KEY_INPUT_S) || Input::Stick::LDown(STICK_DOWN))
			{
				m_vRot.y = getCamRot - cPlaycamera.Maxspin / 2.5f;
			}

			fspd = -1.0f + Dash_spd;
		}
		if (CheckHitKey(KEY_INPUT_D) || Input::Stick::LDown(STICK_RIGHT))
		{
			m_vRot.y = getCamRot + cPlaycamera.Maxspin / 4.0f;
			if (CheckHitKey(KEY_INPUT_W) || Input::Stick::LDown(STICK_UP))
			{
				m_vRot.y = getCamRot + cPlaycamera.Maxspin / 5.5f;
			}
			if (CheckHitKey(KEY_INPUT_S) || Input::Stick::LDown(STICK_DOWN))
			{
				m_vRot.y = getCamRot + cPlaycamera.Maxspin / 2.5f;
			}


			fspd = -1.0f + Dash_spd;
		}
		if (CheckHitKey(KEY_INPUT_W) || Input::Stick::LDown(STICK_UP))
		{
			if (CheckHitKey(KEY_INPUT_A) == 0 && Input::Stick::LDown(STICK_LEFT) == 0)
			{
				if (CheckHitKey(KEY_INPUT_D) == 0 && Input::Stick::LDown(STICK_RIGHT) == 0)
				{
					m_vRot.y = getCamRot;
					fspd = -1.0f + Dash_spd;
				}
			}

		}
		else if (CheckHitKey(KEY_INPUT_S) || Input::Stick::LDown(STICK_DOWN))
		{
			if (CheckHitKey(KEY_INPUT_A) == 0 && Input::Stick::LDown(STICK_LEFT) == 0)
			{
				if (CheckHitKey(KEY_INPUT_D) == 0 && Input::Stick::LDown(STICK_RIGHT) == 0)
				{
					m_vRot.y = getCamRot + cPlaycamera.Maxspin / 2;
					fspd = -1.0f + Dash_spd;
				}
			}

		}
		if (fspd == 0.0f)
		{
			if (animID != PLAYER_GETREF && animID != PLAYER_THORW && animID != PLAYER_CATCH && animID != PLAYER_DASHATTACK)//被ダメージモーションを優先的に
			{
				if (m_shotmode == false)
				{
					animID = PLAYER_STOP;
				}
				else
				{
					animID = PLAYER_MSTOP;
				}
			}
		}
		if (Input::Stick::LDown(STICK_MOVE))
		{
			m_vRot.y = getCamRot + (float)atan2(control.X, -control.Y);
		}

		if (acceleration_spd > fspd)
		{
			acceleration_spd -= 0.2f;
		}
		else if (animID != PLAYER_STOP && animID != PLAYER_MSTOP)
		{
			acceleration_spd += 0.1f;
		}
		if ((animID == PLAYER_STOP || animID == PLAYER_MSTOP) && acceleration_spd < 0.0f)
		{
			acceleration_spd += 0.2f;
			if (acceleration_spd > -0.3f && acceleration_spd < 0.3f)
			{
				acceleration_spd = 0.0f;
			}
		}

		//移動速度を現在の座標に加算する
		m_vPos = VAdd(m_vPos, m_vSpeed);
		//入力したキー情報とプレイヤーの角度から移動速度を求める
		m_vSpeed.x = sinf(m_vRot.y) * acceleration_spd;
		m_vSpeed.z = cosf(m_vRot.y) * acceleration_spd;
	}
}

void CPlayer::DashSpeedExec()
{
	CData& data = CData::get_instance();
	if (Dashflag)//シフトを押したらダッシュに切り替え
	{
		Dash_spd = Max_DashSpeed[data.GetPlayerLevel(data.CARD_SPEED)];

	}
	else
	{
		Dash_spd = Max_WalkSpeed[data.GetPlayerLevel(data.CARD_SPEED)];
	}
}

void CPlayer::JumpExec(bool GetHitfield)
{
	Hitfield = GetHitfield;
	if (m_attackmoving == false)//攻撃中は向きと移動を固定
	{
		if (animID != PLAYER_DASHATTACK)
		{
			if (m_isActive == true)
			{
				if (Hitfield == true)
				{
					//地面と接触し、生存状態であるときのみジャンプできる
					if (Input::Key::Push(KEY_INPUT_SPACE)|| Input::Control::Push(BUTTON_A))
					{
						jumpflag = true;
						Hitfield = false;
					}
				}
			}
		}
		//ジャンプ時、重力を加算し、ジャンプモーションになるように
		if (jumpflag == true)
		{
			gravity = 0.1f;
			if (animID != PLAYER_DASHATTACK)
			{
				animID = PLAYER_JUMP;
			}
			m_vPos.y += 5.5f;
			fall_time++;
		}

		befjumpflag = jumpflag;

		if (Hitfield == true)
		{
			CSoundManager::Stop(CSoundManager::SOUNDID_SE_WIND);
			jumpflag = false;
			Gspeed = 0.0f;
			motionrag = 0.0f;
			gravity = 0.1f;
			fall_time = 0.0f;
		}
		else if (jumpflag == false && motionrag <= 4.0f)
		{
			motionrag++;
			gravity = 0.6f;
		}
		if (motionrag >= 5.0f)
		{
			animID = PLAYER_JUMP;
			gravity = 0.1f;
			fall_time++;
		}
		if (befjumpflag != jumpflag && befjumpflag == true && jumpflag == false)
		{
			if (m_shotmode == false)
			{
				animID = PLAYER_STOP;
			}
			else
			{
				animID = PLAYER_MSTOP;
			}
			motionrag = 0.0f;
			gravity = 0.1f;
			fall_time = 0.0f;
			CSoundManager::Stop(CSoundManager::SOUNDID_SE_WIND);
		}
		if (befjumpflag == true && jumpflag == true)
		{
			gravity = 0.1f;
		}
		if (befjumpflag == true && jumpflag == false)
		{
			CSoundManager::Play(CSoundManager::SOUNDID_SE_JUMP, CSoundManager::TYPE_SE);

		}
		Gspeed += 0.3f;
		if (Gspeed >= MaxGravitySpeed)//一応ステージ外すり抜け＆詰み対策に
		{
			Gspeed = MaxGravitySpeed;
		}
		m_vPos.y -= (gravity + Gspeed);
	}
	if (Dashflag == true&& DashAttacktime < 60.0f)
	{
		DashAttacktime++;
	}
	else if(Dashflag == false)
	{
		DashAttacktime = 0;
		DashAtkcanUseflag = false;
	}
	if (DashAttacktime > 50.0)
	{
		DashAtkcanUseflag = true;
	}
}

void CPlayer::DownExec(int stagenumber)
{
	CData& data = CData::get_instance();
	switch (data.GetPlayerLevel(data.CARD_HEALTH))
	{
	case 0:
		MaxDowngauge = 10000;
		break;
	case 1:
		MaxDowngauge = 12500;
		break;
	case 2:
		MaxDowngauge = 15000;
		break;
	case 3:
		MaxDowngauge = 20000;
		break;
	}
	if (Downgauge >= MaxDowngauge&& m_isActive ==true)//ダウンゲージが一定量超えたら
	{
		Downgauge = MaxDowngauge;
		DownCount += 1;
		m_isActive = false;//ダウンして行動不能に
		DownHealRag = 30.0f;//ダウンした後すぐにゲージ回復が始まるように時間を再設定
	}
	//一定以下の低さまで落ちたらスポーン位置に戻ってくるように
	float fLength;
	switch (stagenumber)
	{
		case 0:
		fLength = 2000.0f;
		if (m_vPos.y < -fLength)
		{
			m_vPos = { 0.0f,60.0f,0.0f };
			DownHealRag = ENEMY_ATTACK_GAUGE;//攻撃を食らうごとにダウンゲージが回復する時間をリセット
			Downgauge = MaxDowngauge / 2;
		}
		break;
		case 2:
		fLength = 400.0f;
		if (m_vPos.y < -fLength)
		{
			m_vPos = { 0.0f,60.0f,0.0f };
			DownHealRag = ENEMY_ATTACK_GAUGE;//攻撃を食らうごとにダウンゲージが回復する時間をリセット
			Downgauge = MaxDowngauge / 2;
		}
		break;
		default:
			fLength = 2000.0f;
			if (m_vPos.y < -fLength)
			{
				m_vPos = { 0.0f,60.0f,0.0f };
				DownHealRag = ENEMY_ATTACK_GAUGE;//攻撃を食らうごとにダウンゲージが回復する時間をリセット
				Downgauge = MaxDowngauge / 2;
			}
			break;
	}

	

	if (m_isActive == false)//ダウン中
	{
		animID = PLAYER_DOWN;
		if(Anim_CurrentTime >=9.75f&& Anim_CurrentTime <= 10.0f)
		CSoundManager::Play(CSoundManager::SOUNDID_SE_PLAYER_DOWN, CSoundManager::TYPE_SE);
		//ダウン回数ごとに秒数が増える処理
	}
	if (DownHealRag > 0.0f)
	{
		DownHealRag -= 1.0f;
	}
	else if (Downgauge > 0.0f)
	{
		Downgauge -= MaxDowngauge/400.0f;
	}
	else
	{
		m_isActive = true;
	}
}

void CPlayer::ModeChangeExec()
{
	CPlayData& playdata = CPlayData::get_instance();
	if (HandChangeCoolTime > 0.0f)
	{
		HandChangeCoolTime--;
	}
	if (animID != PLAYER_DASHATTACK)
	{
		//Rを押したら戦闘モードに
		if (HandChangeCoolTime <= 0.0f && 
		(m_shotmode == true &&((mousewheelrot >= MWHEEL_SENS || mousewheelrot <= -MWHEEL_SENS)|| Input::Key::Push(KEY_INPUT_R)|| Input::Control::Push(BUTTON_Y))))
		{
			changeADS = false;
			HandChangeCoolTime = MaxHandChangeCoolTime;
			m_shotmode = false;
			CSoundManager::Play(CSoundManager::SOUNDID_SE_SWORDM, CSoundManager::TYPE_SE);
		}
		//Rを押したら素材投擲モードに
		for (int index = 0; index < Max_Mode_num; index++)
		{
			if (playdata.Getmaterial_num(index) >= 1.0f)
			{
				if ((m_guardmoving == false && m_attackmoving == false && DashAttackflag == false) &&
					((HandChangeCoolTime <= 0.0f &&
						(m_shotmode == false && (Input::Key::Push(KEY_INPUT_R)) ||
							m_shotmode == false && (mousewheelrot >= MWHEEL_SENS ||
								mousewheelrot <= -MWHEEL_SENS) ||
							m_shotmode == false && Input::Control::Push(BUTTON_Y)))))
				{
					for (int material_index = Max_Mode_num-1; material_index >= 0; material_index--)
					{
						if (playdata.Getmaterial_num(usematerialmode) >= 1.0f)
						{
							break;
						}
						if (playdata.Getmaterial_num(material_index) >= 1.0f)
						{
							usematerialmode = material_index;
						}
					}
					
					m_shotmode = true;
					HandChangeCoolTime = MaxHandChangeCoolTime;
					CSoundManager::Play(CSoundManager::SOUNDID_SE_SHOTM, CSoundManager::TYPE_SE);
				}
				break;
			}
		}
	
		
		//素材投擲モードに変更できない場合ビープ音をならす
		for (int index = 0; index < Max_Mode_num; index++)
		{
			if (playdata.Getmaterial_num(index) < 1.0f)
			{
				if ((HandChangeCoolTime <= 0.0f && (m_shotmode == false && (Input::Key::Release(KEY_INPUT_R)) ||
						m_shotmode == false && (mousewheelrot >= MWHEEL_SENS || mousewheelrot <= -MWHEEL_SENS) || Input::Control::Push(BUTTON_Y))))
				{
					if (CSoundManager::IsPlay(CSoundManager::SOUNDID_SE_MISS) == false)
					{
						CSoundManager::Play(CSoundManager::SOUNDID_SE_MISS, CSoundManager::TYPE_SE);
					}
					break;
				}
			}
		}
	}
}

void CPlayer::S_AttackExec(CAttack& cPlayerAttack, AttackManager& cAttackmanager, VECTOR GetCam)
{
	CData& data = CData::get_instance();
	CPlayData& playdata = CPlayData::get_instance();
	//剣での攻撃
	if (cPlayerAttack.IsThorwAttackActive() == false)
	{
		if (m_guardmoving == false && m_shotmode == false)
		{
			m_attackmoving = cPlayerAttack.IsActive();
			if (befattackmoving != m_attackmoving && befattackmoving == true && m_attackmoving == false)
			{
				NormalAttackflag = false;
			}
			if (cPlayerAttack.IsActive())//攻撃フラグがtrueになったら
			{
				if (animID != PLAYER_ATTACK2 && animID != PLAYER_ATTACK3)
				{
					if (DashAttackflag == true)
					{
						animID = PLAYER_DASHATTACK;
					}
					else if (NormalAttackflag == true)
					{
						animID = PLAYER_ATTACK;
					}
				}
			}


			if ((Input::Mouse::Push(MOUSE_INPUT_LEFT)|| Input::Control::Push(BUTTON_R1) || Input::Control::Push(BUTTON_X)) && DashAtkcanUseflag == false)
			{

				if (m_attackmoving == false && SwordThrowFlug == false)
				{
					vPos = m_vPos;
					vPos.y += ATTACK_Y;
					Atkrot.x = sinf(m_vRot.y) * -ATTACK_DECISION;
					Atkrot.z = cosf(m_vRot.y) * -ATTACK_DECISION;
					Atkrot.y = 0.0f;

					NormalAttackflag = true;

					m_iEfhndl = CEffekseerCtrl::Request(iID[EFFECT_ATTACK1], vPos, false);
					m_iEfnum = EFFECT_ATTACK1;
					cAttackmanager.RequestPlayerAttack(vPos, Atkrot);
					DashAttacktime = 0;
				}
			}
			if ((Input::Mouse::Push(MOUSE_INPUT_LEFT)|| Input::Control::Push(BUTTON_R1) || Input::Control::Push(BUTTON_X)) && DashAtkcanUseflag == true)
			{
				if (animID != PLAYER_DASHATTACK)
				{
					Attackspeed = m_vSpeed;
					DashAttackflag = true;
					DashAttackcountFlug = true;
					Dashattackspd2 = MaxDashattackspd2;

				}
			}
			//ダッシュ攻撃
			if (DashattackRag > DashATK_OccurrenceTime)
			{
				vPos = m_vPos;
				vPos.y += ATTACK_Y;
				Atkrot.x = sinf(m_vRot.y) * -DASHATTACK_DECISION;
				Atkrot.z = cosf(m_vRot.y) * -DASHATTACK_DECISION;
				Atkrot.y = 0.0f;
				m_iEfhndl = CEffekseerCtrl::Request(iID[EFFECT_DASHATTACK], vPos, false);
				m_iEfnum = EFFECT_DASHATTACK;
				CSoundManager::Play(CSoundManager::SOUNDID_SE_ATTACK3, CSoundManager::TYPE_SE);
				cAttackmanager.RequestPlayerAttack(vPos, Atkrot);
				DashattackRag = 0.0f;
				DashAttackflag = false;
				DashAttacktime = 0.0f;


			}
			//3段攻撃の派生
			if (data.GetPlayerLevel(data.CARD_POWER) >= ThardAttack_MinNeedlevel)
			{
				if ((Anim_CurrentTime >= MinAttack_CancelTiming && Anim_CurrentTime <= MaxThardAttack_CancelTiming) &&
					(animID == PLAYER_ATTACK2 &&( Input::Mouse::Push(MOUSE_INPUT_LEFT) || Input::Control::Push(BUTTON_R1) || Input::Control::Push(BUTTON_X))))
				{
					if (Input::Mouse::Push(MOUSE_INPUT_LEFT) || Input::Control::Push(BUTTON_R1) || Input::Control::Push(BUTTON_X))
					{
						animID = PLAYER_ATTACK3;
						Atkrot.x = sinf(m_vRot.y) * -ATTACK_DECISION3;
						Atkrot.z = cosf(m_vRot.y) * -ATTACK_DECISION3;
						Atkrot.y = 0.0f;
						cAttackmanager.RequestPlayerAttack(vPos, Atkrot);
						CSoundManager::Play(CSoundManager::SOUNDID_SE_ATTACK3, CSoundManager::TYPE_SE);
						DashAttacktime = 0.0f;
						m_iEfhndl = CEffekseerCtrl::Request(iID[EFFECT_ATTACK3], vPos, false);
						m_iEfnum = EFFECT_ATTACK3;
					}
				}

			}
			//2段攻撃の派生
			if ((Anim_CurrentTime >= MinAttack_CancelTiming && Anim_CurrentTime <= MaxSecondAttack_CancelTiming) &&
				(animID == PLAYER_ATTACK && 
					(Input::Mouse::Push(MOUSE_INPUT_LEFT)|| Input::Control::Push(BUTTON_R1) || Input::Control::Push(BUTTON_X))))
			{
				if (Input::Mouse::Push(MOUSE_INPUT_LEFT)|| Input::Control::Push(BUTTON_R1)|| Input::Control::Push(BUTTON_X))
				{
					animID = PLAYER_ATTACK2;
					Atkrot.x = sinf(m_vRot.y) * -ATTACK_DECISION2;
					Atkrot.z = cosf(m_vRot.y) * -ATTACK_DECISION2;
					Atkrot.y = 0.0f;
					cAttackmanager.RequestPlayerAttack(vPos, Atkrot);
					CSoundManager::Play(CSoundManager::SOUNDID_SE_ATTACK2, CSoundManager::TYPE_SE);
					DashAttacktime = 0.0f;
					NormalAttackflag = false;
					m_iEfhndl = CEffekseerCtrl::Request(iID[EFFECT_ATTACK2], vPos, false);
					m_iEfnum = EFFECT_ATTACK2;
				}
			}
		}
	}
	if (animID == PLAYER_ATTACK)
	{
		playdata.SetAttackforwardspeed(AttackForwardSpeed[0]);
		Dashattackspd.x = Atkrot.x * playdata.GetAttackforwardspeed();
		Dashattackspd.y = Atkrot.y * playdata.GetAttackforwardspeed();
		Dashattackspd.z = Atkrot.z * playdata.GetAttackforwardspeed();
		m_vPos = VAdd(m_vPos, Dashattackspd);
	}
	if (animID == PLAYER_ATTACK2)
	{
		playdata.SetAttackforwardspeed(AttackForwardSpeed[1]);
		Dashattackspd.x = Atkrot.x * playdata.GetAttackforwardspeed();
		Dashattackspd.y = Atkrot.y * playdata.GetAttackforwardspeed();
		Dashattackspd.z = Atkrot.z * playdata.GetAttackforwardspeed();
		m_vPos = VAdd(m_vPos, Dashattackspd);
	}
}

void CPlayer::S_ThrowAttackExec(CAttack& cPlayerAttack, AttackManager& cAttackmanager, VECTOR GetCam)
{
	CData& data = CData::get_instance();
	//パワーレベルが一定値以上だと剣を投げる攻撃を行える
	if (data.GetPlayerLevel(data.CARD_POWER) >= ThrowAttack_MinNeedLevel)
	{
		if (SwordThrowFlug == true)
		{
			animID = PLAYER_SWORDTHORW;
		}
		if (SwordThrowRag > 25.0f)
		{
			m_vRot.y = GetCam.y + cPlaycamera.Maxspin;
			VECTOR vPos = m_vPos;
			vPos.y += GUARD_Y;
			VECTOR Grdrot;//攻撃の向き
			Grdrot.x = sinf(m_vRot.y) * -GUARD_DECISION;
			Grdrot.z = cosf(m_vRot.y) * -GUARD_DECISION;
			Grdrot.y = 0.0f;
			cAttackmanager.RequestPlayerAttack(vPos, Grdrot);
			m_iEfhndl = CEffekseerCtrl::Request(iID[EFFECT_THORWATTACK], vPos, true);
			m_iEfnum = EFFECT_THORWATTACK;
			SwordThrowRag = 0.0f;

		}
	}
	if (DashAttackflag && DashAttackcountFlug)
	{
		if (Dashattackspd2 >= 0.0f)
		{
			Dashattackspd2 -= 0.025f;
		}

		Dashattackspd.x = Attackspeed.x * Dashattackspd2;
		Dashattackspd.y = Attackspeed.y * Dashattackspd2;
		Dashattackspd.z = Attackspeed.z * Dashattackspd2;

		m_vPos = VAdd(m_vPos, Dashattackspd);
		DashattackRag++;
	}
	else if (animID == PLAYER_DASHATTACK)
	{
		if (Dashattackspd2 >= 0.0f)
		{
			Dashattackspd2 -= 0.025f;
		}

		Dashattackspd.x = Attackspeed.x * Dashattackspd2;
		Dashattackspd.y = Attackspeed.y * Dashattackspd2;
		Dashattackspd.z = Attackspeed.z * Dashattackspd2;
		m_vPos = VAdd(m_vPos, Dashattackspd);
	}
	
	if (SwordThrowFlug)
	{
		GuardActive = false;
		m_vRot.y = GetCam.y + cPlaycamera.Maxspin;
		SwordThrowRag++;
	}
}

void CPlayer::GuardExec(CAttack& cPlayerAttack, VECTOR GetCam)
{
	CData& data = CData::get_instance();
	//ダッシュアタック中でなければ使用可能
	if (animID != PLAYER_DASHATTACK)
	{
		befattackmoving = m_attackmoving;

		if (m_attackmoving == false && m_shotmode == false && DashAttackflag == false)
		{
			if (GuardActive == true)
			{
				m_guardmoving = true;
				animID = PLAYER_GUARD;
			}
			else
			{
				m_guardmoving = false;

			}
			//剣投げ中でなければ使用可能
			if (cPlayerAttack.IsThorwAttackActive() == false)
			{
				if (data.GetPlayerLevel(data.CARD_POWER) >= ThrowAttack_MinNeedLevel)
				{
					if ((Input::Mouse::Keep(MOUSE_INPUT_RIGHT) && Input::Mouse::Push(MOUSE_INPUT_LEFT))||( Input::Control::Keep(BUTTON_L1)&& (Input::Control::Push(BUTTON_R1)|| Input::Control::Push(BUTTON_X))))
					{
						SwordThrowFlug = true;
						GuardActive = false;
					}
				}
				if (Input::Mouse::Keep(MOUSE_INPUT_RIGHT)||Input::Control::Keep(BUTTON_L1))
				{
					//視点の方向に防御判定が行くように
					m_vRot.y = GetCam.y + cPlaycamera.Maxspin;
					VECTOR vPos = m_vPos;
					vPos.y += GUARD_Y;
					VECTOR Grdrot;//攻撃の向き
					Grdrot.x = sinf(m_vRot.y) * -GUARD_DECISION;
					Grdrot.z = cosf(m_vRot.y) * -GUARD_DECISION;
					Grdrot.y = 0.0f;

					RequestPlayerGuard(vPos, Grdrot);
				}
				if (Input::Mouse::Release(MOUSE_INPUT_RIGHT)|| Input::Control::Release(BUTTON_L1))
				{
					GuardActive = false;

					animID = PLAYER_STOP;
				}
			}
		}
	}
}

void CPlayer::KnockBackExec()
{
	m_vPos = VAdd(m_vPos, knockbackRot);
	knockbackRot.x = knockbackRot.x - (knockbackRot.x / 10);
	knockbackRot.z = knockbackRot.z - (knockbackRot.z / 10);
	knockbackRot.y = knockbackRot.y;
	if (knockbackRot.x <= 0.2f && knockbackRot.z <= 0.2f)
	{
		knockbackflag = false;
		Gspeed = 0.0f;
	}
}

void CPlayer::ShotExec(VECTOR GetCam, ShotManager& cShotmanager, int stagenumber)
{
	CData& data = CData::get_instance();
	CPlayData& playdata = CPlayData::get_instance();
	if (m_shotmode == true)//素材投擲関係の処理
	{
		for (int index = 0; index < Max_Mode_num; index++)
		{
			if (playdata.Getmaterial_num(index) >= 1.0f)
			{
				if (m_guardmoving == false || m_attackmoving == false)
				{
					VECTOR vPos = m_vPos;
					vPos.y += SHOT_Y;
					VECTOR shotrot;//攻撃の向き
					switch (data.GetFocusType())
					{
					case KeepKeyFocus:
						if (changeADS == false)
						{
							if (Input::Mouse::Keep(MOUSE_INPUT_RIGHT) || Input::Control::Keep(BUTTON_L1))
							{
								changeADS = true;
							}
						}
						if (changeADS == true)
						{
							m_vRot.y = GetCam.y + cPlaycamera.Maxspin;
							if (Input::Mouse::Release(MOUSE_INPUT_RIGHT) || Input::Control::Release(BUTTON_L1))
							{
								changeADS = false;
							}
						}
						break;
					case PushKeyFocus:
						if (changeADS == false)
						{
							if (Input::Mouse::Push(MOUSE_INPUT_RIGHT) || Input::Control::Push(BUTTON_L1))
							{
								changeADS = true;
							}
						}
						else if (changeADS == true)
						{
							m_vRot.y = GetCam.y + cPlaycamera.Maxspin;
							if (Input::Mouse::Push(MOUSE_INPUT_RIGHT) || Input::Control::Push(BUTTON_L1))
							{
								changeADS = false;
							}
						}
						
						break;
					default:
						break;
					}
					if (Input::Mouse::Release(MOUSE_INPUT_LEFT) || (Input::Control::Release(BUTTON_R1) || Input::Control::Release(BUTTON_X)))
					{
						shotrot = ShotAngle(SHOTDECISION[usematerialmode]);

						if (changeADS == false)
						{
							shotrot.x += (GetRand(ShotError) - ShotError / 2) / 10.0f;
							shotrot.z += (GetRand(ShotError) - ShotError / 2) / 10.0f;
							shotrot.y += (GetRand(ShotError) - ShotError / 2) / 10.0f;
						}
						if (stagenumber != 5)
						{
							playdata.Setmaterial_num(usematerialmode, playdata.Getmaterial_num(usematerialmode)-1);
						}

						cShotmanager.RequestShot(vPos, shotrot, m_vRot.y, usematerialmode);
						//所持している素材が底を尽きたとき、持つ素材を変更する
						//変更される優先度は切れた素材から右側に変更されるように
						if (playdata.Getmaterial_num(usematerialmode) < 1.0f)
						{
							int changemode = usematerialmode + 1;
							while (changemode != usematerialmode)
							{
								if (changemode >= Max_Mode_num)
								{
									changemode = 0;
								}
								if (playdata.Getmaterial_num(changemode) >= 1.0f)
								{
									usematerialmode = changemode;
									break;
								}
								if (changemode != usematerialmode)
								{
									changemode++;
								}
								else
								{
									break;
								}
							}
						}
					
						animID = PLAYER_THORW;

						if (playdata.Getmaterial_num(0) < 1.0f &&
							playdata.Getmaterial_num(1) < 1.0f &&
							playdata.Getmaterial_num(2) < 1.0f &&
							playdata.Getmaterial_num(3) < 1.0f)
						{
							m_shotmode = false;
							HandChangeCoolTime = MaxHandChangeCoolTime;
							CSoundManager::Play(CSoundManager::SOUNDID_SE_SWORDM, CSoundManager::TYPE_SE);
						}
					}
				}
				break;
			}
		}
	}
}

VECTOR CPlayer::ShotAngle(float Shotpower)
{
	VECTOR shotrot;
	shotrot.x = sinf(m_vRot.y) * -Shotpower;
	shotrot.z = cosf(m_vRot.y) * -Shotpower;
	shotrot.y = (shotangleX + DX_PI_F) * Shotpower;

	return shotrot;
}
void CPlayer::PupStageExec(int stagenumber)
{
	if (stagenumber == 1)
	{
		DashAttackflag = false;
		Dashflag = false;
		DashattackRag = 0.0f;
		SwordThrowRag = 0.0f;
		GuardActive = false;
		SwordThrowFlug = false;
		if (changeeventflag == false)
		{
			memset(&m_vPos, 0, sizeof(VECTOR));
			m_vPos.y = 5.0f;
			animID = PLAYER_SAFEZONE;
		}
		if (Input::Key::Push(KEY_INPUT_RETURN)|| Input::Control::Push(BUTTON_B))
		{
			changeeventflag = true;
			animID = PLAYER_SAFEZONEGO;
		}
		if (changeeventflag == true && animID == PLAYER_RUN)
		{
			m_vPos.x += 1.0f;
		}
		m_vRot.y = 4.7f;
	}
	if (stagenumber != 1 && changeeventflag == true)
	{
		changeeventflag = false;
		Init(VGet(0.0f, 0.0f, 0.0f), VGet(0.0f, 1.48f, 0.0f));
		animID = PLAYER_STOP;
	}
}

void CPlayer::UseMaterialChangeExec()
{
	CPlayData& playdata = CPlayData::get_instance();
	//キーボード用処理
	if (Input::Key::Push(KEY_INPUT_1) && playdata.Getmaterial_num(Material_Slime) >= 1.0f)//1を押すと、投げる素材がスライム素材になる
	{
		usematerialmode = Material_Slime;
	}
	if (Input::Key::Push(KEY_INPUT_2) && playdata.Getmaterial_num(Material_Goblin) >= 1.0f)//2を押すと、投げる素材がゴブリン素材になる
	{
		usematerialmode = Material_Goblin;
	}
	if (Input::Key::Push(KEY_INPUT_3) && playdata.Getmaterial_num(Material_Skull) >= 1.0f)//3を押すと、投げる素材がガイコツ素材になる
	{
		usematerialmode = Material_Skull;
	}
	if (Input::Key::Push(KEY_INPUT_4) && playdata.Getmaterial_num(Material_ROBO) >= 1.0f)//4を押すと、投げる素材がロボット素材になる
	{
		usematerialmode = Material_ROBO;
	}
	//コントローラー用処理
	if (usematerialmode - 1 < 0)
	{
		if (Input::POV::Push(SWITCH_LEFT) && playdata.Getmaterial_num(Max_Mode_num - 1) >= 1.0f)
		{
			usematerialmode = Max_Mode_num - 1;
		}
	}
	else
	{
		if (Input::POV::Push(SWITCH_LEFT) && playdata.Getmaterial_num(usematerialmode - 1) >= 1.0f)
		{
			usematerialmode = usematerialmode - 1;
		}
	}
	if (usematerialmode + 1 >= Max_Mode_num)
	{
		if (Input::POV::Push(SWITCH_RIGHT) && playdata.Getmaterial_num(Material_Slime) >= 1.0f)
		{
			usematerialmode = Material_Slime;
		}
	}
	else
	{
		if (Input::POV::Push(SWITCH_RIGHT) && playdata.Getmaterial_num(usematerialmode + 1) >= 1.0f)
		{
			usematerialmode = usematerialmode + 1;
		}
	}
}

void CPlayer::MoveSoundExec()
{
	//歩き、走りなどのサウンド適応に関するプログラム
	if ((animID == PLAYER_MRUN || animID == PLAYER_RUN) && (CSoundManager::IsPlay(CSoundManager::SOUNDID_SE_DASH) == false))
	{
		CSoundManager::Play(CSoundManager::SOUNDID_SE_DASH, CSoundManager::TYPE_SE);
	}
	if (animID != PLAYER_MRUN && animID != PLAYER_RUN)
	{
		CSoundManager::Stop(CSoundManager::SOUNDID_SE_DASH);
	}
	if ((animID == PLAYER_MWALK || animID == PLAYER_WALK) && (CSoundManager::IsPlay(CSoundManager::SOUNDID_SE_WALK) == false))
	{
		CSoundManager::Play(CSoundManager::SOUNDID_SE_WALK, CSoundManager::TYPE_SE);
	}
	if (animID != PLAYER_MWALK && animID != PLAYER_WALK)
	{
		CSoundManager::Stop(CSoundManager::SOUNDID_SE_WALK);
	}

}

void CPlayer::DebugCommand()
{
	CPlayData& playdata = CPlayData::get_instance();
	if (Input::Key::Push(KEY_INPUT_M))//デバッグ用
	{
		for (int index = 0; index < Max_Mode_num; index++)
		{
			playdata.Setmaterial_num(index, playdata.Getmaterial_num(index) +99.0f);
		}
	}
	if (Input::Key::Push(KEY_INPUT_7))//デバッグ用
	{
		playdata.Setmaterial_num(0, playdata.Getmaterial_num(0) + 1.0f);
	}
	if (Input::Key::Push(KEY_INPUT_8))//デバッグ用
	{
		playdata.Setmaterial_num(1, playdata.Getmaterial_num(1) + 1.0f);
	}
	if (Input::Key::Push(KEY_INPUT_9))//デバッグ用
	{
		playdata.Setmaterial_num(2, playdata.Getmaterial_num(2) + 1.0f);
	}
	if (Input::Key::Push(KEY_INPUT_0))//デバッグ用
	{
		playdata.Setmaterial_num(3, playdata.Getmaterial_num(3) + 1.0f);
	}
}

void CPlayer::ClearExec(bool clearmovieflag,int stagenumber)
{
	if (clearmovieflag && stagenumber != 1)
	{
		switch (stagenumber)
		{
		case 0:
			animID = PLAYER_STAGECLEAR;
			m_vPos = { -900.12f,178.7f, 132.0f };
			m_vRot.y = -2.78f;
			break;
		case 2:
			animID = PLAYER_STAGECLEAR;
			m_vPos = { -5332.12f,410.7f, -8.9f };
			m_vRot.y = -2.78f;
			break;
		default:
			animID = PLAYER_STAGECLEAR;
			m_vPos = { -900.12f,173.7f, 132.0f };
			m_vRot.y = -2.78f;
			break;
		}
	}
}

//コンストラクタ
CPlayer::CPlayer()
{
	Init();
}
//デストラクタ
CPlayer::~CPlayer()
{
	Delete();
	Exit();
}

//初期化
void CPlayer::Init()
{
	//ひとまず安全そうな値を入れておく
	Init(VGet(0.0f, 0.0f, 0.0f), VGet(0.0f, 0.0f, 0.0f));
	m_isActive = true;
	//ひとまず初期化
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&vPos, 0, sizeof(VECTOR));
	memset(&m_vRot, 0, sizeof(VECTOR));
	memset(&m_vSpeed, 0, sizeof(VECTOR));
	memset(&GurPos, 0, sizeof(VECTOR));
	memset(&Guard_Rot, 0, sizeof(VECTOR));
	memset(&Atkrot, 0, sizeof(VECTOR));
	memset(&Attackspeed, 0, sizeof(VECTOR));
	memset(&Dashattackspd, 0, sizeof(VECTOR));
	memset(&sh_pos, 0, sizeof(MATRIX));
	memset(&sw_pos, 0, sizeof(MATRIX));
	m_vRot.y = 1.48f;
	m_iHndl = -1;
	m_swordHndl = -1;
	for (int index = 0; index < 4; index++)
	{
		m_MaterialHndl[index] = -1;
	}
	mousex = 0;
	mousey = 0;
	movex = 0;
	movey = 0;
	m_fRadius = PLAYER_RADIUS;
	MaxDowngauge = 10000.0f;
	DownHealRag = 0.0f;
	m_fGuardRadius = GUARD_RADIUS;
	animID = PLAYER_STOP;
	material_magnification = 1;
	magnet_fRadius = MAGNET_RADIUS;
	changeeventflag = false;
	Dashattackspd2 = MaxDashattackspd2;
	Invisible_time = 0.0f;	
	Downgauge = 0.0f;
	m_attackmoving = false;
	befattackmoving = false;
	DashAttackflag = false;
	NormalAttackflag = false;
	knockbackflag = false;
	DownGaugeHeal_flag = false;
	m_shotmode = false;
	motionrag = 0.0f;			//ジャンプ以外で落下モーションに入るまでの遅延（下がりの段差による不自然なモーションの挙動を改善するため）
	SearchRadius = MaxSearchRadius;
	m_iEfhndl = -1;
	m_iEfnum = -1;
	shotangleX = -1;
	AnimeId;
	DashAttacktime = 0.0f;
	Anim_AddTime = 0.0f;
	Hitfield = false;
	Anim_CurrentTime = 0.0f;
	gravity = 0.1f;
	Gspeed = 0.0f;
	fall_time = 0.0f;
	mousewheelrot = 0;
	HandChangeCoolTime = 0;
	jumpflag = false;
	befjumpflag = false;
	Dash_spd = 0.0f;
	changeADS = false;
	acceleration_spd = 0.0f;
	DashAtkcanUseflag = false;
	Dashflag = false;
	DashAttackm_isActive = false;
	DashattackRag = 0.0f;
	DashAttackcountFlug = false;
	m_guardmoving = false;	    //プレイヤーが防御の最中かどうか
	GuardActive = false;
	DmotionLoopCancel = false;
	befanimId = -1;				//1フレーム前のあにめID
	DownCount = 0;
}

//初期化
void CPlayer::Init(VECTOR vPos, VECTOR vRot)
{
	m_vPos = vPos;
	m_vRot = vRot;
	memset(&m_vSpeed, 0, sizeof(VECTOR));
}

//データ関連のロード
void CPlayer::Load()
{
	if (m_iHndl == -1)
	{
		m_iHndl = MV1LoadModel(PLAYR_MODEL_PATH);
	}
	if (m_swordHndl == -1)
	{
		m_swordHndl = MV1LoadModel(SWORD_MODEL_PATH);
	}
	if (m_MaterialHndl[0] == -1)
	{
		m_MaterialHndl[0] = MV1LoadModel(MATERIAL_MODEL_PATH);
	}
	if (m_MaterialHndl[1] == -1)
	{
		m_MaterialHndl[1] = MV1LoadModel(MATERIAL2_MODEL_PATH);
	}
	if (m_MaterialHndl[2] == -1)
	{
		m_MaterialHndl[2] = MV1LoadModel(MATERIAL3_MODEL_PATH);
	}
	if (m_MaterialHndl[3] == -1)
	{
		m_MaterialHndl[3] = MV1LoadModel(MATERIAL4_MODEL_PATH);
	}
	
	iID[EFFECT_ATTACK1] = CEffekseerCtrl::LoadData("data/effect/sword.efk");
	iID[EFFECT_ATTACK2] = CEffekseerCtrl::LoadData("data/effect/sword2.efk");
	iID[EFFECT_ATTACK3] = CEffekseerCtrl::LoadData("data/effect/sword3.efk");
	iID[EFFECT_DASHATTACK] = CEffekseerCtrl::LoadData("data/effect/dashsword.efk");
	iID[EFFECT_THORWATTACK] = CEffekseerCtrl::LoadData("data/effect/swordthorw.efk");
	
	// アニメーションの関連付け
	StartAnimation(m_iHndl, animID, 0.25f);
}

//データ関連の破棄
void CPlayer::Delete()
{
	if (m_iHndl != -1)
	{
		MV1DeleteModel(m_iHndl);
		m_iHndl = -1;
	}
	if (m_swordHndl != -1)
	{
		MV1DeleteModel(m_swordHndl);
		m_swordHndl = -1;
	}
	for (int index = 0; index < 4; index++)
	{
		if (m_MaterialHndl[index] != -1)
		{
			MV1DeleteModel(m_MaterialHndl[index]);
			m_MaterialHndl[index] = -1;
		}
	}
}
//終了処理
void CPlayer::Exit()
{
	//ひとまず安全そうな値を入れておく
	Init(VGet(0.0f, 0.0f, 0.0f), VGet(0.0f, 0.0f, 0.0f));
	//ひとまず初期化
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&m_vRot, 0, sizeof(VECTOR));
	memset(&m_vSpeed, 0, sizeof(VECTOR));
	memset(&GurPos, 0, sizeof(VECTOR));
	memset(&Guard_Rot, 0, sizeof(VECTOR));
	memset(&Atkrot, 0, sizeof(VECTOR));
	memset(&sw_pos, 0, sizeof(MATRIX));
	memset(&sh_pos, 0, sizeof(MATRIX));
	memset(&thorwPos, 0, sizeof(VECTOR));
	memset(&Attackspeed, 0, sizeof(VECTOR));
	m_iHndl = -1;
	m_swordHndl = -1;
	for (int index = 0; index < 4; index++)
	{
		m_MaterialHndl[index] = -1;
	}
	MaxDowngauge = -1;
	DownHealRag = -1;
	animID = PLAYER_STOP;
	material_magnification = -1;
	Dashattackspd2 = -1;
	Invisible_time = -1;
	Downgauge = -1;
	SwordThrowRag = 0.0f;			//ダッシュアタックが出るまでのラグ
	m_iEfhndl = -1;
	m_iEfnum = -1;
	for (int index = 0; index < PLAYER_EFFECTNUM; index++)
	{
		iID[index] = -1;
	}
	 motionrag = -1;			//ジャンプ以外で落下モーションに入るまでの遅延（下がりの段差による不自然なモーションの挙動を改善するため）
	Anim_CurrentTime = -1;		//現時点のアニメーション時間	
	Anim_AddTime = -1;			//アニメーション加算時間
	Anim_MaxTime = 0.0f;			//使用中のアニメーションの時間
	AnimeId = -1;
	animID = -1;				//あにめID
	befanimId = -1;				//1フレーム前のあにめID

	material_probability = 0;			//素材を2倍入手する確率
	material_magnification = 0;			//素材の入手倍率
	magnet_fRadius = 0;				//周囲の素材が引き寄せられる当たり判定の半径
	GurPos;			//座標
	Guard_Rot;		//回転角度
	m_fGuardRadius = -1;
	DashAttacktime = -1;	//ダッシュアタックが打てるようになるまでのラグ
	m_iEfnum = -1;
	SearchRadius = -1;
	m_fRadius = -1;
	gravity = -1;
	shotangleX = -1;
	Gspeed = -1;
	fall_time = -1;
	mousewheelrot = -1;
	HandChangeCoolTime = -1;
	Dash_spd = -1;
	acceleration_spd = -1;
	DashattackRag = -1;
	DownCount = -1;

	changeADS = false;
	m_shotmode = false;
	m_isActive = false;
	changeeventflag = false;
	m_attackmoving = false;
	befattackmoving = false;
	DashAttackflag = false;
	NormalAttackflag = false;
	SwordThrowFlug = false;		//剣投げモーション中のみのフラグ
	SwordThrowActiveFlug = false;	//剣投げ中のフラグ
	changeeventflag = false;
	m_UseMaterialNum = false;			//素材を消費したかどうか
	m_guardmoving = false;	    //プレイヤーが防御の最中かどうか
	GuardActive = false;		//1防御の生存判定
	DmotionLoopCancel = false;	//ダメージモーションをループさせないための処理
	knockbackflag = false;
	fadeflag = false;
	DownGaugeHeal_flag = false;
	DashAttackm_isActive = false;
	DashAttackcountFlug = false;
	Dashflag = false;
	DashAtkcanUseflag = false;
	befjumpflag = false;
	Hitfield = false;
	jumpflag = false;
	Delete();
}

void CPlayer::Step(AttackManager& cAttackmanager,
	VECTOR GetCam,
	bool GetHitfield, 
	ShotManager& cShotmanager,
	CPowerUp& cpowerup,
	bool clearmovieflag
	)
{
	CData& data = CData::get_instance();
	cpowerup.MoneyExec();
	DebugCommand();
	if (clearmovieflag==false)
	{
		if (knockbackflag == true)//敵にヒットし、ノックバックが発生した際に実行
		{
			KnockBackExec();
		}
		else
		{
			UseMaterialChangeExec();
			shotangleX = GetCam.x;//素材投擲モード時、カメラの上下に合わせて角度を変えるための処理
			if (m_isActive == true && data.Getstagenumber() != 1 && animID != PLAYER_DASHATTACK)
			{
				NormalExec(GetCam.y);
				JumpExec(GetHitfield);
			}
			if (animID == PLAYER_DASHATTACK)
			{
				JumpExec(GetHitfield);
			}
		}

		if (knockbackflag == false)
		{
			DownExec( data.Getstagenumber());

			MoveSoundExec();

			mousewheelrot = GetMouseWheelRotVol();

			ModeChangeExec();

			if (Invisible_time > 0.0f)
			{
				Invisible_time -= 1.0f;
			}

			if (m_isActive == true && data.Getstagenumber() != 1)
			{
				ShotExec(GetCam, cShotmanager, data.Getstagenumber());

				if (DashAttackflag == true)
				{

					animID = PLAYER_DASHATTACK;
				}

				if (SwordThrowFlug)
				{
					DashAttackflag = false;
					Dashflag = false;
				}
				//攻撃時のプレイヤーを向いている向きと位置を固定する
				CAttack& cPlayerAttack = cAttackmanager.GetPlayerAttack();
				SwordThrowActiveFlug = cPlayerAttack.IsThorwAttackActive();
				DashAttackm_isActive = cPlayerAttack.IsDashAttackActive();
				S_AttackExec(cPlayerAttack, cAttackmanager, GetCam);
				GuardExec(cPlayerAttack, GetCam);
				S_ThrowAttackExec(cPlayerAttack, cAttackmanager, GetCam);

				thorwPos = cPlayerAttack.HitPosition();
			}

			if (data.Getstagenumber() == 5 && (m_vPos.x <= Tutorial_ClearLine[0]
				|| m_vPos.x >= Tutorial_ClearLine[1]))
			{
				fadeflag = true;
			}
		}
		else
		{
			m_vPos.y -= (gravity + Gspeed);
			Gspeed += 0.3f;
		}
	}
	
	ClearExec(clearmovieflag, data.Getstagenumber());
}

void CPlayer::Updateanim()
{
	//前フレームとアニメーションIDが違ったら通る
	if (befanimId != animID)
	{
		StartAnimation(m_iHndl, animID, AnimSpeed);
		if(PLAYER_DASHATTACK ==animID|| PLAYER_STAGECLEAR == animID)
			StartAnimation(m_iHndl, animID, 0.8);
		for (int index = 0; index < MaxHeal_flagoff_num; index++)
		{
			if (animID == Heal_flagoff_num[index])
			{
				DownGaugeHeal_flag = false;
			}
		}
	}
		
	befanimId = animID;
}

void CPlayer::Update(int stagenumber)
{
	//パワーアップするステージ専用の処理----------------------------
	PupStageExec(stagenumber);
	//--------------------------------------------------------

	Updateanim();

	MV1SetScale(m_iHndl, VGet(0.5f, 0.5f, 0.5f));
	if (gravity_changeflag == false)
	{
		MV1SetRotationXYZ(m_iHndl, m_vRot);
	}
	else
	{
		MV1SetRotationXYZ(m_iHndl, { DX_PI_F, m_vRot.y+ DX_PI_F ,0 });
	}
	MV1SetPosition(m_iHndl, m_vPos);
	// アニメーション設定
	UpdateAnimation(m_iHndl);
	if (SwordThrowActiveFlug == false && m_iEfnum == EFFECT_THORWATTACK&&animID!= PLAYER_SWORDTHORW)
	{
		CEffekseerCtrl::Stop(m_iEfhndl);
	}
	if (CEffekseerCtrl::IsActive(m_iEfhndl) == false)
	{
		m_iEfnum = -1;
	}
	
	if (m_iEfhndl != -1)
	{
		if (m_iEfnum != EFFECT_THORWATTACK)
		{
			CEffekseerCtrl::SetPosition(m_iEfhndl, { m_vPos.x, vPos.y, m_vPos.z });
			CEffekseerCtrl::SetRot(m_iEfhndl, m_vRot);
		}
		else
		{
			CEffekseerCtrl::SetPosition(m_iEfhndl, thorwPos);
		}
	}
	CEffekseerCtrl::UpdateAutoCamera();
}

//描画処理
void CPlayer::Draw()
{
	if (m_shotmode == true)
	{
		sw_pos = MV1GetFrameLocalWorldMatrix(m_iHndl, frame2);
	}
	else
	{
		sw_pos = MV1GetFrameLocalWorldMatrix(m_iHndl, frame);
	}
	
	sh_pos = MV1GetFrameLocalWorldMatrix(m_iHndl, frame3);
	MV1DrawModel(m_iHndl);
	if (m_shotmode == false)
	{
		if (SwordThrowActiveFlug == false)
		{
			MV1SetMatrix(m_swordHndl, sw_pos);
			MV1DrawModel(m_swordHndl);
		}
	}
	else
	{
		if (SwordThrowActiveFlug == false)
		{
			MV1SetMatrix(m_swordHndl, sw_pos);
			MV1DrawModel(m_swordHndl);
		}
		MV1SetMatrix(m_MaterialHndl[usematerialmode], sh_pos);
		MV1DrawModel(m_MaterialHndl[usematerialmode]);
	}
	
	CEffekseerCtrl::Draw();
}

void CPlayer::ReflectCollision(VECTOR vAddVec)
{
	// オールゼロなら何もしない
	if (vAddVec.x == 0.0f && vAddVec.y == 0.0f && vAddVec.z == 0.0f) return;

		m_vPos = MV1GetPosition(m_iHndl);
		m_vPos = VAdd(m_vPos, vAddVec);
	MV1SetPosition(m_iHndl, m_vPos);
	gravity = 0.0f;	// とりあえず物体にぶつかったら重力を0に
}

void CPlayer::HitCalc(VECTOR enemypos)
{
	if (Invisible_time <= 0.0f&&DashAttackflag ==false&& DashAttackm_isActive == false)
	{
		animID = PLAYER_GETREF;
		DownHealRag = ENEMY_ATTACK_GAUGE;//攻撃を食らうごとにダウンゲージが回復する時間をリセット
		Downgauge += 1000.0f;
		Invisible_time = 60.0f;
		knockbackflag = true;
		Gspeed = 0.0f;
		knockbackRot.x = (enemypos.x - m_vPos.x) * -PLAYER_KNOCKBACKPOWER;
		knockbackRot.z = (enemypos.z - m_vPos.z) * -PLAYER_KNOCKBACKPOWER;
		knockbackRot.y = PLAYER_KNOCKBACKPOWERY;	
	}
}

void CPlayer::MaterialHitCalc(int Material_kinds)
{
	CData& data = CData::get_instance();
	CPlayData& playdata = CPlayData::get_instance();
	if (data.GetPlayerLevel(data.CARD_MATERIAL) >= 1)//素材レベル1以上の状態で素材を入手すると
	{
		material_probability = GetRand(100) + 1;
		if (material_probability <= BonusMaterialprobabilityLv1 * data.GetPlayerLevel(data.CARD_MATERIAL))//25%×レベルの確率で
		{
			material_magnification = 2;//素材2倍入手
			if (data.GetPlayerLevel(data.CARD_MATERIAL) >= 2)//素材レベル1以上の状態で素材を入手すると
			{
				if (material_probability <= BonusMaterialprobabilityLv2 * data.GetPlayerLevel(data.CARD_MATERIAL))//さらに3%×レベルの確率で
				{
					material_magnification = 3;//素材3倍入手
				}
			}
		}
		else//外すと等倍
		{
			material_magnification = 1;
		}
	}
	playdata.Setmaterial_num(Material_kinds, playdata.Getmaterial_num(Material_kinds)+ 1 * material_magnification);

	CSoundManager::Play(CSoundManager::SOUNDID_SE_GET, CSoundManager::TYPE_SE);
}

void CPlayer::StartAnimation(int ModelHdl, int AnimeIndex, float AddTime) {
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

void CPlayer::UpdateAnimation(int ModelHdl) {
	Anim_CurrentTime += Anim_AddTime;
	// アニメーションの再生時間を超える場合は時間を初期化
	if (Anim_CurrentTime > Anim_MaxTime){
		if (animID != PLAYER_DOWN&& animID != PLAYER_STAGECLEAR) {
			Anim_CurrentTime = 0.0f;
		}
		if (animID == PLAYER_SAFEZONEGO)
		{
			animID = PLAYER_RUN;
		}
		if (animID == PLAYER_GETREF ||animID== PLAYER_THORW||animID == PLAYER_CATCH)
		{
			DmotionLoopCancel = true;
		}
		if (animID == PLAYER_DASHATTACK)
		{
			DashAttackflag = false;
			DashattackRag = 0.0f;
		}
		if (animID == PLAYER_SWORDTHORW)
		{
			SwordThrowFlug = false;
			SwordThrowRag = 0.0f;
		}
		if (animID == PLAYER_DASHATTACK)
		{
			animID = PLAYER_STOP;
		}
	}
	if (DmotionLoopCancel == true)
	{
		if (m_shotmode == false)
		{
			animID = PLAYER_STOP;
		}
		else
		{
			animID = PLAYER_MSTOP;
		}
		DmotionLoopCancel = false;
	}

	// アニメーション時間をセット
	MV1SetAttachAnimTime(ModelHdl, AnimeId, Anim_CurrentTime);
	
	
}
//トロッコの当たり判定
void CPlayer::CartHitCalc()
{
	CPlayData& playdata = CPlayData::get_instance();
	for (int index = 0; index < Max_Mode_num; index++)
	{
		if (playdata.Getmaterial_num(index) >= 1.0f)
		{
			if (Input::Key::Push(KEY_INPUT_F) || Input::Control::Push(BUTTON_B))//トロッコに当たっているとき、Fを押して素材を使用可能
			{
				playdata.Setmaterial_num(usematerialmode, playdata.Getmaterial_num(usematerialmode)-1);
				//所持している素材が底を尽きたとき、持つ素材を変更する
				//変更される優先度は切れた素材から右側に変更されるように
				if (playdata.Getmaterial_num(usematerialmode) >= 1.0f)
				{
					int changemode = usematerialmode + 1;
					while (changemode != usematerialmode)
					{
						if (changemode >= Max_Mode_num)
						{
							changemode = 0;
						}
						if (playdata.Getmaterial_num(changemode) >= 1.0f)
						{
							usematerialmode = changemode;
							break;
						}
						if (changemode != usematerialmode)
						{
							changemode++;
						}
						else
						{
							break;
						}
					}
				}

				m_UseMaterialNum = true;
				//何らかの素材を一つも持っていないとき、投げるモードを強制終了
				if (playdata.Getmaterial_num(0) < 1.0f &&
					playdata.Getmaterial_num(1) < 1.0f &&
					playdata.Getmaterial_num(2) < 1.0f &&
					playdata.Getmaterial_num(3) < 1.0f)
				{
					m_shotmode = false;
					HandChangeCoolTime = MaxHandChangeCoolTime;
					CSoundManager::Play(CSoundManager::SOUNDID_SE_SWORDM, CSoundManager::TYPE_SE);
				}
			}
			break;
		}
		else
		{
			if (Input::Key::Push(KEY_INPUT_F) || Input::Control::Push(BUTTON_B))
			{
				CSoundManager::Play(CSoundManager::SOUNDID_SE_MISS, CSoundManager::TYPE_SE);
			}
		}
	}

}
//プレイヤーの防御
bool CPlayer::RequestPlayerGuard(const VECTOR& vPos, const VECTOR& Grdrot)
{
	GurPos = vPos;
	GuardActive = true;
	Guard_Rot = Grdrot;
	GurPos = VAdd(GurPos, Grdrot);
	return true;
}
//ガードの当たり判定
void CPlayer::GuardHitCalc()
{
	if(DownHealRag <= 120.0f)
	DownHealRag = 120.0f;//攻撃を食らうごとにダウンゲージが回復する時間をリセット
	CSoundManager::Play(CSoundManager::SOUNDID_SE_PLAYER_GUARD, CSoundManager::TYPE_SE);
}

void CPlayer::ReUseMaterialHitCalc(bool MaterialHitfield, int material_kind)
{
	CData& data = CData::get_instance();
	CPlayData& playdata = CPlayData::get_instance();
	if (data.GetPlayerLevel(data.CARD_MATERIAL) >= 3&& MaterialHitfield==true)//素材レベル3以上の状態で投げた球に触れると
	{
		playdata.Setmaterial_num(material_kind, playdata.Getmaterial_num(material_kind) + 1);//素材を再利用可能
	
		CSoundManager::Play(CSoundManager::SOUNDID_SE_GET, CSoundManager::TYPE_SE);
	}
}

//ガードの当たり判定
void CPlayer::GuardShotHitCalc()
{
	//ぼうぎょ判定にヒットした場合、SE再生
	CSoundManager::Play(CSoundManager::SOUNDID_SE_PLAYER_GUARD, CSoundManager::TYPE_SE);
}
//プレイヤーが投げた剣のヒット後処理
void CPlayer::SwordHitCalc()
{
	//剣を投げているモーション中ではない時のみ
	if (SwordThrowFlug == false)
	{
		animID = PLAYER_CATCH;//剣をキャッチするアニメーションにする。
		CSoundManager::Play(CSoundManager::SOUNDID_SE_CATCH, CSoundManager::TYPE_SE);
	}
}
//金額処理
void CPlayer::GetMoneyCalc(float TakeMoney)
{
	CData& data = CData::get_instance();
	//敵が落とす金額を参照して入手
	data.SetMoney(data.GetMoney() + TakeMoney);
}
//プレイヤーの攻撃のヒット後処理
void CPlayer::AttackHitcalc()
{
	CData& data = CData::get_instance();
	if (data.GetPlayerLevel(data.CARD_POWER) >= 1)
	{
		if (DownGaugeHeal_flag == false)
		{
			DownGaugeHeal_flag = true;
			Downgauge -= 250.0f * ((float)data.GetPlayerLevel(data.CARD_POWER) + 1);
			if (Downgauge < 0)
			{
				Downgauge = 0.0f;
			}
		}
	}
}