#include "QuestionLoader.h"

#include "SaveManager.h"
#include "GameData.h"

QuestionLoader::QuestionLoader()
{
}

QuestionLoader::~QuestionLoader()
{
}

static Question MakeQuestion(string text, string correct, string o1, string o2, string o3, string o4)
{
	return Question{ text, correct, o1, o2, o3, o4 };
}

void QuestionLoader::Init()
{
	dragonBallPack =
	{
		MakeQuestion("Como se llama el protagonista de Dragon Ball Z?", "Goku", "Vegeta", "Gohan", "Piccolo", "Krilin"),
		MakeQuestion("Cual es el nombre saiyajin de Goku?", "Kakarotto", "Raditz", "Bardock", "Nappa", "Broly"),
		MakeQuestion("Cuantas esferas del dragon hay que reunir para invocar a Shenlong?", "7", "5", "6", "8", "10"),
		MakeQuestion("Que villano destruyo el planeta Vegeta?", "Freezer", "Cell", "Majin Buu", "Raditz", "Dabura"),
		MakeQuestion("Como se llama la tecnica mas famosa de Goku?", "Kamehameha", "Final Flash", "Makankosappo", "Kienzan", "Big Bang Attack"),
	};

	narutoPack =
	{
		MakeQuestion("Que bestia con cola esta sellada dentro de Naruto?", "El Zorro de Nueve Colas (Kurama)", "Shukaku", "Gyuki", "Matatabi", "Isobu"),
		MakeQuestion("Cual es el gran sueno de Naruto?", "Convertirse en Hokage", "Convertirse en Kazekage", "Vengar a su clan", "Ser el ninja mas rico", "Irse de la aldea"),
		MakeQuestion("En que aldea vive Naruto?", "Konoha, la Aldea de la Hoja", "Suna, la Aldea de la Arena", "Kiri, la Aldea de la Niebla", "Kumo, la Aldea de las Nubes", "Iwa, la Aldea de la Roca"),
		MakeQuestion("Quien es el sensei del Equipo 7?", "Kakashi Hatake", "Jiraiya", "Iruka", "Might Guy", "Asuma"),
		MakeQuestion("Cual es el apellido de Sasuke?", "Uchiha", "Uzumaki", "Hyuga", "Haruno", "Senju"),
	};

	overwatchPack =
	{
		MakeQuestion("Que empresa desarrollo Overwatch?", "Blizzard Entertainment", "Riot Games", "Valve", "Epic Games", "Bungie"),
		MakeQuestion("Que heroina britanica puede teletransportarse en rafagas y retroceder en el tiempo?", "Tracer", "Widowmaker", "Mercy", "D.Va", "Sombra"),
		MakeQuestion("Que heroina es una sanadora con alas y un baston?", "Mercy", "Ana", "Moira", "Kiriko", "Brigitte"),
		MakeQuestion("Como se llama la piloto que maneja un meka rosa?", "D.Va", "Echo", "Pharah", "Mei", "Zarya"),
		MakeQuestion("Cuantos jugadores tenia cada equipo cuando salio Overwatch 2?", "5", "6", "4", "3", "8"),
	};

	gameAwardsPack =
	{
		MakeQuestion("Que juego gano Game of the Year en The Game Awards 2026?", "Grand Theft Auto VI", "007 First Light", "Control Resonant", "Resident Evil Requiem", "Phantom Blade Zero"),
		MakeQuestion("Que estudio desarrollo el ganador del Game of the Year 2026?", "Rockstar Games", "Remedy Entertainment", "IO Interactive", "Capcom", "Nintendo"),
		MakeQuestion("En que ciudad se realizo The Game Awards 2026?", "Los Angeles", "Nueva York", "Las Vegas", "Tokio", "Londres"),
		MakeQuestion("Que juego gano Mejor Juego de Pelea en The Game Awards 2026?", "Marvel Tokon: Fighting Souls", "Street Fighter 6", "Tekken 8", "Mortal Kombat 1", "Super Smash Bros. Ultimate"),
		MakeQuestion("Que juego fue elegido como el Mas Esperado en The Game Awards 2026?", "The Witcher IV", "Kingdom Hearts IV", "The Elder Scrolls VI", "Half-Life 3", "Intergalactic: The Heretic Prophet"),
	};

	marvelPack =
	{
		MakeQuestion("Cual es el nombre real de Iron Man?", "Tony Stark", "Steve Rogers", "Bruce Banner", "Peter Parker", "Stephen Strange"),
		MakeQuestion("Como se llama el martillo de Thor?", "Mjolnir", "Stormbreaker", "Gungnir", "Excalibur", "Jarnbjorn"),
		MakeQuestion("Que villano busca reunir las Gemas del Infinito?", "Thanos", "Loki", "Ultron", "Red Skull", "Galactus"),
		MakeQuestion("De que pais es rey Black Panther?", "Wakanda", "Latveria", "Sokovia", "Genosha", "Madripoor"),
		MakeQuestion("En que se convierte Bruce Banner cuando se enoja?", "Hulk", "Abominacion", "La Mole", "Groot", "Venom"),
	};

	SavePacks();
}

void QuestionLoader::PushPack(vector<Question>& emptyPack, Question dataPack[5])
{
	for (int i = 0; i < 5; i++)
	{
		emptyPack.push_back(dataPack[i]);
	}
}

void QuestionLoader::SavePacks()
{
	SaveManager::SaveQuestionsPack(dragonBallPack, SaveManager::GetThemeFilePath("DragonBallZ"));
	SaveManager::SaveQuestionsPack(narutoPack, SaveManager::GetThemeFilePath("Naruto"));
	SaveManager::SaveQuestionsPack(overwatchPack, SaveManager::GetThemeFilePath("Overwatch"));
	SaveManager::SaveQuestionsPack(gameAwardsPack, SaveManager::GetThemeFilePath("GameAwards2026"));
	SaveManager::SaveQuestionsPack(marvelPack, SaveManager::GetThemeFilePath("Marvel"));
}

vector<Question> QuestionLoader::GetDragonBallPack()
{
	return dragonBallPack;
}

vector<Question> QuestionLoader::GetNarutoPack()
{
	return narutoPack;
}

vector<Question> QuestionLoader::GetOverwatchPack()
{
	return overwatchPack;
}

vector<Question> QuestionLoader::GetGameAwardsPack()
{
	return gameAwardsPack;
}

vector<Question> QuestionLoader::GetMarvelPack()
{
	return marvelPack;
}
