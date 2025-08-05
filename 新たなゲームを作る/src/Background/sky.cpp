#include "sky.h"
#include "math.h"

static const char SKY_MODEL_PATH[] = { "model/sky/sky.mv1" };
static const char NIGHT_MODEL_PATH[] = { "model/sky/nightTenkyu.mv1" };


CSky::CSky()
{
	iSkyHndl = -1;
	//îwåiÇÃèâä˙âª
	vSkyPos = { 0.0f,0.0f,0.0f };
	skyrotate = 0.0f;
}

CSky::~CSky()
{
	Delete();
	Exit();
}

void CSky::Init()
{


}

void CSky::Load()
{
	
	iSkyHndl = MV1LoadModel(SKY_MODEL_PATH);
}

void CSky::Update()
{
	
	
	MV1SetPosition(iSkyHndl, cPlayer.GetPosition());
	MV1SetScale(iSkyHndl, VGet(0.7f, 0.7f, 0.7f));
}

void CSky::Delete()
{
	MV1DeleteModel(iSkyHndl);
}

void CSky::Step(VECTOR Pos)
{
	vSkyPos = Pos;
	skyrotate += 0.01f;
	MV1SetRotationXYZ(iSkyHndl, VGet(0.0f, skyrotate * DX_PI_F / 180.0f, 0.0f));
	MV1SetPosition(iSkyHndl, vSkyPos);
}

void CSky::Draw()
{
	MV1DrawModel(iSkyHndl);
}

void CSky::Exit()
{

}