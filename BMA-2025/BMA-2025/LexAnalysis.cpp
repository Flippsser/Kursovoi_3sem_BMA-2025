#include "LexAnalysis.h"
#include "Graphs.h"
#include "Error.h"
#include "Log.h"
#include <stack>
#include <string>

#pragma warning(disable : 4996)

int DecimicalNotation(std::string input, int scaleofnot) {
	try {
		size_t startIdx = input.size() > 2 && (input[1] == 'x' || input[1] == 'X') ? 2 : 0;
		unsigned __int64 value = std::stoull(input.substr(startIdx), nullptr, scaleofnot);
		if (value > INT_MAXSIZE) return (int)INT_MAXSIZE;
		return (int)value;
	}
	catch (const std::out_of_range&) {
		return (int)INT_MAXSIZE;
	}
}

namespace Lexer
{
	Graph graphs[N_GRAPHS] =
	{
		{ LEX_SEPARATORS, FST::FST(GRAPH_SEPARATORS) },
		{ LEX_LITERAL, FST::FST(GRAPH_INT_LITERAL) },
		{ LEX_LITERAL, FST::FST(GRAPH_STRING_LITERAL) },
		{ LEX_LITERAL, FST::FST(GRAPH_CHAR_LITERAL) },
		{ LEX_VAR, FST::FST(GRAPH_VAR) },
		{ LEX_MAIN, FST::FST(GRAPH_MAIN) },
		{ LEX_ID_TYPE, FST::FST(GRAPH_NUMBER) },
		{ LEX_ID_TYPE, FST::FST(GRAPH_STRING) },
		{ LEX_ID_TYPE, FST::FST(GRAPH_CHAR) },
		{ LEX_FUNCTION, FST::FST(GRAPH_FUNCTION) },
		{ LEX_VOID, FST::FST(GRAPH_VOID) },
		{ LEX_RETURN, FST::FST(GRAPH_RETURN) },
		{ LEX_WRITE, FST::FST(GRAPH_WRITE) },
		{ LEX_NEWLINE, FST::FST(GRAPH_NEWLINE) },
		{ LEX_CONDITION, FST::FST(GRAPH_CONDITION) },
		{ LEX_CYCLE, FST::FST(GRAPH_CYCLE) },
		{ LEX_ISFALSE, FST::FST(GRAPH_ISFALSE) },
		{ LEX_ISTRUE, FST::FST(GRAPH_ISTRUE) },
		{ LEX_ID, FST::FST(GRAPH_ID) },
		{ LEX_LITERAL_HEX, FST::FST(GRAPH_HEX_LITERAL) }
	};

	char* getScopeName(IT::IdTable idtable, char* prevword) // Получить имя области видимости (если предыдущее слово main)
	{
		char* a = new char[5];
		a[0] = 'm';
		a[1] = 'a';
		a[2] = 'i';
		a[3] = 'n';
		a[4] = '\0';
		if (strcmp(prevword, MAIN) == 0)
			return a;
		for (int i = idtable.size - 1; i >= 0; i--)
			if (idtable.table[i].idtype == IT::IDTYPE::F)
				return idtable.table[i].id;
		return nullptr; // Не найдено имя функции
	}

	int getLiteralIndex(IT::IdTable ittable, char* value, IT::IDDATATYPE type, Log::LOG log, int line) // Получить индекс литерала (по значению)
	{
		for (int i = 0; i < ittable.size; i++)
		{
			if (ittable.table[i].idtype == IT::IDTYPE::L && ittable.table[i].iddatatype == type)
			{
				switch (type)
				{
				case IT::IDDATATYPE::INT: {
					if ((unsigned int)ittable.table[i].value.vint == (unsigned int)_strtoui64(value, NULL, 10))
						return i;
					break;
				}
				case IT::IDDATATYPE::STR:
					char buf[STR_MAXSIZE];
					for (unsigned j = 1; j < strlen(value) - 1; j++) // без кавычек
						buf[j - 1] = value[j];
					buf[strlen(value) - 2] = IN_CODE_NULL;
					if (strcmp(ittable.table[i].value.vstr.str, buf) == 0)
						return i;
					break;
				case IT::IDDATATYPE::CHAR:
					char buk[STR_MAXSIZE];
					for (unsigned j = 1; j < strlen(value) - 1; j++) // без кавычек
						buk[j - 1] = value[j];
					buk[strlen(value) - 2] = IN_CODE_NULL;
					if (strcmp(ittable.table[i].value.vstr.str, buk) == 0)
						return i;
					break;
				}
			}
		}
		return NULLIDX_TI;
	}

	IT::IDDATATYPE getType(char* curword, char* idtype)
	{
		if (!strcmp(TYPE_VOID, idtype))
			return IT::IDDATATYPE::PROC; // процедура
		if (!strcmp(TYPE_STRING, idtype))
			return IT::IDDATATYPE::STR;  // строковый тип
		if (!strcmp(TYPE_CHAR, idtype))
			return IT::IDDATATYPE::CHAR;  // символьный тип
		if (!strcmp(TYPE_DIGIT, idtype))
			return IT::IDDATATYPE::INT;	 // целочисленный тип
				if (isdigit(*curword))
					return IT::IDDATATYPE::INT;				//   цифра
		else if (*curword == IN_CODE_QUOTE)
			return IT::IDDATATYPE::STR;	// строковый литерал
		else if (*curword == IN_CODE_QUOTE2)
			return IT::IDDATATYPE::CHAR;	// символьный литерал

		return IT::IDDATATYPE::UNDEF;		// неопределенный тип
	}

		int getIndexInLT(LT::LexTable& lextable, int itTableIndex)					// Найти первое вхождение в ТЛ

		{

			if (itTableIndex == NULLIDX_TI)		// Если идентификатор не найден

				return lextable.size;

			for (int i = 0; i < lextable.size; i++)

				if (itTableIndex == lextable.table[i].idxTI)

					return i;

			return NULLIDX_TI;

		}

	

		bool isLiteral(char* id)

		{

			if (isdigit(*id) || *id == IN_CODE_QUOTE || *id == IN_CODE_QUOTE2)

				return true;

			return false;

		}

	

		IT::STDFNC getStandFunction(char* id)

		{
			if (!strcmp(LENGHT, id))

				return IT::STDFNC::F_LENGHT;

			if (!strcmp(COPY, id))

				return IT::STDFNC::F_COPY;

			return IT::STDFNC::F_NOT_STD;

		}

	

		char* getNextLiteralName()						// Генерация имени для литерала

		{

			static int literaldigit = 1;

			char* buf = new char[SCOPED_ID_MAXSIZE], lich[3];

			strcpy_s(buf, MAXSIZE_ID, "LTRL");

			_itoa_s(literaldigit++, lich, 10);

			strcat(buf, lich);

			return buf;

		}

	

		IT::Entry* getEntry( 						// Поиск в таблице и добавление

			Lexer::LEX& tables,						// Лекс. таблица + Ид. таблица

			char lex,								// Лексема

			char* id,								// Идентификатор

			char* idtype,							// Тип данных (вид)

			bool isParam,							// Является параметром

			bool isFunc,							// Является функцией

			Log::LOG log,							// Лог

			int line,								// Номер строки

			bool& lex_ok)							// Результат (успех)

		{

			// Тип данных

			IT::IDDATATYPE type = getType(id, idtype);

			int index = IT::isId(tables.idtable, id);	// Поиск идентификатора в таблице

			if (lex == LEX_LITERAL)

				index = getLiteralIndex(tables.idtable, id, type, log, line);

			if (index != NULLIDX_TI)

				return nullptr;	// Уже существует

	

			IT::Entry* itentry = new IT::Entry;

			itentry->iddatatype = type; // Устанавливаем тип

	

			// Индекс первого вхождения

			itentry->idxfirstLE = getIndexInLT(tables.lextable, index);

	

			if (lex == LEX_LITERAL) // Литерал

			{

				bool int_ok = IT::SetValue(itentry, id);

				if (!int_ok)

				{

					// Ошибка преобразования в число

					Log::writeError(log.stream, Error::GetError(313, line, 0));

					lex_ok = false;

				}

				if (itentry->iddatatype == IT::IDDATATYPE::STR && itentry->value.vstr.len == 0)

				{

					// Пустая строка

					Log::writeError(log.stream, Error::GetError(310, line, 0));

					lex_ok = false;

				}

				if (itentry->iddatatype == IT::IDDATATYPE::CHAR && itentry->value.vstr.len > CHAR_MAXSIZE)

				{

					Log::writeError(log.stream, Error::GetError(319, line, 0));

					lex_ok = false;

				}

				if (itentry->iddatatype == IT::IDDATATYPE::CHAR && itentry->value.vstr.len == 0)

				{

					// Пустая строка

					Log::writeError(log.stream, Error::GetError(310, line, 0));

					lex_ok = false;

				}

				strcpy_s(itentry->id, getNextLiteralName());

				itentry->idtype = IT::IDTYPE::L;

			}

			else // Идентификатор

			{

				switch (type)

				{

				case IT::IDDATATYPE::STR:

					strcpy_s(itentry->value.vstr.str, "");

					itentry->value.vstr.len = STR_DEFAULT;

					break;

				case IT::IDDATATYPE::CHAR:

					strcpy_s(itentry->value.vstr.str, "");

					itentry->value.vstr.len = STR_DEFAULT;

					break;

				case IT::IDDATATYPE::INT:

					itentry->value.vint = INT_DEFAULT;

					break;

				}

	

			if (isFunc)
			{
				switch (getStandFunction(id))
				{
				case IT::STDFNC::F_LENGHT:
				{
					itentry->idtype = IT::IDTYPE::S;
					itentry->iddatatype = LENGHT_TYPE;
					itentry->value.params.count = LENGHT_PARAMS_CNT;
					itentry->value.params.types = new IT::IDDATATYPE[LENGHT_PARAMS_CNT];
					for (int k = 0; k < LENGHT_PARAMS_CNT; k++)
						itentry->value.params.types[k] = IT::LENGHT_PARAMS[k];
					break;
				}
				case IT::STDFNC::F_COPY:
					itentry->idtype = IT::IDTYPE::S;
					itentry->iddatatype = COPY_TYPE;
					itentry->value.params.count = COPY_PARAMS_CNT;
					itentry->value.params.types = new IT::IDDATATYPE[COPY_PARAMS_CNT];
					for (int k = 0; k < COPY_PARAMS_CNT; k++)
						itentry->value.params.types[k] = IT::COPY_PARAMS[k];
					break;
				case IT::STDFNC::F_NOT_STD:
					itentry->idtype = IT::IDTYPE::F;
					break;
				}
			}
			else if (isParam)
				itentry->idtype = IT::IDTYPE::P;
			else
				itentry->idtype = IT::IDTYPE::V;

			strncpy_s(itentry->id, id, SCOPED_ID_MAXSIZE);
		}

	
		int i = tables.lextable.size; 

		if (i > 1 && itentry->idtype == IT::IDTYPE::V && tables.lextable.table[i - 2].lexema != LEX_VAR)
		{
			
			Log::writeError(log.stream, Error::GetError(304, line, 0));
			lex_ok = false;
		}
		if (i > 1 && itentry->idtype == IT::IDTYPE::F && tables.lextable.table[i - 1].lexema != LEX_FUNCTION)
		{
			
			Log::writeError(log.stream, Error::GetError(303, line, 0));
			lex_ok = false;
		}
		if (itentry->iddatatype == IT::IDDATATYPE::UNDEF)
		{
			
			Log::writeError(log.stream, Error::GetError(300, line, 0));
			lex_ok = false;
		}
		
		return itentry;
	}

	bool analyze(LEX& tables, In::IN& in, Log::LOG& log, Parm::PARM& parm)
	{
		static bool lex_ok = true;
		tables.lextable = LT::Create(MAXSIZE_LT);
		tables.idtable = IT::Create(MAXSIZE_TI);

		bool isParam = false, isFunc = false;
		int enterPoint = NULL;
		char curword[STR_MAXSIZE], nextword[STR_MAXSIZE];
		int curline;
		std::stack <char*> scopes;			

		for (int i = 0; i < In::InWord::size; i++)
		{
			strcpy_s(curword, in.words[i].word);
			if (i < In::InWord::size - 1)
				strcpy_s(nextword, in.words[i + 1].word);
			curline = in.words[i].line;
			isFunc = false;
			int idxTI = NULLIDX_TI;

			for (int j = 0; j < N_GRAPHS; j++)
			{
				FST::FST fst(curword, graphs[j].graph);
				if (FST::execute(fst))
				{
					char lexema = graphs[j].lexema;
					switch (lexema)
					{
					case LEX_MAIN:
						enterPoint++;
						break;
					case LEX_SEPARATORS:
					{
						switch (*curword)
						{
						case LEX_LEFTHESIS:	
						{
							isParam = true;
							if (*nextword == LEX_RIGHTTHESIS || ISTYPE(nextword))
							{
								char* functionname = new char[MAXSIZE_ID];
								char* scopename = getScopeName(tables.idtable, in.words[i - 1].word);
								if (scopename == nullptr)
									break;
								strcpy_s(functionname, MAXSIZE_ID, scopename);
								scopes.push(functionname);
							}
							break;
						}
						case LEX_RIGHTTHESIS:	
						{
							isParam = false;
							
							if (*in.words[i - 1].word == LEX_LEFTHESIS || (i > 2 && (tables.lextable.table[tables.lextable.size - 2].lexema == LEX_ID_TYPE)))
								scopes.pop();
							break;

						}
						case LEX_LEFTBRACE:		
						{
							if (i > 0 && *in.words[i - 1].word == LEX_ISFALSE || *in.words[i - 1].word == LEX_ISTRUE || *in.words[i - 1].word == LEX_CYCLE)
								break;
							char* functionname = new char[MAXSIZE_ID];
							char* scopename = getScopeName(tables.idtable, in.words[i - 1].word);
							if (scopename == nullptr)  break;
							strcpy_s(functionname, MAXSIZE_ID, scopename);
							scopes.push(functionname);
							break;
						}
						case LEX_BRACELET:		
						{
						
							if (*in.words[i + 1].word == LEX_ID_TYPE || *in.words[i + 1].word == LEX_VOID || *in.words[i + 1].word == LEX_MAIN)
							{
								if (!scopes.empty())
									scopes.pop();
							}
							break;
						}
						}
						lexema = *curword;
						break;
					}

					case LEX_LITERAL_HEX:
					{
						int value;
						if (lexema == LEX_LITERAL_HEX) {
							value = DecimicalNotation(curword, 16);
						}
						else {
							value = DecimicalNotation(curword, 2);
						}
						bool isNegative = value < 0;
						if (isNegative) {
							value = -value;
						}
						int x = 0;
						char* str = (char*)malloc(12 * sizeof(char));
						while (value > 9) {
							str[x++] = (value % 10) + '0';
							value = value / 10;
						}
						str[x++] = value + '0';
						if (isNegative) {
							str[x++] = '-';
						}
						str[x] = '\0';
						char t;
						for (int u = 0; u < x / 2; u++) {
							t = str[u];
							str[u] = str[x - 1 - u];
							str[x - 1 - u] = t;
						}
						strcpy_s(curword, "");
						strcat(curword, str);
						free(str);
						lexema = 'l';
					}

					case LEX_ID:
					{
						char* str = new char[256];
						str = in.words[i].word;
						if (strlen(str) > MAXSIZE_ID) {
							Log::writeError(log.stream, Error::GetError(204, curline, 0));
							lex_ok = false;
							break;
						}
					}

					case LEX_LITERAL:
					{
						char id[STR_MAXSIZE] = "";
						idxTI = NULLDX_TI;  
						if (*nextword == LEX_LEFTHESIS)
							isFunc = true;						
						char* idtype = (isFunc && i > 1) ?	
							in.words[i - 2].word : in.words[i - 1].word;	
						if (!isFunc && !scopes.empty())
							strncpy_s(id, scopes.top(), MAXSIZE_ID);
						strncat(id, curword, MAXSIZE_ID);
						if (isLiteral(curword))
							strcpy_s(id, curword); 

						IT::Entry* itentry = getEntry(tables, lexema, id, idtype, isParam, isFunc, log, curline, lex_ok);
						if (itentry != nullptr) 
						{
							if (isFunc) 
							{
								if (getStandFunction(id) == IT::STDFNC::F_NOT_STD)
								{
									itentry->value.params.count = NULL;
									itentry->value.params.types = new IT::IDDATATYPE[MAX_PARAMS_COUNT];
									for (int k = i; in.words[k].word[0] != LEX_RIGHTTHESIS; k++)
									{
										if (k == In::InWord::size || in.words[k].word[0] == LEX_SEPARATOR)
											break;
										if (ISTYPE(in.words[k].word))
										{
											if (itentry->value.params.count >= MAX_PARAMS_COUNT)
											{
												Log::writeError(log.stream, Error::GetError(306, curline, 0));
												lex_ok = false;
												break;
											}
											itentry->value.params.types[itentry->value.params.count++] = getType(NULL, in.words[k].word);
										}
									}
								}
							}
							IT::Add(tables.idtable, *itentry);
							idxTI = tables.idtable.size - 1;
						}
						else 
						{
							int i = tables.lextable.size - 1; 
							if (i > 0 && tables.lextable.table[i - 1].lexema == LEX_VAR || tables.lextable.table[i].lexema == LEX_VAR
								|| tables.lextable.table[i - 1].lexema == LEX_FUNCTION || tables.lextable.table[i].lexema == LEX_FUNCTION
								|| tables.lextable.table[i - 1].lexema == LEX_ID_TYPE || tables.lextable.table[i].lexema == LEX_ID_TYPE
								|| tables.lextable.table[i - 1].lexema == LEX_VOID || tables.lextable.table[i].lexema == LEX_VOID)
							{
								Log::writeError(log.stream, Error::GetError(305, curline, 0));
								lex_ok = false;
							}
							idxTI = IT::isId(tables.idtable, id);
							if (lexema == LEX_LITERAL)
								idxTI = getLiteralIndex(tables.idtable, curword, getType(id, in.words[i - 1].word), log, curline);
						}
					}
					break;
					}

					LT::Entry* ltentry = new LT::Entry(lexema, curline, idxTI);
					LT::Add(tables.lextable, *ltentry);
					break;
				}
				else if (j == N_GRAPHS - 1) 
				{
					Log::writeError(log.stream, Error::GetError(201, curline, 0));
					lex_ok = false;
				}
			}
		}

		if (enterPoint == NULL) 
		{
			Log::writeError(log.stream, Error::GetError(301));
			lex_ok = false;
		}
		if (enterPoint > 1)
		{
			Log::writeError(log.stream, Error::GetError(302));
			lex_ok = false;
		}
		return lex_ok;
	}
};
