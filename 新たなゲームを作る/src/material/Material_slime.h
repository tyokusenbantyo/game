#pragma once
#include <DxLib.h>
#include "../Input/Input.h"
#include "../material/MaterialBase.h"

class CMaterial_slime:public CMaterialBase
{
	
public:
	//コンストラクタ・デストラクタ
	CMaterial_slime();
	~CMaterial_slime();

	//初期化
	void Init();

	//データロード
	void Load(int modelhndl);
	//終了処理
	void Exit();
	//毎フレーム呼ぶ処理
	void Step();
	//描画処理
	void Draw();
	
	//リクエスト
	// vPos :初期座標
	// vSpeed :移動速度(方向ベクトルで）
	//　@return　：true = リクエスト成功false=失敗
	bool RequestMaterial(const VECTOR& vPos, const VECTOR& vSpeed);
	//生存判定
	// @return : true = 生存 false = 死亡
	bool IsActive() { return m_isActive; }

	inline VECTOR HitPosition() { return m_vPos; }
	//vpos :座標を保存する変数
	void GetPosition(VECTOR& vPos) { vPos = m_vPos; }
	//半径取得
	float GetRadius(void) { return m_fRadius; }

};