#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include "SaveManager.h"

#include <fstream>
#include <filesystem>
#include <cstdint>

namespace fs = std::filesystem;

const string SaveManager::questionsFileName = "preguntas.dat";

static const uint32_t maxStringSize = 4096;
static const uint32_t maxQuestions = 1000;

bool SaveManager::SaveQuestionsPack(const vector<Question>& questionsPack, const string& filePath)
{
	ofstream outputStream;
	outputStream.exceptions(ofstream::failbit | ofstream::badbit);

	try
	{
		fs::path path(filePath);

		if (path.has_parent_path())
		{
			fs::create_directories(path.parent_path());
		}

		outputStream.open(filePath, ios::out | ios::binary | ios::trunc);

		auto writeSize = [&](uint32_t size)
			{
				outputStream.write(reinterpret_cast<const char*>(&size), sizeof(size));
			};

		auto writeString = [&](const string& str)
			{
				writeSize(static_cast<uint32_t>(str.size()));
				outputStream.write(str.data(), str.size());
			};

		writeSize(static_cast<uint32_t>(questionsPack.size()));

		for (const auto& question : questionsPack)
		{
			writeString(question.question);
			writeString(question.correctOption);
			writeString(question.option1);
			writeString(question.option2);
			writeString(question.option3);
			writeString(question.option4);
		}

		outputStream.close();
		return true;
	}
	catch (const exception& exception)
	{
		cerr << "OUTPUT FILE STREAM ERROR (" << filePath << "): " << exception.what() << endl;
		return false;
	}
}

bool SaveManager::LoadQuestionsPack(vector<Question>& questionsPack, const string& filePath, string& errorMessage)
{
	ifstream inputStream;
	vector<Question> loaded;

	try
	{
		if (!fs::exists(filePath))
		{
			throw runtime_error("No existe el archivo " + filePath);
		}

		inputStream.exceptions(ifstream::failbit | ifstream::badbit);
		inputStream.open(filePath, ios::in | ios::binary);

		auto readSize = [&]()
			{
				uint32_t size = 0;
				inputStream.read(reinterpret_cast<char*>(&size), sizeof(size));
				return size;
			};

		auto readString = [&](string& str)
			{
				uint32_t size = readSize();

				if (size > maxStringSize)
				{
					throw runtime_error("Archivo corrupto (texto demasiado largo)");
				}

				str.resize(size);

				if (size > 0)
				{
					inputStream.read(&str[0], size);
				}
			};

		uint32_t questionCount = readSize();

		if (questionCount == 0 || questionCount > maxQuestions)
		{
			throw runtime_error("Archivo corrupto (cantidad de preguntas invalida)");
		}

		for (uint32_t i = 0; i < questionCount; ++i)
		{
			Question question;
			readString(question.question);
			readString(question.correctOption);
			readString(question.option1);
			readString(question.option2);
			readString(question.option3);
			readString(question.option4);

			loaded.push_back(question);
		}

		inputStream.close();
	}
	catch (const ios_base::failure&)
	{
		errorMessage = "Error de lectura: el archivo esta incompleto o danado.";
		return false;
	}
	catch (const exception& exception)
	{
		errorMessage = exception.what();
		return false;
	}

	questionsPack = loaded;
	return true;
}

string SaveManager::FindDataDirectory()
{
	vector<fs::path> roots;
	roots.push_back(fs::current_path());

	char exePath[MAX_PATH] = {};

	if (GetModuleFileNameA(NULL, exePath, MAX_PATH) > 0)
	{
		roots.push_back(fs::path(exePath).parent_path());
	}

	for (fs::path root : roots)
	{
		for (int level = 0; level < 5 && !root.empty(); level++)
		{
			fs::path candidate = root / "Data";

			std::error_code error;

			if (fs::is_directory(candidate, error))
			{
				return candidate.string();
			}

			if (!root.has_parent_path() || root.parent_path() == root)
			{
				break;
			}

			root = root.parent_path();
		}
	}

	return "../Data";
}

string SaveManager::GetThemeFilePath(const string& themeFolder)
{
	return (fs::path(FindDataDirectory()) / themeFolder / questionsFileName).string();
}
