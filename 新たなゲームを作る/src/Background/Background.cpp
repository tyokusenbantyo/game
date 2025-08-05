#include "Background.h"
#include "math.h"


static const char FIELD_MODEL_PATH[] = { "model/field/stage.mv1" };

Background::Background()
{
	m_iGroundHndl = -1;
	//îwåiÇÃèâä˙âª
	m_vGroundPos = { 0.0f,0.0f,0.0f };
}

Background::~Background()
{
	Delete();
	Exit();
}

void Background::Init()
{

	
}

void Background::Load()
{
	m_iGroundHndl = MV1LoadModel(FIELD_MODEL_PATH);
}

void Background::Update()
{
	MV1SetPosition(m_iGroundHndl, m_vGroundPos);
}

void Background::Delete()
{
	MV1DeleteModel(m_iGroundHndl);
}

void Background::Draw()
{
	MV1DrawModel(m_iGroundHndl);
}

void Background::Exit()
{

}