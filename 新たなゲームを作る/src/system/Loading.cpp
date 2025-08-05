#include "Loading.h"
#include "../system/Data.h"

static const char TITLE_SUPPORT_MODEL_PATH[] = { "model/support/Title_ikeruyokun.mv1" };

CLoading::CLoading()
{

}
//デストラクタ
CLoading::~CLoading()
{
	Delete();
	Exit();
}

//初期化
void CLoading::Init()
{
	//ひとまず安全そうな値を入れておく
	Init(VGet(0.0f, 0.0f, 0.0f), VGet(0.0f, 0.0f, 0.0f));
}

//初期化
void CLoading::Init(VECTOR vPos, VECTOR vRot)
{
	Now_Graph_num = 0;

}

void CLoading::Exit()
{
	Now_Graph_num = 0;
}

void CLoading::Delete()
{
	Now_Graph_num = 0;
}

void CLoading::Load()
{

}

void CLoading::Step()
{
	Update();
}
void CLoading::Update()
{
}

//描画処理
void CLoading::Draw(bool fadeflag)
{
	CData& data = CData::get_instance();
	if (fadeflag)
	{
		if (CheckHandleASyncLoad(data.GetLoadGraph(0)) == FALSE)
		{
			data.SetLoadingCount(data.GetLoadingCount()+1.0f);
			if (data.GetLoadingCount() >= 30)
			{
				if (Now_Graph_num >= 3)
				{
					Now_Graph_num = 0;
				}
				else
				{
					Now_Graph_num++;
					data.SetLoadingCount(0);
				}
			}
			DrawGraph(0, 0, data.GetLoadGraph(Now_Graph_num), TRUE);
		}
	}
	
}
