#include "math.h"
#include "enemy_skull.h"


CEnemy3::CEnemy3()
{
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&v1, 0, sizeof(VECTOR));
	memset(&m_vSpeed, 0, sizeof(VECTOR));
	memset(&knockbackRot, 0, sizeof(VECTOR));
	memset(&shotrot, 0, sizeof(VECTOR));
	memset(&weapon_pos, 0, sizeof(MATRIX));
	m_iHndl = -1;
	m_fRadius = ENEMYRADIUS3;
	SearchRadius = SEARCHRADIUS3;
	m_isActive = false;
	m_vHealth = 0.0f;
	enemy_hit = false;
	dealing_damage = ENEMYDAMAGE3;
	enemy_angry = false;
	attackflag = false;
	memset(&m_fRot, 0, sizeof(VECTOR));
	moverag = 0.0f;
	moveflag = false;
	knockbackflag = false;
	Angle = 0.0f;
	Dead_flag = false;
	flame_through = 0;
	animID = 2;
	weapon_hndl = -1;
	frame = 0;	
	attackcooltime = 50.0f;
	take_money = 0;
	damage_prev_anim = -1;
	efkID = -1;
	randomsound = -1;
	Enemy_Kind = ENEMY_SKULL;
}

//デストラクタ
CEnemy3::~CEnemy3()
{
	//本来は必要ないけど、念のため
	Exit();
}

//初期化
void CEnemy3::Init()
{
	Dead_flag = false;
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&v1, 0, sizeof(VECTOR));
	memset(&m_vSpeed, 0, sizeof(VECTOR));
	m_iHndl = -1;
	m_fRadius = ENEMYRADIUS3;
	SearchRadius = SEARCHRADIUS3;
	m_isActive = false;
	m_vHealth = 0.0f;
	enemy_hit = false;
	dealing_damage = ENEMYDAMAGE3;
	enemy_angry = false;
	attackflag = false;
	memset(&m_fRot, 0, sizeof(VECTOR));
	moverag = 0.0f;
	moveflag = false;
	knockbackflag = false;
	Angle = 0.0f;
	Dead_flag = false;
	flame_through = 0;
	animID = 2;
	weapon_hndl = -1;
	frame = 0;
	attackcooltime = 50.0f;

}

//終了処理
void CEnemy3::Exit()
{
	//モデルハンドル解放
	if (m_iHndl != -1)
	{
		MV1DeleteModel(m_iHndl);
		m_iHndl = -1;
	}
	if (weapon_hndl != -1)
	{
		MV1DeleteModel(weapon_hndl);
		weapon_hndl = -1;
	}
	Dead_flag = false;
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&v1, 0, sizeof(VECTOR));
	memset(&m_vSpeed, 0, sizeof(VECTOR));
	m_iHndl = -1;
	m_fRadius = -1;
	SearchRadius = -1;
	m_isActive = false;
	m_vHealth = 0.0f;
	enemy_hit = false;
	dealing_damage = -1;
	enemy_angry = false;
	attackflag = false;
	memset(&m_fRot, 0, sizeof(VECTOR));
	moverag = 0.0f;
	moveflag = false;
	knockbackflag = false;
	Angle = 0.0f;
	Dead_flag = false;
	flame_through = 0;
	animID = -1;
	weapon_hndl = -1;
	frame = 0;
	attackcooltime = -1;
}

//データロード
void CEnemy3::Load(int Enemymodel)
{

	if (m_iHndl == -1)
	{
		m_iHndl = MV1DuplicateModel(Enemymodel);
		MV1SetScale(m_iHndl, VGet(0.1f, 0.1f, 0.1f));
	}
	if (weapon_hndl == -1)
	{
		weapon_hndl = MV1LoadModel(WEAPON_MODEL_PATH);
	}
	// アニメーションの関連付け
	StartAnimation(m_iHndl, animID, 0.25f);
	efkID = CEffekseerCtrl::LoadData("data/effect/damage.efk");
}

//描画処理
void CEnemy3::Draw()
{
	if (m_isActive)
	{
		weapon_pos = MV1GetFrameLocalWorldMatrix(m_iHndl, frame);

		MV1DrawModel(m_iHndl);
		CEffekseerCtrl::Draw();
		MV1SetMatrix(weapon_hndl, weapon_pos);
		MV1DrawModel(weapon_hndl);
	}
}
void CEnemy3::NormalExec(VECTOR PlayerPos, VECTOR CartPos, bool PlayerDown, bool GetHitfield)
{
	bool Hitfield = GetHitfield;
	//敵の攻撃-----------------
	VECTOR subvec;
	if (PlayerDown == false)
	{
		enemy_angry = false;
	}
	//トロッコに対する攻撃処理
	if (attackflag == true && enemy_angry == false)
	{
		Hitfield = false;
		subvec = VSub(CartPos, m_vPos);

		Angle = atan2(subvec.x, subvec.z);

		VECTOR vSpd; //敵の移動速度
		vSpd = Move(m_vPos, CartPos);

		// 現在座標に速度を加算する
		animID = 0;
		m_vPos.x += vSpd.x * m_vSpeed.x * 3;
		m_vPos.z += vSpd.z * m_vSpeed.z * 3;

		Gspeed += 0.1f;
		m_vPos.y -= (GRAVITY + Gspeed);

		if (Hitfield == true)
		{
			Gspeed = 0.0f;
			knockbackflag = false;
		}
	}

	//プレイヤーに対する攻撃処理
	if (attackflag == true && enemy_angry == true)
	{
		Hitfield = false;
		subvec = VSub(PlayerPos, m_vPos);

		Angle = atan2(subvec.x, subvec.z);

		VECTOR vSpd; //敵の移動速度
		vSpd = Move(m_vPos, PlayerPos);

		// 現在座標に速度を加算する
		
			animID = 0;
			m_vPos.x += vSpd.x * m_vSpeed.x * 3;
			m_vPos.z += vSpd.z * m_vSpeed.z * 3;

		
		Gspeed += 0.1f;
		m_vPos.y -= (GRAVITY + Gspeed);
		if (Hitfield == true)
		{
			Gspeed = 0.0f;
			knockbackflag = false;
		}
	}

	//敵の移動----------------------
	//トロッコに対する移動処理
	if (enemy_angry == false && moverag <= 0.0f && attackflag == false)
	{

		subvec = VSub(CartPos, m_vPos);

		Angle = atan2(subvec.x, subvec.z);

		VECTOR vSpd; //敵の移動速度
		vSpd = Move(m_vPos, CartPos);

		// 現在座標に速度を加算する
		m_vPos.x += vSpd.x * m_vSpeed.x;
		m_vPos.z += vSpd.z * m_vSpeed.z;

	}

	//プレイヤーに対する移動処理
	else if (enemy_angry == true && attackflag == false)
	{
		subvec = VSub(PlayerPos, m_vPos);

		Angle = atan2(subvec.x, subvec.z);

		VECTOR vSpd; //敵の移動速度
		vSpd = Move(m_vPos, PlayerPos);

		// 現在座標に速度を加算する
		if (moveflag == false)
		{
			m_vPos.x += vSpd.x * m_vSpeed.x;
			m_vPos.z += vSpd.z * m_vSpeed.z;
		}
	}
	if (attackflag == false)
	{
		Gspeed += 0.1f;
		m_vPos.y -= (GRAVITY + Gspeed);
	}
	Hitfield = GetHitfield;
	if (Hitfield == true)
	{

		Gspeed = 0.0f;
		knockbackflag = false;
	}

	if ((v1.x > INTEREST_DISTANCE3 ||
		v1.x < -INTEREST_DISTANCE3 ||
		v1.z >INTEREST_DISTANCE3 ||
		v1.z < -INTEREST_DISTANCE3) && enemy_angry == true)//一定距離離れると
	{
		if (moveflag == false)//1秒間のカウント後に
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
			animID = 2;
			moveflag = false;//ターゲッティングが外れる
			enemy_angry = false;
			attackflag = false;
		}
	}
	if (befanimId != animID)
		switch (animID)
		{
		case 0:
			StartAnimation(m_iHndl, 0,0.5f);
			break;
		case 1:
			StartAnimation(m_iHndl, 1, 0.5f);
			break;
		case 2:
			StartAnimation(m_iHndl, 2, 0.25f);
			break;
		}

	befanimId = animID;
	// アニメーション設定
	UpdateAnimation(m_iHndl);
}

void CEnemy3::ShotExec( ShotManager& cShotManager)
{
	//トロッコに対する攻撃処理
	if (attackflag == true && enemy_angry == false)
	{
		if (attackcooltime <= 0.0f)
		{
			VECTOR vPos = m_vPos;
			vPos.y += SHOT_Y;

			shotrot.x = sinf(Angle) * SHOTDECISION[2];
			shotrot.z = cosf(Angle) * SHOTDECISION[2];
			shotrot.y = 0;


			cShotManager.RequestShot(vPos, shotrot, Angle,4);
			attackcooltime = Shotmaxcount;
		}
		else
		{
			attackcooltime--;
		}
	}
	//プレイヤーに対する攻撃処理
	if (attackflag == true && enemy_angry == true)
	{
		if (attackcooltime <= 0.0f)
		{
			VECTOR vPos = m_vPos;
			vPos.y += SHOT_Y;

			shotrot.x = sinf(Angle) * SHOTDECISION[2];
			shotrot.z = cosf(Angle) * SHOTDECISION[2];
			shotrot.y = 0;

			cShotManager.RequestShot(vPos, shotrot, Angle,4);
			attackcooltime = Shotmaxcount;
		}
		else
		{
			attackcooltime--;
		}
	}
}

//毎フレーム呼ぶ処理
void CEnemy3::Step()
{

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
		knockbackRot.x = knockbackRot.x - (knockbackRot.x / 10);
		knockbackRot.z = knockbackRot.z - (knockbackRot.z / 10);
		knockbackRot.y = knockbackRot.y;

		Gspeed += 0.1f;
		m_vPos.y -= (GRAVITY + Gspeed);
		if (knockbackRot.x <= 0.6f && knockbackRot.z <= 0.6f)
		{
			knockbackflag = false;
			Gspeed = 0.0f;
			attackflag = false;
		}
	}
	if (m_vAttackMovingflag == false && m_vThrowAttackFlug == false)
	{
		enemy_hit = false;
	}
	if (!m_isActive)return;
	NormalExec(m_vPlayer_Pos, m_vCart_Pos, m_vPlayerActive, GetHitfield);

	ShotExec(cShotManager);
	//座標に速度を加算
	//m_vPos = VAdd(m_vPos, m_vSpeed);
	//m_vPos = VAdd(m_vPos, gravity);
	//gravity.y -= 0.1f;
	//一定速度を超えたら消す
	float fLength = 300.0f;
	if (m_vPos.y < -fLength || EnemyBase::GetStagenumber() == 1)
	{
		m_isActive = false;
		enemy_hit = false;
		enemy_angry = false;
		m_vPos.y = 0.0f;
		attackflag = false;
		Gspeed = 0.0f;
		knockbackflag = false;
		animID = 2;
		attackcooltime = 50.0f;
	}
	//座標更新
	MV1SetRotationXYZ(m_iHndl, VGet(0.0f, Angle + DX_PI_F, 0.0f));
	MV1SetPosition(m_iHndl, m_vPos);

}

//リクエスト
bool CEnemy3::RequestEnemy(const VECTOR& vPos,bool tutorialflag)
{
	//すでに発射されている
	if (m_isActive)return false;

	if (tutorialflag)
	{
		m_vSpeed = ENEMY_TUTORIAL_MAXSPEED[2];
		m_vHealth = ENEMY_TUTORIAL_MAXHEALTH[2];
	}
	else
	{
		m_vSpeed = ENEMYMAXSPEED[2];
		m_vHealth = ENEMYMAXHEALTH[2];
	}
	m_vPos = vPos;
	m_isActive = true;
	frame = 20;
	MV1SetPosition(m_iHndl, m_vPos);
	weapon_pos = MV1GetFrameLocalWorldMatrix(m_iHndl, frame);
	MV1SetMatrix(weapon_hndl, weapon_pos);
	
	return true;
}

void CEnemy3::BulletHitCalc(float damage_taken)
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
		animID = 2;
		attackcooltime = 50.0f;
		take_money = (float)GetRand(60) + 100.0f;
		Deadnum++;
	}
}

void CEnemy3::PlayerHitCalc()
{
	enemy_angry = true;
	if (attackflag == true && enemy_angry == true)
	{
		knockbackflag = true;
		knockbackRot = KnockBack(m_vCart_Pos, KNOCKBACKPOWER, KNOCKBACKPOWERY);
		Gspeed = 0.0f;
	}
	if (CSoundManager::IsPlay(CSoundManager::SOUNDID_SE_ENEMY_ATTACK1) == false && CSoundManager::IsPlay(CSoundManager::SOUNDID_SE_ENEMY_ATTACK2) == false)
	{
		randomsound = GetRand(1);
		if (randomsound == 0)
			CSoundManager::Play(CSoundManager::SOUNDID_SE_ENEMY_ATTACK1, CSoundManager::TYPE_SE);
		if (randomsound == 1)
			CSoundManager::Play(CSoundManager::SOUNDID_SE_ENEMY_ATTACK2, CSoundManager::TYPE_SE);
	}
}

void CEnemy3::CartHitCalc()
{
	if (attackflag == true && enemy_angry == false)
	{
		knockbackflag = true;
		knockbackRot = KnockBack(m_vCart_Pos, KNOCKBACKPOWER, KNOCKBACKPOWERY);
		Gspeed = 0.0f;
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

void CEnemy3::AttackHitCalc(CPlayer& cplayer, bool ThrowAttackflag, float damage_taken)
{
	take_money = 0;
	if (cplayer.GetAnimID() != damage_prev_anim)
	{
		if (ThrowAttackflag == false)
		{
			enemy_hit = false;
		}
	}
	if (enemy_hit != true && (cplayer.AttackMoving() == true || ThrowAttackflag == true))//一度の攻撃で何度もヒットしないようにする処理
	{
		take_money = 0;
		damage_prev_anim = cplayer.GetAnimID();
		knockbackflag = true;
		enemy_angry = true;
		m_vHealth -= damage_taken;
		enemy_hit = true;
		m_vPos.y += 2.0f;
		knockbackRot = cplayer.GetPosition();
		knockbackRot.x = (knockbackRot.x - m_vPos.x) * -KNOCKBACKPOWER;
		knockbackRot.z = (knockbackRot.z - m_vPos.z) * -KNOCKBACKPOWER;
		knockbackRot.y = KNOCKBACKPOWERY;

		CSoundManager::Play(CSoundManager::SOUNDID_SE_ATTACK_HIT, CSoundManager::TYPE_SE);
		CEffekseerCtrl::Request(efkID, m_vPos, false);
	}
	if (m_vHealth <= 0.0f) {//HPが0になったら削除
		enemy_hit = false;
		enemy_angry = false;
		m_isActive = false;
		Dead_flag = true;
		Deadnum++;
		animID = 2;
		attackcooltime = 50.0f;
		take_money = (float)GetRand(take_Random_Money) + Mintake_Money;
	}
}

void CEnemy3::SearchHitCalc()
{
	if (attackflag == false)
	{
		animID = 1;
	}
	
}

void CEnemy3::SearchPlayerHitCalc()
{
	if (attackflag == false)
	{
		enemy_angry = true;
		animID = 1;
	}

}
void CEnemy3::StartAnimation(int ModelHdl, int AnimeIndex, float AddTime) {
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

void CEnemy3::UpdateAnimation(int ModelHdl) {
	Anim_CurrentTime += Anim_AddTime;
	// アニメーションの再生時間を超える場合は時間を初期化
	if (Anim_CurrentTime > Anim_MaxTime) {
		Anim_CurrentTime = 0.0f;
		if (animID == 1)
		{
			attackflag = true;
		}
	}

	// アニメーション時間をセット
	MV1SetAttachAnimTime(ModelHdl, AnimeId, Anim_CurrentTime);
}