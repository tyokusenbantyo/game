#include "../Title_BackGround/title_background.h"

static const char FIELD_MODEL_PATH[] = { "model/field/titlestage.mv1" };
static const char SUPPORT_MODEL_PATH[] = { "model/support/Title_ikeruyokun.mv1" };
static const char PLAYER_MODEL_PATH[] = { "model/player/titleplayer.mv1" };
static const char SKY_MODEL_PATH[] = { "model/sky/titletenkyu.mv1" };
static const char SWORD_MODEL_PATH[] = { "model/player/titlesword.mv1" };
static const char STAR_MODEL_PATH[] = { "model/sky/titleTenkyu_ster.mv1" };


Title_Background::Title_Background()
{
	Init();
}

Title_Background::~Title_Background()
{
	Delete();
	Exit();
}

void Title_Background::Init()
{
	iGroundHndl = -1;
	iPlayerHndl = -1;
	iSkyHndl = -1;
	iSwordHndl = -1;
	SkysterHndl = -1;
	iSupportHndl = -1;
	//背景の初期化
	memset(&vGroundPos, 0, sizeof(VECTOR));
	memset(&vPlayerPos, 0, sizeof(VECTOR));
	memset(&vSkyPos, 0, sizeof(VECTOR));
	memset(&vSwordPos, 0, sizeof(VECTOR));
	memset(&vSupportPos, 0, sizeof(VECTOR));
	memset(&vSkysterRot, 0, sizeof(VECTOR));
	x = 0.0f, y = 0.0f, z = 0.0f;
	rx = -1.57f, ry = 0.0f, rz = 0.0f;
}

void Title_Background::Load()
{
	iPlayerHndl = MV1LoadModel(PLAYER_MODEL_PATH);
	iSkyHndl = MV1LoadModel(SKY_MODEL_PATH);
	iGroundHndl = MV1LoadModel(FIELD_MODEL_PATH);
	iSwordHndl = MV1LoadModel(SWORD_MODEL_PATH);
	iSupportHndl = MV1LoadModel(SUPPORT_MODEL_PATH);
	SkysterHndl = MV1LoadModel(STAR_MODEL_PATH);

	MV1SetScale(iSkyHndl, VGet(0.010f, 0.01f, 0.01f));
	MV1SetScale(SkysterHndl, VGet(0.010f, 0.01f, 0.01f));
	MV1SetScale(iGroundHndl, VGet(0.1f, 0.1f, 0.1f));
	MV1SetScale(iSwordHndl, VGet(0.05f, 0.05f, 0.05f));

	vSupportPos = { 20.0,7.0,-17.0 };
	vGroundPos = { 91.0f,7.0f,-121.0f };
	vSwordPos = { -83.0f,14.0f,106.0f };
	// アニメーションの関連付け
	StartAnimation(iPlayerHndl, animID, 0.25f);
	StartAnimation(iSupportHndl, Sup_animID, 0.25f);
}

void Title_Background::Update()
{
	// アニメーション設定
	UpdateAnimation(iPlayerHndl);
	UpdateAnimation(iSupportHndl);
	MV1SetPosition(iGroundHndl, vGroundPos);
	MV1SetPosition(iPlayerHndl, vPlayerPos);
	MV1SetPosition(iSkyHndl, vSkyPos);
	MV1SetPosition(iSwordHndl, vSwordPos);


	MV1SetRotationXYZ(iSkyHndl, {0.0f,1.3f,0.0f});
	MV1SetRotationXYZ(iGroundHndl, {12.6f,-0.3f,-0.2f });
	MV1SetRotationXYZ(iSwordHndl, { -1.57f,0.5f,-0.12f });

	MV1SetPosition(SkysterHndl, vSkyPos);
	MV1SetRotationXYZ(SkysterHndl, vSkysterRot);

	MV1SetScale(iSupportHndl, VGet(0.025f, 0.025f, 0.025f));
	MV1SetPosition(iSupportHndl, vSupportPos);

	if (vSkysterRot.y <= 6.28)
	{
		vSkysterRot.y += 0.0005f;
	}
	else
	{
		vSkysterRot.y = 0.0;
	}

	if (befanimId != animID)
		switch (animID)
		{
		case 0:
			StartAnimation(iPlayerHndl, 0, 0.25f);
		}
	befanimId = animID;

	if (Sup_befanimId != Sup_animID)
		switch (Sup_animID)
		{
		case 0:
			StartAnimation(iSupportHndl, 0, 0.25f);
		}
	Sup_befanimId = Sup_animID;

}

void Title_Background::Delete()
{
	MV1DeleteModel(iGroundHndl);
	MV1DeleteModel(iPlayerHndl);
	MV1DeleteModel(iSkyHndl);
	MV1DeleteModel(iSwordHndl);
	MV1DeleteModel(iSupportHndl);
	MV1DeleteModel(SkysterHndl);
}

void Title_Background::Draw()
{
	MV1DrawModel(iGroundHndl);
	MV1DrawModel(iPlayerHndl);
	MV1DrawModel(iSkyHndl);
	MV1DrawModel(iSwordHndl);
	MV1DrawModel(iSupportHndl);
	MV1DrawModel(SkysterHndl);
}

void Title_Background::Exit()
{
	Delete();
	iGroundHndl = -1;
	iPlayerHndl = -1;
	iSkyHndl = -1;
	iSwordHndl = -1;
	SkysterHndl = -1;

	rotateflag = false;
	moveflag = true;
	//アニメーション関連----------------------
	Anim_CurrentTime = 0.0f;		//現時点のアニメーション時間	
	Anim_AddTime = 0.0f;			//アニメーション加算時間
	Anim_MaxTime = 0.0f;			//使用中のアニメーションの時間
	AnimeId = -1;
	animID = 0;				//あにめID
	Sup_animID = 0;
	befanimId = -1;				//1フレーム前のあにめID

}

void Title_Background::StartAnimation(int ModelHdl, int AnimeIndex, float AddTime) {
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

void Title_Background::UpdateAnimation(int ModelHdl) {
	Anim_CurrentTime += Anim_AddTime;
	// アニメーションの再生時間を超える場合は時間を初期化
	if (Anim_CurrentTime > Anim_MaxTime) {
			Anim_CurrentTime = 0.0f;
	}
	
	// アニメーション時間をセット
	MV1SetAttachAnimTime(ModelHdl, AnimeId, Anim_CurrentTime);
}