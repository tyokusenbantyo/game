#include "math.h"
#include "enemy_goblin.h"

CEnemy2::CEnemy2()
{
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&v1, 0, sizeof(VECTOR));
	memset(&m_vSpeed, 0, sizeof(VECTOR));
	memset(&knockbackRot, 0, sizeof(VECTOR));
	m_iHndl = -1;
	m_fRadius = ENEMYRADIUS2;
	SearchRadius = SEARCHRADIUS2;
	m_isActive = false;
	m_vHealth = 0.0f;
	enemy_hit = false;
	dealing_damage = 0;
	enemy_angry = false;
	attackflag = false;
	memset(&m_fRot, 0, sizeof(VECTOR));
	moverag = 0.0f;
	moveflag = false;
	knockbackflag = false;
	Angle = 0.0f;
	Dead_flag = false;
	flame_through = 0;
	animID = ENEMY_WALK;
	distanceflag = false;
	take_money = 0;
	attackcooltime = attackMaxcooltime;
	damage_prev_anim = -1;
	efkID = -1;
	randomsound = -1;
	Enemy_Kind = ENEMY_GOBLIN;
	RandommoveX = 0;
	RandommoveZ = 0;
	RandommoveTime = MaxRandommoveTime;
}

//デストラクタ
CEnemy2::~CEnemy2()
{
	//本来は必要ないけど、念のため
	Exit();
}

//初期化
void CEnemy2::Init()
{
	Dead_flag = false;
	m_iHndl = -1;
	m_fRadius = ENEMYRADIUS2;
	SearchRadius = SEARCHRADIUS2;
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
	animID = ENEMY_WALK;
	distanceflag = false;
	attackcooltime = attackMaxcooltime;
	Discovered_flag = false;
	RandommoveTime = 0.0f;
	RandommoveX = 0;
	RandommoveZ = 0;
}

//終了処理
void CEnemy2::Exit()
{
	//モデルハンドル解放
	if (m_iHndl != -1)
	{
		MV1DeleteModel(m_iHndl);
		m_iHndl = -1;
	}
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&v1, 0, sizeof(VECTOR));
	memset(&m_vSpeed, 0, sizeof(VECTOR));
	Dead_flag = false;
	m_iHndl = -1;
	m_fRadius =-1;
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
	distanceflag = false;
	attackcooltime = attackMaxcooltime;
	Discovered_flag = false;
	RandommoveTime = 0.0f;
	RandommoveX = 0;
	RandommoveZ = 0;
}

//データロード
void CEnemy2::Load(int Enemymodel)
{

	if (m_iHndl == -1)
	{
		m_iHndl = MV1DuplicateModel(Enemymodel);
		MV1SetScale(m_iHndl, VGet(0.02f, 0.02f, 0.02f));
	}
	// アニメーションの関連付け
	StartAnimation(m_iHndl, animID, 0.25f);
	efkID = CEffekseerCtrl::LoadData("data/effect/damage.efk");
}

//描画処理
void CEnemy2::Draw()
{
	if (m_isActive)
	{
		MV1DrawModel(m_iHndl);
		CEffekseerCtrl::Draw();
	}
}

void CEnemy2::NormalExec(VECTOR PlayerPos, VECTOR CartPos, bool PlayerDown, bool GetHitfield)
{
	bool Hitfield = GetHitfield;
	//敵の攻撃-----------------
	VECTOR subvec;
	if (PlayerDown == false)
	{
		enemy_angry = false;
	}
	//トロッコに対する攻撃処理
	if (attackflag == true && enemy_angry == false&& Discovered_flag)
	{
		Hitfield = false;
		subvec = VSub(CartPos, m_vPos);

		Angle = atan2(subvec.x, subvec.z);


		VECTOR vSpd; //敵の移動速度
		vSpd = EnemyBase::Move(m_vPos, CartPos);
		// 現在座標に速度を加算する
		if (knockbackflag == false)
		{
			m_vPos.x += vSpd.x * m_vSpeed.x * 3;
			m_vPos.z += vSpd.z * m_vSpeed.z * 3;
			animID = ENEMY_WALK;


			m_vPos.y += 3.0f;
			Gspeed += 0.2f;
			m_vPos.y -= (GRAVITY + Gspeed);
		}
	}
	//プレイヤーに対する攻撃処理
	if (attackflag == true && enemy_angry == true)
	{
		Hitfield = false;
		subvec = VSub(PlayerPos, m_vPos);

		Angle = atan2(subvec.x, subvec.z);

		VECTOR vSpd; //敵の移動速度
		vSpd = EnemyBase::Move(m_vPos, PlayerPos);

		// 現在座標に速度を加算する
		if (knockbackflag == false)
		{

			m_vPos.x += vSpd.x * m_vSpeed.x * 3;
			m_vPos.z += vSpd.z * m_vSpeed.z * 3;
			animID = ENEMY_WALK;
			m_vPos.y += 3.0f;
			Gspeed += 0.2f;
			m_vPos.y -= (GRAVITY + Gspeed);
		}
	}
	//敵の移動----------------------
	//トロッコに対する移動処理
	if (enemy_angry == false && moverag <= 0.0f && attackflag == false&& Discovered_flag)
	{
		animID = ENEMY_WALK;
		subvec = VSub(CartPos, m_vPos);

		Angle = atan2(subvec.x, subvec.z);


		VECTOR vSpd; //敵の移動速度
		vSpd = EnemyBase::Move(m_vPos, CartPos);

		// 現在座標に速度を加算する
		if (distanceflag == true)
		{
			m_vPos.x += vSpd.x * -m_vSpeed.x;
			m_vPos.z += vSpd.z * -m_vSpeed.z;
			distanceflag = false;
		}
		else
		{
			m_vPos.x += vSpd.x * m_vSpeed.x;
			m_vPos.z += vSpd.z * m_vSpeed.z;
		}
	}
	//プレイヤーに対する移動処理
	if (enemy_angry == true && attackflag == false)
	{
		animID = ENEMY_WALK;
		subvec = VSub(PlayerPos, m_vPos);

		Angle = atan2(subvec.x, subvec.z);

		VECTOR vSpd; //敵の移動速度
		vSpd = EnemyBase::Move(m_vPos, PlayerPos);

		// 現在座標に速度を加算する
		if (moveflag == true && distanceflag == true)
		{
			//攻撃後は一定時間攻撃対象から一定の間合いを取るように離れる。
			m_vPos.x += vSpd.x * -m_vSpeed.x;
			m_vPos.z += vSpd.z * -m_vSpeed.z;

			//下記のフラグがtrueだと離れ続けるので、trueとfalseを繰り返して一定の間合いをとるように
			distanceflag = false;

		}
		else
		{
			m_vPos.x += vSpd.x * m_vSpeed.x;
			m_vPos.z += vSpd.z * m_vSpeed.z;
		}
	}
	//どちらも発見していない場合の処理
	if (enemy_angry == false && Discovered_flag == false)
	{
		
		subvec = VSub(RandomPos, m_vPos);

		Angle = atan2(subvec.x, subvec.z);

		if (RandommoveTime <= 0.0f)
		{
			//移動していない場合8方向からランダムな方向に移動する
			RandommoveX = GetRand(2) - 1;
			RandommoveZ = GetRand(2) - 1;
			RandommoveTime = MaxRandommoveTime;
		}
		if (RandommoveX != 0 && RandommoveZ != 0)
		{
			animID = ENEMY_WALK;
			RandomPos = VGet(m_vPos.x + RandommoveX, m_vPos.y, m_vPos.z + RandommoveZ);

			VECTOR vSpd; //敵の移動速度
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
		else
		{
			animID = ENEMY_STOP;
		}
		RandommoveTime--;
	}
	if (attackflag == false)
	{
		Gspeed += 0.01f;
		m_vPos.y -= (GRAVITY + Gspeed);
	}
	if (attackcooltime > 0.0f)
	{
		attackcooltime--;
	}
	Hitfield = GetHitfield;
	if (Hitfield == true)
	{
		attackflag = false;
		Gspeed = 0.0f;
		knockbackflag = false;
		animID = ENEMY_WALK;
	}

	if ((v1.x > INTEREST_DISTANCE2 ||
		v1.x < -INTEREST_DISTANCE2 ||
		v1.z >INTEREST_DISTANCE2 ||
		v1.z < -INTEREST_DISTANCE2) && enemy_angry == true)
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
		animID = ENEMY_STOP;
		if (moverag <= 0.0f)
		{
			animID = ENEMY_WALK;
			moveflag = false;
			enemy_angry = false;
		}
	}
	if (befanimId != animID)
		switch (animID)
		{
		case ENEMY_ATTACK:
			StartAnimation(m_iHndl, ENEMY_ATTACK, 1.0f);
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
//毎フレーム呼ぶ処理
void CEnemy2::Step()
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
		if (GetHitfield==true)
		{
			knockbackflag = false;
			Gspeed = 0.0f;
			attackflag = false;
		}
		animID = ENEMY_ATTACK;
	}
	else
	{
		if (m_vAttackMovingflag == false && m_vThrowAttackFlug == false)
		{
			enemy_hit = false;
		}
		if (!m_isActive)return;
		NormalExec(m_vPlayer_Pos, m_vCart_Pos, m_vPlayerActive, GetHitfield);
	}
	if (attackcooltime > 0.0f)
	{
		dealing_damage = 0.0f;
	}
	else
	{
		dealing_damage = ENEMYDAMAGE2;
	}
	
	

	//一定高度を超えたら消す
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
		animID = ENEMY_WALK;
		Discovered_flag = false;
	}
	//座標更新
	MV1SetRotationXYZ(m_iHndl, VGet(0.0f, Angle + DX_PI_F, 0.0f));
	MV1SetPosition(m_iHndl, m_vPos);
}


//リクエスト
bool CEnemy2::RequestEnemy(const VECTOR& vPos, bool tutorialflag)
{
	//すでに発射されている
	if (m_isActive)return false;

	if (tutorialflag)
	{
		m_vSpeed = ENEMY_TUTORIAL_MAXSPEED[1];
		m_vHealth = ENEMY_TUTORIAL_MAXHEALTH[1];
	}
	else
	{
		m_vSpeed = ENEMYMAXSPEED[1];
		m_vHealth = ENEMYMAXHEALTH[1];
	}
	m_vPos = vPos;
	m_isActive = true;
	attackcooltime = attackMaxcooltime;

	MV1SetPosition(m_iHndl, m_vPos);
	return true;
}

void CEnemy2::BulletHitCalc(float damage_taken)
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
		animID = ENEMY_WALK;
		distanceflag = false;
		attackflag = false;
		take_money = (float)GetRand(60) + 70.0f;
		Deadnum++;
	}
}

void CEnemy2::PlayerHitCalc()
{
	//どのような場合でも、プレイヤーにヒットした際は、標的をプレイヤーに切り替える。
	enemy_angry = true;
	if ((attackflag == true && enemy_angry == true) && attackcooltime <= 0.0f)
	{
		knockbackflag = true;
		knockbackRot = KnockBack(m_vPlayer_Pos, KNOCKBACKPOWER, KNOCKBACKPOWERY);
		Gspeed = 0.0f;
		attackcooltime = attackMaxcooltime;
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

void CEnemy2::CartHitCalc()
{
	//プレイヤーを狙っていないかつ、攻撃のクールダウンが0であることで起動
	if ((attackflag == true && enemy_angry == false) && attackcooltime <= 0.0f)
	{
		//敵ヒット時にノックバックフラグをtrueにする
		knockbackflag = true;
		knockbackRot = KnockBack(m_vCart_Pos, KNOCKBACKPOWER2, KNOCKBACKPOWERY2);

		//ジャンプ時にヒットした際に埋まらないために重力加速度をリセット
		Gspeed = 0.0f;
		attackcooltime = attackMaxcooltime;
		//ヒット時の効果音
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
void CEnemy2::AttackHitCalc(CPlayer& cplayer,bool ThrowAttackflag, float damage_taken)
{
	if (cplayer.GetAnimID() != damage_prev_anim)
	{
		if (ThrowAttackflag == false)
		{
			enemy_hit = false;
		}
	}
	take_money = 0;
	if ((enemy_hit != true && (cplayer.AttackMoving() == true || ThrowAttackflag == true)))//一度の攻撃で何度もヒットしないようにする処理
	{
		attackcooltime = attackMaxcooltime;
		damage_prev_anim = cplayer.GetAnimID();
		knockbackflag = true;
		enemy_angry = true;
		m_vHealth -= damage_taken;
		enemy_hit = true;
		Gspeed = 0.0f;
		knockbackRot = KnockBack(m_vPlayer_Pos, KNOCKBACKPOWER, KNOCKBACKPOWERY);
		CSoundManager::Play(CSoundManager::SOUNDID_SE_ATTACK_HIT, CSoundManager::TYPE_SE);
		CEffekseerCtrl::Request(efkID, m_vPos, false);
	}
	if (m_vHealth <= 0.0f) {//HPが0になったら削除
		enemy_hit = false;
		enemy_angry = false;
		m_isActive = false;
		Dead_flag = true;
		Deadnum++;
		take_money = (float)GetRand(take_Random_Money) + Mintake_Money;
		animID = ENEMY_WALK;
		attackflag = false;
	}
}
void CEnemy2::SearchHitCalc()
{
	if (attackcooltime <= 0.0f)
	{
		attackflag = true;
		distanceflag = false;
	}
	else
	{
		distanceflag = true;
	}
}

void CEnemy2::StartAnimation(int ModelHdl, int AnimeIndex, float AddTime) {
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

void CEnemy2::UpdateAnimation(int ModelHdl) {
	Anim_CurrentTime += Anim_AddTime;
	// アニメーションの再生時間を超える場合は時間を初期化
	if (Anim_CurrentTime > Anim_MaxTime) {
		Anim_CurrentTime = 0.0f;
	}

	// アニメーション時間をセット
	MV1SetAttachAnimTime(ModelHdl, AnimeId, Anim_CurrentTime);
}