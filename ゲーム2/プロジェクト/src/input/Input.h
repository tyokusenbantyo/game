#pragma once

#define KEY_BUF_LEN		256
#define MOUSE_BUF_LEN	3
#define BUTTON_BUF_LEN	32
#define POV_BUF_LEN 4
//キーボード(特殊)
#define KEY_INPUT_MOVE 300//移動キーをいずれか入力した場合
//ボタン
#define BUTTON_X 0
#define BUTTON_A 1
#define BUTTON_B 2
#define BUTTON_Y 3
#define BUTTON_L1 4
#define BUTTON_R1 5
#define BUTTON_L2 6
#define BUTTON_R2 7
#define BUTTON_BACK 8
#define BUTTON_START 9
#define BUTTON_L3 10
#define BUTTON_R3 11
//スティック
#define STICK_LEFT 10
#define STICK_RIGHT 11
#define STICK_UP 12
#define STICK_DOWN 13
#define STICK_MOVE 14		//スティックを上下左右どれかに傾けているか
//L2R2(どれだけ深く推したか検知できるタイプ)
#define SPECIAL_L2_HALF 15	//L2を半分まで押したとき
#define SPECIAL_R2_HALF 16	//R2を半分まで押したとき
#define SPECIAL_L2_FULL 17	//L2を完全に押したとき
#define SPECIAL_R2_FULL 18	//R2を完全に押したとき
//十字ボタン
#define SWITCH_LEFT 0
#define SWITCH_RIGHT 1
#define SWITCH_UP 2
#define SWITCH_DOWN 3

#define SWITCH_RIGHTUP 4
#define SWITCH_RIGHTDOWN 5
#define SWITCH_LEFTUP 6
#define SWITCH_LEFTDOWN 7

#define STICK_DEADZONE 300
#define STICK_MINUSDEADZONE -300

#define L2R2_FULL 1000
#define L2R2_FALF 0


class Input
{
private:
	//現在フレームのキー情報
	static char currentKeyBuf[KEY_BUF_LEN];
	//現在フレームのマウス情報
	static char currentMouseBuf[MOUSE_BUF_LEN];
	//現在フレームのコントローラーボタン情報
	static int currentButtonBuf[BUTTON_BUF_LEN];
	//現在フレームのコントローラースティック情報
	static int CurrentRStickXBuf;
	//現在フレームのコントローラースティック情報
	static int CurrentRStickYBuf;
	//現在フレームのコントローラースティック情報
	static int CurrentLStickXBuf;
	//現在フレームのコントローラースティック情報
	static int CurrentLStickYBuf;
	//現在フレームのコントローラーR2もしくはL2情報
	static int currentL2_or_R2_Buf;
	//現在フレームのコントローラー十字キー情報
	static int currentPOVBuf[POV_BUF_LEN];

	static int switch_direction[8];

	//前のフレームのキー情報
	static char preKeyBuf[KEY_BUF_LEN];
	//前のフレームのキー情報
	static char preMouseBuf[MOUSE_BUF_LEN];
	//前のフレームのコントローラーボタン情報
	static int preButtonBuf[BUTTON_BUF_LEN];
	//前のフレームのコントローラースティック情報
	static int preRStickXBuf;
	//前のフレームのコントローラースティック情報
	static int preRStickYBuf;
	//前のフレームのコントローラースティック情報
	static int preLStickXBuf;
	//前のフレームのコントローラースティック情報
	static int preLStickYBuf;
	//前のフレームのコントローラーR2もしくはL2情報
	static int preL2_or_R2_Buf;
	//前のフレームのコントローラー十字キー情報
	static int prePOVBuf[POV_BUF_LEN];

	
public:
	//入力制御初期化
	static void Init();

	//入力制御ステップ
	//他のStepより早く呼ぶ
	static void Step();

	
	/*==========================================================
							キーボード
	==========================================================*/
	class Key
	{
	public:
		//今押された：KEY_INPUT_～
		static bool Push(int key_code);

		//押し続けられている：KEY_INPUT_～
		static bool Keep(int key_code);

		//たった今離された：KEY_INPUT_～
		static bool Release(int key_code);

		//=======================================

		//単純に押されているか：KEY_INPUT_～
		static bool Down(int key_code);
	};

	/*==========================================================
								マウス
	==========================================================*/
	class Mouse
	{
	public:
		//今押された：MOUSE_INPUT_LEFT or MOUSE_INPUT_RIGHT
		static bool Push(int key_code);

		//押し続けられている：MOUSE_INPUT_LEFT or MOUSE_INPUT_RIGHT
		static bool Keep(int key_code);

		//たった今離された：MOUSE_INPUT_LEFT or MOUSE_INPUT_RIGHT
		static bool Release(int key_code);
	};
	/*==========================================================
							コントローラー
	==========================================================*/
	class Control
	{
	public:
		//今押された：BUTTON_～
		static bool Push(int key_code);

		//押し続けられている：BUTTON_～
		static bool Keep(int key_code);

		//たった今離された：BUTTON_～
		static bool Release(int key_code);
		//=======================================

	//単純に押されているか：BUTTON_～
		static bool Down(int key_code);

	};
	/*==========================================================
							スティック
	==========================================================*/
	class Stick
	{
	public:
		//今押された：STICK_～
		static bool LPush(int key_code);

		//押し続けられている：STICK_～
		static bool LKeep(int key_code);

		//たった今離された：STICK_～
		static bool LRelease(int key_code);
		//=======================================

	//単純に押されているか：STICK_～
		static bool LDown(int key_code);
		//=======================================
		// 
		//今押された：STICK_～
		static bool RPush(int key_code);

		//押し続けられている：STICK_～
		static bool RKeep(int key_code);

		//たった今離された：STICK_～
		static bool RRelease(int key_code);
		//=======================================

	//単純に押されているか：KEY_INPUT_～
		static bool RDown(int key_code);
	};
	/*==========================================================
							R2 or L2
	==========================================================*/
	class Special
	{
	public:
		//今押された：SPECIAL_～
		static bool Push(int key_code);

		//押し続けられている：SPECIAL_～
		static bool Keep(int key_code);

		//たった今離された：SPECIAL_～
		static bool Release(int key_code);
		//=======================================

	//単純に押されているか：SPECIAL_～
		static bool Down(int key_code);
	};
	/*==========================================================
							十字ボタン
	==========================================================*/
	class POV
	{
	public:
		//今押された： SWITCH_～
		static bool Push(int key_code);

		//押し続けられている：SWITCH_～
		static bool Keep(int key_code);

		//たった今離された：SWITCH_～
		static bool Release(int key_code);
		//=======================================

	//単純に押されているか：SWITCH_～
		static bool Down(int key_code);
	};
};