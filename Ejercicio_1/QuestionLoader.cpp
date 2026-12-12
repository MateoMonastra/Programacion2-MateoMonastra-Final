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
	sciencePack =
	{
		MakeQuestion("Cual es el planeta mas grande del sistema solar?", "Jupiter", "Marte", "Venus", "Saturno", "Tierra"),
		MakeQuestion("Cual es el metal mas abundante en la corteza terrestre?", "Aluminio", "Hierro", "Cobre", "Oro", "Plata"),
		MakeQuestion("Que gas es esencial para la respiracion humana?", "Oxigeno", "Nitrogeno", "Dioxido de carbono", "Hidrogeno", "Helio"),
		MakeQuestion("Cuantos huesos tiene el cuerpo humano adulto?", "206", "186", "212", "250", "300"),
		MakeQuestion("Cual es el simbolo quimico del oro?", "Au", "Ag", "Or", "Go", "Fe"),
	};

	phisicsPack =
	{
		MakeQuestion("Cual es la unidad de fuerza en el Sistema Internacional?", "Newton", "Joule", "Watt", "Pascal", "Kelvin"),
		MakeQuestion("A que velocidad aproximada viaja la luz en el vacio?", "300.000 km/s", "150.000 km/s", "30.000 km/s", "1.000.000 km/s", "3.000 km/s"),
		MakeQuestion("Quien formulo las tres leyes del movimiento?", "Isaac Newton", "Albert Einstein", "Galileo Galilei", "Nikola Tesla", "Max Planck"),
		MakeQuestion("Que mide un amperimetro?", "Corriente electrica", "Voltaje", "Resistencia", "Potencia", "Temperatura"),
		MakeQuestion("A cuantos grados Celsius hierve el agua a nivel del mar?", "100", "90", "80", "120", "212"),
	};

	gamingPack =
	{
		MakeQuestion("Como se llama el protagonista de The Legend of Zelda?", "Link", "Zelda", "Ganon", "Epona", "Navi"),
		MakeQuestion("Que empresa desarrollo Half-Life?", "Valve", "id Software", "Epic Games", "Blizzard", "Bungie"),
		MakeQuestion("En que anio salio el primer Super Mario Bros.?", "1985", "1983", "1987", "1990", "1981"),
		MakeQuestion("Como se llama el hermano de Mario?", "Luigi", "Wario", "Toad", "Yoshi", "Waluigi"),
		MakeQuestion("Que consola lanzo Sega en 1998?", "Dreamcast", "Saturn", "Mega Drive", "Game Gear", "Master System"),
	};

	mechanicsPack =
	{
		MakeQuestion("Que pieza transforma el movimiento lineal de los pistones en rotacion?", "Ciguenal", "Arbol de levas", "Biela", "Volante", "Embrague"),
		MakeQuestion("Cuantos tiempos tiene el ciclo de un motor Otto convencional?", "4", "2", "3", "5", "6"),
		MakeQuestion("Que componente se encarga de enfriar el refrigerante del motor?", "Radiador", "Alternador", "Carburador", "Filtro de aire", "Bomba de nafta"),
		MakeQuestion("Para que sirve el embrague?", "Acoplar y desacoplar el motor de la caja", "Frenar el auto", "Enfriar el motor", "Cargar la bateria", "Inyectar combustible"),
		MakeQuestion("Que genera la chispa en un motor naftero?", "La bujia", "El inyector", "El alternador", "La bateria", "El escape"),
	};

	mathsPack =
	{
		MakeQuestion("Cuanto es la raiz cuadrada de 144?", "12", "14", "11", "16", "72"),
		MakeQuestion("Cuantos grados suman los angulos internos de un triangulo?", "180", "90", "360", "270", "120"),
		MakeQuestion("Que es un vector unitario?", "Un vector de modulo 1", "Un vector nulo", "Un vector de una sola componente", "Un vector negativo", "Un vector perpendicular"),
		MakeQuestion("Cual es el resultado del producto punto entre dos vectores perpendiculares?", "0", "1", "-1", "Infinito", "Depende del modulo"),
		MakeQuestion("Cuanto vale pi aproximadamente?", "3.1416", "3.0", "2.7182", "1.6180", "3.5"),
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
	SaveManager::SaveQuestionsPack(sciencePack, SaveManager::GetThemeFilePath("Ciencia"));
	SaveManager::SaveQuestionsPack(phisicsPack, SaveManager::GetThemeFilePath("Fisica"));
	SaveManager::SaveQuestionsPack(gamingPack, SaveManager::GetThemeFilePath("Gaming"));
	SaveManager::SaveQuestionsPack(mechanicsPack, SaveManager::GetThemeFilePath("Mecanica"));
	SaveManager::SaveQuestionsPack(mathsPack, SaveManager::GetThemeFilePath("Matematicas"));
}

vector<Question> QuestionLoader::GetSciencePack()
{
	return sciencePack;
}

vector<Question> QuestionLoader::GetPhisicsPack()
{
	return phisicsPack;
}

vector<Question> QuestionLoader::GetGamingPack()
{
	return gamingPack;
}

vector<Question> QuestionLoader::GetMechanicsPack()
{
	return mechanicsPack;
}

vector<Question> QuestionLoader::GetMathsPack()
{
	return mathsPack;
}
