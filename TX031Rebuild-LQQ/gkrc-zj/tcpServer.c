#include "tcpserver.h"
#include "dma.h"
#include "gpio_emio.h"
#include "common.h"
/**
 * @ 创建socket套接字
 * @ 成功返回描述符，失败返回ERROR
 */
int create_socket(void)
{
    int sfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sfd == ERROR)
        printf("create tcp client socket error...\n");

    return sfd;
}

/**
 * @ 绑定端口号
 * @ sfd:描述符        sport:端口号
 * @ 成功返回OK，失败返回ERROR
 */
int bind_port(int sfd, unsigned short sport)
{
    struct sockaddr_in addr;
    int len = sizeof(struct sockaddr_in);

    /* 绑定套接字 */
    bzero((char *)&addr, len);
    addr.sin_len = (u_char)len;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(sport);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sfd, (struct sockaddr *)&addr, len) == ERROR) {
        printf("bind error...\n");
        close(sfd);
        return ERROR;
    }
    return OK;
}

/**
 * @ 监听客户端
 * @ sfd:描述符        cli_num:允许接入客户端个数
 */
void listen_client(int sfd, unsigned short cli_num)
{
    listen(sfd, cli_num);
}

/**
 * @ 接入客户端连接
 * @ sfd:服务器描述符
 * @ 成功返回客户端描述符
 */
int accept_client(int sfd)
{
    char ip[20];
    struct sockaddr_in caddr;
    int cfd, len = sizeof(struct sockaddr_in);

    cfd = accept(sfd, (struct sockaddr *)&caddr, &len);
    inet_ntop(AF_INET,&caddr.sin_addr.s_addr, ip, sizeof(ip));
    printf("ip[%s] port[%d] connect...\n", ip, ntohs(caddr.sin_port));

    return cfd;
}

/**
 * @ 接收数据
 * @ sfd:描述符        buf:数据      len:长度
 * @ 成功返回数据长度，失败返回ERROR
 */
int recv_data(struct tcp tcp, signed char *buf, unsigned int len)
{
//    int size = read(cfd, buf, len);
	int size = recv(tcp.cfd,buf,len,MSG_WAITALL);
    if(0 == size)
    {
    	close_tcp_client(tcp.cfd);
//    	close_tcp_server(tcp.sfd);
//    	printf("close client connect...\n");
    	printf("close client connect...\n");
    	printf("cfd:%d\n",tcp.cfd);
    	
        /* 3. 监听客户端 */
        listen_client(tcp.sfd, 5);
        /* 4. 接入客户端连接 */
        tcp.cfd = accept_client(tcp.sfd);
        if(tcp.cfd < 0)
        {
            /* 3. 监听客户端 */
            listen_client(tcp.sfd, 5);
            /* 4. 接入客户端连接 */
            tcp.cfd = accept_client(tcp.sfd);
            taskDelay(sysClkRateGet()/10);
            if(tcp.cfd < 0)
            {
                /* 3. 监听客户端 */
                listen_client(tcp.sfd, 5);
                /* 4. 接入客户端连接 */
                tcp.cfd = accept_client(tcp.sfd);
                taskDelay(sysClkRateGet()/10);
                if(tcp.cfd < 0)
                {
                    /* 3. 监听客户端 */
                    listen_client(tcp.sfd, 5);
                    /* 4. 接入客户端连接 */
                    tcp.cfd = accept_client(tcp.sfd);
                    taskDelay(sysClkRateGet()/10);
             
                    if(tcp.cfd < 0)
                    {
                        /* 3. 监听客户端 */
                        listen_client(tcp.sfd, 5);
                        /* 4. 接入客户端连接 */
                        tcp.cfd = accept_client(tcp.sfd);
                        taskDelay(sysClkRateGet()/10); 
                    }
                }      
            }
        }
//        if (new_tcp(&tcp, 0, PORT) == ERROR) 
//        {
//            printf("new tcp class error1...\n");
//            taskDelay(sysClkRateGet()/10);
//            if (new_tcp(&tcp, 0, PORT) == ERROR) 
//            {
//                printf("new tcp class error2...\n");
//                taskDelay(sysClkRateGet()/10);
//                if (new_tcp(&tcp, 0, PORT) == ERROR) 
//                {
//                    printf("new tcp class error3...\n");
//                    taskDelay(sysClkRateGet()/10);
//                    if (new_tcp(&tcp, 0, PORT) == ERROR) 
//                    {
//                        printf("new tcp class error4...\n");
//                        taskDelay(sysClkRateGet()/10);
//                        if (new_tcp(&tcp, 0, PORT) == ERROR) 
//                        {
//                            printf("new tcp class error5...\n");
//                        }
//                    }
//                }
//            }
//            else
//            {
//            	;
//            }
//        }
    }
//    else if(size < 0)
//    {
//    	printf("recv error\n");
//    }
    else
    	;
    return size;
}

struct tcp_info;
/**
 * @ 发送数据
 * @ sfd:描述符        buf:数据      len:长度
 * @ 成功返回OK，失败返回ERROR
 */
int send_data(int cfd, signed char *buf, unsigned int len)
{
    int size = write(cfd, buf, len);

    if (size != len) {
        printf("write error...\n");
        return ERROR;
    }
    return OK;
}

/**
 * @ 关闭tcp服务器
 * @ sfd:服务器描述符
 */
void close_tcp_server(int sfd)
{
    close(sfd);
}

/**
 * @ 关闭tcp客户端
 * @ cfd：客户端描述符
 */
void close_tcp_client(int cfd)
{
    close(cfd);
}


/**
 * @ 创建对象
 * @ p_tcp:类        num：编号      sport:端口号
 */
int new_tcp(struct tcp *p_tcp, int num, unsigned short sport)
{
    memset(p_tcp, 0, sizeof(struct tcp));

    p_tcp->num = num;
    p_tcp->sport = sport;

    /* 1. 创建套接字 */
    if ((p_tcp->sfd = create_socket()) == ERROR)
        return ERROR;

    /* 2. 绑定端口号 */
    if (bind_port(p_tcp->sfd, p_tcp->sport) == ERROR) {
        close_tcp_server(p_tcp->sfd);
        return ERROR;
    }

    /* 3. 监听客户端 */
    listen_client(p_tcp->sfd, 20);

    /* 4. 接入客户端连接 */
    p_tcp->cfd = accept_client(p_tcp->sfd);

    return OK;
}


/**
 * Funciton:接收tcp数据并转发
 */
unsigned int count = 0;
#if 0
int UserAppMain(void) {
    int i, len;
    unsigned char buf[100];
    struct tcp tcp;
	int ret;
    sysClkRateSet(1000);
    logMsg("\nSYS_CLK_RATE:%d\n", sysClkRateGet(), 2, 3, 4, 5, 6);
	logMsg("app running!\n\r", 1, 2, 3, 4, 5, 6);
	taskDelay(3); 
	if (access(PL_FPGA_FILE_PATH, F_OK) != 0)	  //pl 程序加载 配置文件不存在
	{
		logMsg("%s not exist.\n", PL_FPGA_FILE_PATH, 2, 3, 4, 5, 6);
        return -1;        
    } 
    testvx_update_bit2(PL_FPGA_FILE_PATH);
    taskDelay(sysClkRateGet());
    ret = checkZ7Status();
    if (ret != 0)
	{
		logMsg("checkZ7Status is failure!\n\r", 1, 2, 3, 4, 5, 6);
		return ERROR;
	}
	/* DMA中断初始化 */
	DmaIntInit();
	printf("IntInit End\n");
	taskDelay(4); 
	/* DMA通道初始化 */
	DmaInit();
	printf("DmaInit End\n");
	taskDelay(4); 
	/* GPIO初始化 */
	GpioEmioInit();
	printf("GpioEmioInit End\n");
    vuBitCfgLoad(F3_FPGA_FILE_PATH,3);
    taskDelay(sysClkRateGet()/10);
    BramCtrlWrite(8, 0xAFAFAFAF); 
    taskDelay(sysClkRateGet()/10);
    if (new_tcp(&tcp, 0, PORT) == ERROR) 
    {
        printf("new tcp class error...\n");
        return -1;
    }
    taskDelay(sysClkRateGet()/10);
    
    while(1) 
    {
        if ((len=recv_data(tcp, buf, 100)) > 0)
        {
        	count++;
            printf("recv data[%d]:", len);
            for (i=0; i<3; i++) 
            {
                printf("%x", buf[i]);
            }
            printf("\n");
            printf("count:%d\n",count);
            send_data(tcp.cfd, buf, len);
        }
       
    }

    return 0;
}
#endif
