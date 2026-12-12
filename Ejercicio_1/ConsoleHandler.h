#pragma once

#include "Vector2.h"

#include <iostream>
#include <string>
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

using namespace std;

enum Color
{
	grey = 8,
	blue = 9,
	green = 10,
	red = 12,
	violet = 13,
	yellow = 14,
	white = 15,
};

class ConsoleHandler
{
private:

	COORD cursorPosition;

	CONSOLE_FONT_INFOEX cfi;
	SMALL_RECT rect;
	COORD coord;
	CONSOLE_CURSOR_INFO cci;

	COORD consoleCenter;

	void Init();
	void SetConsoleCenter();

public:

	HANDLE hwnd;
	char userInput;
	bool keepPlaying;
	int consoleWide;
	int consoleHeight;

	ConsoleHandler();
	~ConsoleHandler();

	void SetConsoleSize(int wide, int height);
	void SetConsoleFont(int wide, int height);
	void SetCursorPosition(int x, int y);
	void SetCursorPosition(Vector2<int> position);
	void SetCursorAfter(Vector2<int> position, string text);
	COORD GetConsoleCenter();
	Vector2<int> GetConsoleCenterV2();
	void PrintText(string text, Vector2<int> position);
	void PrintCenteredText(string text, int desplacementX, int desplacementY);
	void PrintCenteredText(string text);
	void ClearText(string text, Vector2<int> position);
	void ClearText(string text);
	void ClearInput(string text, Vector2<int> position, string textInput);
	void ClearConsole();
	int PrintWrappedText(string text, Vector2<int> position, int maxWidth);
	void ResetConsoleSize();
	void WaitForKey();
	string ReadLineUtf8();

	static const int defaultWide = 80;
	static const int defaultHeight = 35;
};

