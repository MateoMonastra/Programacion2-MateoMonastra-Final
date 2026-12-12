#pragma once

#include "ConsoleHandler.h"
#include "SumaTest.h"

class LauncherSumaTest
{
private:

	ConsoleHandler* consoleData;

	void SetSumaTestDifficulty();

	template <is_numeric T>
	void RunSumaTest()
	{
		SumaTest<T> sumaTest(consoleData);
		sumaTest.Init();
	}

public:
	LauncherSumaTest(ConsoleHandler* consoleData);
	~LauncherSumaTest();

	void Init();
};

