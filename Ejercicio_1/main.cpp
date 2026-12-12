#include "MainMenu.h"
#include "ConsoleHandler.h"
#include "QuestionLoader.h"

using namespace std;

int main()
{
	QuestionLoader questionLoader;
	questionLoader.Init();

	ConsoleHandler consoleData;
	MainMenu mainMenu(&consoleData);

	mainMenu.RunMenu();

	return 0;
}