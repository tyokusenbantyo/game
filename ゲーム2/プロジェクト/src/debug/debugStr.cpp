#include "debugstr.h"
#include <cstdarg>	//可変引数に必要
#include <cstdio>	//vsnprintfの使用に必要
#include <Windows.h>

//インスタンスの初期化
DebugString* DebugString::m_Instance = nullptr;

//コンストラクタ
DebugString::DebugString()
{
	m_TextInfoList.resize(TEXTINFO_LIST_SIZE);
		for(TextInfo& value : m_TextInfoList)
		{
			value.isUse = false;
		}
}

//デストラクタ
DebugString::~DebugString()
{

}

//インスタンスの生成
void DebugString::Create() {
	if (m_Instance == nullptr)
		m_Instance = new DebugString();
}

//インスタンスの削除
void DebugString::Destroy() {
	if (m_Instance != nullptr)
	{
		delete m_Instance;
		m_Instance = nullptr;
	}
}

DebugString* DebugString::GetInstance()
{
	if (m_Instance == nullptr)
	{
		//インスタンスがない場合は生成
		Create();
		return m_Instance;
	}
	else
	{
		return m_Instance;
	}
}

//デバッグ文言データを追加
void DebugString::AddString(int _x, int _y, string _string) {

	TextInfo value = { _x,_y,_string,DEFAULT_COLOR, true };
	AddTextInfo(value);
}

void DebugString::AddFormatString(int _x, int _y, const char* format, ...)
{
	//フォーマット済みの部文言データを追加
	char buffer[CHAR_SIZE];

	va_list args;
	va_start(args, format);
	vsnprintf(buffer, sizeof(buffer), format, args);
	va_end(args);

	TextInfo value = { _x,_y,buffer,DEFAULT_COLOR,true };
	AddTextInfo(value);
}

void DebugString::DrawLogString(string _string)
{
	if (!isDebug)
		return;
	{
		_string += "\n";

		OutputDebugString(_string.c_str());
	}
}
void  DebugString::DrawLogFormatString(const char* format, ...)
{
	char buffer[CHAR_SIZE];

	va_list args;
	va_start(args, format);

	vsnprintf(buffer, sizeof(buffer), format, args);
	va_end(args);

	DrawLogString(buffer);
}

void DebugString::AddTextInfo(TextInfo _textinfo)
{
	for (TextInfo& value : m_TextInfoList)
	{
		if (!value.isUse)
		{
			value = _textinfo;
			return;
		}
	}
}

void DebugString::Draw()
{
	if (!isDebug)
		return;
	for (TextInfo& value : m_TextInfoList)
	{
		if (value.isUse) {
			DrawString(value.x, value.y, value.DebugString.c_str(), value.color);
			value.isUse = false;
		}
	}
}