#pragma once
#include <iostream>

#define MAXSIZE_ID	16						//Макс длина имени идентификатора
#define SCOPED_ID_MAXSIZE   MAXSIZE_ID*2	//Макс длина имени идентификатора + префикс
#define MAXSIZE_TI		4096				//Макс кол-во элементов в таблице идентификаторов
#define INT_DEFAULT	0x00000000				//Значение по умолчанию для unsint
#define STR_DEFAULT	0x00					//Значение по умолчанию для string
#define NULLIDX_TI		0xffffffff			//Индекс несуществующего элемента
#define STR_MAXSIZE	255						//Максимальная длина строкового литерала
#define CHAR_MAXSIZE 1						//Максимальная длина символьного литерала
#define INT_MAXSIZE   4294967295			//Максимальное значение для беззнакового типа
#define INT_MINSIZE   0						//Минимальное значение для беззнакового типа
#define MAX_PARAMS_COUNT 3					//Максимальное количество параметров в функции
#define CONCAT_PARAMS_CNT 2					//Кол-во параметров в функции concat
#define POW_PARAMS_CNT 2					//Кол-во параметров в функции pow
#define RANDOM_PARAMS_CNT 2					//Кол-во параметров в функции random
#define LENGHT_PARAMS_CNT 1					//Кол-во параметров в функции lenght
#define ATOII_PARAMS_CNT 1					//Кол-во параметров в функции atoii
#define COMPARE_PARAMS_CNT 2				//Кол-во параметров в функции compare
#define COPY_PARAMS_CNT 1					//Кол-во параметров в функции copystr
#define LENGHT_TYPE IT::IDDATATYPE::INT
#define COPY_TYPE IT::IDDATATYPE::STR


namespace IT
{
	enum IDDATATYPE { INT = 1, STR = 2, PROC = 3, CHAR = 4, UNDEF };//Типы данных идентификатора: число, строка, процедура, символ, неопределен
	enum IDTYPE { V = 1, F = 2, P = 3, L = 4, S = 5 };	//Тип идентификатора: переменная, функция, параметр, литерал, стандартная функция
	enum STDFNC { F_LENGHT, F_COPY, F_NOT_STD };	//Стандартные функции
	static const IDDATATYPE LENGHT_PARAMS[] = { IT::IDDATATYPE::STR };//Параметры функции strlen
	static const IDDATATYPE COPY_PARAMS[] = { IT::IDDATATYPE::STR}; //Параметры функции copystr
	struct Entry
	{
		                union
		                {
		                    unsigned int	vint;            			// integer
		                    struct			{
		        		int len;					//Длина строки
		        		char str[STR_MAXSIZE - 1];//Строка
		        			} vstr;							//Значение строки
		        			struct
		        			{
		        		int count;					// Количество параметров функции
		        				IDDATATYPE* types;			//Типы параметров функции
		        			} params;
		        		} value;						//Значение идентификатора
		        		int			idxfirstLE;				//Индекс в таблице лексем		
		        		char			id[SCOPED_ID_MAXSIZE];	//Идентификатор
		        		IDDATATYPE	iddatatype;				//Тип данных
		        		IDTYPE			idtype;					//Тип идентификатора
		        
		        		Entry()						//Конструктор по умолчанию
		        		{
		        			this->value.vint = INT_DEFAULT;
		        			this->value.vstr.len = NULL;
		        			this->value.params.count = NULL;
		        		};
		        		Entry(char* id, int idxLT, IDDATATYPE datatype, IDTYPE idtype) //Конструктор с параметрами
		        		{
		        			strncpy_s(this->id, id, SCOPED_ID_MAXSIZE - 1);
		        			this->idxfirstLE = idxLT;
		        			this->iddatatype = datatype;
		        			this->idtype = idtype;
		        		};
		        	};
		        	struct IdTable		//Структура таблицы идентификаторов
		        	{
		        		int maxsize;	//Максимальный размер таблицы < TI_MAXSIZE
		        		int size;		//Текущий размер таблицы < maxsize
		        		Entry* table;	//Массив элементов таблицы
		        	};
		        	IdTable Create(int size = NULL);	//Создание таблицы идентификаторов < TI_MAXSIZE
		        	void Add(					//Добавление записи в таблицу идентификаторов
		        		IdTable& idtable,		//Структура таблицы идентификаторов
		        		Entry entry);			//Запись таблицы идентификаторов 
		        	int isId(					//Проверка: есть ли идентификатор (индекс), TI_NULLIDX(если нет)
		        		IdTable& idtable,		//Структура таблицы идентификаторов
		        		char id[SCOPED_ID_MAXSIZE]);	//Идентификатор
		        	bool SetValue(IT::Entry* entry, char* value);	//Установка значения идентификатора
		        	bool SetValue(IT::IdTable& idtable, int index, char* value);
		        	void writeIdTable(std::ostream* stream, IT::IdTable& idtable); //Вывод таблицы идентификаторов
		        };
