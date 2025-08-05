#pragma once
#include"DxLib.h"

#define SCREEN_SIZE_X 1720
#define	SCREEN_SIZE_Y	980	

enum SceneID {
	PLAY,

	SCENE_NUM
};
extern SceneID sceneID;


class Object
{
protected:
	VECTOR pos;
	VECTOR size;
public:
	virtual void Init() = 0;

	virtual void Step() = 0;

	virtual void Draw()= 0;

	virtual void Delete() = 0;

	VECTOR GetPos() { return pos; }

	VECTOR GetSize() { return size; }
};
