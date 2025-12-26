#include "Header.h"
#include <stack>
#include <cstring>
#include <iostream>

using namespace std;
namespace Polish
{
    int getPriority(LT::Entry& e)
    {
        switch (e.lexema)
        {
        case LEX_LEFTHESIS: case LEX_RIGHTTHESIS: return 0;
        case LEX_PLUS: case LEX_MINUS: return 1;
        case LEX_STAR: case LEX_DIRSLASH: case LEX_PERSENT: return 2;
        case LEX_LEFT: case LEX_RIGHT: return 3;
        default: return -1;
        }
    }

    // Helper to find end of expression
    int findExprEnd(LT::LexTable& lextable, int startPos) {
        int balance = 0;
        for (int i = startPos; i < lextable.size; i++) {
            if (lextable.table[i].lexema == LEX_SEPARATOR) {
                return i;
            }
            if (lextable.table[i].lexema == LEX_LEFTHESIS) {
                balance++;
            }
            else if (lextable.table[i].lexema == LEX_RIGHTTHESIS) {
                if (balance == 0) return i; // Found closing parenthesis of 'for' loop or similar
                balance--;
            }
        }
        return lextable.size;
    }

    int __cdecl fillVector(int posExprBegin, LT::LexTable& lextable, ltvec& v)
    {
        v.clear();
        int endPos = findExprEnd(lextable, posExprBegin);
        for (int i = posExprBegin; i < endPos; i++)
        {
            v.push_back(LT::Entry(lextable.table[i]));
        }
        return v.size();
    }

    void addToTable(LT::LexTable& new_table, IT::IdTable& idtable, ltvec& v)
    {
        for (unsigned i = 0; i < v.size(); i++)
        {
            LT::Add(new_table, v[i]);
            if (v[i].lexema == LEX_ID || v[i].lexema == LEX_LITERAL)
            {
                int firstind = Lexer::getIndexInLT(new_table, v[i].idxTI);
                idtable.table[v[i].idxTI].idxfirstLE = firstind;
            }
        }
    }

    intvec getExprPositions(Lexer::LEX& tbls)
    {
        intvec v;
        for (int i = 0; i < tbls.lextable.size; i++)
        {
            if (tbls.lextable.table[i].lexema == LEX_EQUAL)
            {
                v.push_back(i + 1);
            }
        }
        return v;
    }

    bool __cdecl setPolishNotation(IT::IdTable& idtable, Log::LOG& log, int lextable_pos, ltvec& v)
    {
        vector<LT::Entry> result;
        stack<LT::Entry> s;
        bool ignore = false;

        for (unsigned i = 0; i < v.size(); i++)
        {
            if (ignore)
            {
                result.push_back(v[i]);
                if (v[i].lexema == LEX_RIGHTTHESIS)
                    ignore = false;
                continue;
            }
            int priority = getPriority(v[i]);

            if (v[i].lexema == LEX_LEFTHESIS || v[i].lexema == LEX_RIGHTTHESIS || v[i].lexema == LEX_PLUS || v[i].lexema == LEX_MINUS || v[i].lexema == LEX_STAR || v[i].lexema == LEX_DIRSLASH || v[i].lexema == LEX_PERSENT || v[i].lexema == LEX_LEFT || v[i].lexema == LEX_RIGHT)
            {
                if (s.empty() || v[i].lexema == LEX_LEFTHESIS)
                {
                    s.push(v[i]);
                    continue;
                }

                if (v[i].lexema == LEX_RIGHTTHESIS)
                {
                    while (!s.empty() && s.top().lexema != LEX_LEFTHESIS)
                    {
                        result.push_back(s.top());
                        s.pop();
                    }
                    if (!s.empty() && s.top().lexema == LEX_LEFTHESIS)
                        s.pop();
                    continue;
                }
                while (!s.empty() && getPriority(s.top()) >= priority)
                {
                    result.push_back(s.top());
                    s.pop();
                }
                s.push(v[i]);
            }

            if (v[i].lexema == LEX_LITERAL || v[i].lexema == LEX_ID)
            {
                if (idtable.table[v[i].idxTI].idtype == IT::IDTYPE::F || idtable.table[v[i].idxTI].idtype == IT::IDTYPE::S)
                    ignore = true;
                result.push_back(v[i]);
            }
            if (v[i].lexema != LEX_LEFTHESIS & v[i].lexema != LEX_RIGHTTHESIS & v[i].lexema != LEX_PLUS & v[i].lexema != LEX_MINUS & v[i].lexema != LEX_STAR & v[i].lexema != LEX_DIRSLASH & v[i].lexema != LEX_PERSENT & v[i].lexema != LEX_ID & v[i].lexema != LEX_LITERAL & v[i].lexema != LEX_LEFT & v[i].lexema != LEX_RIGHT)
            {
                // Logic check: if we are here, it's an unhandled token in expression?
                // But we filtered in fillVector.
                // However, logic here is strict.
                // Assuming fillVector only captured valid tokens.
            }
        }

        while (!s.empty()) { result.push_back(s.top()); s.pop(); }
        v = result;
        return true;
    }
    
    bool PolishNotation(Lexer::LEX& tbls, Log::LOG& log)
    {
        unsigned curExprBegin = 0;
        ltvec v;
        LT::LexTable new_table = LT::Create(tbls.lextable.maxsize);
        intvec vpositions = getExprPositions(tbls);

        for (int i = 0; i < tbls.lextable.size; i++)
        {
            if (curExprBegin < vpositions.size() && i == vpositions[curExprBegin])
            {
                int lexcount = fillVector(vpositions[curExprBegin], tbls.lextable, v);
                if (lexcount > 1) // Only convert if length > 1 (e.g. not just '5')
                {
                    // Basic heuristic: if it contains operators or parens
                    bool needsPN = false;
                    for(auto& e : v) {
                        if (getPriority(e) >= 0) { needsPN = true; break; }
                        if (tbls.idtable.table[e.idxTI].idtype == IT::IDTYPE::F || tbls.idtable.table[e.idxTI].idtype == IT::IDTYPE::S) { needsPN = true; break; }
                    }
                    
                    if (needsPN) {
                        bool rc = setPolishNotation(tbls.idtable, log, vpositions[curExprBegin], v);
                        if (!rc) return false;
                        
                        // Debug print
                         for (int k = 0; k < v.size(); k++) cout << v[k].lexema; cout << endl;
                    }
                }

                addToTable(new_table, tbls.idtable, v);
                i += lexcount - 1; // Advance i by original length
                // Wait, logic flaw:
                // fillVector returns size of ORIGINAL expression.
                // i is current index in OLD table.
                // We add NEW v (RPN) to new_table.
                // We advance i to skip OLD expression.
                // Correct.
                
                curExprBegin++;
                continue;
            }
            
            // Handle non-expression tokens
             if (tbls.lextable.table[i].lexema == LEX_ID || tbls.lextable.table[i].lexema == LEX_LITERAL)
            {
                // Update references in ID table if we copy
                // This logic is tricky. If we reorder, we might mess up idxfirstLE?
                // But we are building a NEW table.
                 int firstind = Lexer::getIndexInLT(new_table, tbls.lextable.table[i].idxTI);
                if (firstind == -1)
                    firstind = new_table.size;
                tbls.idtable.table[tbls.lextable.table[i].idxTI].idxfirstLE = firstind;
            }
            LT::Add(new_table, tbls.lextable.table[i]);
        }

        tbls.lextable = new_table;
        return true;
    }
}