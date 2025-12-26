#pragma once
#include "LT.h"
#include "IT.h"
#include "In.h"
#include "Log.h"
#include "FST.h"

#define TYPE_DIGIT		"unsint"
#define TYPE_STRING		"string"
#define TYPE_CHAR		"char"
#define TYPE_VOID		"proc"
#define MAIN			"main"
#define LENGHT			"stringlen"
#define COPY			"stringcpy"


#define ISTYPE(str) ( !strcmp(str, TYPE_DIGIT) || !strcmp(str, TYPE_STRING)|| !strcmp(str, TYPE_CHAR) )

namespace Lexer
{
	struct LEX
	{
		LT::LexTable lextable;
		IT::IdTable	idtable;
		LEX() {}
	};
		struct Graph
		{
			char lexema;
			FST::FST graph;
		};
	
		IT::Entry* getEntry		// Поиск в таблице и добавление
		(
			Lexer::LEX& tables,						// Лекс. таблица + Ид. таблица
			char lex,								// Лексема
			char* id,								// Идентификатор
			char* idtype,							// Тип данных (вид)
			bool isParam,							// Является параметром
			bool isFunc,							// Является функцией
			Log::LOG log,							// Лог
			int line,								// Номер строки
			bool& rc_err							// Результат (успех)
		);
	
		struct ERROR_S							// Структура для исключений throw ERROR_THROW | ERROR_THROW_IN
		{
			int id;
			char message[ERROR_MAXSIZE_MESSAGE];			// Сообщение			
			struct
			{
				short line = -1;						//Номер строки (0, 1, 2, ...)
				short col = -1;						//Номер позиции в строке(0, 1, 2, ...)
			} position;
		};
		bool analyze(LEX& tables, In::IN& in, Log::LOG& log, Parm::PARM& parm);
		int	getIndexInLT(LT::LexTable& lextable, int itTableIndex);					// Получить индекс в таблице лексем
	};

