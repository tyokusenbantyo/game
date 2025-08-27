#pragma once
#include "DxLib.h"

class SceneBase {
protected:
	int pal;
public:
	SceneBase();
	virtual ~SceneBase() {};

	//ŒJ‚è•Ô‚µs‚¤ˆ—
	virtual int Loop() = 0;

	virtual void Init() = 0;

	virtual void Step() = 0;

	virtual void Load() = 0;

	virtual void Draw() = 0;

	virtual void Exit() = 0;
};