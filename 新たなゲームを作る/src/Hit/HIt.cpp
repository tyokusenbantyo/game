#include "Hit.h"

//bool CHit::CheckDotToSquare(VECTOR vDotPos, VECTOR vSquare,VECTOR vSize)
//{
// 
// VECTOR aHalfsize = VScale(size1, 0.5f);
// VECTOR bHalfsize = VScale(size2, 0.5f);
//
//	if (CenterPos2.y + bHalfsize.y > CenterPos1.y - aHalfsize.y &&
//CenterPos1.y + aHalfsize.y > CenterPos2.y - bHalfsize.y &&
//CenterPos2.x + bHalfsize.x > CenterPos1.x - aHalfsize.x &&
//CenterPos1.x + aHalfsize.x > CenterPos2.x - bHalfsize.x &&
//CenterPos2.z + bHalfsize.z > CenterPos1.z - aHalfsize.z &&
//CenterPos1.z + aHalfsize.z > CenterPos2.z - bHalfsize.z)
//{
//		return true;
//	}
//}
bool CHit::CheckSphereToSphere(VECTOR Pos1, VECTOR Pos2, float vSize1, float vSize2)
{
	VECTOR temppos;
	temppos.x = Pos1.x - Pos2.x;
	temppos.y = Pos1.y - Pos2.y;
	temppos.z = Pos1.z - Pos2.z;

	float tempR = vSize1 + vSize2;

	if (temppos.x * temppos.x + temppos.y * temppos.y + temppos.z * temppos.z < tempR * tempR)
	{
		return true;
	}
	else {
		return false;
	}
}
