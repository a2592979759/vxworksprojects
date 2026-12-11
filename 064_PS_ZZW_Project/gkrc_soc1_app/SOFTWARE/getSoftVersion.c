#include "getSoftVersion.h"

void vGet_ps_version(void)
{
	int  iIndex;
	char pcCompile_data[20];
	char pcCompile_time[20];
	char pcMonth[4];
	const char *pcMonths[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug","Sep", "Oct", "Nov", "Dec"};
	int iYear,iMonth,iDay,iHour,iMinute,iSecond;

	sprintf(pcCompile_data,"%s",__DATE__);
	sprintf(pcCompile_time,"%s",__TIME__);
	printf("%s,%s",pcCompile_data,pcCompile_time);
	
	sscanf(pcCompile_data,"%s %d %d",pcMonth,&iDay,&iYear);
	sscanf(pcCompile_time,"%d:%d:%d",&iHour,&iMinute,&iSecond);

  	for (iIndex = 0; iIndex < 12; iIndex++)
  	{
    	if (!strcmp(pcMonth, pcMonths[iIndex]))
    	{
			printf("app version convert finished\r\n");
    	}
  	}

}


void vGet_FPGA_version(const char *filePath)
{
  	FILE *fp = NULL;
	char *pcPosition = NULL;
	char *pcVersionPostion = NULL;
	int  iPositionOffset = 0;
	
	int iYear,iMonth,iDay,iHour,iMinute,iSecond;
	
	char pcFPGAVersion[512];
	
	memset(pcFPGAVersion,0,sizeof(pcFPGAVersion));
	
	pcPosition = (char *)malloc(128);

	fp = fopen(filePath, "rb");
	fread(pcPosition, 128, 1, fp);

	for(iPositionOffset = 0;iPositionOffset < 128; iPositionOffset++)
	{
		if((*(pcPosition + iPositionOffset) == 0x00) && (*(pcPosition + iPositionOffset + 1) == 0x63) && 
		(*(pcPosition + iPositionOffset + 2) == 0x00) && (*(pcPosition + iPositionOffset + 3) == 0x0B))
		{
			break;
		}
	}
	if(iPositionOffset == 128)
	{
		printf("FPGP bit File Error\r\n");
		return ;
	}

	pcVersionPostion = pcPosition + (iPositionOffset + 3);
	sscanf(pcVersionPostion,"%04d/%02d/%02d",&iYear,&iMonth,&iDay);

	pcVersionPostion = pcVersionPostion + 14;
	sscanf(pcVersionPostion,"%02d:%02d:%02d",&iHour,&iMinute,&iSecond);

	sprintf(pcFPGAVersion,"%s FPGAVersion: %d.%02d.%02d  %02d:%02d:%02d",filePath,iYear,iMonth,iDay,iHour,iMinute,iSecond);
	printf("%s",pcFPGAVersion);


  	pcPosition = NULL;
  	pcVersionPostion = NULL;
	
  	free(pcPosition);
  	fclose(fp);
}
