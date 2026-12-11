#ifndef _INTERLV_PARA_H_
#define _INTERLV_PARA_H_
/*信道交织表路径*/
#define CHANNEL_SPEED_1_64K_PATH 				"/mmc0:1/Interwine/interleaver_64k_1.coe"
#define CHANNEL_SPEED_2_128K_PATH 				"/mmc0:1/Interwine/interleaver_128k_2.coe"
#define CHANNEL_SPEED_3_256K_PATH 				"/mmc0:1/Interwine/interleaver_256k_3.coe"
#define CHANNEL_SPEED_4_512K_PATH 				"/mmc0:1/Interwine/interleaver_512k_4.coe"
#define CHANNEL_SPEED_5_1024K_PATH 				"/mmc0:1/Interwine/interleaver_1024k_5.coe"
#define CHANNEL_SPEED_6_2048K_PATH 				"/mmc0:1/Interwine/interleaver_2048k_6.coe"
#define CHANNEL_SPEED_7_4096K_PATH 				"/mmc0:1/Interwine/interleaver_4096k_7.coe"
#define CHANNEL_SPEED_8_ZHUOJIAN_PATH 			"/mmc0:1/Interwine/interleaver_zhuojian_8.coe"
#define CHANNEL_SPEED_9_ZHUOJIAN_PATH 			"/mmc0:1/Interwine/interleaver_zhuojian_9.coe"
#define CHANNEL_SPEED_10_5P3K_PATH  	   	    "/mmc0:1/Interwine/interleaver_5p3k_10.coe"
#define CHANNEL_SPEED_11_12K_PATH 				"/mmc0:1/Interwine/interleaver_12k_11.coe"
#define CHANNEL_SPEED_12_18K_PATH 				"/mmc0:1/Interwine/interleaver_18k_12.coe"
#define CHANNEL_SPEED_13_36K_PATH 				"/mmc0:1/Interwine/interleaver_36k_13.coe"
#define CHANNEL_SPEED_14_PATH					"/mmc0:1/Interwine/interleaver_speed_14.coe"
#define CHANNEL_SPEED_15_128KHOP_PATH    		"/mmc0:1/Interwine/interleaver_128k_hop_15.coe"
#define CHANNEL_SPEED_16_VOICE_PATH				"/mmc0:1/Interwine/interleaver_voice_16.coe"
#define CHANNEL_SPEED_17_128KFIX_PATH 	    	"/mmc0:1/Interwine/interleaver_128k_fix_17.coe"
#define CHANNEL_SPEED_18_256KFIX_PATH 	    	"/mmc0:1/Interwine/interleaver_256k_fix_18.coe"

/*信道解交织表路径*/
#define DECHANNEL_SPEED_1_64K_PATH 			    "/mmc0:1/Interwine/deinterleaver_64k_1.coe"
#define DECHANNEL_SPEED_2_128K_PATH 			"/mmc0:1/Interwine/deinterleaver_128k_2.coe"
#define DECHANNEL_SPEED_3_256K_PATH 			"/mmc0:1/Interwine/deinterleaver_256k_3.coe"
#define DECHANNEL_SPEED_4_512K_PATH 			"/mmc0:1/Interwine/deinterleaver_512k_4.coe"
#define DECHANNEL_SPEED_5_1024K_PATH 			"/mmc0:1/Interwine/deinterleaver_1024k_5.coe"
#define DECHANNEL_SPEED_6_2048K_PATH 			"/mmc0:1/Interwine/deinterleaver_2048k_6.coe"
#define DECHANNEL_SPEED_7_4096K_PATH 			"/mmc0:1/Interwine/deinterleaver_4096k_7.coe"
#define DECHANNEL_SPEED_8_ZHUOJIAN_PATH 		"/mmc0:1/Interwine/deinterleaver_zhuojian_8.coe"
#define DECHANNEL_SPEED_9_ZHUOJIAN_PATH 		"/mmc0:1/Interwine/deinterleaver_zhuojian_9.coe"
#define DECHANNEL_SPEED_10_5P3K_PATH  	        "/mmc0:1/Interwine/deinterleaver_5p3k_10.coe"
#define DECHANNEL_SPEED_11_12K_PATH 			"/mmc0:1/Interwine/deinterleaver_12k_11.coe"
#define DECHANNEL_SPEED_12_18K_PATH 			"/mmc0:1/Interwine/deinterleaver_18k_12.coe"
#define DECHANNEL_SPEED_13_36K_PATH 			"/mmc0:1/Interwine/deinterleaver_36k_13.coe"
#define DECHANNEL_SPEED_14_PATH 	    		"/mmc0:1/Interwine/deinterleaver_speed_14.coe"
#define DECHANNEL_SPEED_15_128KHOP_PATH      	"/mmc0:1/Interwine/deinterleaver_128k_hop_15.coe"
#define DECHANNEL_SPEED_16_VOICE_PATH 	    	"/mmc0:1/Interwine/deinterleaver_voice_16.coe"
#define DECHANNEL_SPEED_17_128KFIX_PATH 	    "/mmc0:1/Interwine/deinterleaver_128k_fix_17.coe"
#define DECHANNEL_SPEED_18_256KFIX_PATH 	    "/mmc0:1/Interwine/deinterleaver_256k_fix_18.coe"


/*Turbo码内交织表路径*/
#define TURBO_SPEED_1_64K_PATH 					"/mmc0:1/Interwine/Turbo_interleaver_64k_1.coe"
#define TURBO_SPEED_2_128K_PATH 				"/mmc0:1/Interwine/Turbo_interleaver_128k_2.coe"
#define TURBO_SPEED_3_256K_PATH 				"/mmc0:1/Interwine/Turbo_interleaver_256k_3.coe"
#define TURBO_SPEED_4_512K_PATH 				"/mmc0:1/Interwine/Turbo_interleaver_512k_4.coe"
#define TURBO_SPEED_5_1024K_PATH 				"/mmc0:1/Interwine/Turbo_interleaver_1024k_5.coe"
#define TURBO_SPEED_6_2048K_PATH 				"/mmc0:1/Interwine/Turbo_interleaver_2048k_6.coe"
#define TURBO_SPEED_7_4096K_PATH 				"/mmc0:1/Interwine/Turbo_interleaver_4096k_7.coe"
#define TURBO_SPEED_8_ZHUOJIAN_PATH 			"/mmc0:1/Interwine/Turbo_interleaver_zhuojian_8.coe"
#define TURBO_SPEED_9_ZHUOJIAN_PATH 			"/mmc0:1/Interwine/Turbo_interleaver_zhuojian_9.coe"

/*Turbo码内解交织表路径*/
#define DETURBO_SPEED_1_64K_PATH 				"/mmc0:1/Interwine/Turbo_deinterleaver_64k_1.coe"
#define DETURBO_SPEED_2_128K_PATH 				"/mmc0:1/Interwine/Turbo_deinterleaver_128k_2.coe"
#define DETURBO_SPEED_3_256K_PATH 				"/mmc0:1/Interwine/Turbo_deinterleaver_256k_3.coe"
#define DETURBO_SPEED_4_512K_PATH 				"/mmc0:1/Interwine/Turbo_deinterleaver_512k_4.coe"
#define DETURBO_SPEED_5_1024K_PATH 				"/mmc0:1/Interwine/Turbo_deinterleaver_1024k_5.coe"
#define DETURBO_SPEED_6_2048K_PATH 				"/mmc0:1/Interwine/Turbo_deinterleaver_2048k_6.coe"
#define DETURBO_SPEED_7_4096K_PATH 				"/mmc0:1/Interwine/Turbo_deinterleaver_4096k_7.coe"
#define DETURBO_SPEED_8_ZHUOJIAN_PATH 			"/mmc0:1/Interwine/Turbo_deinterleaver_zhuojian_8.coe"
#define DETURBO_SPEED_9_ZHUOJIAN_PATH 			"/mmc0:1/Interwine/Turbo_deinterleaver_zhuojian_9.coe"

/*CTC码内交织表路径*/
#define CTC_SPEED_10_5P3K_PATH  	    	 	"/mmc0:1/Interwine/Turbo_CTC_interleaver_5p3k_10.coe"
#define CTC_SPEED_11_12K_PATH 					"/mmc0:1/Interwine/Turbo_CTC_interleaver_12k_11.coe"
#define CTC_SPEED_12_18K_PATH 					"/mmc0:1/Interwine/Turbo_CTC_interleaver_18k_12.coe"
#define CTC_SPEED_13_36K_PATH 					"/mmc0:1/Interwine/Turbo_CTC_interleaver_36k_13.coe"
#define CTC_SPEED_14_PATH 	    				"/mmc0:1/Interwine/Turbo_CTC_interleaver_speed_14.coe"
#define CTC_SPEED_15_128KHOP_PATH    			"/mmc0:1/Interwine/Turbo_CTC_interleaver_128k_hop_15.coe"
#define CTC_SPEED_16_VOICE_PATH 	    		"/mmc0:1/Interwine/Turbo_CTC_interleaver_voice_16.coe"
#define CTC_SPEED_17_128KFIX_PATH 	    		"/mmc0:1/Interwine/Turbo_CTC_interleaver_128k_fix_17.coe"
#define CTC_SPEED_18_256KFIX_PATH 	    		"/mmc0:1/Interwine/Turbo_CTC_interleaver_256k_fix_18.coe"


/*CTC码内解交织表路径*/
#define DECTC_SPEED_10_5P3K_PATH  	    		"/mmc0:1/Interwine/Turbo_CTC_deinterleaver_5p3k_10.coe"
#define DECTC_SPEED_11_12K_PATH 				"/mmc0:1/Interwine/Turbo_CTC_deinterleaver_12k_11.coe"
#define DECTC_SPEED_12_18K_PATH 				"/mmc0:1/Interwine/Turbo_CTC_deinterleaver_18k_12.coe"
#define DECTC_SPEED_13_36K_PATH 				"/mmc0:1/Interwine/Turbo_CTC_deinterleaver_36k_13.coe"
#define DECTC_SPEED_14_PATH 	    			"/mmc0:1/Interwine/Turbo_CTC_deinterleaver_speed_14.coe"
#define DECTC_SPEED_15_128KHOP_PATH    			"/mmc0:1/Interwine/Turbo_CTC_deinterleaver_128k_hop_15.coe"
#define DECTC_SPEED_16_VOICE_PATH 	    		"/mmc0:1/Interwine/Turbo_CTC_deinterleaver_voice_16.coe"
#define DECTC_SPEED_17_128KFIX_PATH 	    	"/mmc0:1/Interwine/Turbo_CTC_deinterleaver_128k_fix_17.coe"
#define DECTC_SPEED_18_256KFIX_PATH 	    	"/mmc0:1/Interwine/Turbo_CTC_deinterleaver_256k_fix_18.coe"

int DdrWriteInit();
int GetIniString(char *title, char *filename, void *buf, int len,int flagset);

#endif
