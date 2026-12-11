#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>
#include <math.h>
#include <stdint.h>
#include "test.h"
#include "test2.h"
#include <pthread.h>
#include <signal.h>
#include <sys/wait.h>
#include <errno.h>
#include <unistd.h>
#include <regex.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <arpa/inet.h>
#include <net/if.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <mqueue.h>
#include <aio.h>
#include <pthread.h>
#include <sched.h>
#include <semaphore.h>
#include <limits.h>
#include <float.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>
#include <setjmp.h>
#include <sys/wait.h>
#include <sys/times.h>
#include <signal.h>
#include <sys/socket.h>
unsigned short bit_init_data[1024] = {0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1};
unsigned int  sync_bit_arr[384]   = {0xA0787878,0x269BF091,0xD485A8F1,0xBF3010AA,0xD53ED519,0x95570DE2,0x9CAE8DD8,0xEF89C95C,0xFF5867A6,0x5B59F8B4,0xB927101D,0x42E1BA96,0x7C844000,0xF85A6C79,0x215E54B5,0x17B554B7,0xDD395EEE,0xE096EC15,0x50888888,0xD66B0061,0x24755801,0x4FC0E05A,0x25CE25E9,0x65A7FD12,0x6C5E7D28,0x1F7939AC,0x0FA89756,0xABA90844,0x49D7E0ED,0xB2114A66,0x8C74B0F0,0x08AA9C89,0xD1AEA445,0xE745A447,0x2DC9AE1E,0x10661CE5,0x6CB4B4B4,0xEA573C5D,0x1849643D,0x73FCDC66,0x19F219D5,0x599BC12E,0x50624114,0x23450590,0x3394AB6A,0x97953478,0x75EBDCD1,0x8E2D765A,0xB0488CCC,0x3496A0B5,0xED929879,0xDB79987B,0x11F59222,0x2C5A20D9,0x9C444444,0x1AA7CCAD,0xE8B994CD,0x830C2C96,0xE902E925,0xA96B31DE,0xA092B1E4,0xD3B5F560,0xC3645B9A,0x6765C488,0x851B2C21,0x7EDD86AA,0x40B87C3C,0xC4665045,0x1D626889,0x2B89688B,0xE10562D2,0xDCAAD029,0x0AD2D2D2,0x8C315A3B,0x7E2F025B,0x159ABA00,0x7F947FB3,0x3FFDA748,0x36042772,0x452363F6,0x55F2CD0C,0xF1F3521E,0x138DBAB7,0xE84B103C,0xD62EEAAA,0x52F0C6D3,0x8BF4FE1F,0xBD1FFE1D,0x7793F444,0x4A3C46BF,0xEF81AC5F,0xF0F4129B,0x8663A997,0x3176CECF,0xD5C0CB51,0x38803A26,0x17DD6B8A,0x1785A833,0x324126A3,0xEF6064C4,0xA63B0AF7,0x490BCE14,0xFF871C06,0xFB47B424,0x373C3989,0x64FC55E8,0xAABA9F2E,0x25DA719E,0x565BD02E,0x0965B89B,0x1391F977,0x959CD94D,0x6D8C349A,0x9067EA0D,0xC4DBD4B3,0x0A50F482,0xE3192A17,0x91AAEF77,0xFFA13D50,0xD2F607EE,0x234454A1,0xBFB1054E,0x9D606D6D,0x446064AC,0x7C72F3F4,0x3FC3A07F,0x2D7DE4F0,0x3E770B26,0x4A535B77,0xBC739DDB,0xB71E2F50,0x58A16227,0xA1DDB5B7,0xDC0B2588,0x478834DA,0x7430A477,0x116B70D7,0xEDA1EAE4,0x2E60200D,0x8ACD2689,0xFA7884FD,0xD7203E5A,0xB4FC971C,0x91DF255D,0x82BB2396,0xBC37C4ED,0x5E45CE84,0x9D83A561,0xFC0F3B35,0x2D26E549,0xB111CE8C,0xD93DB7D7,0x2885D2FA,0x8F6319A6,0xBAD04C62,0xB98574B1,0x9C4984FE,0x3D11DB82,0x4ABF77CC,0xFFADAAB9,0xDE4F0270,0x704D9D2B,0xCA48B3E7,0xC5DDB4AA,0xE2F5F438,0x19DD84B1,0x24A7758A,0x72588AE2,0x8342523F,0xF5B88878,0x48CD7743,0x1EAE4EE9,0x02FF2126,0x2D9752E6,0x744FD8A3,0x03E55058,0x068E32B2,0x7D2821CF,0x8C1F70B2,0x34A53448,0x0BD8C622,0x848E1AF5,0x8A0A1623,0x8A1DC4A4,0xAC3F4DA0,0x8B87034D,0x8F430A58,0x411748F2,0xC125E12E,0x6D1E0200,0x58ACD397,0xAFB877B0,0x328DFBE5,0x3E310970,0x90B582A8,0x4BB08DE0,0x463DCAA5,0xE5150C27,0x165C7C8F,0x3B2495F4,0x4C5F6A1A,0xFD4DD3C7,0x0DA70B98,0xB0F370A3,0xFED04168,0xE2073EA5,0xAC6F6CE1,0xF7AFA6AC,0x0405A847,0x890FCA8C,0x15088888,0x1D66B006,0xA2475580,0x94FC0E05,0x225CE25E,0x865A7FD1,0xC6C5E7D2,0x61F7939A,0x40FA8975,0xDABA9084,0x649D7E0E,0xAB2114A6,0x9CE6DC57,0x8F7EAA27,0x6E3A2AD1,0x7D6CC2AC,0xAB88A3F7,0x15319705,0xF0FFF30B,0x7EC597E6,0xB5C52736,0x7155172D,0x00000FE0};
unsigned int  sync_bit_arr2[432]   = {0};
unsigned int  sync_bit_arr3[384]   = {0xA0787878,0x269BF091,0xD485A8F1,0xBF3010AA,0xD53ED519,0x95570DE2,0x9CAE8DD8,0xEF89C95C,0xFF5867A6,0x5B59F8B4,0xB927101D,0x42E1BA96,0x7C844000,0xF85A6C79,0x215E54B5,0x17B554B7,0xDD395EEE,0xE096EC15,0x50888888,0xD66B0061,0x24755801,0x4FC0E05A,0x25CE25E9,0x65A7FD12,0x6C5E7D28,0x1F7939AC,0x0FA89756,0xABA90844,0x49D7E0ED,0xB2114A66,0x8C74B0F0,0x08AA9C89,0xD1AEA445,0xE745A447,0x2DC9AE1E,0x10661CE5,0x6CB4B4B4,0xEA573C5D,0x1849643D,0x73FCDC66,0x19F219D5,0x599BC12E,0x50624114,0x23450590,0x3394AB6A,0x97953478,0x75EBDCD1,0x8E2D765A,0xB0488CCC,0x3496A0B5,0xED929879,0xDB79987B,0x11F59222,0x2C5A20D9,0x9C444444,0x1AA7CCAD,0xE8B994CD,0x830C2C96,0xE902E925,0xA96B31DE,0xA092B1E4,0xD3B5F560,0xC3645B9A,0x6765C488,0x851B2C21,0x7EDD86AA,0x40B87C3C,0xC4665045,0x1D626889,0x2B89688B,0xE10562D2,0xDCAAD029,0x0AD2D2D2,0x8C315A3B,0x7E2F025B,0x159ABA00,0x7F947FB3,0x3FFDA748,0x36042772,0x452363F6,0x55F2CD0C,0xF1F3521E,0x138DBAB7,0xE84B103C,0xD62EEAAA,0x52F0C6D3,0x8BF4FE1F,0xBD1FFE1D,0x7793F444,0x4A3C46BF,0xEF81AC5F,0xF0F4129B,0x8663A997,0x3176CECF,0xD5C0CB51,0x38803A26,0x17DD6B8A,0x1785A833,0x324126A3,0xEF6064C4,0xA63B0AF7,0x490BCE14,0xFF871C06,0xFB47B424,0x373C3989,0x64FC55E8,0xAABA9F2E,0x25DA719E,0x565BD02E,0x0965B89B,0x1391F977,0x959CD94D,0x6D8C349A,0x9067EA0D,0xC4DBD4B3,0x0A50F482,0xE3192A17,0x91AAEF77,0xFFA13D50,0xD2F607EE,0x234454A1,0xBFB1054E,0x9D606D6D,0x446064AC,0x7C72F3F4,0x3FC3A07F,0x2D7DE4F0,0x3E770B26,0x4A535B77,0xBC739DDB,0xB71E2F50,0x58A16227,0xA1DDB5B7,0xDC0B2588,0x478834DA,0x7430A477,0x116B70D7,0xEDA1EAE4,0x2E60200D,0x8ACD2689,0xFA7884FD,0xD7203E5A,0xB4FC971C,0x91DF255D,0x82BB2396,0xBC37C4ED,0x5E45CE84,0x9D83A561,0xFC0F3B35,0x2D26E549,0xB111CE8C,0xD93DB7D7,0x2885D2FA,0x8F6319A6,0xBAD04C62,0xB98574B1,0x9C4984FE,0x3D11DB82,0x4ABF77CC,0xFFADAAB9,0xDE4F0270,0x704D9D2B,0xCA48B3E7,0xC5DDB4AA,0xE2F5F438,0x19DD84B1,0x24A7758A,0x72588AE2,0x8342523F,0xF5B88878,0x48CD7743,0x1EAE4EE9,0x02FF2126,0x2D9752E6,0x744FD8A3,0x03E55058,0x068E32B2,0x7D2821CF,0x8C1F70B2,0x34A53448,0x0BD8C622,0x848E1AF5,0x8A0A1623,0x8A1DC4A4,0xAC3F4DA0,0x8B87034D,0x8F430A58,0x411748F2,0xC125E12E,0x6D1E0200,0x58ACD397,0xAFB877B0,0x328DFBE5,0x3E310970,0x90B582A8,0x4BB08DE0,0x463DCAA5,0xE5150C27,0x165C7C8F,0x3B2495F4,0x4C5F6A1A,0xFD4DD3C7,0x0DA70B98,0xB0F370A3,0xFED04168,0xE2073EA5,0xAC6F6CE1,0xF7AFA6AC,0x0405A847,0x890FCA8C,0x15088888,0x1D66B006,0xA2475580,0x94FC0E05,0x225CE25E,0x865A7FD1,0xC6C5E7D2,0x61F7939A,0x40FA8975,0xDABA9084,0x649D7E0E,0xAB2114A6,0x9CE6DC57,0x8F7EAA27,0x6E3A2AD1,0x7D6CC2AC,0xAB88A3F7,0x15319705,0xF0FFF30B,0x7EC597E6,0xB5C52736,0x7155172D,0x00000FE0};
void syncOrPilotConnect(unsigned int *syncOrPilotArr,unsigned short *BitArr,unsigned int BitLen,unsigned int BitStartPos);
unsigned int bitNumberTest = 1024;
unsigned int BitStartPos   = 882;
void clearFunc()
{
	printf("clearArr\n");
	memset(sync_bit_arr,0,384*4);
	memset(sync_bit_arr2,0,432*4);
}
int main(void)
{
	printf("app start\n");

	while(1)
	{	
		printf("11\n");
		for(unsigned long long  i = 0;i < 10000000000;i++)
		{
			__asm__("nop");
		}
		printf("22\n");
//		syncOrPilotConnect(sync_bit_arr,bit_init_data,bitNumberTest,BitStartPos);
	}
	return 0;
}
void test()
{
	int i,k;
	
	
    /*封装后的PN与导频拼接*/
	syncOrPilotConnect(sync_bit_arr,sync_bit_speed_8,SYNCBITNUMBER_8,SYNCBITSTARTPOS_8);
	syncOrPilotConnect(sync_bit_arr,sync_bit_speed_9,SYNCBITNUMBER_9,SYNCBITSTARTPOS_9);
	syncOrPilotConnect(sync_bit_arr,sync_bit_speed_16,SYNCBITNUMBER_16,SYNCBITSTARTPOS_16);
	syncOrPilotConnect(sync_bit_arr,sync_bit_speed_14,SYNCBITNUMBER_14,SYNCBITSTARTPOS_14);
	for(k = 0; k < 384;)
	{
		printf("syncBitSeq:%x %x %x %x %x %x %x %x\n",sync_bit_arr[k],sync_bit_arr[k+1],sync_bit_arr[k+2],sync_bit_arr[k+3],sync_bit_arr[k+4],sync_bit_arr[k+5],sync_bit_arr[k+6],sync_bit_arr[k+7]);
		k += 8;
	}
	recvBitAndPeriodNum();
	totalPNSpeed14();					
//	memcpy(sync_bit_arr2,sync_bit_arr,384*4);
	syncOrPilotConnect(sync_bit_arr2,sync_bit_speed_8,SYNCBITNUMBER_8,SYNCBITSTARTPOS_8);
	syncOrPilotConnect(sync_bit_arr2,sync_bit_speed_9,SYNCBITNUMBER_9,SYNCBITSTARTPOS_9);
	syncOrPilotConnect(sync_bit_arr2,sync_bit_speed_16,SYNCBITNUMBER_16,SYNCBITSTARTPOS_16);
	syncOrPilotConnect(sync_bit_arr2,PN_bit_head,20*264,SYNCBITSTARTPOS_14);
	for(k = 0; k < 432;)
	{
		printf("syncBitSeqSpeed14:%x %x %x %x %x %x %x %x\n",sync_bit_arr2[k],sync_bit_arr2[k+1],sync_bit_arr2[k+2],sync_bit_arr2[k+3],sync_bit_arr2[k+4],sync_bit_arr2[k+5],sync_bit_arr2[k+6],sync_bit_arr2[k+7]);
		k += 8;
	}
}
void test2()
{
	int i,j,k;
	
    testFun_zj_sync_bit();
    sync_bit_arr3[232] = sync_bit_arr3[232] | zj_sync_bit_8_9_int[0];
    for(i = 0; i < 21; i++)
    {
    	sync_bit_arr3[233 + i] = zj_sync_bit_8_9_int[1 + i];
    }
    /*16档,2024-8-26 10:46:53*/
    for(i = 0;i < 5;i++)
    {
    	zj_sync_bit_16_send_int[i] = 0;
    }
	for(i = 0; i < 20; i++)
	{
		zj_sync_bit_16_send_int[0] += ((zj_sync_bit_16[i]&0x01) << (i + 12));								
	}
	for(i = 20; i < 160; i++)
	{
		j = ((i - 20)/32 + 1);
		zj_sync_bit_16_send_int[j] += ((zj_sync_bit_16[i]&0x01) << ((i - 20)%32));
	}
	sync_bit_arr3[253] = sync_bit_arr3[253] | zj_sync_bit_16_send_int[0];		//最后一个序号前面有20个0在253的前面采用此方法拼接数据
    for(i = 0; i < 4; i++)
    {
    	sync_bit_arr3[254 + i] = zj_sync_bit_16_send_int[1 + i];							//拼接完后的值
    }
    /*14档PN码 2024-9-11 14:34:13占用257.875，下一次从0.125，即占用第258个32bit的前4bit*/
    for(int i = 0;i < 12;i++)
    {
    	zj_sync_bit_14_send_int[i] = 0;							
    }
    for(int i = 0;i < 4;i++)
    {
    	zj_sync_bit_14_send_int[0] += ((zj_sync_bit_14[i]&0x01) << (i + 28));		//取出低4bit依次放到高4bit
    }
    for(int i = 4;i < 368;i++)
    {
  		j = ((i - 4)/32 + 1);
  		zj_sync_bit_14_send_int[j] += ((zj_sync_bit_14[i]&0x01) << ((i - 4)%32));	//将剩下的数据全部存到后续数组中
    }
    sync_bit_arr3[257] = sync_bit_arr3[257] | zj_sync_bit_14_send_int[0];		//拼接到第258个的高4bit
    for(int i = 0;i < 10;i++)
    {
    	sync_bit_arr3[258 + i] = zj_sync_bit_14_send_int[1 + i];						//后面的依次赋值即可，无需考虑后面的值(为0即可)
    }
	for(k = 0; k < 384;)
	{
		printf("syncBitSeq2:%x %x %x %x %x %x %x %x\n",sync_bit_arr3[k],sync_bit_arr3[k+1],sync_bit_arr3[k+2],sync_bit_arr3[k+3],sync_bit_arr3[k+4],sync_bit_arr3[k+5],sync_bit_arr3[k+6],sync_bit_arr3[k+7]);
		k += 8;
	}
}
#if 0
#define GETLENVAL(x,n)   ((x%n)?((x/32)+1):(x/32))
/* @author  	 :lqq
 * @time    	 :2024-9-24
 * @function	 :pn和pilot固定数据拼接
 * @arg			 :形参说明如下
 * syncOrPilotArr:最终拼接完成PN or Pilot数组
 * BitArr		 :PN or Pilot数组(0,1序列且Bit低下标 == 32bit的低位)
 * BitLen		 :BitArr的序列长度
 * BitStartPos	 :在pn序列中的bit起始位置(前档pn之和)
 * @version      :V1.2
 * @全拼接验证完成:2024-9-26 14:41:07
 * */
void syncOrPilotConnect(unsigned int *syncOrPilotArr,unsigned short *BitArr,unsigned int BitLen,unsigned int BitStartPos)
{
	unsigned int i = 0,j = 0;
	unsigned int bitSendTotalArr[384] = {0};										
	unsigned int syncOrPioltLen		  = 0;
	unsigned int occupyNum_32bit      = 0;
	unsigned int BitLenReal			  = 0;
	unsigned int occupyOverBitNum     = BitStartPos%32; 	
	occupyOverBitNum = 32 - occupyOverBitNum;	
	syncOrPioltLen	= GETLENVAL((BitLen+BitStartPos),32);
	BitLenReal 	 	= GETLENVAL(BitLen,32);
	occupyNum_32bit = GETLENVAL(BitStartPos,32);
	if(syncOrPioltLen > 512)																//限定拼接的最大范围
	{
		printf("arrary length out of range\n");
		return ;
	}
	if((occupyOverBitNum % 32) != 0)
	{
		if(occupyOverBitNum < BitLen)
		{
			for(i = 0;i < occupyOverBitNum;i++)
			{
				bitSendTotalArr[0] += ((BitArr[i] & 0x01) << (i+32-occupyOverBitNum));		//Bit低下标 == 32bit的低位
			}
			for(i = occupyOverBitNum;i < BitLen;i++)
			{
				j = ((i - occupyOverBitNum)/32 + 1);
				bitSendTotalArr[j] += ((BitArr[i] & 0x01) << ((i - occupyOverBitNum)%32));
			}
		}
		else
		{
			for(i = 0;i < BitLen;i++)
			{
				bitSendTotalArr[0] += ((BitArr[i] & 0x01) << (i+32-occupyOverBitNum));		
			}
		}
		syncOrPilotArr[occupyNum_32bit-1] = syncOrPilotArr[occupyNum_32bit-1] | bitSendTotalArr[0];
		for(i = 0;i < BitLenReal;i++)
		{
			syncOrPilotArr[occupyNum_32bit+i] = syncOrPilotArr[occupyNum_32bit+i] | bitSendTotalArr[i+1];
		}
	}
	else
	{
		for(i = 0;i < BitLen;i++)
		{
			j = (i/32);
			bitSendTotalArr[j] += (BitArr[i] & 0x01) << (i%32);
		}
		for(i = 0;i < BitLenReal;i++)
		{
			syncOrPilotArr[occupyNum_32bit+i] = bitSendTotalArr[i];
		}
	}	
}
#endif

unsigned int hopFactorSwitch = 0;
unsigned int Debug_FreqRatioSelect = 262144;
unsigned int hopFactorTotalArr[256] = {0};
unsigned int freqCode[160] = {1,41,81,121,161,201,241,281,321,361,401,441,481,521,561,601,641,681,721,761,801,841,881,921,961,1001,1041,1081,1121,1161,1201,1241,1281,1321,1361,1401,1441,1481,1521,1561,1601,1641,1681,1721,1761,1801,1841,1881,1921,1961,2001,2041,2081,2121,2161,2201,2241,2281,2321,2361,2401,2441,2481,2521,2561,2601,41,81,121,161,201,241,281,321,361,401,441,481,521,561,601,641,681,721,761,801,841,881,921,961,1001,1041,1081,1121,1161,1201,1241,1281,1321,1361,1401,1441,1481,1521,1561,1601,1641,1681,1721,1761,1801,1841,1881,1921,1961,2001,2041,2081,2121,2161,2201,2241,2281,2321,2361,2401,2441,2481,2521,2561,2601};
/*跳频图案纠正因子计算*/
unsigned int* hopFactorFunc(unsigned int *freqCode,unsigned int FreqRatioSelect,unsigned short hopFactorSwi)
{
	int i;
	static unsigned int hopFactorTempArr[256] = {0};
    if(1 == hopFactorSwi)
    {
    	for(i = 0;i < 105;i++)
		{ 	
    		if(freqCode[i] >= 1)
    		{
    			hopFactorTempArr[i]  =  (unsigned int)((512 / ((double)((double)(freqCode[i] - 1) / 40) + 108)) * (1  << 18)) ;	
    		}   		
		}
    	for(i = 105;i < 128;i++)
    	{
    		hopFactorTempArr[i]  = (unsigned int)( (512 / ((double)((double)(freqCode[0] - 1) / 40) + 108)) * (1  << 18));					
    	}
		for(i = 128;i < 233;i++)
		{
    		if(freqCode[i - 128] >= 1)
    		{
    			hopFactorTempArr[i]  = (unsigned int)((((double)((double)(freqCode[i - 128] - 1)/40) + 108 ) / 512) * (1  << 18));
    		}
		}
		for(i = 233;i < 256;i++)
		{
			hopFactorTempArr[i]  = (unsigned int)( (512 / ((double)((double)(freqCode[0] - 1) / 40) + 108)) * (1  << 18));				
		}
    }
    else if(2 == hopFactorSwi)
    {
    	for(i = 0;i < 105;i++)
		{ 	
    		if(freqCode[i] > 1)
    		{
    			hopFactorTempArr[i]  = (unsigned int)((((double)(freqCode[i] - 1))/40 + 108 ) * 512 * 2) ;
    		}
		}
		for(i = 105;i < 256;i++)
		{
			hopFactorTempArr[i]  = FreqRatioSelect;					
		}
    }
    else
    {
    	for(i = 0;i < 256;i++)
		{
    		hopFactorTempArr[i]  = FreqRatioSelect;					
		}
    }
	return hopFactorTempArr;
}
void testhopFactor()
{
	int i;
	printf("hopFactorTest\r\n");
	memcpy(hopFactorTotalArr,hopFactorFunc(freqCode,Debug_FreqRatioSelect,hopFactorSwitch),sizeof(hopFactorTotalArr));
	for(i = 0;i < sizeof(hopFactorTotalArr)/sizeof(int);)
	{
		printf("%d %d %d %d",hopFactorTotalArr[i+0],hopFactorTotalArr[i+1],hopFactorTotalArr[i+2],hopFactorTotalArr[i+3]);
		if(i % 4 == 0)
		{
			printf("\n");
		}
		i += 4; 
	}
}

int testArr1[8] = {10,9,2,5,3,7,101,18};										//4 
int testArr2[8] = {1,1,1,1,1,1,1,1};										   //1
/*动态规划算法实现最长递增子序列*/
int lengthOfList(int *listArr,int ArrLength)
{
	int i,j;
	int maxLength = 1;
	if(ArrLength == 0)
	{
		return 0;
	}
	int *dp = (int*)malloc(sizeof(ArrLength));
	if(NULL == dp)
	{
		perror("mem alloc failure\r\n");
	}
	for(i = 0;i < ArrLength;i++)
	{
		dp[i] = 1;
	}
	for(i = 1;i < ArrLength;i++)
	{
		for(j = 0;j < i;j++)
		{
			if(listArr[i] > listArr[j])
			{
				dp[i] = (dp[i] > dp[j] + 1)?dp[i]:dp[j] + 1;				//找dp数组中i与j的关系,在用动态规划思路遍历数组时,将i与j假设代入
			}
		}
		if(maxLength < dp[i])
		{
			maxLength = dp[i];
		}
	}
	free(dp);
	return maxLength;
}
void testlengthOfList()
{
	printf("lengthOfList\n");
	printf("%d\n",lengthOfList(testArr1,8));
	printf("%d\n",lengthOfList(testArr2,8));
	return ;
}
int testfunc()
{
	static int count = 1;
	return ++count;
}

/*@auther:lqq
 *@function:编写一个函数,把一个给定的值存储到一个整数中指定的几个位
 *@整数从右向左进行编号,因此起始位的位置不会小于结束位的位置
 **/
int store_bit_field(int original_value,int  value_to_store,unsigned int starting_bit,unsigned int ending_bit)
{
	return (~(~((unsigned int)(~0) << (starting_bit - ending_bit + 1)) << ending_bit) & original_value) | ((~((unsigned int)(~0) << (starting_bit - ending_bit + 1)) & value_to_store) << ending_bit);
}
int original_val = 0x00;
int store_val  = 0x01;
unsigned int start_bit = 4;
unsigned int end_bit = 4;
void test0929()
{
	int answer;
	answer = testfunc() - testfunc()*testfunc();
	printf("%d\n",answer);
	printf("0x%x\n",store_bit_field(original_val,store_val,start_bit,end_bit));
}


char teststr[]  = "abcd efg higk lmn";
char *teststr1  = "abcd efg higk lmn"; 			//内部值不能改变
/*编写一个函数，从一个字符串中去除多余的空格*/
void deblank(char *string)
{
	while(*string != '\0')
	{
		if(*string == ' ')
		{
			for(int i = 0;i < strlen(string) - 1;i++)
			{
				*(string + i) = *(string + i + 1);
			}
			*(string + strlen(string) - 1) = '\0';
		}
		string++;
	}
	return ;
}
void deblank1(char string[])
{
	int i = 0,j = 0;
	int blank_flag = 0;
	for(i = 0;string[i] != '\0';i++)
	{
		if(string[i] != ' ')
		{
			string[j++] = string[i];
			blank_flag = 0;
		}
		else if(!blank_flag)
		{
			string[j++] = ' ';
			blank_flag = 1;
		}
	}
	string[j] = '\0';
	return ;
}
void test3()
{
	printf("%s\n",teststr);
	deblank(teststr);
	printf("%s\n",teststr);
}
/*编写一个函数从字符串中取出一个子字符串*/
char teststr2[]  = "abcd efg higk lmn";
char teststr3[]  = "qweqweqweqweqweqw";
int  subStart = 6;
int  subLen   = 7;
int subStr(char dst[],char src[],int start,int len)
{
	int i = 0,j = 0;
	if(start > strlen(src) || start < 0 || len < 0)
	{
		dst[0] = '\0';
		return 0;
	}
	else
	{
		for(i = start;(src[i] != '\0') && ((i - start) < len);i++)
		{
			dst[j++] = src[i];
		}
		dst[j] = '\0';
		return j;
	}
}
void test4()
{
	printf("%s\n",teststr2);
	printf("len:%d\n",subStr(teststr3,teststr2,subStart,subLen));
	printf("%s\n",teststr3);
}
/*编写一个函数颠倒一个unsigned int的32bit位序*/
unsigned int reverse_bits(unsigned int value)
{
	unsigned int retVal = 0;
	for(int i = 0;i < 32;i++)
	{
		retVal |= (((value >> i)&0x01) << (31-i));
	}
	return retVal;
}

void test5()
{
	printf("val:%u\n",reverse_bits(25));
}

/*编写一组函数，实现位数组,第一个参数是字符数组用于实际存储所有的位,实际应用中将对应的位存于到该字符数组中即可*/
void set_bit(char bit_array[],unsigned bit_number)
{
	if(bit_number > 31)return;
	bit_array[bit_number] = 1;
}
void clear_bit(char bit_array[],unsigned bit_number)
{
	if(bit_number > 31)return;
	bit_array[bit_number] = 0;
}
void assign_bit(char bit_array[],unsigned bit_number,int val)
{
	if(bit_number > 31)return;
	if(val)
	{
		bit_array[bit_number] = 1;
	}
	else
	{
		bit_array[bit_number] = 0;
	}
}
int test_bit(char bit_array[],unsigned bit_number)
{
	if(bit_number > 31)return 2;
	if(bit_array[bit_number])
		return 1;
	else
		return 0;
}

/*编写一个函数,他在一个字符串中进行搜索,查找在一个给定字符集合中出现的所有字符*/
char *find_char(char const *source,char const *chars)
{
	int i = 0,j = 0;
	char *ret_char = NULL;
	if(!source )
	for(i = 0;*(chars + i) != '\0';i++)
	{
		for(j = 0;*(source + j) != '\0';j++)
		{
			if(((chars + i) == NULL) || ((source + j) == NULL) || (*(chars + i) == NULL) || (*(source + j) == NULL))return NULL;
			if(*(chars + i) == *(source + j))
			{
				ret_char == (source + j);
				return ret_char;
			}
		}
	}
	return NULL;
}

char test_str[] = "abcdefghijklmn";
char test_substr[] = "mn";
/*编写一个函数,删除一个字符串的一部分*/
int del_substr(char *str,char const *substr)
{
	int i = 0,j = 0,k = 0;
	int ret_val;
	int substrFlag = 0;
	for(i = 0;*(str + i) != '\0';i++)
	{
		substrFlag = 0;
		if(*(str + i) == *substr)
		{
			for(j = 0;(*(substr + j) != '\0') && (*(str + i + j) != '\0');j++)
			{
				if(*(str + i + j) != *(substr + j))
				{
					substrFlag++;
					break;
				}
			}
			if(!substrFlag)break;
		}
	}
	if(!substrFlag && (j == strlen(substr)))
	{
		ret_val = 1;
		for(k = 0;k < (strlen(str) - j - i);k++)
		{
			*(str + i + k) = *(str + i + j + k);
		}
		*(str + i + k) = '\0';
	}
	else
	{
		ret_val = 0; 
	}
	return ret_val;
}
void test6()
{
	printf("str:%s\n",test_str);
	printf("num:%d\n",del_substr(test_str,test_substr));
	printf("str:%s\n",test_str);
	return ;
}

char testreverse_string[] = "abcdefghijklmno";
/*编写函数reverse_string,函数把参数字符串中的字符反向排列,注:不需要声明一个局部数组来临时储存参数字符串*/
void reverse_string(char *string)
{
	int i = 0;
	char temphead,temptail;
	for(i = 0;i < (strlen(string)/2+strlen(string)%2);i++)
	{
		temphead = *(string + i);
		temptail = *(string + strlen(string) - i - 1);
		*(string + i) = temptail;
		*(string + strlen(string) - i - 1) = temphead;
	}
	return;
}
void test7()
{
	printf("str:%s\n",testreverse_string);
	reverse_string(testreverse_string);
	printf("str:%s\n",testreverse_string);
	return ;
}

/*Eratosthenes筛选法是一种计算质数的有效方法,实现这个算法*/
/*C语言可变参数列表stdarg.h*/

/*编写一个max_list用于检查任意数目的整型参数并返回它们中的最大值,参数列表必须以一个负数结尾,用于提示列表的结束*/
int  max_list(int count,...)
{
	va_list args;
	int ret_max_val = INT32_MIN;
	va_start(args,count);			//初始化args指向第一个可变参数
	for(int i = 0;i < count;i++)
	{
		int num = va_arg(args,int);
		if(num < 0)break;
		if(num > ret_max_val)ret_max_val = num;
	}
	va_end(args);					//清理args
	return ret_max_val;
}

/*高级字符串查找1、strspn 2、strtok*/
void teststrspn()
{
	int len1,len2;
	char *ptr;
	char buffer[] = "25,142,330,Smith,J,239-4123";
	len1 = strspn(buffer,"0123456789");
	len2 = strspn(buffer,",0123456789");
	ptr = buffer + strspn(buffer,"\n\r\f\t\v");
	printf("len1:%d\nlen2:%d\nbuffer:0x%d\nptr:0x%x\n",len1,len2,buffer,ptr);
}

void teststrtok()
{
	char line[] = "25,142,3 30,Smi\fth,J,239-4123\r";
	static char whitespace[] = " \t\f\r\v\n";
	char *token;
	for(token = strtok(line,whitespace);token != NULL;token = strtok(NULL,whitespace))
	{
		printf("lineStr:%s\n",line);
		printf("next token is:%s\n",token);	
	}
}

/*使用strerror打印errno的错误信息*/
void teststrerror()
{
	printf("errno:%s\n",strerror(2));
}

/*记住Ascll表中的Ascll值a为97,0为48,A为65即可
 * (\r,\n,\v,\t,\f, ) isspace
 * isxdigit
 * islower
 * isupper
 * isalpha
 * isalnum
 * tolower
 * toupper
 * */

/*测试memcmp与按值比较的效果*/
void testmemcmp()
{
	int  arr1[100];
	int  arr2[100];
	for(int i = 0;i < 100;i++)
	{
		arr1[i] = i;
		arr2[i] = i;
	}
	if(memcmp(arr1,arr2,100*4) == 0)
	{
		printf("arr1 = arr2\n");
	} 
	else
	{
		printf("arr1 != arr2\n");
	}
	return;
}
/*函数的形参实际是传入其中的一个副本，不能修改标量的值。cplus中可以传入原值的一个引用(与指针只是应用上的差别)，而c中应该使用指针的形式来实现间址访问*/
int testarr[20] = {1,2,3,4,5,6,};
int test_temp1 = 3;
int test_temp2 = 4;
void testArrFunction(int temp1,int temp2)
{
	int temp = temp1;
	temp1 = temp2;
	temp2 = temp;
	return ;
}
void testarr1()
{
	printf("testarr[1]:%d testarr[2]:%d\n",testarr[1],testarr[2]);
	printf("test_temp1:%d test_temp2:%d\n",test_temp1,test_temp2);
	testArrFunction(testarr[1],testarr[2]);
	testArrFunction(test_temp1,test_temp2);
	printf("testarr[1]:%d testarr[2]:%d\n",testarr[1],testarr[2]);
	printf("test_temp1:%d test_temp2:%d\n",test_temp1,test_temp2);
}
/*cplus允许将部分或全部形参设置默认的参数值*/

void test_rand0()
{
	int pairs[10][2];
	int i,j,num1,num2;
//	srand((unsigned int)time(NULL));
	srand(0x07E70001);
	for(i = 0;i < 10;i++)
	{
		do{
			num1 = rand() % 20;
			num2 = rand() % 20;
		}while(num1 == num2);//检查num1与num2是否相等,相等则重新生成num2
		pairs[i][0] = num1;
		pairs[i][1] = num2;
	}
	for(int i= 0;i < 10; i++)
	{
		printf("pair:%d:(%d,%d)\n",i+1,pairs[i][0],pairs[i][1]);
	}
	return;
}
void swap(int *a,int *b)
{
	int temp = *a;
	*a = *b;
	*b = temp;
	return;
}
void test_rand()
{ 
	int numbers[20];
	int i,j;
	for(i = 0;i < 20;i++)
	{
		numbers[i] = i;
	}
	srand(0x07E70001);
	for(i = 0;i < 20;i++)
	{
		j = rand() % 20;
		swap(&numbers[i],&numbers[j]);
	}
	//将打乱的数组分成10对,i 与 10 + i为一组
	printf("pairs:\n");

	return;
}
void test_gethostname()
{
	char namestr[256];

	if(gethostname(namestr,256)==0)
	{
		printf("hosename:%s\n",namestr);
	}
	else
	{
		printf("gethostnameerror\n");
	}
}


unsigned int reverseEachByte(unsigned int num)
{
	unsigned int reversed = 0;
	unsigned char byte;
	unsigned char reversedByte = 0;
	
	int i,j;
	for(i = 0;i < 4;++i)
	{
		byte = (num >> (i * 8)) & 0xff;
		reversedByte = 0;
		for(j = 0;j < 8;++j)
		{
			reversedByte |= ((byte >> j) & 1) << (7 - j);
		}
		reversed |= (reversedByte << (i*8));
	}
	return reversed;

}
void reverseBytesInArray(unsigned int *array,unsigned int length)
{
	int i;
	for(i = 0;i < length;i++)
	{
		array[i] = reverseEachByte(array[i]);
	}
}

#define ugphy_printk(format,arg...)  \
	printf(format"\n",##arg)
#define ugphy_dbg(format,arg...)	     \
	ugphy_printk(format ,##arg)
#define ugphy_vdbg(ugeth, fmt, args...) do { } while (0)

typedef enum sepeed{
	SPEED_150 = 50,
	SPEED_100 = 100
}Sepeed;

typedef enum duplex{
	DUPLEX_HALF = 5,
	DUPLEX_FULL = 10
}Duplex;

#define CONFIG_SYS_FIXED_PHY_PORT(name,speed,duplex) \
                {name, speed, duplex},

#define CONFIG_SYS_FIXED_PHY_PORTS \
                 CONFIG_SYS_FIXED_PHY_PORT("UEC0",SPEED_100,DUPLEX_FULL) \
                 CONFIG_SYS_FIXED_PHY_PORT("UEC2",SPEED_100,DUPLEX_HALF)

struct fixed_phy_port{
	char name[16];					
	unsigned int speed;					
	unsigned int duplex;	
};

static const struct fixed_phy_port fixed_phy_port[] = {
	CONFIG_SYS_FIXED_PHY_PORTS
};

#define CONFIG_SYS_BITBANG_PHY_PORT(name) 	(#name),
#define CONFIG_SYS_BITBANG_PHY_PORTS CONFIG_SYS_BITBANG_PHY_PORT(UEC0)
static const char *bitbang_phy_port[] = {
		CONFIG_SYS_BITBANG_PHY_PORTS
};

#include <limits.h>
typedef unsigned int   u32;
typedef unsigned char  u8;					//255
typedef unsigned short u16;

/*Linux内核编程中、通过已知的结构体成员的地址来获取包含该成员的结构体首地址*/
#ifndef container_of
#define container_of(ptr,type,member) ({\
                const typeof(((type*)0)->member) *__mptr = (ptr);\
                	(type *)((char *)__mptr - offsetof(type,member));\
                }\
)
#endif

#ifndef offsetof
#define offsetof(type,member)({\
     ((unsigned int)&((type*)0)->member) \   	
}\
)
#endif

		
/*底层Linux具体实现的过程中,主要起到标记的作用,也便于后续进行find查阅*/
#define __init
#define __taskinit
		
void __init initFunction()
{
	
}
void __taskinit initTask1()
{
	
}

void ugphy_printk_t()
{
	char str[64];
	ugphy_printk("%d%d%d",123,456,789);
	ugphy_dbg("%d%d%d",789,456,123);
	
	printf("%s,%d,%d\n",fixed_phy_port[0].name,fixed_phy_port[0].speed,fixed_phy_port[0].duplex);
	printf("%s,%d,%d\n",fixed_phy_port[1].name,fixed_phy_port[1].speed,fixed_phy_port[1].duplex);
	printf("%s\n",bitbang_phy_port[0]);
	u16 vart1 = 0x0000001f;
	u16 vart2 = 0x0000001f;
	vart1 |= 0x0000001f;
	vart2 += 0x0000001f;
	printf("%hd %hd\n",vart1,vart2);
	for(int i = 0;i < 32;i++)
	{
		sprintf(&str[2*i],"%d",i);
	}
	puts(str);
	for(int i = 0;i < 64;i++)
	{
		putchar(str[i]);
		if(i == 63)
		{
			printf("\n");
		}
	}
	char *str2 = "sdfsdf";
	printf("%d\n",(sizeof(str)));
	printf("%d\n",(strlen(str)));
	printf("%d\n",(sizeof(str2)));
	printf("%d\n",(strlen(str2)));
}




void testunion()
{
	union {
		float a;
		int b;
		char c[4];
	}uniontest;
	uniontest.a = 1.23;
	printf("%0.2f\n",uniontest.a);
	printf("%d\n",uniontest.b);
	printf("%c %c %c %c\n",uniontest.c[0],uniontest.c[1],uniontest.c[2],uniontest.c[3]);
	return ;
}
#define CMD_OK		0	
#define CMD_ERROR   -1
static int matches(const char *cmd,const char *pattern)
{
	int len = strlen(cmd);
	if(len > strlen(pattern))
	{
		return -1;
	}
	memcpy(cmd,pattern,len);
	
	return 0;
}

static int cmd_load(char *arg)
{
	char *subcmd,*cont,*temp = strdup(arg);
	int ret = CMD_OK;
	int flag = 1;
	subcmd = strtok_r(temp," ",&cont);
	printf("subcmd:%s\n",subcmd);
	printf("cont:%s\n",cont);
	subcmd = strtok_r(NULL," ",&cont);
	printf("subcmd:%s\n",subcmd);
	printf("cont:%s\n",cont);
	subcmd = strtok_r(NULL," ",&cont);
	printf("subcmd:%s\n",subcmd);
	printf("cont:%s\n",cont);
	if(subcmd == NULL)
		goto out;
	if(flag)
	{
		printf("ok\n");
	}
	else
	{
out:
		printf("error\n");
		ret = CMD_ERROR;
	}

	free(temp);
	return ret;
}
#define STRBUFLEN 50

char *strtokS1 = "abc def,ghi,jkl, pqlmn";
int strtoktest(char *str)
{
	int ret = CMD_OK;
	printf("strtok Start\n");
	printf("%s\n",str);
	printf("%c %c %c\n",str[0],str[1],str[2]);		
//	str[0] = 'c';								//相当于操作char* 是const类型
//	str[1] = 'b';	
//	str[2] = 'a';
//	printf("%s\n",str);
//	printf("%c %c %c\n",str[0],str[1],str[2]);
	char *strbuf = malloc(strlen(str));
//	char *strbuf = strdup(str);					
//	strbuf = str;								//在此处strbuf指向str还是不行，本质还是指向const的指针类型
	memcpy(strbuf,str,strlen(str));				//要malloc内存之后将内容拷贝到strbuf开头的起始位置				
	printf("%s\n",strbuf);
	printf("%c %c %c\n",strbuf[0],strbuf[1],strbuf[2]);			
	strbuf[0] = 'c';
	strbuf[1] = 'b';
	strbuf[2] = 'a';
	printf("%s\n",strbuf);
	printf("%c %c %c\n",strbuf[0],strbuf[1],strbuf[2]);
	char *tok = strtok(strbuf," ");
	for(;tok != NULL;tok = strtok(NULL,","))
	{
		if(strcmp(tok,"pqlmn") == 0)
		{
			ret = CMD_ERROR;
		}
		printf("tok:%s\n",tok);
	}
	free(strbuf);
	return ret;	
}

int strspntest()
{
	int ret = CMD_OK;
	char *str =   "abcdefghijklmn,";										 	 //找到第一个不存在于匹配字符集的位置
	char *matchstr = "12354678970997632134567890765432abff,cdefghddikssfflmggjn";//总的匹配字符集
	ret = strspn(str,matchstr);
	return ret;
}
char *strpbrktest()
{
	char *ret;
	char *str = "zzzz,,zzzzzzzzzzzzzzzzzzzz,,,,,,,,,,,,zzzzzzz,,,,";									      //20 找到第一个符合匹配字符的内容								
	char *matchstr = "12354678970997632134567890765432abff,cdefghddikssfflmggjn";//总的匹配字符集
	ret = strpbrk(str,matchstr);
	return ret;
}
void testcmdload()
{
	printf("OK:%d\n",cmd_load("abcd efgh ijkl"));
	printf("STRTOK:%d\n",strtoktest(strtokS1));
	printf("STRSPN:%d\n",strspntest());
	printf("STRPBRK:%s\n",strpbrktest());
}

/*2024-12-25 tasklet*/
struct tasklet_struct
{
	struct tasklet_struct *next;
	unsigned long state;
	atomic_t count;
	void (*func)(unsigned long);
	unsigned long data;
};

#define DECLARE_TASKLET(name, func, data) \
struct tasklet_struct name = { NULL, 0, ATOMIC_INIT(0), func, data }

#define DECLARE_TASKLET_DISABLED(name, func, data) \
struct tasklet_struct name = { NULL, 0, ATOMIC_INIT(1), func, data }

void union_1226()
{
	union{
		unsigned int lock;
		unsigned int word;
	}old, new;

	
	old.lock = 32;
	new.word = 64;
	printf("oldlock%u\n",old.word);
	printf("newword%u\n",new.lock);
}
/* descriptors */

// ------------------------------------------------------------ dma_descr_group
typedef struct dma_descr_group {
  struct dma_descr_group       *next;
  unsigned                      eol        : 1;
  unsigned                      tol        : 1;
  unsigned                      bol        : 1;
  unsigned                                 : 1;
  unsigned                      intr       : 1;
  unsigned                                 : 2;
  unsigned                      en         : 1;
  unsigned                                 : 7;
  unsigned                      dis        : 1;
  unsigned                      md         : 16;
  struct dma_descr_group       *up;
  union {
    struct dma_descr_context   *context;
    struct dma_descr_group     *group;
  }                             down;
} dma_descr_group;

// ---------------------------------------------------------- dma_descr_context
typedef struct dma_descr_context {
  struct dma_descr_context     *next;
  unsigned                      eol        : 1;
  unsigned                                 : 3;
  unsigned                      intr       : 1;
  unsigned                                 : 1;
  unsigned                      store_mode : 1;
  unsigned                      en         : 1;
  unsigned                                 : 7;
  unsigned                      dis        : 1;
  unsigned                      md0        : 16;
  unsigned                      md1;
  unsigned                      md2;
  unsigned                      md3;
  unsigned                      md4;
  struct dma_descr_data        *saved_data;
  char                         *saved_data_buf;
} dma_descr_context;

// ------------------------------------------------------------- dma_descr_data
typedef struct dma_descr_data {
  struct dma_descr_data        *next;
  char                         *buf;
  unsigned                      eol        : 1;
  unsigned                                 : 2;
  unsigned                      out_eop    : 1;
  unsigned                      intr       : 1;
  unsigned                      wait       : 1;
  unsigned                                 : 2;
  unsigned                                 : 3;
  unsigned                      in_eop     : 1;
  unsigned                                 : 4;
  unsigned                      md         : 16;
  char                         *after;
} dma_descr_data;

/*
 * from upper:
 * 3 bits: reserved for other usage
 * 12 bits: size
 * 49 bits: time
 */
#define BLK_STAT_RES_BITS	3
#define BLK_STAT_SIZE_BITS	12
#define BLK_STAT_RES_SHIFT	(64 - BLK_STAT_RES_BITS)
#define BLK_STAT_SIZE_SHIFT	(BLK_STAT_RES_SHIFT - BLK_STAT_SIZE_BITS)
#define BLK_STAT_TIME_MASK	((1ULL << BLK_STAT_SIZE_SHIFT) - 1)
#define BLK_STAT_SIZE_MASK	\
	(((1ULL << BLK_STAT_SIZE_BITS) - 1) << BLK_STAT_SIZE_SHIFT)
#define BLK_STAT_RES_MASK	(~((1ULL << BLK_STAT_RES_SHIFT) - 1))

/*
 * #define XXX_MASK(M,N)		((1ULL << (M)) - 1)	<< (N)		//===> 0-(N-1)N位全1
 * (((1ULL << BLK_STAT_SIZE_BITS) - 1) << BLK_STAT_SIZE_SHIFT)	//	(0 + BLK_STAT_SIZE_SHIFT) - (N-1+BLK_STAT_SIZE_SHIFT)N位全1
 * #define XXX_RES_MASK(M,N)	(~((1ULL << (M)) - 1)) << (N)		//===>除0-(N-1)外(64-N)位全1
 * 
 */

static inline void mac_fix_string(char *stg, int len)
{
	int i;

	for (i = len - 1; i >= 0; i--)
		stg[i] = 0;							//空字符 NUL
}


#define LONGS(x) (((x) + sizeof(unsigned long) - 1)/sizeof(unsigned long))		//检测是否超过unsigned long的最大值
void test0102_01()
{
	dma_descr_group group;
//	char *string1 = "abcdefg" ;
	char string2[] = "abcdefg";
	const char string3[] = "abcdefg";
//	mac_fix_string(string1,7);
	mac_fix_string(string2,7);
	mac_fix_string(string3,7);
//	printf("string1:%s\n",string1);
	printf("string2:%s\n",string2);
	printf("string3:%s\n",string3);
	return ;
}

#define ENTROPY_SHIFT  3
static struct poolinfo {
	int poolbitshift, poolwords, poolbytes, poolbits, poolfracbits;
#define S(x) 5, (x), (x)*4, (x)*32, (x) << (ENTROPY_SHIFT+5)								
	int tap1, tap2, tap3, tap4, tap5;
} poolinfo_table[] = {
	/* was: x^128 + x^103 + x^76 + x^51 +x^25 + x + 1 */
	/* x^128 + x^104 + x^76 + x^51 +x^25 + x + 1 */
	[0] = { S(128),	104,	76,	51,	25,	1 },
	/* was: x^32 + x^26 + x^20 + x^14 + x^7 + x + 1 */
	/* x^32 + x^26 + x^19 + x^14 + x^7 + x + 1 */
	[1] = { S(32),	26,	19,	14,	7,	1 },
#if 1
	/* x^2048 + x^1638 + x^1231 + x^819 + x^411 + x + 1  -- 115 */
	[2] = { S(2048),	1638,	1231,	819,	411,	1 },

	/* x^1024 + x^817 + x^615 + x^412 + x^204 + x + 1 -- 290 */
	[3] = { S(1024),	817,	615,	412,	204,	1 },

	/* x^1024 + x^819 + x^616 + x^410 + x^207 + x^2 + 1 -- 115 */
	[4] = { S(1024),	819,	616,	410,	207,	2 },

	/* x^512 + x^411 + x^308 + x^208 + x^104 + x + 1 -- 225 */
	[5] = { S(512),	411,	308,	208,	104,	1 },

	/* x^512 + x^409 + x^307 + x^206 + x^102 + x^2 + 1 -- 95 */
	[6] = { S(512),	409,	307,	206,	102,	2 },
	/* x^512 + x^409 + x^309 + x^205 + x^103 + x^2 + 1 -- 95 */
	[7] = { S(512),	409,	309,	205,	103,	2 },

	/* x^256 + x^205 + x^155 + x^101 + x^52 + x + 1 -- 125 */
	[8] = { S(256),	205,	155,	101,	52,	1 },

	/* x^128 + x^103 + x^78 + x^51 + x^27 + x^2 + 1 -- 70 */
	[9] = { S(128),	103,	78,	51,	27,	2 },

	/* x^64 + x^52 + x^39 + x^26 + x^14 + x + 1 -- 15 */
	[10] = { S(64),	52,	39,	26,	14,	1 },
#endif
};
struct entropy_store;
struct entropy_store {
	/* read-only data: */
	const struct poolinfo *poolinfo;
//	__u32 *pool;
	const char *name;
	struct entropy_store *pull;
//	struct work_struct push_work;

	/* read-write data: */
	unsigned long last_pulled;
//	spinlock_t lock;
	unsigned short add_ptr;
	unsigned short input_rotate;
	int entropy_count;
	int entropy_total;
	unsigned int initialized:1;						//只看第0 bit的值，例如赋值为4，第0bit为0，则值为0
	unsigned int last_data_init:1;
//	__u8 last_data[EXTRACT_SIZE];
};
void test0102_02()
{
	struct entropy_store entropy_store;
	entropy_store.initialized = 4;
	printf("%+10u\n",entropy_store.initialized);
	return ;
}
#define REG_MASK32(REG,M,N)  	  (REG) & (__MASK32(M,N))
#define REG_RES_MASK32(REG,M,N)   (REG) & (__RES_MASK32(M,N))
#define __MASK32(M,N)		 	  ((1UL << (M)) - 1)	<< (N)
#define __RES_MASK32(M,N)	 	  (~((1UL << (M)) - 1)) << (N)

#define __REG_MN_BIT_0(M,N)		  ((~0U)<<(M-N+1)) << N)
#define __REG_MN_BIT_1(M,N)		  (~((~0U)<<(M-N+1)) << N)

#ifndef container_of
#define container_of(ptr,type,member) ({\
                const typeof(((type*)0)->member) *__mptr = (ptr);\
                	(type *)((char *)__mptr - offsetof(type,member));\
                }\
)
#endif

#ifndef container_of1
#define offsetof1(type,member)\
	do{\
		(int)((char*)&((type*)0)->member - (char*)0);\
	}while(0);
#define container_of1(ptr,type,member)  \
	do{\
	const typeof(((type*)0)->member)* __mptr = (ptr);\
	(type*)((char*)__mptr - offsetof1(type,member));\
	}while(0);
#endif

void swapArrHighAndLow(char *arr,int len)
{
	int i;
	char temp;
	temp = arr[0];
	arr[0] = arr[7];
	arr[7] = temp;
	return ;
}
char swap_a = 3;
char swap_b = 4;
//void swap_char(char a,char b)
//{
//	int i,j;
//	a ^= b;
//	b  = a ^ b;
//	a ^= b;
//	return ;
//	for(i = 0,j = 7;i < 4 && j > 4;i++,j--)
//	{
//		swap_char(arr[i],arr[j]);
//	}
//
//}
#include <types.h>

#define SWAPU64(DATA)  ((DATA&(0xFFULL << 0 * 8)) << 7 * 8) | ((DATA&(0xFFULL << 1 * 8)) << 5 * 8) | ((DATA&(0xFFULL << 2 * 8)) << 3 * 8) | ((DATA&(0xFFULL << 3 * 8)) << 1 * 8) | \
					   ((DATA&(0xFFULL << 7 * 8)) >> 7 * 8) | ((DATA&(0xFFULL << 6 * 8)) >> 5 * 8) | ((DATA&(0xFFULL << 5 * 8)) >> 3 * 8) | ((DATA&(0xFFULL << 4 * 8)) >> 1 * 8)

void test20250110()
{
	unsigned long long testdata = 0x7856341278563412;
	printf("%016llx\n",testdata);
	printf("%016llx\n",SWAPU64(testdata));
}
//测试函数形参，带值只起到显性的指示作用
int arrtest01101[11] = {0};
int arrtest01102[10] = {0};
void testarr0101(int arr[10])
{
	for(int i = 0;i < 3;i++)
	printf("%d\n",arr[i]);
	
	return;
}

void test0110()
{
	
	testarr0101(arrtest01101);
	testarr0101(arrtest01102);
}
#if 0
void test0304()
{
	void testdat1;
	unsigned char testdat2;
	(unsigned char)testdat1 = 256;
	testdat2 = 256;
	printf("dat1 dat2:%d %d\n",testdat1,testdat2);
}
#endif
#include <stdio.h>
#include <stdlib.h>


#define LFSR_SIZE 24
#define SEQUENCE_LENGTH 320
unsigned int poly1_feedback_mask = 0x000000F5;
unsigned int poly2_feedback_mask = 0x0000001B;

/*f1 = x^24 + x^7 + x^6 + x^5 + x^4 + x^2 + 1*/
/*f2 = x^24 + x^4 + x^3 + x + 1*/
int testmain_14()
{
    int i = 0;
    unsigned int lfsr1 = 22;
    unsigned int lfsr2 = 22;
    for(i = 0;i < SEQUENCE_LENGTH;i++)
    {
        //计算LFSR的反馈
        unsigned int feedback1 = ((lfsr1 & poly1_feedback_mask) ^ (lfsr1 & 1)) & 1;
        unsigned int feedback2 = ((lfsr2 & poly2_feedback_mask) ^ (lfsr2 & 1)) & 1;
        //更新LFSR
        lfsr1 = (lfsr1 << 1) | feedback1;
        lfsr2 = (lfsr2 << 1) | feedback2;
        printf("%d",(feedback1 ^ feedback2));
    }
    return 0;
}
void testmain__1(const unsigned int arg1,const unsigned int arg2)
{
	(void)arg1;
	(void)arg2;
	printf("testmain__1\n");
}
typedef unsigned int uint_32;
typedef struct sTimeDef{
	uint_32 Sec		:4;
	uint_32 Min 	:4;
	uint_32 Hour	:4;
	uint_32 day 	:4;
	uint_32 month   :4;
	uint_32 year 	:12;
}sTime_t;

typedef struct sDay{
	union u{
		struct{
			uint_32 Sec		:12;
			uint_32 Min 	:12;
			uint_32 Hour	:12;
		}sTime;
		uint32_t uxTime;
	}u;
}sDay_t;
void vTestStructAndIntToConvert()
{
	uint32_t uxTempVar = 255;
	sTime_t *xTime = (sTime_t *)&uxTempVar;
	
	sDay_t uxDay;
	uxDay.u.uxTime = uxTempVar;
	printf("%d\n",uxDay.u.sTime.Sec);
	printf("%d\n",xTime->day);
	printf("%d\n",xTime->Sec);
	printf("%d\n",((sTime_t *)(&uxTempVar))->Sec);
	return ;
}

#define MASK32__1 (((1 << (M - N + 1)) - 1) << N)
#define MASK32__2 (~((~0U << (M - N + 1))   << N))

#ifndef ofsetof
#define ofsetof(type,member)({\
	((unsigned int)&(((type*)(0))->member))\
	}\
)
#endif

#ifndef container_of
#define container_of(ptr,type,member) ({\
		const typeof(((type*)(0))->member) * mptr = (ptr);\
		(type*)((char*)mptr - offsetof(type,member))\
				}\
)
#endif

#define VAR_NAME(body,to,does)  body##to##does
#define portTESKRECV 
uint32_t VAR_NAME(uxTask,SendDataTo,Queue) = 20;

void vTestTaskToSendData()
{
	printf("%d\n",uxTaskSendDataToQueue);
}
typedef enum eExtiMode
{
  EXTI_Mode_Interrupt = 0x00,
  EXTI_Mode_Event = 0x04
}eExtiMode_t;

#define IS_EXTI_MODE(MODE) (((MODE) == EXTI_Mode_Interrupt) || ((MODE) == EXTI_Mode_Event))
void vTestExtiModeAssert()
{
	IS_EXTI_MODE(1);
	printf("vTestExtiModeAssert\n");
}
