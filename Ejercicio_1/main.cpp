#include "MainMenu.h"
#include "ConsoleHandler.h"

using namespace std;

int main()
{
	ConsoleHandler consoleData;
	MainMenu mainMenu(&consoleData);

	mainMenu.RunMenu();

	return 0;
}