#pragma once

#include "math.h"
#include "DxLib.h"
class CHit
{
public:
	//2D用関数

	//点と矩形の当たり判定
	// vDotPos :点の位置
	//vSquarePos ：矩形の中心位置
	//vSize		 :矩型の縦、横幅(半径）
	static bool CheckDotToSquare(VECTOR vDotPos, VECTOR vSquare,VECTOR vSize);

	//矩型同士の当たり判定
	//vPos1,vPos2	:判定する2つの物体の中心位置
	//vSize1,vSize2	:判定する２つの物体の縦、横幅（半径）
	static bool CheckSphereToSphere(VECTOR Pos1, VECTOR Pos2, float vSize1, float vSize2);
};