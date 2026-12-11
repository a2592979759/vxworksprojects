#include <stdlib.h>
#include <stdio.h>
#include "inventor.h"

Invrec *create_subassy_record(int n_parts)
{
	Invrec *new_rec;
	new_rec = (Invrec *)malloc(sizeof(Invrec));
	if(NULL != new_rec)
	{
		new_rec->info.subassy = (Subassyinfo *)malloc(sizeof(Subassyinfo));
		if(NULL != new_rec->info.subassy)
		{
			new_rec->info.subassy->part = (struct SUBASSYPART*)malloc(n_parts * sizeof(struct SUBASSYPART));
			if(NULL != new_rec->info.subassy->part)
			{
				new_rec->info.subassy->n_parts = n_parts;
				new_rec->type = SUBASSY;
				return new_rec;
			}
			free(new_rec->info.subassy);
		}
		free(new_rec);
	}
	return NULL;
}
