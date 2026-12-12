#include "ConsoleHandler.h"

#include <conio.h>
#include <sstream>

ConsoleHandler::ConsoleHandler()
{
	consoleWide = defaultWide;
	consoleHeight = defaultHeight;
	userInput = '0';
	keepPlaying = true;
	hwnd = GetStdHandle(STD_OUTPUT_HANDLE);

	Init();
}

ConsoleHandler::~ConsoleHandler()
{
}

void ConsoleHandler::Init()
{
	srand(static_cast<unsigned int>(time(NULL)));

	SetConsoleOutputCP(CP_UTF8);

	SetConsoleFont(10, 18);
	SetConsoleSize(consoleWide, consoleHeight);
	SetConsoleCenter();
}

void ConsoleHandler::SetConsoleCenter()
{
	consoleCenter.X = consoleWide / 2;
	consoleCenter.Y = consoleHeight / 2;
}

void ConsoleHandler::SetConsoleSize(int wide, int height)
{
	consoleWide = wide;
	consoleHeight = height;
	SetConsoleCenter();

	coord.X = consoleWide;
	coord.Y = consoleHeight;

	rect.Top = 0;
	rect.Left = 0;
	rect.Bottom = coord.Y - 1;
	rect.Right = coord.X - 1;

	hwnd = GetStdHandle(STD_OUTPUT_HANDLE);

	SMALL_RECT minimal = { 0, 0, 1, 1 };
	SetConsoleWindowInfo(hwnd, TRUE, &minimal);
	SetConsoleScreenBufferSize(hwnd, coord);
	SetConsoleWindowInfo(hwnd, TRUE, &rect);

	GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cci);
	cci.bVisible = 0;
	SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cci);

}

void ConsoleHandler::SetConsoleFont(int wide, int height)
{
	cfi.cbSize = sizeof(cfi);
	cfi.nFont = 0;

	cfi.dwFontSize.X = wide;
	cfi.dwFontSize.Y = height;
	cfi.FontFamily = FF_DONTCARE;
	cfi.FontWeight = FW_NORMAL;

	wcscpy_s(cfi.FaceName, L"Lucida Console");
	SetCurrentConsoleFontEx(GetStdHandle(STD_OUTPUT_HANDLE), FALSE, &cfi);
}

void ConsoleHandler::SetCursorPosition(int x, int y)
{
	COORD newPos{};
	newPos.X = x;
	newPos.Y = y;
	SetConsoleCursorPosition(hwnd, newPos);
}

void ConsoleHandler::SetCursorPosition(Vector2<int> position)
{
	SetCursorPosition(position.x, position.y);
}

void ConsoleHandler::SetCursorAfter(Vector2<int> position, string text)
{
	int x = position.x + static_cast<int>(text.length()) + 1;
	int y = position.y;

	SetCursorPosition(x, y);
}

COORD ConsoleHandler::GetConsoleCenter()
{
	return consoleCenter;
}

Vector2<int> ConsoleHandler::GetConsoleCenterV2()
{
	return Vector2<int>(consoleCenter.X, consoleCenter.Y);
}

void ConsoleHandler::PrintText(string text, Vector2<int> position)
{
	SetCursorPosition(position);
	cout << text;
}

void ConsoleHandler::PrintCenteredText(string text, int desplacementX, int desplacementY)
{
	Vector2<int> center = GetConsoleCenterV2();
	center.x -= text.length() / 2;
	center.x -= desplacementX / 2;
	center.y += desplacementY;

	PrintText(text, center);
}

void ConsoleHandler::PrintCenteredText(string text)
{
	PrintCenteredText(text, 0, 0);
}

void ConsoleHandler::ClearText(string text, Vector2<int> position)
{
	SetCursorPosition(position);

	ClearText(text);
}

void ConsoleHandler::ClearText(string text)
{
	for (int i = 0; i < text.length(); i++)
	{
		cout << ' ';
	}
}

void ConsoleHandler::ClearInput(string text, Vector2<int> position, string textInput)
{
	SetCursorAfter(position, text);
	ClearText(textInput);
	SetCursorAfter(position, text);
}

void ConsoleHandler::ClearConsole()
{
	system("cls");
	SetConsoleTextAttribute(hwnd, Color::grey);
}

int ConsoleHandler::PrintWrappedText(string text, Vector2<int> position, int maxWidth)
{
	istringstream words(text);
	string word;
	string line;
	int lines = 0;

	auto flush = [&]()
		{
			PrintText(line, Vector2<int>(position.x, position.y + lines));
			line.clear();
			lines++;
		};

	while (words >> word)
	{
		if (!line.empty() && static_cast<int>(line.length() + 1 + word.length()) > maxWidth)
		{
			flush();
		}

		if (!line.empty())
		{
			line += ' ';
		}

		line += word;
	}

	if (!line.empty())
	{
		flush();
	}

	return lines;
}

void ConsoleHandler::ResetConsoleSize()
{
	if (consoleWide != defaultWide || consoleHeight != defaultHeight)
	{
		SetConsoleSize(defaultWide, defaultHeight);
	}
}

void ConsoleHandler::WaitForKey()
{
	while (_kbhit())
	{
		_getch();
	}

	_getch();
}

string ConsoleHandler::ReadLineUtf8()
{
	HANDLE input = GetStdHandle(STD_INPUT_HANDLE);
	DWORD mode = 0;

	if (!GetConsoleMode(input, &mode))
	{
		string line;
		getline(cin, line);
		return line;
	}

	FlushConsoleInputBuffer(input);

	wstring wideLine;
	wchar_t buffer[256];
	DWORD read = 0;

	while (ReadConsoleW(input, buffer, 256, &read, NULL) && read > 0)
	{
		wideLine.append(buffer, read);

		if (wideLine.find(L'\n') != wstring::npos)
		{
			break;
		}
	}

	while (!wideLine.empty() && (wideLine.back() == L'\n' || wideLine.back() == L'\r'))
	{
		wideLine.pop_back();
	}

	if (wideLine.empty())
	{
		return "";
	}

	int size = WideCharToMultiByte(CP_UTF8, 0, wideLine.c_str(), static_cast<int>(wideLine.size()), NULL, 0, NULL, NULL);
	string line(size, '\0');
	WideCharToMultiByte(CP_UTF8, 0, wideLine.c_str(), static_cast<int>(wideLine.size()), &line[0], size, NULL, NULL);

	return line;
}
