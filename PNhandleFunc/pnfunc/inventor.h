#ifndef _INVENTOR_H_
#define _INVENTOR_H_
/*包含零件配件专用信息的结构*/
typedef struct partinfo{
	int cost;
	int supplier;
}Partinfo;
/*存储装配件专用信息的结构*/
typedef struct subassyinfo{
	int n_parts;
	struct SUBASSYPART{
		char partno[10];
		short quan;
	}*part;
}Subassyinfo;
/*存货记录结构,是一个变体记录*/
typedef struct invrec{
	char partno[10];
	int quan;
	enum{PART,SUBASSY}type;
	union{
		Partinfo *part;
		Subassyinfo *subassy;
	}info;
}Invrec;
#endif
