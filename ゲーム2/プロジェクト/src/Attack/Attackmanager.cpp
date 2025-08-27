#include "Attackmanager.h"
#include "../system/Data.h"
//定義関連
static const char SWORD_MODEL_PATH1[] = { "model/player/sword.mm_v1" };

//コンストラクタ
AttackManager::AttackManager()
{

}


//デストラクタ
AttackManager::~AttackManager()
{

}

//初期化
void AttackManager::Init()
{
	cPlayerAttack.Init();
}


//ロード
void AttackManager::Load()
{
	m_iHndl = MV1LoadModel(SWORD_MODEL_PATH1);
	cPlayerAttack.Load(m_iHndl);
}

//終了処理
void AttackManager::Exit()
{
		cPlayerAttack.Exit();
}

//毎フレーム呼ぶ処理
void AttackManager::Step(bool DashAttackflag, VECTOR PlayerPos, bool ThrowAttackflag)
{
	CData& data = CData::get_instance();
	cPlayerAttack.Step(data.GetPlayerLevel(data.CARD_POWER), DashAttackflag, PlayerPos, ThrowAttackflag);
}

//更新処理
void AttackManager::Draw()
{
		cPlayerAttack.Draw();
}

//プレイヤーのショットリクエスト
void AttackManager::RequestPlayerAttack(const VECTOR& vPos,const VECTOR& atkrot)
{
	cPlayerAttack.RequestAttack(vPos, atkrot);
}