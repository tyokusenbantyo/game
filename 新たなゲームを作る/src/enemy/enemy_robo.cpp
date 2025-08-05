#include "math.h"
#include "enemy_robo.h"


CEnemy4::CEnemy4()
{
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&v1, 0, sizeof(VECTOR));
	memset(&m_vSpeed, 0, sizeof(VECTOR));
	m_iHndl = -1;
	m_fRadius = ENEMYRADIUS4;
	SearchRadius = SEARCHRADIUS;
	m_isActive = false;
	m_vHealth = 0.0f;
	enemy_hit = false;
	dealing_damage = ENEMYDAMAGE4;
	attackflag = false;
	memset(&m_fRot, 0, sizeof(VECTOR));
	moverag = 0.0f;
	moveflag = false;
	knockbackflag = false;
	Angle = 0.0f;
	Dead_flag = false;
	flame_through = 0;
	take_money = 0;
	damage_prev_anim = 0;
	randomsound = 0;
	Enemy_Kind = ENEMY_ROBO;
}

//デストラクタ
CEnemy4::~CEnemy4()
{
	//本来は必要ないけど、念のため
	Exit();
}

//初期化
void CEnemy4::Init()
{

	Dead_flag = false;
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&v1, 0, sizeof(VECTOR));
	memset(&m_vSpeed, 0, sizeof(VECTOR));
	m_iHndl = -1;
	m_fRadius = ENEMYRADIUS4;
	SearchRadius = SEARCHRADIUS;
	m_isActive = false;
	m_vHealth = 0.0f;
	enemy_hit = false;
	dealing_damage = ENEMYDAMAGE4;
	attackflag = false;
	memset(&m_fRot, 0, sizeof(VECTOR));
	moverag = 0.0f;
	moveflag = false;
	knockbackflag = false;
	Angle = 0.0f;
	Dead_flag = false;
	flame_through = 0;
	take_money = 0;
	animID = 3;
	attackcooltime = Maxboomtime;
}

//終了処理
void CEnemy4::Exit()
{
	//モデルハンドル解放
	if (m_iHndl != -1)
	{
		MV1DeleteModel(m_iHndl);
		m_iHndl = -1;
	}
	Dead_flag = false;
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&v1, 0, sizeof(VECTOR));
	memset(&m_vSpeed, 0, sizeof(VECTOR));
	m_iHndl = -1;
	m_fRadius = ENEMYRADIUS4;
	SearchRadius = SEARCHRADIUS;
	m_isActive = false;
	m_vHealth = 0.0f;
	enemy_hit = false;
	dealing_damage = ENEMYDAMAGE4;
	attackflag = false;
	memset(&m_fRot, 0, sizeof(VECTOR));
	moverag = -1;
	moveflag = false;
	knockbackflag = false;
	Angle = -1;
	Dead_flag = false;
	flame_through = 0;
	take_money = -1;
	animID = -1;
	attackcooltime = Maxboomtime;
}

//データロード
void CEnemy4::Load(int Enemymodel)
{
	if (m_iHndl == -1)
	{
		m_iHndl = MV1DuplicateModel(Enemymodel);
		MV1SetScale(m_iHndl, VGet(0.05f, 0.05f, 0.05f));
	}
	// アニメーションの関連付け
	StartAnimation(m_iHndl, animID, 0.25f);
	efkID = CEffekseerCtrl::LoadData("data/effect/damage.efk");
}

//描画処理
void CEnemy4::Draw()
{
	if (m_isActive)
	{
		MV1DrawModel(m_iHndl);
		CEffekseerCtrl::Draw();
	}
}
void CEnemy4::NormalExec(VECTOR PlayerPos, VECTOR CartPos, bool PlayerDown, bool GetHitfield)
{
	bool Hitfield = GetHitfield;
	VECTOR subvec;

	//敵の移動----------------------
	//トロッコに対する移動処理
	if (moverag <= 0.0f)
	{

		subvec = VSub(CartPos, m_vPos);

		Angle = atan2(subvec.x, subvec.z);
		VECTOR vSpd; //敵の移動速度
		vSpd = EnemyBase::Move(m_vPos, CartPos);

		// 現在座標に速度を加算する
		m_vPos.x += vSpd.x * m_vSpeed.x;
		m_vPos.z += vSpd.z * m_vSpeed.z;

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

	
}

//毎フレーム呼ぶ処理
void  CEnemy4::Step() 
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
	if (m_vThrowAttackFlug == false && m_vAttackMovingflag == false)
	{
		enemy_hit = false;
	}
	if (!m_isActive)return;
	NormalExec(m_vPlayer_Pos, m_vCart_Pos, m_vPlayerActive, GetHitfield);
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
		m_vPos.y = 0.0f;
		attackflag = false;
		Gspeed = 0.0f;
		knockbackflag = false;
	}
	//座標更新
	MV1SetRotationXYZ(m_iHndl, VGet(0.0f, Angle + DX_PI_F, 0.0f));
	MV1SetPosition(m_iHndl, m_vPos);
	if (befanimId != animID)
		switch (animID)
		{
		case 0:
			StartAnimation(m_iHndl, 0, 0.5f);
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

//リクエスト
bool CEnemy4::RequestEnemy(const VECTOR& vPos,bool tutorialflag)
{
	//すでに発射されている
	if (m_isActive)return false;

	if (tutorialflag)
	{
		m_vSpeed = ENEMY_TUTORIAL_MAXSPEED[3];
		m_vHealth = ENEMY_TUTORIAL_MAXHEALTH[3];
	}
	else
	{
		m_vSpeed = ENEMYMAXSPEED[3];
		m_vHealth = ENEMYMAXHEALTH[3];
	}
	m_vPos = vPos;
	m_isActive = true;

	MV1SetPosition(m_iHndl, m_vPos);
	return true;
}

void CEnemy4::PlayerHitCalc()
{

}

void CEnemy4::BulletHitCalc(float damage_taken)
{
	CSoundManager::Play(CSoundManager::SOUNDID_SE_MATERRIAL_ATTACK, CSoundManager::TYPE_SE);
	//とりあえずフラグを消すだけ
	m_vHealth -= damage_taken;
	knockbackflag = true;
	take_money = 0;
	if (m_vHealth <= 0.0f) {//HPが0になったら削除
		enemy_hit = false;
		m_isActive = false;
		Dead_flag = true;
		take_money = GetRand(take_Random_Money) + Mintake_Money;
		Deadnum++;
	}

}
void CEnemy4::CartHitCalc()
{
		if (attackcooltime > 0)//自爆まで時間があるときは
		{
			attackcooltime--;
		}
		else
		{
			attackflag = true;
		}
		if (boomcompleteflag == true)
		{
			attackcooltime = 300;
			m_vHealth = 0;
			m_isActive = false;
			enemy_hit = false;
			m_isActive = false;
			Dead_flag = true;
		}
		if (attackflag == true)
		{
			CSoundManager::Play(CSoundManager::SOUNDID_SE_BOMB, CSoundManager::TYPE_SE);
			boomcompleteflag = true;
		}
		
}
void CEnemy4::AttackHitCalc(CPlayer& cplayer, bool ThrowAttackflag, float damage_taken)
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
		damage_prev_anim = cplayer.GetAnimID();
		knockbackflag = true;
		m_vHealth -= damage_taken;
		enemy_hit = true;
		m_vPos.y += 2.0f;
		take_money = 0;
		CSoundManager::Play(CSoundManager::SOUNDID_SE_ATTACK_HIT, CSoundManager::TYPE_SE);
		CEffekseerCtrl::Request(efkID, m_vPos, false);
	}
	if (m_vHealth <= 0.0f) {//HPが0になったら削除
		enemy_hit = false;
		m_isActive = false;
		Dead_flag = true;
		take_money = (float)GetRand(60) + 300.0f;
		Deadnum++;
	}
}
void CEnemy4::SearchHitCalc()
{

}

void CEnemy4::StartAnimation(int ModelHdl, int AnimeIndex, float AddTime) {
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

void CEnemy4::UpdateAnimation(int ModelHdl) {
	Anim_CurrentTime += Anim_AddTime;
	// アニメーションの再生時間を超える場合は時間を初期化
	if (Anim_CurrentTime > Anim_MaxTime) {
		Anim_CurrentTime = 0.0f;
	}

	// アニメーション時間をセット
	MV1SetAttachAnimTime(ModelHdl, AnimeId, Anim_CurrentTime);
}