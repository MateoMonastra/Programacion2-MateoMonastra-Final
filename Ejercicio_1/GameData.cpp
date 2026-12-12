#include "GameData.h"

namespace TestData
{
	// Poner en false para desactivar la tecla de testeo antes de entregar
	bool enableAnswerKey = true;
	char answerKey = 'm';
	string answerKeyHint = "M - Mostrar respuesta (test)";
}

namespace SumaTestData
{
	bool isDecimal = false;
	string welcome = ">>Opciones de dificultad<<";
	string type = "Seleccione el tipo de dato: ";
	string integer = "1- Facil (enteros)";
	string decimal = "2- Dificil (decimales)";
	string values = "Seleccione el rango de valores (sin signo)";
	string values2 = "Diferencia minima entre min y max (10)";
	string minText = "Minimo:";
	string maxText = "Maximo:";
	string roundsQnty = "Cantidad de rondas (min 1)";
	string roundLength = "Cantidad de numeros por ronda (min 3)";
	string delayText = "Tiempo de respuesta (min 0.5s)";
	string resultInputStr = "Ingrese el resultado:";
	string wellDone = "Correcto!";
	string wrongAnswer = "Incorrecto, el resultado es: ";
	string nextRound = "Siguiente ronda >>>>";
	string totalAcerted = "Aciertos totales: ";
	string testAnswer = "[TEST] Resultado: ";
	string configTitle = "SumaTest - Configuracion";
	string roundText = "Ronda ";
	string numberText = "Numero ";
	string gameFinished = "Juego terminado!";
	string exitText = "ESC - Volver";

	Vector2<int> welcomePos{};
	Vector2<int> typePos{};
	Vector2<int> integerPos{};
	Vector2<int> decimalPos{};
	Vector2<int> valuesPos{};
	Vector2<int> values2Pos{};
	Vector2<int> minPos{};
	Vector2<int> maxPos{};
	Vector2<int> roundsQntyPos{};
	Vector2<int> roundLengthPos{};
	Vector2<int> delayPos{};
	Vector2<int> resultInputPos{};
	Vector2<int> wellDonePos{};
	Vector2<int> wrongAnswerPos{};
	Vector2<int> nextRoundPos{};
	Vector2<int> totalAcertedPos{};
}

namespace MainMenuData
{
	string option1 = "1- SumaTest";
	string option2 = "2- Pregunta3";
	string option3 = "3- Definite";
	string exitStr = "ESC - Exit";
	string clean = "                               ";

	Vector2<int> option1Pos{};
	Vector2<int> option2Pos{};
	Vector2<int> option3Pos{};
	Vector2<int> exitPos{};
}

namespace Pregunta3Data
{
	vector<Theme> themes =
	{
		{ "Dragon Ball Z", "DragonBallZ" },
		{ "Naruto", "Naruto" },
		{ "Overwatch", "Overwatch" },
		{ "Game Awards 2026", "GameAwards2026" },
		{ "Marvel", "Marvel" },
	};

	string loadError = "No se pudieron cargar las preguntas:";
	string pressAnyKey = "Presione una tecla para volver...";
	string questionCounter = "Pregunta ";

	string selectTheme = "Seleccione el tema";
	string dragonBallText = "1-Dragon Ball Z";
	string narutoText = "2-Naruto";
	string overwatchText = "3-Overwatch";
	string gameAwardsText = "4-Game Awards 2026";
	string marvelText = "5-Marvel";

	string exitText = "ESC - Exit";
	string wellDone = "Correcto!";
	string wrongAnswer = "Incorrecto, la respuesta correcta es: ";
	string nextAnswer = "Siguiente pregunta >>>>";

	string totalAcertedQnty = "Aciertos totales: ";
	string testAnswer = "[TEST] Respuesta: ";

	Vector2<int> selectThemePos{};
	Vector2<int> dragonBallPos{};
	Vector2<int> narutoPos{};
	Vector2<int> overwatchPos{};
	Vector2<int> gameAwardsPos{};
	Vector2<int> marvelPos{};

	Vector2<int> questionPos{};
	vector<Vector2<int>> optionsPos{};
	Vector2<int> exitPos{};

	Vector2<int> wellDonePos{};
	Vector2<int> wrongAnswerPos{};
	Vector2<int> nextAnswerPos{};

	Vector2<int> totalAcertedQntyPos{};
}

namespace DefiniteData
{
	vector<LanguageOption> languages =
	{
		{ "English", "en" },
		{ "Espa\xC3\xB1ol", "es" },
		{ "Portugu\xC3\xAAs", "pt" },
	};

	string selectLanguage = "Seleccione el idioma";
	string exitText = "ESC - Volver";
	string loading = "Cargando palabras ";
	string cancelHint = "ESC - Cancelar";
	string cancelling = "Cancelando...      ";
	string definitionTitle = "Definicion ";
	string answerText = "Tu respuesta:";
	string answerHint = "(mayusculas y tildes no importan)";
	string correct = "Correcto!";
	string incorrect = "Incorrecto! La palabra era:";
	string gameFinished = "Juego terminado!";
	string scoreText = "Palabras acertadas: ";
	string connectionError = "No se pudo cargar ninguna palabra. Revise su conexion a Internet.";
	string partialLoad = "Algunas palabras no se pudieron cargar; se juega con las disponibles.";
	string pressAnyKey = "Presione una tecla para volver...";
	string testAnswer = "[TEST] La palabra es: ";
}
