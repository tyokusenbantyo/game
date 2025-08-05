#include"DxLib.h"
#include"Input.h"

//現在フレームのキー情報
char Input::currentKeyBuf[KEY_BUF_LEN];
//現在フレームのマウス情報
char Input::currentMouseBuf[MOUSE_BUF_LEN];
//現在フレームのコントローラーボタン情報
int Input::currentButtonBuf[BUTTON_BUF_LEN];
//現在フレームのコントローラースティック情報
int Input::CurrentRStickXBuf;
//現在フレームのコントローラースティック情報
int Input::CurrentRStickYBuf;
//現在フレームのコントローラースティック情報
int Input::CurrentLStickXBuf;
//現在フレームのコントローラースティック情報
int Input::CurrentLStickYBuf;
//現在フレームのコントローラーR2もしくはL2情報
int Input::currentL2_or_R2_Buf;
//現在フレームのコントローラー十字キー情報
int Input::currentPOVBuf[POV_BUF_LEN];

int  Input::switch_direction[8];

//前のフレームのキー情報
char Input::preKeyBuf[KEY_BUF_LEN];
//前のフレームのキー情報
char Input::preMouseBuf[MOUSE_BUF_LEN];
//前のフレームのキー情報
int Input::preButtonBuf[BUTTON_BUF_LEN];
//前のフレームのコントローラースティック情報
int Input::preRStickXBuf;
//前のフレームのコントローラースティック情報
int Input::preRStickYBuf;
//前のフレームのコントローラースティック情報
int Input::preLStickXBuf;
//前のフレームのコントローラースティック情報
int Input::preLStickYBuf;
//現在フレームのコントローラーR2もしくはL2情報
int  Input::preL2_or_R2_Buf;
//前のフレームのコントローラー十字キー情報
int Input::prePOVBuf[POV_BUF_LEN];

//入力制御初期化
void Input::Init()
{

	for (int index = 0; index < KEY_BUF_LEN; index++)
	{
		currentKeyBuf[index] = '\0';
		preKeyBuf[index] = '\0';
	}

	for (int index = 0; index < MOUSE_BUF_LEN; index++)
	{
		currentMouseBuf[index] = '\0';
		preMouseBuf[index] = '\0';
	}
	for (int index = 0; index < BUTTON_BUF_LEN; index++)
	{
		currentButtonBuf[index] = 0;
		preButtonBuf[index] = 0;
	}
	CurrentRStickXBuf = 0;
	CurrentRStickYBuf = 0;
	CurrentLStickXBuf = 0;
	CurrentLStickYBuf = 0;
	preRStickXBuf = 0;
	preRStickYBuf = 0;
	preLStickXBuf = 0;
	preLStickYBuf = 0;

	switch_direction[0] = 27000;
	switch_direction[1] = 9000;
	switch_direction[2] = 0;
	switch_direction[3] = 18000;
	switch_direction[4] = 4500;
	switch_direction[5] = 13500;
	switch_direction[6] = 31500;
	switch_direction[7] = 22500;
}

//入力制御ステップ
//他のStepより早く呼ぶ
void Input::Step()
{
	DINPUT_JOYSTATE control;
	GetJoypadDirectInputState(DX_INPUT_PAD1, &control);


	//前フレームのキー情報変数に記録しておく
	for (int index = 0; index < KEY_BUF_LEN; index++)
	{
		preKeyBuf[index] = currentKeyBuf[index];
	}

	for (int index = 0; index < MOUSE_BUF_LEN; index++)
	{
		preMouseBuf[index] = currentMouseBuf[index];
	}

	for (int index = 0; index < BUTTON_BUF_LEN; index++)
	{
		preButtonBuf[index] = currentButtonBuf[index];
	}
	for (int index = 0; index < BUTTON_BUF_LEN; index++)
	{
		currentButtonBuf[index] = control.Buttons[index];
	}
	for (int index = 0; index < POV_BUF_LEN; index++)
	{
		prePOVBuf[index] = currentPOVBuf[index];
	}
	preL2_or_R2_Buf = currentL2_or_R2_Buf;
	preRStickXBuf = CurrentRStickYBuf;
	preRStickYBuf = CurrentRStickXBuf;
	preLStickXBuf = CurrentLStickXBuf;
	preLStickYBuf = CurrentLStickYBuf;

	CurrentRStickYBuf = control.Ry;
	CurrentRStickXBuf = control.Rx;
	CurrentLStickXBuf = control.X;
	CurrentLStickYBuf = control.Y;
	currentL2_or_R2_Buf = control.Z;
	for (int index = 0; index < POV_BUF_LEN; index++)
	{
		currentPOVBuf[index] = control.POV[index];
	}
	//現在のキー情報を取得
	GetHitKeyStateAll(currentKeyBuf);


	if ((GetMouseInput() & MOUSE_INPUT_LEFT) != 0)
	{
		currentMouseBuf[MOUSE_INPUT_LEFT] = 1;
	}
	else
	{
		currentMouseBuf[MOUSE_INPUT_LEFT] = 0;
	}

	if ((GetMouseInput() & MOUSE_INPUT_RIGHT) != 0)
	{
		currentMouseBuf[MOUSE_INPUT_RIGHT] = 1;
	}
	else
	{
		currentMouseBuf[MOUSE_INPUT_RIGHT] = 0;
	}
}

/*==========================================================
						キーボード
==========================================================*/

//今押された：KEY_INPUT_～
bool Input::Key::Push(int key_code)
{
	if (KEY_INPUT_MOVE == key_code)
	{
		if (preKeyBuf[KEY_INPUT_W] == 0 &&
			preKeyBuf[KEY_INPUT_A] == 0&&
			preKeyBuf[KEY_INPUT_S] == 0 &&
			preKeyBuf[KEY_INPUT_D] == 0)
		{

			if (currentKeyBuf[KEY_INPUT_W] == 1 ||
				currentKeyBuf[KEY_INPUT_A] == 1 ||
				currentKeyBuf[KEY_INPUT_D] == 1 ||
				currentKeyBuf[KEY_INPUT_S] == 1 )
			{
				return true;
			}
		}
		return false;
	}
	//前フレで押されてない　かつ　現フレで押されている
	if (preKeyBuf[key_code] == 0 && currentKeyBuf[key_code] == 1)
	{
		return true;
	}
	//押されてないので false
	return false;
}

//押し続けられている：KEY_INPUT_～
bool Input::Key::Keep(int key_code)
{
	if (KEY_INPUT_MOVE == key_code)
	{
		if (preKeyBuf[KEY_INPUT_W] == 1 ||
			preKeyBuf[KEY_INPUT_A] == 1 ||
			preKeyBuf[KEY_INPUT_S] == 1 ||
			preKeyBuf[KEY_INPUT_D] == 1)
		{

			if (currentKeyBuf[KEY_INPUT_W] == 1 ||
				currentKeyBuf[KEY_INPUT_A] == 1 ||
				currentKeyBuf[KEY_INPUT_D] == 1 ||
				currentKeyBuf[KEY_INPUT_S] == 1)
			{
				return true;
			}
		}
		return false;
	}
	//前フレで押されている　かつ　現フレで押されている
	if (preKeyBuf[key_code] == 1 && currentKeyBuf[key_code] == 1)
	{
		return true;
	}
	
	//押されてないので false
	return false;
}

//たった今離された：KEY_INPUT_～
bool Input::Key::Release(int key_code)
{
	if (KEY_INPUT_MOVE == key_code)
	{
		if (preKeyBuf[KEY_INPUT_W] == 1 ||
			preKeyBuf[KEY_INPUT_A] == 1 ||
			preKeyBuf[KEY_INPUT_S] == 1 ||
			preKeyBuf[KEY_INPUT_D] == 1)
		{

			if (currentKeyBuf[KEY_INPUT_W] == 0 &&
				currentKeyBuf[KEY_INPUT_A] == 0 &&
				currentKeyBuf[KEY_INPUT_D] == 0 &&
				currentKeyBuf[KEY_INPUT_S] == 0)
			{
				return true;
			}
		}
		return false;
	}
	//前フレで押されている　かつ　現フレで押されていない
	if (preKeyBuf[key_code] == 1 && currentKeyBuf[key_code] == 0)
	{
		return true;
	}
	//押されてるので false
	return false;
}

//=========================================================================================================

//単純に押されているか：KEY_INPUT_～
bool Input::Key::Down(int key_code)
{
	if (KEY_INPUT_MOVE == key_code)
	{
			if (currentKeyBuf[KEY_INPUT_W] == 1 ||
				currentKeyBuf[KEY_INPUT_A] == 1 ||
				currentKeyBuf[KEY_INPUT_D] == 1 ||
				currentKeyBuf[KEY_INPUT_S] == 1)
			{
				return true;
			}
		
		return false;
	}
	//現フレで押されている（前フレの状態は関係なし）
	if (currentKeyBuf[key_code] == 1)
	{
		return true;
	}
	return false;
}

/*==========================================================
							マウス
==========================================================*/
//今押された：MOUSE_INPUT_LEFT or MOUSE_INPUT_RIGHT
bool Input::Mouse::Push(int key_code)
{
	//前フレで押されてない　かつ　現フレで押されている
	if (preMouseBuf[key_code] == 0 && currentMouseBuf[key_code] == 1)
	{
		return true;
	}
	//押されてないので false
	return false;
}

//押し続けられている：MOUSE_INPUT_LEFT or MOUSE_INPUT_RIGHT
bool Input::Mouse::Keep(int key_code)
{
	//前フレで押されている　かつ　現フレで押されている
	if (preMouseBuf[key_code] == 1 && currentMouseBuf[key_code] == 1)
	{
		return true;
	}

	//押されてないので false
	return false;
}

//たった今離された：MOUSE_INPUT_LEFT or MOUSE_INPUT_RIGHT
bool Input::Mouse::Release(int key_code)
{
	//前フレで押されている　かつ　現フレで押されていない
	if (preMouseBuf[key_code] == 1 && currentMouseBuf[key_code] == 0)
	{
		return true;
	}

	//押されてるので false
	return false;
}


/*==========================================================
						コントローラー
==========================================================*/

//今押された：KEY_INPUT_～
bool Input::Control::Push(int key_code)
{

	//前フレで押されてない　かつ　現フレで押されている
	if (preButtonBuf[key_code] == 0 && currentButtonBuf[key_code] == 128)
	{
		return true;
	}
	//押されてないので false
	return false;
}

//押し続けられている：KEY_INPUT_～
bool Input::Control::Keep(int key_code)
{
	//前フレで押されている　かつ　現フレで押されている
	if (preButtonBuf[key_code] == 128 && currentButtonBuf[key_code] == 128)
	{

		return true;
	}

	//押されてないので false
	return false;
}

//たった今離された：KEY_INPUT_～
bool Input::Control::Release(int key_code)
{
	//前フレで押されている　かつ　現フレで押されていない
	if (preButtonBuf[key_code] == 128 && currentButtonBuf[key_code] == 0)
	{
		return true;
	}
	//押されてるので false
	return false;
}

//=========================================================================================================

//単純に押されているか：KEY_INPUT_～
bool Input::Control::Down(int key_code)
{
	//現フレで押されている（前フレの状態は関係なし）
	if (currentButtonBuf[key_code] == 128)
	{
		return true;
	}
	return false;
}

/*==========================================================
							スティック
	==========================================================*/
//今押された：KEY_INPUT_～
bool Input::Stick::LPush(int key_code)
{

	//前フレで押されてない　かつ　現フレで押されている
	if (key_code == STICK_LEFT)
	{
		if (preLStickXBuf < STICK_MINUSDEADZONE && CurrentLStickXBuf >= STICK_MINUSDEADZONE)
		{
			return true;
		}
	}
	else if(key_code == STICK_RIGHT)
	{
		if (preLStickXBuf > STICK_DEADZONE && CurrentLStickXBuf <= STICK_DEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_UP)
	{
		if (preLStickYBuf < STICK_MINUSDEADZONE && CurrentLStickYBuf >= STICK_MINUSDEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_DOWN)
	{
		if (preLStickYBuf > STICK_DEADZONE && CurrentLStickYBuf <= STICK_DEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_MOVE)
	{
		if ((preLStickXBuf > STICK_MINUSDEADZONE && preLStickXBuf < STICK_DEADZONE)&&
			(CurrentLStickXBuf <= STICK_MINUSDEADZONE|| CurrentLStickXBuf >= STICK_DEADZONE))
		{
			return true;
		}
		if ((preLStickYBuf > STICK_MINUSDEADZONE && preLStickYBuf < STICK_DEADZONE) &&
			(CurrentLStickYBuf <= STICK_MINUSDEADZONE || CurrentLStickYBuf >= STICK_DEADZONE))
		{
			return true;
		}
	}
	
	//押されてないので false
	return false;
}

//押し続けられている：KEY_INPUT_～
bool Input::Stick::LKeep(int key_code)
{
	//前フレで押されている　かつ　現フレで押されている
	if (key_code == STICK_LEFT)
	{
		if (preLStickXBuf >= STICK_MINUSDEADZONE && CurrentLStickXBuf >= STICK_MINUSDEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_RIGHT)
	{
		if (preLStickXBuf <= STICK_DEADZONE && CurrentLStickXBuf <= STICK_DEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_UP)
	{
		if (preLStickYBuf >= STICK_MINUSDEADZONE && CurrentLStickYBuf >= STICK_MINUSDEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_DOWN)
	{
		if (preLStickYBuf <= STICK_DEADZONE && CurrentLStickYBuf <= STICK_DEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_MOVE)
	{
		if ((preLStickXBuf <= STICK_MINUSDEADZONE && preLStickXBuf >= STICK_DEADZONE) &&
			(CurrentLStickXBuf <= STICK_MINUSDEADZONE && CurrentLStickXBuf >= STICK_DEADZONE))
		{
			return true;
		}
		if ((preLStickYBuf <= STICK_MINUSDEADZONE && preLStickYBuf >= STICK_DEADZONE) &&
			(CurrentLStickYBuf <= STICK_MINUSDEADZONE && CurrentLStickYBuf >= STICK_DEADZONE))
		{
			return true;
		}
	}
	//押されてないので false
	return false;
}

//たった今離された：KEY_INPUT_～
bool Input::Stick::LRelease(int key_code)
{

	//前フレで押されてない　かつ　現フレで押されている
	if (key_code == STICK_LEFT)
	{
		if (preLStickXBuf > STICK_MINUSDEADZONE && CurrentLStickXBuf <= STICK_MINUSDEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_RIGHT)
	{
		if (preLStickXBuf < STICK_DEADZONE && CurrentLStickXBuf >= STICK_DEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_UP)
	{
		if (preLStickYBuf > STICK_MINUSDEADZONE && CurrentLStickYBuf <= STICK_MINUSDEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_DOWN)
	{
		if (preLStickYBuf < STICK_DEADZONE && CurrentLStickYBuf >= STICK_DEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_MOVE)
	{
		if ((preLStickXBuf <= STICK_MINUSDEADZONE || preLStickXBuf >= STICK_DEADZONE) &&
			(CurrentLStickXBuf > STICK_MINUSDEADZONE && CurrentLStickXBuf < STICK_DEADZONE))
		{
			return true;
		}
		if ((preLStickYBuf <= STICK_MINUSDEADZONE || preLStickYBuf >= STICK_DEADZONE) &&
			(CurrentLStickYBuf > STICK_MINUSDEADZONE && CurrentLStickYBuf < STICK_DEADZONE))
		{
			return true;
		}
	}
	//押されてるので false
	return false;
}

//=========================================================================================================

//単純に押されているか：KEY_INPUT_～
bool Input::Stick::LDown(int key_code)
{
	//現フレで押されている（前フレの状態は関係なし）
	if (key_code == STICK_LEFT)
	{
		if ( CurrentLStickXBuf <= STICK_MINUSDEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_RIGHT)
	{
		if (CurrentLStickXBuf >= STICK_DEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_UP)
	{
		if (CurrentLStickYBuf <= STICK_MINUSDEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_DOWN)
	{
		if (CurrentLStickYBuf >= STICK_DEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_MOVE)
	{
		if (CurrentLStickXBuf <= STICK_MINUSDEADZONE || CurrentLStickXBuf >= STICK_DEADZONE)
		{
			return true;
		}
		if (CurrentLStickYBuf <= STICK_MINUSDEADZONE || CurrentLStickYBuf >= STICK_DEADZONE)
		{
			return true;
		}
	}
	return false;
}

//=========================================================================================================



//今押された：KEY_INPUT_～
bool Input::Stick::RPush(int key_code)
{

	//前フレで押されてない　かつ　現フレで押されている
	if (key_code == STICK_LEFT)
	{
		if (preRStickXBuf < STICK_MINUSDEADZONE && CurrentRStickXBuf >= STICK_MINUSDEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_RIGHT)
	{
		if (preRStickXBuf > STICK_DEADZONE && CurrentRStickXBuf <= STICK_DEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_UP)
	{
		if (preRStickYBuf < STICK_MINUSDEADZONE && CurrentLStickYBuf >= STICK_MINUSDEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_DOWN)
	{
		if (preRStickYBuf > STICK_DEADZONE && CurrentLStickYBuf <= STICK_DEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_MOVE)
	{
		if ((preRStickXBuf > STICK_MINUSDEADZONE && preRStickXBuf < STICK_DEADZONE) &&
			(CurrentRStickXBuf <= STICK_MINUSDEADZONE || CurrentRStickXBuf >= STICK_DEADZONE))
		{
			return true;
		}
		if ((preRStickYBuf > STICK_MINUSDEADZONE && preRStickYBuf < STICK_DEADZONE) &&
			(CurrentRStickYBuf <= STICK_MINUSDEADZONE || CurrentRStickYBuf >= STICK_DEADZONE))
		{
			return true;
		}
	}
	//押されてないので false
	return false;
}

//押し続けられている：KEY_INPUT_～
bool Input::Stick::RKeep(int key_code)
{
	//前フレで押されている　かつ　現フレで押されている
	if (key_code == STICK_LEFT)
	{
		if (preRStickXBuf >= STICK_MINUSDEADZONE && CurrentRStickXBuf >= STICK_MINUSDEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_RIGHT)
	{
		if (preRStickXBuf <= STICK_DEADZONE && CurrentRStickXBuf <= STICK_DEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_UP)
	{
		if (preRStickYBuf >= STICK_MINUSDEADZONE && CurrentRStickYBuf >= STICK_MINUSDEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_DOWN)
	{
		if (preRStickYBuf <= STICK_DEADZONE && CurrentRStickYBuf <= STICK_DEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_MOVE)
	{
		if ((preRStickXBuf <= STICK_MINUSDEADZONE && preRStickXBuf >= STICK_DEADZONE) &&
			(CurrentRStickXBuf <= STICK_MINUSDEADZONE && CurrentRStickXBuf >= STICK_DEADZONE))
		{
			return true;
		}
		if ((preRStickYBuf <= STICK_MINUSDEADZONE && preRStickYBuf >= STICK_DEADZONE) &&
			(CurrentRStickYBuf <= STICK_MINUSDEADZONE && CurrentRStickYBuf >= STICK_DEADZONE))
		{
			return true;
		}
	}
	//押されてないので false
	return false;
}

//たった今離された：KEY_INPUT_～
bool Input::Stick::RRelease(int key_code)
{
	//前フレで押されてない　かつ　現フレで押されている
	if (key_code == STICK_LEFT)
	{
		if (preRStickXBuf > STICK_MINUSDEADZONE && CurrentRStickXBuf <= STICK_MINUSDEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_RIGHT)
	{
		if (preRStickXBuf < STICK_DEADZONE && CurrentRStickXBuf >= STICK_DEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_UP)
	{
		if (preRStickYBuf > STICK_MINUSDEADZONE && CurrentRStickYBuf <= STICK_MINUSDEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_DOWN)
	{
		if (preRStickYBuf < STICK_DEADZONE && CurrentRStickYBuf >= STICK_DEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_MOVE)
	{
		if ((preRStickXBuf <= STICK_MINUSDEADZONE || preRStickXBuf >= STICK_DEADZONE) &&
			(CurrentRStickXBuf > STICK_MINUSDEADZONE && CurrentRStickXBuf < STICK_DEADZONE))
		{
			return true;
		}
		if ((preRStickYBuf <= STICK_MINUSDEADZONE || preRStickYBuf >= STICK_DEADZONE) &&
			(CurrentRStickYBuf > STICK_MINUSDEADZONE && CurrentRStickYBuf < STICK_DEADZONE))
		{
			return true;
		}
	}
	//押されてるので false
	return false;
}

//=========================================================================================================

//単純に押されているか：KEY_INPUT_～
bool Input::Stick::RDown(int key_code)
{
	//現フレで押されている（前フレの状態は関係なし）
	if (key_code == STICK_LEFT)
	{
		if (CurrentRStickXBuf >= STICK_MINUSDEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_RIGHT)
	{
		if (CurrentRStickXBuf <= STICK_DEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_UP)
	{
		if (CurrentRStickYBuf >= STICK_MINUSDEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_DOWN)
	{
		if (CurrentRStickYBuf <= STICK_DEADZONE)
		{
			return true;
		}
	}
	else if (key_code == STICK_MOVE)
	{
		if (CurrentRStickXBuf <= STICK_MINUSDEADZONE || CurrentRStickXBuf >= STICK_DEADZONE)
		{
			return true;
		}
		if (CurrentRStickYBuf <= STICK_MINUSDEADZONE || CurrentRStickYBuf >= STICK_DEADZONE)
		{
			return true;
		}
	}
	return false;
}
/*==========================================================
							R2 or L2
	==========================================================*/

bool Input::Special::Push(int key_code)
{

	//前フレで押されてない　かつ　現フレで押されている
	if (key_code == SPECIAL_L2_HALF)
	{
		if (preL2_or_R2_Buf < L2R2_FALF && currentL2_or_R2_Buf >= L2R2_FALF)
		{
			return true;
		}
	}
	else if (key_code == SPECIAL_R2_HALF)
	{
		if (preL2_or_R2_Buf > L2R2_FALF && currentL2_or_R2_Buf <= L2R2_FALF)
		{
			return true;
		}
	}
	else if (key_code == SPECIAL_L2_FULL)
	{
		if (preL2_or_R2_Buf < L2R2_FULL && currentL2_or_R2_Buf >= L2R2_FULL)
		{
			return true;
		}
	}
	else if (key_code == SPECIAL_R2_FULL)
	{
		if (preL2_or_R2_Buf > L2R2_FULL && currentL2_or_R2_Buf <= L2R2_FULL)
		{
			return true;
		}
	}

	//押されてないので false
	return false;
}

//押し続けられている：KEY_INPUT_～
bool Input::Special::Keep(int key_code)
{
	//前フレで押されている　かつ　現フレで押されている
	if (key_code == SPECIAL_L2_HALF)
	{
		if (preL2_or_R2_Buf >= L2R2_FALF && currentL2_or_R2_Buf >= L2R2_FALF)
		{
			return true;
		}
	}
	else if (key_code == SPECIAL_R2_HALF)
	{
		if (preL2_or_R2_Buf <= L2R2_FALF && currentL2_or_R2_Buf <= L2R2_FALF)
		{
			return true;
		}
	}
	else if (key_code == SPECIAL_L2_FULL)
	{
		if (preL2_or_R2_Buf >= L2R2_FULL && currentL2_or_R2_Buf >= L2R2_FULL)
		{
			return true;
		}
	}
	else if (key_code == SPECIAL_R2_FULL)
	{
		if (preL2_or_R2_Buf <= L2R2_FULL && currentL2_or_R2_Buf <= L2R2_FULL)
		{
			return true;
		}
	}


	//押されてないので false
	return false;
}

//たった今離された：KEY_INPUT_～
bool Input::Special::Release(int key_code)
{

	//前フレで押されてない　かつ　現フレで押されている
	if (key_code == SPECIAL_L2_HALF)
	{
		if (preL2_or_R2_Buf > L2R2_FALF && currentL2_or_R2_Buf <= L2R2_FALF)
		{
			return true;
		}
	}
	else if (key_code == SPECIAL_R2_HALF)
	{
		if (preL2_or_R2_Buf < L2R2_FALF && currentL2_or_R2_Buf >= L2R2_FALF)
		{
			return true;
		}
	}
	else if (key_code == SPECIAL_L2_FULL)
	{
		if (preL2_or_R2_Buf > L2R2_FULL && currentL2_or_R2_Buf <= L2R2_FULL)
		{
			return true;
		}
	}
	else if (key_code == SPECIAL_R2_FULL)
	{
		if (preL2_or_R2_Buf < L2R2_FULL && currentL2_or_R2_Buf >= L2R2_FULL)
		{
			return true;
		}
	}

	//押されてるので false
	return false;
}

//=========================================================================================================

//単純に押されているか：KEY_INPUT_～
bool Input::Special::Down(int key_code)
{
	//現フレで押されている（前フレの状態は関係なし）
	if (key_code == SPECIAL_L2_HALF)
	{
		if (currentL2_or_R2_Buf >= STICK_DEADZONE)
		{
			return true;
		}
	}
	else if (key_code == SPECIAL_R2_HALF)
	{
		if (currentL2_or_R2_Buf <= STICK_MINUSDEADZONE)
		{
			return true;
		}
	}
	else if (key_code == SPECIAL_L2_FULL)
	{
		if (currentL2_or_R2_Buf >= STICK_DEADZONE)
		{
			return true;
		}
	}
	else if (key_code == SPECIAL_R2_FULL)
	{
		if (currentL2_or_R2_Buf <= STICK_MINUSDEADZONE)
		{
			return true;
		}
	}

	return false;
}

/*==========================================================
						十字ボタン
==========================================================*/

bool Input::POV::Push(int key_code)
{
	for (int i = 0; i < POV_BUF_LEN; i++)
	{
		for (int direciton = 0; direciton < 8; direciton++)
		{
			//前フレで押されてない　かつ　現フレで押されている
			if (key_code == direciton)
			{
				if (prePOVBuf[i] != switch_direction[direciton] && currentPOVBuf[i] == switch_direction[direciton])
				{
					return true;
				}
			}
		}
	}


	//押されてないので false
	return false;
}

//押し続けられている：KEY_INPUT_～
bool Input::POV::Keep(int key_code)
{
	for (int i = 0; i < POV_BUF_LEN; i++)
	{
		for (int direciton = 0; direciton < 8; direciton++)
		{
			//前フレで押されている　かつ　現フレで押されている
			if (key_code == direciton)
			{
				if (prePOVBuf[i] == switch_direction[direciton] && currentPOVBuf[i] == switch_direction[direciton])
				{
					return true;
				}
			}
		}
	}



	//押されてないので false
	return false;
}

//たった今離された：KEY_INPUT_～
bool Input::POV::Release(int key_code)
{

	//前フレで押されてない　かつ　現フレで押されている
	for (int i = 0; i < POV_BUF_LEN; i++)
	{
		for (int direciton = 0; direciton < 8; direciton++)
		{
			//前フレで押されてない　かつ　現フレで押されている
			if (key_code == direciton)
			{
				if (prePOVBuf[i] == switch_direction[direciton] && currentPOVBuf[i] != switch_direction[direciton])
				{
					return true;
				}
			}
		}
	}

	//押されてるので false
	return false;
}

//=========================================================================================================

//単純に押されているか：KEY_INPUT_～
bool Input::POV::Down(int key_code)
{
	//現フレで押されている（前フレの状態は関係なし）
	for (int i = 0; i < POV_BUF_LEN; i++)
	{
		for (int direciton = 0; direciton < 8; direciton++)
		{
			if (key_code == direciton)
			{
				if (currentPOVBuf[i] == switch_direction[direciton])
				{
					return true;
				}
			}
		}
	}

	return false;
}
