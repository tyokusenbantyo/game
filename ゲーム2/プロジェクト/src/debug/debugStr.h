#pragma once
#include "DxLib.h"
#include "list"
#include "string"

using namespace std;

//デバッグフラグ
constexpr bool isDebug = true;

//デフォルトの色
#define DEFAULT_COLOR GetColor(255,255,255)

//デバッグ文言表示リストのサイズ
constexpr int TEXTINFO_LIST_SIZE = 50;

//表示文字数のサイズ
constexpr int CHAR_SIZE = 512;

//デバッグ文言表示用構造体
struct TextInfo
{
	int x;				//表示座標:X
	int y;				//表示座標:Y
	string DebugString;	//文言
	unsigned int color;	//文字色
	bool isUse;			//使用フラグ

};
class DebugString {
private:
	DebugString();
	~DebugString();

	static DebugString* m_Instance;		//インスタンス
public:
	static void Create();				 //インスタンスの生成
	static void Destroy();				//インスタンスの削除
	static DebugString* GetInstance(); //インスタンスの取得

	//デバッグ文言データを追加
	void AddString(int _x, int _y, string _string);
	void AddFormatString(int _x, int _y, const char* format, ...);

	void DrawLogString(string _string);
	void DrawLogFormatString(const char* format, ...);

	void Draw();
private:
	//デバッグ文言表示リスト
	list<TextInfo> m_TextInfoList;

	//listにデータを追加
	void AddTextInfo(TextInfo _textInfo);
};