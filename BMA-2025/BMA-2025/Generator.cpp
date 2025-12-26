#include "Generator.h"
#include "Parm.h"
#include "LexAnalysis.h"
#include "IT.h"
#include "LT.h"
#include <sstream>
#include <cstring>
#include <iosfwd>
#include <stack>
#include <vector>

using namespace std;

namespace Gener
{
	static int labelCounter = 0;
	string numberOfPoints = "k";
	string uitoS(unsigned int x) { stringstream r;  r << x;  return r.str(); }

    struct LoopInfo {
        int startLabel;
        int endLabel;
        int updateStart;
        int updateEnd;
    };
    
    enum BlockType { BLOCK_LOOP, BLOCK_IF, BLOCK_OTHER };

    stack<LoopInfo> loopStack;
    stack<BlockType> blockStack;

	string genCallFuncCode(Lexer::LEX& tables, Log::LOG& log, int i)
	{
		string str;
		IT::Entry e = ITENTRY(i);
        bool stnd = (e.idtype == IT::IDTYPE::S);
        stack <IT::Entry> temp;

		for (int j = i + 1; LEXEMA(j) != LEX_RIGHTTHESIS; j++)
		{
			if (LEXEMA(j) == LEX_ID || LEXEMA(j) == LEX_LITERAL) {
                temp.push(ITENTRY(j));
            }
		}
        
        str += "\n";
        // stdcall
        while(!temp.empty()) {
            IT::Entry arg = temp.top();
            temp.pop();
            
            if (arg.idtype == IT::IDTYPE::L && (arg.iddatatype == IT::IDDATATYPE::STR || arg.iddatatype == IT::IDDATATYPE::CHAR))
                str += "push offset " + string(arg.id) + "\n";
            else
                str += "push " + string(arg.id) + "\n";
        }

        if (stnd) {
            str += "push offset buffer\n";
        }

		str += "call " + string(e.id) + "\n";
		return str;
	}

	string genEqualCode(Lexer::LEX& tables, Log::LOG& log, int i, char terminator = LEX_SEPARATOR)
	{
		string str;
		IT::Entry e1 = ITENTRY(i - 1);
		switch (e1.iddatatype)
		{
		case IT::IDDATATYPE::INT:
		{
			bool first = true;
			for (int j = i + 1; LEXEMA(j) != terminator; j++)
			{
				switch (LEXEMA(j))
				{
				case LEX_LITERAL:
				case LEX_ID:
				{
					if (ITENTRY(j).idtype == IT::IDTYPE::F || ITENTRY(j).idtype == IT::IDTYPE::S)
					{
						str = str + genCallFuncCode(tables, log, j);
						str = str + "push eax\n"; // результат в eax
						while (LEXEMA(j) != LEX_RIGHTTHESIS) j++;
						break;
					}
					else {
                        str += "push " + string(ITENTRY(j).id) + "\n";
                    }
					break;
				}
				case LEX_PLUS:
					str += "pop ebx\npop eax\nadd eax, ebx\njc b" + numberOfPoints + "\npush eax\njmp e" + numberOfPoints + "\nb" + numberOfPoints + ":\npush offset ovf_err\ncall outrad\npush -1\ncall ExitProcess\ne" + numberOfPoints + ":\n"; numberOfPoints += "p"; break;
				case LEX_MINUS:
					str += "pop ebx\npop eax\nsub eax, ebx\njb b" + numberOfPoints + "\npush eax\njmp e" + numberOfPoints + "\nb" + numberOfPoints + ":\npush offset neg_err\ncall outrad\npush -1\ncall ExitProcess\ne" + numberOfPoints + ":\n"; numberOfPoints += "m"; break;
				case LEX_STAR:
					str += "pop ebx\npop eax\nmul ebx\njo b" + numberOfPoints + "\npush eax\njmp e" + numberOfPoints + "\nb" + numberOfPoints + ":\npush offset ovf_err\ncall outrad\npush -1\ncall ExitProcess\ne" + numberOfPoints + ":\n"; numberOfPoints += "s"; break;
				case LEX_DIRSLASH:
					str += "pop ebx\npop eax\nmov edx, 0\ndiv ebx\npush eax\n"; break;
				case LEX_PERSENT:
					str += "pop ebx\npop eax\nmov edx, 0\ndiv ebx\npush edx\n"; break;
				case LEX_RIGHT:
					str += "pop ebx \npop eax \nmov cl, bl \nshr eax, cl\npush eax\n"; break;
				case LEX_LEFT:
					str += "pop ebx \npop eax \nmov cl, bl \nshl eax, cl\npush eax\n"; break;
				}
			}
			str = str + "\npop ebx\nmov " + e1.id + ", ebx\n";
			break;
		}
		case IT::IDDATATYPE::STR:
		case IT::IDDATATYPE::CHAR:
		{
			char lex = LEXEMA(i + 1);
			IT::Entry e2 = ITENTRY(i + 1);
			if (lex == LEX_ID && (e2.idtype == IT::IDTYPE::F || e2.idtype == IT::IDTYPE::S))
			{
				str += genCallFuncCode(tables, log, i + 1);
				str = str + "mov " + e1.id + ", eax";
			}
			else if (lex == LEX_LITERAL)
			{
				str = str + "mov " + e1.id + ", offset " + e2.id;
			}
			else
			{
				str = str + "mov eax, " + e2.id + "\nmov " + e1.id + ", eax";
			}
			break;
		}
		}
		return str;
	}

	string genFunctionCode(Lexer::LEX& tables, int i, string funcname, int pcount)
	{
		string str;
		IT::Entry e = ITENTRY(i + 1);
		str = SEPSTR(funcname) + string(e.id) + string(" PROC ");
		int j = i + 3;
        bool first = true;
		while (LEXEMA(j) != LEX_RIGHTTHESIS)
		{
			if (LEXEMA(j) == LEX_ID) {
                if (first) str += ", "; else str += ", ";
				str = str + string(ITENTRY(j).id) + " : dword";
                first = false;
            }
			j++;
		}
        str += "\n";
		str += "\n; --- save registers ---\npush ebx\npush edx\n; ----------------------";
		return str;
	}

	string genExitCode(Lexer::LEX& tables, int i, string funcname, int pcount)
	{
		string str = "; --- restore registers ---\npop edx\npop ebx\n; -------------------------\n";
		if (LEXEMA(i + 1) != LEX_SEPARATOR)
		{
			str = str + "mov eax, " + string(ITENTRY(i + 1).id) + "\n";
		}
		str += "ret\n";
		str += funcname + " ENDP" + SEPSTREMP;
		return str;
	}

    string genComparison(Lexer::LEX& tables, int leftIdx, int opIdx, int rightIdx, int trueLabel, int falseLabel) {
        string str;
        str += "mov eax, " + string(ITENTRY(leftIdx).id) + "\n";
        str += "cmp eax, " + string(ITENTRY(rightIdx).id) + "\n";
        
        string jmpTrue, jmpFalse;
        switch(LEXEMA(opIdx)) {
            case LEX_MORE: jmpTrue = "ja"; jmpFalse = "jbe"; break;
            case LEX_LESS: jmpTrue = "jb"; jmpFalse = "jae"; break;
            case LEX_EQUALS: jmpTrue = "je"; jmpFalse = "jne"; break;
            case LEX_NOTEQUALS: jmpTrue = "jne"; jmpFalse = "je"; break;
            case LEX_MOREEQUALS: jmpTrue = "jae"; jmpFalse = "jb"; break;
            case LEX_LESSEQUALS: jmpTrue = "jbe"; jmpFalse = "ja"; break;
        }

        if (falseLabel != -1)
            str += jmpFalse + " L" + uitoS(falseLabel) + "\n";
        
        return str;
    }

	string genConditionCode(Lexer::LEX& tables, int i, string& cyclecode)
	{
		string str;
		labelCounter++;
		cyclecode.clear();
		IT::Entry lft = ITENTRY(i + 1);
		IT::Entry rgt = ITENTRY(i + 3);
        
		bool w = false, r = false, c = false;
		string wstr, rstr;

		for (int j = i + 5; LEXEMA(j) != LEX_DIEZ; j++)
		{
			if (LEXEMA(j) == LEX_ISTRUE) r = true;
			if (LEXEMA(j) == LEX_ISFALSE) w = true;
			if (LEXEMA(j) == LEX_CYCLE) c = true;
		}
		str = str + "mov edx, " + lft.id + "\ncmp edx, " + rgt.id + "\n";
		switch (LEXEMA(i + 2))
		{
		case LEX_MORE:  rstr = "ja";  wstr = "jbe";  break;
		case LEX_LESS:   rstr = "jb";  wstr = "jae";  break;
		case LEX_EQUALS:    rstr = "je";  wstr = "jne";  break;
		case LEX_NOTEQUALS:   rstr = "jne";  wstr = "je";  break;
		case LEX_MOREEQUALS:   rstr = "jae"; wstr = "jb";  break;
		case LEX_LESSEQUALS:   rstr = "jbe"; wstr = "ja";  break;
		}

		if (!c && r) str = str + "\n" + rstr + " right" + uitoS(labelCounter);
		if (!c && w) str = str + "\n" + wstr + " wrong" + uitoS(labelCounter);

		if (!r || !w)  str = str + "\njmp next" + uitoS(labelCounter);
		return str;
	}

	vector <string> startFillVector(Lexer::LEX& tables)
	{
		vector <string> v;
		v.push_back(BEGIN);
		v.push_back(EXTERN);
		vector <string> vlt;  vlt.push_back(CONST);
		vector <string> vid;  vid.push_back(DATA);
		for (int i = 0; i < tables.idtable.size; i++)
		{
			IT::Entry e = tables.idtable.table[i];
			string str = "\t\t" + string(e.id);

			if (tables.idtable.table[i].idtype == IT::IDTYPE::L)
			{
				switch (e.iddatatype)
				{
				case IT::IDDATATYPE::INT:  str = str + " dword " + uitoS(e.value.vint);  break;
				case IT::IDDATATYPE::STR:  str = str + " byte '" + string(e.value.vstr.str) + "', 0";  break;
				case IT::IDDATATYPE::CHAR:  str = str + " byte '" + string(e.value.vstr.str) + "', 0";  break;
				}
				vlt.push_back(str);
			}
			else if (tables.idtable.table[i].idtype == IT::IDTYPE::V)
			{
				switch (e.iddatatype)
				{
				case IT::IDDATATYPE::INT: str = str + " dword 0";  break;
				case IT::IDDATATYPE::STR: str = str + " dword ?";  break;
				case IT::IDDATATYPE::CHAR: str = str + " dword ?";  break;
				}
				vid.push_back(str);
			}
		}
		v.insert(v.end(), vlt.begin(), vlt.end());
		v.insert(v.end(), vid.begin(), vid.end());
		v.push_back(CODE);
		return v;
	}

	void CodeGeneration(Lexer::LEX& tables, Parm::PARM& parm, Log::LOG& log)
	{
		vector <string> v = startFillVector(tables);
		ofstream ofile(parm.out);
		string funcname;
		string cyclecode;
		int pcount;
		string str;

		for (int i = 0; i < tables.lextable.size; i++)
		{
			switch (LEXEMA(i))
			{
			case LEX_MAIN:
			{
				str = str + SEPSTR("MAIN") + "main PROC";
				break;
			}
			case LEX_FUNCTION:
			{
				funcname = ITENTRY(i + 1).id;
				pcount = ITENTRY(i + 1).value.params.count;
				str = genFunctionCode(tables, i, funcname, pcount);
				break;
			}
			case LEX_RETURN:
			{
				str = genExitCode(tables, i, funcname, pcount);
				break;
			}
			case LEX_ID:
			{
				if (LEXEMA(i + 1) == LEX_LEFTHESIS && LEXEMA(i - 1) != LEX_FUNCTION && LEXEMA(i-1) != LEX_CYCLE)
					str = genCallFuncCode(tables, log, i);
				break;
			}
			case LEX_CONDITION:
			{
				str = genConditionCode(tables, i, cyclecode);
				break;
			}
            case LEX_LEFTBRACE:
            {
                if (LEXEMA(i-1) == LEX_ISFALSE || LEXEMA(i-1) == LEX_ISTRUE) {
                    blockStack.push(BLOCK_IF);
                } else {
                    blockStack.push(BLOCK_LOOP);
                }
                break;
            }
			case LEX_BRACELET:
			{
                if (!blockStack.empty()) {
                    BlockType bt = blockStack.top();
                    blockStack.pop();
                    
                    if (bt == BLOCK_LOOP) {
                        if (!loopStack.empty()) {
                            LoopInfo li = loopStack.top();
                            loopStack.pop();
                            for(int k = li.updateStart; k < li.updateEnd; ++k) {
                                if (LEXEMA(k) == LEX_EQUAL) {
                                    str += genEqualCode(tables, log, k, LEX_RIGHTTHESIS);
                                }
                            }
                            str += "jmp L" + uitoS(li.startLabel) + "\n";
                            str += "L" + uitoS(li.endLabel) + ":\n";
                        }
                    } else if (bt == BLOCK_IF) {
                         if (LEXEMA(i + 1) == LEX_ISFALSE || LEXEMA(i + 1) == LEX_ISTRUE)
					        str = str + "jmp next" + uitoS(labelCounter);
                    }
                }
                break;
			}
			case LEX_DIEZ:
			{
				if (LEXEMA(i - 1) == LEX_BRACELET)
				{
					str += "next" + uitoS(labelCounter) + ":";
				}
				break;
			}
			case LEX_ISTRUE:
			{
				str = str + "right" + uitoS(labelCounter) + ":";
				break;
			}
			case LEX_ISFALSE:
			{
				str = str + "wrong" + uitoS(labelCounter) + ":";
				break;
			}
			case LEX_CYCLE:
			{
                int initStart = i + 2;
                int semi1 = -1, semi2 = -1, parenEnd = -1;
                for(int k = i+2; k < tables.lextable.size; ++k) {
                    if (LEXEMA(k) == LEX_SEPARATOR) {
                        if (semi1 == -1) semi1 = k;
                        else if (semi2 == -1) semi2 = k;
                    }
                    if (LEXEMA(k) == LEX_RIGHTTHESIS) {
                        parenEnd = k; break;
                    }
                }
                for(int k = initStart; k < semi1; ++k) {
                    if (LEXEMA(k) == LEX_EQUAL) {
                         str += genEqualCode(tables, log, k);
                    }
                }
                int lblStart = ++labelCounter;
                int lblEnd = ++labelCounter;
                str += "L" + uitoS(lblStart) + ":\n";
                int leftIdx = semi1 + 1;
                int opIdx = semi1 + 2;
                int rightIdx = semi1 + 3;
                str += genComparison(tables, leftIdx, opIdx, rightIdx, -1, lblEnd);
                LoopInfo li;
                li.startLabel = lblStart;
                li.endLabel = lblEnd;
                li.updateStart = semi2 + 1;
                li.updateEnd = parenEnd;
                loopStack.push(li);
				break;
			}
			case LEX_EQUAL:
			{
				str = genEqualCode(tables, log, i);
				while (LEXEMA(++i) != LEX_SEPARATOR);
				break;
			}
			case LEX_NEWLINE:
			{
				str += "push offset newline\ncall outrad\n";
				break;
			}
			case LEX_WRITE:
			{
				IT::Entry e = ITENTRY(i + 1);
				switch (e.iddatatype)
				{
				case IT::IDDATATYPE::INT:
					str = str + "push " + e.id + "\ncall outlich\n";
					break;
				case IT::IDDATATYPE::STR:
				case IT::IDDATATYPE::CHAR:
					if (e.idtype == IT::IDTYPE::L)  str = str + "push offset " + e.id + "\ncall outrad\n";
					else  str = str + "push " + e.id + "\ncall outrad\n";
					break;
				}
				break;
			}
			}
            
            if (LEXEMA(i) == LEX_CYCLE) {
                 int parenEnd = -1;
                 for(int k = i+2; k < tables.lextable.size; ++k) {
                    if (LEXEMA(k) == LEX_RIGHTTHESIS) {
                        parenEnd = k;
                        break;
                    }
                }
                i = parenEnd;
            }
            
			if (!str.empty())
				v.push_back(str);
			str.clear();
		}
		v.push_back(END);
		for (auto x : v)
			ofile << x << endl;
		ofile.close();
	}
};
