1.整理过的VX版本，未验证是否能正常组网。
2.可正常组网和迟入网，话音业务也具备。
3.开始修改路由和上位机的接口。
4.全部帧的接收添加CRC判断。

/*temp-add-2026-3-4*/
1、在mac文件夹的hm_time_control.c中添加g_uw_show_zzw_state观察组网状态，该变量在mac_time_control()中使用
2、在mac文件夹的hm_uplink.c中添加g_uw_freq_code_data,进行数据暂存,并修改ctrl_para.SR_flag = 2的情况下拷贝的跳频参数
3、在mac文件夹的hm_uplink.c中添加g_uw_work_mode,定频、跳频（1）、单载波的切换
4、留意在mac文件夹的mac_DT_state_control()其中包含数据传输的内容和时隙逻辑,其中有对以下参数的详细修改,目前锁定在RATE_250K和RATE_ruwang
// 控制参数
typedef struct {
    u8 frame_flag;            // 帧标志位
    u8 SR_flag;               
    u8 speed_level;           
    u8 cascade;               
    u8 node_of_delay;          
} ControlParams;
在入网之后网络维护阶段,RATE_250K既为默认参数,需要详细验证和修改

5、在mac文件夹的hm_downlink()中添加g_uw_frehop_num = 19,改成预留号的接收跳数参数
6、将接收端上报的跳号捕获，赋值后计算

先固定的参数进行修改和验证然后添加文件进行验证  下周开始进行iperf逻辑的修改

7.2026年3月20日 14:09:05修改迟入网发生错帧时机制。
8.2026年3月20日 14:09:11修改跳频组网机制，并验证
9.2026年3月20日 14:10:03修改上位机接口机制
10.2026-04-10 14:35:53 完成从节点意外退网、再入网（两簇融合简单版）的功能。完成从节点的主动退网功能调试。簇首意外掉网功能。簇首主动退网功能代码有了但是还没有调试成功。
