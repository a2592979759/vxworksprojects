/*******************************************************************************
* COPYRIGHT GKRC
********************************************************************************
* 文件名称: hl_com.c
*
* 功能说明: (源文件的描述)
*
* 修改历史: 
* 编号    日期          修改人              内容描述
* 001   20230602    liujisheng      创建基础版本
*******************************************************************************/
#include "hl_com.h"
#include "commonvx.h"
#include "main.h"


 //FILE *g_pFile = NULL;
 

 extern node_time_para my_time_para;


 
void AOM_DebugInfo(char *param,...) 
{
#if 0
    char aDebugInfo[C_STAT_INFO_LEN - 50] = {'\0'}; /*????20?????????????????????*/
    char aDebugInfo2[C_STAT_INFO_LEN] = {'\0'};
    u16 u16SuperSfn = 0;
    u16 u16Tsn = 0;
    u16 u16MicroTsn = 0;
	u16 u16Len = 0;
	s32 s32Len = 0;
	//FILE *pFile = NULL;

    return;//暂时注释
    va_list arg_list;
    va_start(arg_list, param);
    //(void)vsprintf((char*)aDebugInfo, (char*)param, arg_list);
	vsnprintf(aDebugInfo,(size_t)(sizeof(aDebugInfo)-1), (char *)param,arg_list);


	//sprintf(aDebugInfo,param)
	//args1 = va_arg(arg_list,int);
    va_end(arg_list);

//    (void)SP_GetSfnTsn(&u16SuperSfn,&u16Sfn, &u16Tsn,&u16MicroTsn);

    u16SuperSfn = my_time_para.superframe_number;
    u16Tsn = my_time_para.slot_number;
    u16MicroTsn = my_time_para.slot_number;

    sprintf(aDebugInfo2, "[SuperSfn:%d Tsn:%d Mtsn:%d]%s", u16SuperSfn,u16Tsn,u16MicroTsn, aDebugInfo);

	if (C_STAT_INFO_LEN-1 < strlen(aDebugInfo2))
	{
        u16Len = C_STAT_INFO_LEN-1;
	}
	else
	{
        u16Len = strlen(aDebugInfo2);
	}
    if (NULL == g_pFile)
    {
		g_pFile = fopen(g_au8path,"a+b");
		if (NULL == g_pFile)
		{
		    printf("fopen path err\n");
	        return;
		}
    }
	else
	{
		fseek(g_pFile,0,SEEK_END);/*移动到文件末尾*/

		s32Len = fwrite(aDebugInfo2,sizeof(u8),u16Len,g_pFile);
		if (s32Len <= 0)
		{
	        fclose(g_pFile);
			printf("fwrite file fail\n");
			return;
		}
	}
    #endif
    //fclose(g_pFile);

    return;
}

 u8 HL_GetValid(u8 u8Input, u8 u8BitLen)
 {
	 u8 au8Bitbyte[7] = {0x01,0x03,0x07,0x0F,0x1F,0x3F,0x7F};
	 u8 u8Outp;
 
	 if((u8BitLen > 7)||( 0 == u8BitLen))
	 {
		 return u8Input;
	 }
	 u8Outp = u8Input&au8Bitbyte[u8BitLen - 1];
	 return u8Outp;
 }
 /**
 * @brief 字节流转换为u8
 * @param  u8pdata	需要转换的字节流
 * @param  StartBit 字节流的起始位置的地址，
 * @param u8OutputV   转换为字节的地址
 * @param u8DatabitLen 所取数据的字节长度
 * 
 */
 void HL_BitFlowConvertU8Byte(u8 *u8pdata, u16 *StartBit,u8 *u8OutputV, u8 u8DatabitLen)
 {
	  u16 u16DataIndex = *StartBit / 8;
	  u8 u8CurBitPos = *StartBit % 8;
	  u8 u8Leavebit = 8 - u8CurBitPos;
	  u8 u8tempValue;
 
	 if((u8DatabitLen > 8)||(0 == u8DatabitLen))
	 {
		 return;
	 } 
	  if(u8DatabitLen > u8Leavebit)
	  {
		 u8tempValue = u8pdata[u16DataIndex]<<u8CurBitPos;
		 *u8OutputV = u8tempValue>>(8 - u8DatabitLen);
		 u8tempValue = u8pdata[u16DataIndex + 1]>>(8 -(u8DatabitLen -u8Leavebit));
		 *u8OutputV |= u8tempValue;
	  }
	  else
	  {
		 u8tempValue = (u8pdata[u16DataIndex]<<u8CurBitPos);
		 *u8OutputV = u8tempValue>>(8 - u8DatabitLen);				
	  }
	  *StartBit = *StartBit + u8DatabitLen;
 }
  /*获取u8型数据的高位，低位清零*/
 u8 HL_GetHighBitValid(u8 u8Input, u8 u8BitLen)
 {
	 u8 au8Bitbyte[7] = {0x80,0xc0,0xe0,0xf0,0xf8,0xfc,0xfe};
	 u8 u8Outp;
 
	 if(u8BitLen > 7)
	 {
		 return u8Input;
	 }
	 /*如果从起始位开始，返回初始化值0*/
	 if( 0 == u8BitLen)
	 {
		 return 0;
	 }
 
	 u8Outp = u8Input&au8Bitbyte[u8BitLen - 1];
	 return u8Outp;
 }
 
 /**
 * @brief u8字节转换为字节流
 * @param  u8pdata	转换后的数据域
 * @param  StartBit 字节流的起始位置的地址
 * @param u8InputV为需要转换的数字
 * @param u8DatabitLen 所取数据的字节长度
 * 
 */
 /*所指的数据域初始值设为0，u8InputV需要有效位从低位开始，无效的bit位都为0*/
  void HL_u8ByteConvertbitFlow(u8 *u8pdata, u16 *StartBit,u8 u8InputV, u8 u8DatabitLen)
 {
	 u16 u16DataIndex = *StartBit / 8;
	 u8 u8CurBitPos = *StartBit % 8;
	 u8 u8Leavebit = 8 - u8CurBitPos;
	 u8 u8tempValue;
	 u8 u8TempInitValue = 0;
	 
	 if((u8DatabitLen > 8)||(0 == u8DatabitLen))
	 {
		 return;
	 }
 
	 if(u8DatabitLen > u8Leavebit)
	 {
		 /*首先初始化输出地址的数据*/
		 u8TempInitValue = u8pdata[u16DataIndex];
		 u8pdata[u16DataIndex] =HL_GetHighBitValid(u8TempInitValue,(8-u8Leavebit));
		 /*再进行移位操作*/
		 u8tempValue = (u8InputV >> (u8DatabitLen - u8Leavebit)); 
		 u8pdata[u16DataIndex] |= u8tempValue;		 
		 u8pdata[u16DataIndex + 1] = u8InputV << (8 -u8DatabitLen + u8Leavebit );
	 }
	 else
	 {
		 /*首先初始化输出地址的数据*/
		 u8TempInitValue = u8pdata[u16DataIndex];
		 u8pdata[u16DataIndex] =HL_GetHighBitValid(u8TempInitValue,(8-u8Leavebit));
		 /*再进行移位操作*/
		 u8tempValue =	(u8InputV << (u8Leavebit -u8DatabitLen));
		 u8pdata[u16DataIndex] |= u8tempValue;
	 }	
		 *StartBit = *StartBit + u8DatabitLen;
  
 }
  
 /*大端编码，字节转换为bit流*/
 void HL_u32ByteConvertbitFlow(u8 *u8pdata, u16 *StartBit,u32 u32InputV, u8 u8DatabitLen)
 {
  //   u32 u32TempInputV = htonl(u32InputV);
	 u8 *pu8InputV = (u8 *)&u32InputV;			 
	 u8 u8TempValue;
	 u8 u8Count = (u8DatabitLen - 1) / 8;
	 u8 i;
 
	  
	 if((u8DatabitLen > 32) || (0 == u8DatabitLen))
	 {
		 return;
	 }
	 for(i = u8Count; ;i--)
	 {
		 if(u8Count == i)
		 {
			 if(0 == u8DatabitLen % 8)
			 {
				 HL_u8ByteConvertbitFlow(u8pdata,StartBit,*(pu8InputV + i),8);
			 }
			 else
			 {
				 u8TempValue = HL_GetValid(*(pu8InputV + i),(u8DatabitLen % 8));
				 HL_u8ByteConvertbitFlow(u8pdata,StartBit,u8TempValue,(u8DatabitLen % 8));			 
			 }
		 }
		 else
		 {
			 HL_u8ByteConvertbitFlow(u8pdata,StartBit,*(pu8InputV + i),8);
		 }
 
		 if(0 == i)
		 {
			 break;
		 }
	 }
 }
 
 
 /*大端解码,比特流解码为字节*/
  void HL_BitFlowConvertU32Byte(u8 *u8pdata, u16 *StartBit,u32 *u32OutputV, u8 u8DatabitLen)
 {
 
	 u32 *u32TempInputV;
	 u8 data[4];
 
	 u8 *pu8InputV = (u8 *)data;		  
 
	 u8 u8Count = (u8DatabitLen - 1) / 8;
	 u8 i;
 
	 if((u8DatabitLen > 32) || (0 == u8DatabitLen))
	 {
		 return;
	 }	   
	 memset(data, 0, 4);
	 
	 for(i = u8Count; ; i--)
	 {
	   if(u8Count == i)
	   {
		   if(0 == u8DatabitLen % 8)
		   {
				HL_BitFlowConvertU8Byte(u8pdata,StartBit,(pu8InputV + i),8);
		   }
		   else
		   {
				HL_BitFlowConvertU8Byte(u8pdata,StartBit,(pu8InputV + i),(u8DatabitLen % 8));
		   }
	   }
	   else
	   {
			HL_BitFlowConvertU8Byte(u8pdata,StartBit,(pu8InputV + i),8);
	   }
	   if(0 == i)
	   {
		 break;
	   }
	 }
	 u32TempInputV = ((u32 *)pu8InputV);
	 *u32OutputV = *u32TempInputV;
 
 }
/*******************************************************************************
* 函数名称: SP_Ntohs()
* 功    能:u16网络序转主机序
* 参数类型: void
* 参    数: 无
* 参数名称      类型                 输入/输出       描述
* 返 回 值:无
* 修改历史:
* data                                      name                        reason   
*******************************************************************************/
u16 SP_Ntohs(u16 u16Value)
{
    u16 u16Temp;
    u16Temp = u16Value & 0x00FF;
    u16Temp <<= 8;
    u16Temp = u16Temp | ((u16Value>>8) & 0x00FF);
    return u16Temp;
}
/*******************************************************************************
* 函数名称: SP_Ntohs()
* 功    能:u16主机序转网络序
* 参数类型: void
* 参    数: 无
* 参数名称      类型                 输入/输出       描述
* 返 回 值:无
* 修改历史:
* data                                      name                        reason   
*******************************************************************************/
u16 SP_Htons(u16 u16Value)
{
    u16 u16Temp;
    u16Temp = u16Value & 0x00FF;
    u16Temp <<= 8;
    u16Temp = u16Temp | ((u16Value>>8) & 0x00FF);
    return u16Temp;
}
/*******************************************************************************
* 函数名称: SP_Ntohl()
* 功    能:u32网络序转主机序
* 参数类型: void
* 参    数: 无
* 参数名称      类型                 输入/输出       描述
* 返 回 值:无
* 修改历史:
* data                                      name                        reason   
*******************************************************************************/
u32 SP_Ntohl(u32 u32Value)
{
    u32 u32Temp;
    u32Temp = (u32Value << 24) & 0xFF000000;
    u32Temp |= (u32Value << 8) & 0x00FF0000;
    u32Temp |= (u32Value >> 8) & 0x0000FF00;
    u32Temp |= (u32Value >> 24) & 0x000000FF;
    return u32Temp;
}
/*******************************************************************************
* 函数名称: SP_Htonl()
* 功    能:u32主机序转网络序
* 参数类型: void
* 参    数: 无
* 参数名称      类型                 输入/输出       描述
* 返 回 值:无
* 修改历史:
* data                                      name                        reason   
*******************************************************************************/
u32 SP_Htonl(u32 u32Value)
{
    u32 u32Temp;
    u32Temp = (u32Value << 24) & 0xFF000000;
    u32Temp |= (u32Value << 8) & 0x00FF0000;
    u32Temp |= (u32Value >> 8) & 0x0000FF00;
    u32Temp |= (u32Value >> 24) & 0x000000FF;
    return u32Temp;
}
#if 0
uint32_t PY_CRC_32_M(uint8_t *data, uint32_t len)
{
    uint32_t crc_poly = 0xEDB88320;  //Inversion bit sequence of 0x04C11DB7
	uint32_t crc = 0xFFFFFFFF; //initial value

	for(uint32_t i=0; i<len; i++)
	{
		crc ^=  data[i];
        for (int8_t j = 8; j > 0; --j)
        {
        	crc = (crc >> 1) ^ ((crc & 1)? crc_poly: 0);
        }
	}
	return ~crc;
}
#endif
SYS_STATUS SP_GetSfnTsn(u16 *pu16SuperSfn, u16 *pu16Tsn)
{
    s32 s32Ret = C_SYS_ERR;

	*pu16SuperSfn = my_time_para.superframe_number;	
    *pu16Tsn = my_time_para.slot_number;

    return C_SYS_OK;
}

