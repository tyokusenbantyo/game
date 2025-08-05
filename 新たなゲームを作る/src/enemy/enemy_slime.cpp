#include "math.h"
#include "enemy_slime.h"
#include "../system/PlayData.h"

CEnemy::CEnemy()
{
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&Player_Pos, 0, sizeof(VECTOR));
	memset(&RandomPos, 0, sizeof(VECTOR));
	memset(&v1, 0, sizeof(VECTOR));
	memset(&m_vSpeed, 0, sizeof(VECTOR));
	memset(&m_vPlayer_Pos, 0, sizeof(VECTOR));
	memset(&m_vCart_Pos, 0, sizeof(VECTOR));
	memset(&SpawnPos, 0, sizeof(VECTOR));
	memset(&Angle, 0, sizeof(VECTOR));
	memset(&m_fRot, 0, sizeof(VECTOR));

	m_iHndl = -1;
	m_fRadius = ENEMYRADIUS1;
	SearchRadius = SEARCHRADIUS;
	dealing_damage = ENEMYDAMAGE;
	Enemy_Kind = ENEMY_SLIME;

	m_vHealth = 0.0f;
	moverag = 0.0f;
	Angle = 0.0f;
	flame_through = 0;
	take_money = 0;
	damage_prev_anim = 0;
	randomsound = 0;
	attackcooltime = 0;
	RandommoveTime = 0.0f;
	RandommoveX = 0;
	RandommoveZ = 0;
	Mintake_money = 0;
	takeRandomMoney = 0;
	Deadnum = 0;

	m_isActive = false;
	enemy_hit = false;
	enemy_angry = false;
	attackflag = false;
	moveflag = false;
	knockbackflag = false;
	m_vPlayerActive = false;
	m_vThrowAttackFlug = false;
	m_vAttackMovingflag = false;
	GetHitfield = false;
	Discovered_flag = false;
	knockback_flag = false;
	Dead_flag = false;
}

//デストラクタ
CEnemy::~CEnemy()
{
	//本来は必要ないけど、念のため
	Exit();
}

//初期化
void CEnemy::Init()
{
	Dead_flag = false;
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&v1, 0, sizeof(VECTOR));
	memset(&m_vSpeed, 0, sizeof(VECTOR));
	memset(&m_fRot, 0, sizeof(VECTOR));

	m_iHndl = -1;
	m_fRadius = ENEMYRADIUS1;
	SearchRadius = SEARCHRADIUS;
	m_isActive = false;
	m_vHealth = 0.0f;
	enemy_hit = false;
	dealing_damage = ENEMYDAMAGE;
	enemy_angry = false;
	attackflag = false;
	Enemy_Kind = ENEMY_SLIME;
	damage_prev_anim = 0;
	moverag = 0.0f;
	moveflag = false;
	knockbackflag = false;
	Angle = 0.0f;
	flame_through = 0;
	take_money = 0;
	Discovered_flag = false;
	RandommoveTime = 0.0f;
	RandommoveX = 0;
	RandommoveZ = 0;
	randomsound = -1;
	attackcooltime = 0;
	Mintake_money = -1;
	takeRandomMoney = -1;
	Deadnum = 0;
	m_vPlayerActive = false;
	m_vThrowAttackFlug = false;
	GetHitfield = false;
	slime_atk_flug = false;
	knockback_flag = false;
}

//終了処理
void CEnemy::Exit()
{
	//モデルハンドル解放
	if (m_iHndl != -1)
	{
		MV1DeleteModel(m_iHndl);
		m_iHndl = -1;
	}
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&Player_Pos, 0, sizeof(VECTOR));
	memset(&RandomPos, 0, sizeof(VECTOR));
	memset(&v1, 0, sizeof(VECTOR));
	memset(&m_vSpeed, 0, sizeof(VECTOR));
	memset(&m_vPlayer_Pos, 0, sizeof(VECTOR));
	memset(&m_vCart_Pos, 0, sizeof(VECTOR));
	memset(&SpawnPos, 0, sizeof(VECTOR));
	memset(&Angle, 0, sizeof(VECTOR));
	memset(&m_fRot, 0, sizeof(VECTOR));
	m_iHndl = -1;
	m_fRadius = ENEMYRADIUS1;
	SearchRadius = SEARCHRADIUS;
	m_vHealth = 0.0f;

	dealing_damage = ENEMYDAMAGE;

	Enemy_Kind = -1;
	damage_prev_anim = 0;

	moverag = -1;
	Angle = -1;

	flame_through = -1;
	take_money = -1;
	efkID = -1;
	attackcooltime = -1;
	Discovered_flag = false;
	RandommoveTime = -1;
	RandommoveX = -1;
	RandommoveZ = -1;
	randomsound = -1;
	Mintake_money = -1;
	m_vPlayerActive = false;
	m_vThrowAttackFlug = false;
	m_vAttackMovingflag = false;
	GetHitfield = false;
	Dead_flag = false;
	knockback_flag = false;
	moveflag = false;
	knockbackflag = false;
	enemy_angry = false;
	attackflag = false;
	enemy_hit = false;
	m_isActive = false;
	slime_atk_flug = false;
}

//データロード
void CEnemy::Load(int Enemymodel)
{
	if (m_iHndl == -1)
	{
		m_iHndl = MV1DuplicateModel(Enemymodel);
	}
	efkID = CEffekseerCtrl::LoadData("data/effect/damage.efk");
}

//描画処理
void CEnemy::Draw()
{
	if (m_isActive)
	{
		MV1DrawModel(m_iHndl);
		CEffekseerCtrl::Draw();
	}
}

void CEnemy::NormalExec(VECTOR PlayerPos, VECTOR CartPos, bool PlayerDown, bool GetHitfield)
{
	bool Hitfield = GetHitfield;
	//敵の攻撃-----------------
	VECTOR subvec;
	if (PlayerDown == false)
	{
		enemy_angry = false;
	}
	//トロッコに対する攻撃処理
	if (attackflag && enemy_angry == false && Discovered_flag)
	{
		subvec = VSub(CartPos, m_vPos);

		Angle = atan2(subvec.x, subvec.z);

		VECTOR vSpd;
		 vSpd = Move(m_vPos, CartPos);
		// 現在座標に速度を加算する
		if (knockbackflag == false)
		{
			m_vPos.x += vSpd.x * m_vSpeed.x * 3;
			m_vPos.z += vSpd.z * m_vSpeed.z * 3;

			m_vPos.y += 2.0f;
			Gspeed += 0.1f;
			m_vPos.y -= (GRAVITY + Gspeed);
		}
	
		if (Hitfield == true&& slime_atk_flug==true)
		{
			slime_atk_flug = false;
			attackflag = false;
			Gspeed = 0.0f;
			knockbackflag = false;
		}
		else if (slime_atk_flug == false)
		{
			slime_atk_flug = true;
		}
		
	}
	//プレイヤーに対する攻撃処理
	if (attackflag && enemy_angry)
	{
		subvec = VSub(PlayerPos, m_vPos);

		Angle = atan2(subvec.x, subvec.z);

		VECTOR vSpd;
		vSpd = EnemyBase::Move(m_vPos, PlayerPos);
		if (knockbackflag == false)
		{
			m_vPos.x += vSpd.x * m_vSpeed.x * 3;
			m_vPos.z += vSpd.z * m_vSpeed.z * 3;

			m_vPos.y += 2.0f;
			Gspeed += 0.1f;
			m_vPos.y -= (GRAVITY + Gspeed);
		}

		if (Hitfield == true && slime_atk_flug == true)
		{
			slime_atk_flug = false;
			attackflag = false;
			Gspeed = 0.0f;
			knockbackflag = false;
		}
		else if (slime_atk_flug == false)
		{
			slime_atk_flug = true;
		}
	}
	//敵の移動----------------------
	//トロッコに対する移動処理
	if (enemy_angry == false && moverag <=0.0f&& attackflag == false&& Discovered_flag)
	{
		
		subvec = VSub(CartPos, m_vPos);

		Angle = atan2(subvec.x, subvec.z);

		VECTOR vSpd;
		vSpd = EnemyBase::Move(m_vPos, CartPos);
		// 現在座標に速度を加算する
		if (knockbackflag == false)
		{
			m_vPos.x += vSpd.x * m_vSpeed.x;
			m_vPos.z += vSpd.z * m_vSpeed.z;
		}
	}
	//プレイヤーに対する移動処理
	if (enemy_angry == true && attackflag == false)
	{
		subvec = VSub(PlayerPos, m_vPos);

		Angle = atan2(subvec.x, subvec.z);
		VECTOR vSpd;
		vSpd = EnemyBase::Move(m_vPos, PlayerPos);
		// 現在座標に速度を加算する
		if (moveflag == false)
		{
			if (knockbackflag == false)
			{
				m_vPos.x += vSpd.x * m_vSpeed.x;
				m_vPos.z += vSpd.z * m_vSpeed.z;
			}
		}
	}
	if (enemy_angry == false &&  Discovered_flag == false)//どちらも発見していない場合の処理
	{
		subvec = VSub(RandomPos, m_vPos);

		Angle = atan2(subvec.x, subvec.z);

		if (RandommoveTime <= 0.0f)
		{
			RandommoveX = GetRand(2) - 1;
			RandommoveZ = GetRand(2) - 1;
			RandommoveTime = MaxRandommoveTime;
		}
		if (RandommoveX != 0)
		{
			RandomPos = VGet(m_vPos.x + RandommoveX, m_vPos.y, m_vPos.z + RandommoveZ);

			VECTOR vSpd;
			vSpd = EnemyBase::Move(m_vPos, RandomPos);
			// 現在座標に速度を加算する
			if (moveflag == false)
			{
				if (knockbackflag == false)
				{
					m_vPos.x += vSpd.x * m_vSpeed.x;
					m_vPos.z += vSpd.z * m_vSpeed.z;
				}
			}
		}
		RandommoveTime--;
	}
	if (attackflag == false)
	{
		Gspeed += 0.1f;
		m_vPos.y -= (GRAVITY + Gspeed);
	}


	if (Hitfield == true)
	{
		attackflag = false;
		Gspeed = 0.0f;
 		knockbackflag = false;
	}
	Hitfield = GetHitfield;
	if ((v1.x > INTEREST_DISTANCE ||
		v1.x < -INTEREST_DISTANCE ||
		v1.z >INTEREST_DISTANCE ||
		v1.z < -INTEREST_DISTANCE)&& enemy_angry == true)
	{
		if (moveflag == false)
		{
			moverag = 60.0f;
		}
		moveflag = true;
	}
	if (moveflag == true)
	{
		moverag -= 1.0f;
		if (moverag <= 0.0f)
		{
			moveflag = false;
			enemy_angry = false;
		}
	}
}
//毎フレーム呼ぶ処理
void CEnemy::Step()
{
	CPlayData& playdata = CPlayData::get_instance();
		if (Dead_flag == true)
		{
			flame_through++;
			if (flame_through == 2)
			{
				Dead_flag = false;
				flame_through = 0;
			}
		}
		if (knockbackflag == true)
		{
			m_vPos = VAdd(m_vPos, knockbackRot);

			knockbackRot.x = knockbackRot.x - (knockbackRot.x / playdata.Getknockback_power());
			knockbackRot.z = knockbackRot.z - (knockbackRot.z / playdata.Getknockback_power());
			knockbackRot.y = knockbackRot.y;

			Gspeed += 0.1f;
			m_vPos.y -= (GRAVITY + Gspeed);

			if (GetHitfield == true)
			{
				attackflag = false;
				Gspeed = 0.0f;
				knockbackflag = false;
				
			}
		}
		else
		{
			if (m_vThrowAttackFlug == false && m_vAttackMovingflag == false)
			{
				enemy_hit = false;
			}

			if (!m_isActive)return;
			NormalExec(m_vPlayer_Pos, m_vCart_Pos, m_vPlayerActive, GetHitfield);
		}
		if (attackcooltime > 0.0f)
		{
			attackcooltime--;
		}
	//座標に速度を加算
	//一定速度を超えたら消す
	float fLength = 300.0f;
	if ( m_vPos.y < -fLength|| EnemyBase::GetStagenumber()  == 1)
	{
		m_isActive = false;
		enemy_hit = false;
		enemy_angry = false;
		m_vPos.y = 0.0f;
		attackflag = false;
		Gspeed = 0.0f;
		knockbackflag = false;
		Discovered_flag = false;
	}
	//座標更新
	MV1SetRotationXYZ(m_iHndl, VGet(0.0f, Angle + DX_PI_F, 0.0f));
	MV1SetPosition(m_iHndl, m_vPos);
	
}

//リクエスト
bool CEnemy::RequestEnemy(const VECTOR& vPos, bool tutorialflag)
{
	//すでに発射されている
	if (m_isActive)return false;
	if (tutorialflag)
	{
		m_vSpeed = ENEMY_TUTORIAL_MAXSPEED[0];
		m_vHealth = ENEMY_TUTORIAL_MAXHEALTH[0];
	}
	else
	{
		m_vSpeed = ENEMYMAXSPEED[0];
		m_vHealth = ENEMYMAXHEALTH[0];
	}
	m_vPos = vPos;
	m_isActive = true;
	MV1SetPosition(m_iHndl, m_vPos);
	return true;
}

void CEnemy::BulletHitCalc(float damage_taken)
{
	CSoundManager::Play(CSoundManager::SOUNDID_SE_MATERRIAL_ATTACK, CSoundManager::TYPE_SE);
	//とりあえずフラグを消すだけ
	m_vHealth -= damage_taken;
	knockbackflag = true;
	enemy_angry = true;
	take_money = 0;
	if (m_vHealth <= 0.0f) {//HPが0になったら削除
		enemy_hit = false;
		enemy_angry = false;
		m_isActive = false;
		Dead_flag = true;
		Deadnum++;
		take_money = (float)GetRand(60) + 120.0f;
	}
}
void CEnemy::PlayerHitCalc()
{
	enemy_angry = true;
	//if (attackflag == true && enemy_angry == true)
	//{
		knockbackflag = true;
		knockbackRot = KnockBack(m_vPlayer_Pos, KNOCKBACKPOWER, KNOCKBACKPOWERY);
		Gspeed = 0.0f;
		m_vPos.y += 1.0f;
	//}
	if (CSoundManager::IsPlay(CSoundManager::SOUNDID_SE_ENEMY_ATTACK1) == false && CSoundManager::IsPlay(CSoundManager::SOUNDID_SE_ENEMY_ATTACK2) == false)
	{
		randomsound = GetRand(1);
		if (randomsound == 0)
			CSoundManager::Play(CSoundManager::SOUNDID_SE_ENEMY_ATTACK1, CSoundManager::TYPE_SE);
		if (randomsound == 1)
			CSoundManager::Play(CSoundManager::SOUNDID_SE_ENEMY_ATTACK2, CSoundManager::TYPE_SE);
	}
}

void CEnemy::CartHitCalc()
{
	if (attackflag == true&& enemy_angry == false)
	{
		knockbackflag = true;
		knockbackRot = KnockBack(m_vCart_Pos, KNOCKBACKPOWER, KNOCKBACKPOWERY);
		Gspeed = 0.0f;
		m_vPos.y += 1.0f;
		if (attackcooltime <= 0.0f)
		{
			attackcooltime = attackMaxcooltime;
		}
		if (CSoundManager::IsPlay(CSoundManager::SOUNDID_SE_MINECART_DAMAGE1) == false && CSoundManager::IsPlay(CSoundManager::SOUNDID_SE_MINECART_DAMAGE2) == false)
		{
			randomsound = GetRand(1);
			if (randomsound == 0)
				CSoundManager::Play(CSoundManager::SOUNDID_SE_MINECART_DAMAGE1, CSoundManager::TYPE_SE);
			if (randomsound == 1)
				CSoundManager::Play(CSoundManager::SOUNDID_SE_MINECART_DAMAGE2, CSoundManager::TYPE_SE);
		}
	}
	
}
void CEnemy::AttackHitCalc(CPlayer& cplayer, bool ThrowAttackFlug,float damage_taken)
{
	take_money = 0;
	if (cplayer.GetAnimID() != damage_prev_anim)
	{
		if(ThrowAttackFlug == false)
		{
		enemy_hit = false;
		}
	}
	if (enemy_hit != true&& (cplayer.AttackMoving() == true || ThrowAttackFlug == true))//一度の攻撃で何度もヒットしないようにする処理
	{
		damage_prev_anim = cplayer.GetAnimID();
		knockbackflag = true;
		enemy_angry = true;
		m_vHealth -= damage_taken;
		enemy_hit = true;
		take_money = 0;
		Gspeed = 0.0f;
		m_vPos.y += 1.0f;
		knockbackRot = cplayer.GetPosition();
		knockbackRot = KnockBack(knockbackRot, KNOCKBACKPOWER, KNOCKBACKPOWERY);

		CSoundManager::Play(CSoundManager::SOUNDID_SE_ATTACK_HIT, CSoundManager::TYPE_SE);
		CEffekseerCtrl::Request(efkID, m_vPos, false);
	}
	if (m_vHealth <= 0.0f) {//HPが0になったら削除
		enemy_hit = false;
		enemy_angry = false;
		m_isActive = false;
		Dead_flag = true;
		knockbackflag = false;
		Deadnum++;
		take_money = (float)GetRand(take_Random_Money) + Mintake_Money;
	}
}

void CEnemy::SearchHitCalc()
{
	attackflag = true;
}

