#ifndef HM_UPLINK_H
#define HM_UPLINK_H

void hm_uplink();
u32 Hello_control();
u32 Hello_Back_control();
u32 INTRA_SYNC_control();
u32 INTRAINFOR_SYNC_control();
u32 STATE_CONFIRM_control();
u32 STATE_CONFIRM_BACK_control();
u32 FIXED_DATA_FRAME_control();
u32 NET_control();
int BEACON_FRAME_control();
u32 DATA_FRAME();
int CHCTRL_FRAME_control();
int ceshi_DATA_FRAME_control();
int Delayed_Entry_Frame();
int DELAYED_JOIN_Frame();
u32 sf_back_control(u32 frame_maxlength);
u32 data_frame();
u32 tracking_frame(u32 frame_maxlength);
u32 tracking_back_frame(u32 frame_maxlength);

void hm_send_control_para();

void send_to_ap();
void SendToZzwBroadcastLocationInfo();
int SendToPhy();
void hm_voice_up();
extern void RRM_TxMain(u16 u16tsn);
extern void RRM_PeriodProc(u16 u16tsn);
extern void MAC_AssembleData(u16 u16Tsn);

#define XPAR_BRAM_0_BASEADDR_chang    0x44001000
#define    data_frame_buf  0x40001028
#define    cl_frame_buf    0x40001028
#define    frame_type_buf    0x400010B4
#define    frame_recv_buf    0x400010B8
#define    node_state_buf    0x400010BC
#define    ap_frame_buf    0x40003000
#define    control_frame   0

typedef struct
{
    u8 para_flag:4;         // shifou
    u32 data_length;
    u8 cmd_data;
    u16 crc;

} ps_to_pl;


typedef struct
{
    u8 cmd_type;         // shifou
    u16 data_length;
    u8 cmd_data;
    u16 crc;
    u16 reserved;

} cp_to_ap;



typedef struct
{
    u32 cmd_flag;         // shifou
    u32 cmd_length;
    cp_to_ap data;

} AP_frame;


typedef struct
{
    u8 node_id;         // shifou
    u8 slot;
} Source_of_ctrl_slot;

typedef struct
{



    u32 chip_header1;
    u32 chip_tem1;

    u32 chip_header2;
    u32 chip_tem2;

    u32 chip_header3;
    u32 chip_tem3;

    u32 chip_header4;
    u32 chip_tem4;



} one_wire_temp;

typedef struct
{
    u8 cmd_type;         // shifou
    u16 data_length;
//    u8 reserve;	//4

    u32 wire1_num;
    one_wire_temp wire_temp1[8];
    u32 wire2_num;
    one_wire_temp wire_temp2[8];
    u32 wire3_num;
    one_wire_temp wire_temp3[8];//780

    u16 crc;
    u8 reserve1;
    u8 reserve2;//788
} cpwire_to_ap;

typedef struct
{
    u32 cmd_flag;         // shifou
    u32 cmd_length;
    cpwire_to_ap data;

} AP_frame2;

typedef struct
{
    u8 cmd_type;         // shifou
    u16 data_length;


    u32 soft_data;		//闂佺粯鍑归崑濠囧箹閿熺但闂佸湱灏ㄩ幏锟�闂佸憡顨愰幏锟�

    u32 compony_ID;		//3闂佸湱鍘ч崐鐣岋拷鍨耿閹矂鏁撻敓锟�
    u32 product_ID;		//2闂佺粯鎼幏锟�闁荤姾娅ｅΛ顦�

    u16 crc;
    u8 reserve1;
    u8 reserve2;

} cpwireID_to_ap;

typedef struct
{
    u8 node_id;         // shifou 28

    u8  LON_NorS;
    u16  LON_F;
    u32 LON_D;
    u32 LON_S;

    u32  LAT_NorS;
    u32 LAT_D;
    u32 LAT_S;

    u32 HIGH;

} Node_place_information;

//??? 252
typedef struct
{
	//head 4
    u8 cmd_type;
    u16 data_length;
//    u8 reserve;
    //data 20
    u16 node_net_state;

    u16 node_1_net_connect;
    u16 node_2_net_connect;
    u16 node_3_net_connect;
    u16 node_4_net_connect;
    u16 node_5_net_connect;
    u16 node_6_net_connect;
    u16 node_7_net_connect;
    u16 node_8_net_connect;
    //data 224
    //Node_place_information node_1_place_info[8];
	u8 au8rvd[88];

    //crc 4
    u16 crc;

} Heart_Frame;
//????????? 71
typedef struct
{
    u8 cmd_type;
    u16 data_length;
    //data 66
	u8 au8Node1[10];
	u8 au8Node2[10];
	u8 au8Node3[10];
	u8 au8Node4[10];
	u8 au8Node5[10];
	u8 au8Node6[10];
    //crc 2
    u16 crc;

} Location_Info;
//??????? 45
typedef struct
{
    u8 cmd_type;
    u16 data_length;
	u32 au32FreqSpecInfo[10];

    //crc 2
    u16 crc;

} FreqSpec_Monitor_Info;


typedef struct
{
    u32 cmd_flag;         // shifou
    u32 cmd_length;
    cpwireID_to_ap data;

} AP_frame3;

typedef struct
{
    u8 cmd_type;         // shifou
    u16 data_length;
    u8 data[106];		//婵犵鍓濋〃褔骞忛敓绲梻浣芥硶閸ｏ箓骞忛敓浠嬫⒑鐠恒劌娅愰柟鍑ゆ嫹


    u16 crc;

} heartbeat_to_ap;

typedef struct
{
    u32 cmd_flag;         // shifou
    u32 cmd_length;
    heartbeat_to_ap data;

} AP_frame4;



#endif
