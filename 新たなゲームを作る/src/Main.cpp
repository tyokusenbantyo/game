//ウィンドウを表示するプログラム（ひな形）

#include "DxLib.h"	//DXライブラリのインクルード
#include "math.h"
#include "Scene/SceneManager.h"
#include "shot/shotmanager.h"
#include "enemy/enemymanager.h"
#include "Input/Input.h"
#include "Common.h"
#include "FrameRate/FrameRate.h"
#include "PowerUP/Powerup.h"
#include "debug/debugStr.h"
#include "system/effekseer.h"


//#include "Effekseer.h"
// Win32アプリケーションは WinMain関数 から始まる
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	//ウィンドウの状態を設定する
	ChangeWindowMode(true);

	//DXライブラリの初期化
	if (DxLib_Init() == -1) {
		return -1;
	}

	// 画面サイズを変更
	SetGraphMode(SCREEN_SIZE_X, SCREEN_SIZE_Y, 32);

	//描画するスクリーンを設定する
	SetDrawScreen(DX_SCREEN_BACK);
	SetTransColor(255, 0, 255);
	//-----------------------------------------
	//一番最初に１回だけやる処理をここに書く
	SetMouseDispFlag(FALSE);

	//入力制御初期化
	Input::Init();
	CEffekseerCtrl::Init(15,2000);
	//シーン
	SceneManager cSceneManager;
	FrameRate framerate;
	CEffekseerCtrl effekseer;
	DebugString::GetInstance();
	
	//初期値セット
	//MV1SetPosition(tPlayer.m_iHndl, tPlayer.m_vPos);
	//-----------------------------------------
	
	//ゲームメインループ
	while (ProcessMessage() != -1)
	{
		framerate.Step();
		//60フレームに制限
		if (framerate.Play())
		{
			if (cSceneManager.GetENDFlug()==true)
			{
				//エスケープキーが押されたら終了
				effekseer.Exit();
				break;
			}
			//画面に表示されたものを初期化（１ループの１度だけ行う）
			ClearDrawScreen();

			//入力制御ステップ
			Input::Step();
			//-----------------------------------------
			//ここからゲームの本体を書くことになる
			//-----------------------------------------


			DebugString::GetInstance()->AddString(200, 10, "aaaaa");
				//フレームレート描画
			framerate.CalcFps();
			framerate.DrawCalc();

		}
		SetUseLighting(FALSE);
		//計算処理==========
		cSceneManager.Loop();
		//shotmanager.Step();
		//描画処理==========
		
		cSceneManager.Draw();
		//shotmanager.Draw();
		//==================
		//cCameraManager.Update();
		//==================
		//-----------------------------------------
		//ループの終わりに
		//フリップ関数
		ScreenFlip();

	}

	//-----------------------------------------
	//最後に１回だけやる処理をここに書く
	//shotmanager.Exit();
	//-----------------------------------------
	//DXライブラリの後処理
	DxLib_End();

	return 0;
}

