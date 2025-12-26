#include "Header.h"
#include <iostream>
#include <cstdarg>

namespace FST
{
	RELATION::RELATION(char c = NULL, short ns = NULL)
	{
		this->symbol = c;
		this->nnode = ns;
	};

	NODE::NODE()
	{
		this->n_relation = NULL;
		this->relations = NULL;
	};

	NODE::NODE(short n, RELATION rel, ...)
	{
		this->relations = new RELATION[n];
		this->n_relation = n;
        this->relations[0] = rel;
        
        va_list args;
        va_start(args, rel);
		for (short i = 1; i < n; i++)
			this->relations[i] = va_arg(args, RELATION);
        va_end(args);
	};

	FST::FST(short ns, NODE n, ...)
	{
		this->node = new NODE[ns];
		this->nstates = ns;
		this->rstates = new short[ns];
        this->node[0] = n;

        va_list args;
        va_start(args, n);
		for (short i = 1; i < ns; i++)
			this->node[i] = va_arg(args, NODE);
        va_end(args);
	}

	FST::FST(char* s, FST& fst)
	{
		this->node = new NODE[fst.nstates];
		NODE* temp = fst.node;
		this->string = s;
		this->nstates = fst.nstates;
		this->rstates = new short[this->nstates];
		for (short i = 0; i < this->nstates; i++)
			this->node[i] = *(temp + i);
	}

	bool execute(FST& fst)
	{
		int i, j;
		memset(fst.rstates, -1, fst.nstates * sizeof(short));
		for (fst.rstates[0] = 0, fst.position = 0; fst.position < (signed)(strlen(fst.string)); fst.position++)
		{
			for (i = 0; i < fst.nstates; i++)
			{
				if (fst.rstates[i] == fst.position)
				{
					for (j = 0; j < fst.node[i].n_relation; j++)
					{
						if (fst.node[i].relations[j].symbol == fst.string[fst.position])
						{
							fst.rstates[fst.node[i].relations[j].nnode] = fst.position + 1;
						}
					};
				};
			};
		};
		return (fst.rstates[fst.nstates - 1] == (strlen(fst.string)));
	};
}