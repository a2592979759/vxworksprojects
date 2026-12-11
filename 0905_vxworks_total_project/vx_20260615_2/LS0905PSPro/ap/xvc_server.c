#include "xvc_server.h"
#include "main.h"


static int verbose = 0;

volatile jtag_t* jtag_ptr1 = (volatile jtag_t*)(0x50000000);
volatile jtag_t* jtag_ptr2 = (volatile jtag_t*)(0x43C10000);

#define dsb(scope)    asm volatile("dsb " #scope : : : "memory")

void xvcServerInit()
{
//	pthread_t pthread;
	printf("xvc_init\r\n");
//	taskConcurrency((char *)"xvcServer1",&pthread,(void *)xvcServerTask1);
//	taskConcurrency((char *)"xvcServer2",&pthread,(void *)xvcServerTask2);
	taskSpawn("xvcServerTask1", 130, 0, 0x40000, (FUNCPTR)xvcServerTask1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
//	taskSpawn("xvcServerTask2", 120, 0, 0x40000, (FUNCPTR)xvcServerTask2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void xvcServerTask1()
{
	int listen_fd, client_fd;
	int fd;
	struct sockaddr_in server_addr, client_addr;
	socklen_t client_addr_len = sizeof(client_addr);
	char buf[BUF_SIZE];
	fd_set read_fds, tmp_fds;  // read_fds：监听集合；tmp_fds：临时集合（避免每次重建）
	int max_fd;                // 记录当前最大文件描述符（供 select 使用）

	// 1. 创建监听 socket（TCP）
	if ((listen_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) 
	{
//		perror("socket create failed");
		exit(EXIT_FAILURE);
	}

	// 2. 设置端口复用（避免 TIME_WAIT 导致端口占用）
	int reuse = 1;
	if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) == -1) 
	{
//		perror("setsockopt failed");
		close(listen_fd);
		exit(EXIT_FAILURE);
	}

	// 3. 绑定端口与IP
	memset(&server_addr, 0, sizeof(server_addr));
	server_addr.sin_family = AF_INET;                  // IPv4
	server_addr.sin_addr.s_addr = htonl(INADDR_ANY);   // 监听所有网卡IP
	server_addr.sin_port = htons(XVC_PORT1);                // 端口转换为网络字节序

	if (bind(listen_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) 
	{
//		perror("bind failed");
		close(listen_fd);
		exit(EXIT_FAILURE);
	}

	// 4. 开始监听（最大等待队列长度为5）
	if (listen(listen_fd, 5) == -1)
	{
//		perror("listen failed");
		close(listen_fd);
		exit(EXIT_FAILURE);
	}
//	printf("Server start, listen port: %d\n", XVC_PORT1);

	// 5. 初始化 select 监听集合
	FD_ZERO(&read_fds);                // 清空集合
	FD_SET(listen_fd, &read_fds);      // 将监听 socket 加入可读集合
	max_fd = listen_fd;                // 初始最大 fd 为监听 fd

	// 6. 循环等待事件（select 核心逻辑）
	while (1) 
	{
		tmp_fds = read_fds;  // 复制监听集合（select 会修改原集合，需用临时集合）

		// 调用 select，阻塞等待可读事件（无超时，永久阻塞）
		int ready_num = select(max_fd + 1, &tmp_fds, NULL, NULL, NULL);
		if (ready_num == -1) 
		{
//			perror("select failed");
			break;
		} 
		else if (ready_num == 0) 
		{
			continue;  // 超时（本示例无超时，此分支不会触发）
		}

		// 7. 遍历所有可能的 fd，判断是否就绪
		for (fd = 0; fd <= max_fd; fd++) 
		{
			// 跳过未在就绪集合中的 fd
			if (!FD_ISSET(fd, &tmp_fds)) 
			{
				continue;
			}

			// 8. 处理就绪事件：若为监听 fd，说明有新客户端连接
			if (fd == listen_fd) 
			{
				// 接受客户端连接
				client_fd = accept(listen_fd, (struct sockaddr*)&client_addr, &client_addr_len);
				if (client_fd == -1) 
				{
//					perror("accept failed");
					continue;
				}

				// 检查客户端数量是否超限
				if (client_fd > max_fd) 
				{
					max_fd = client_fd;  // 更新最大 fd
				}
				FD_SET(client_fd, &read_fds);  		// 将新客户端 fd 加入监听集合
//				printf("New client connected: %s:%d (fd=%d)\n",
//						inet_ntoa(client_addr.sin_addr),  // 客户端IP
//						ntohs(client_addr.sin_port),      // 客户端端口
//						client_fd);                      // 客户端 fd
			} 
			// 9. 若为客户端 fd，说明有数据可读或连接关闭
			else 
			{
				memset(buf, 0, BUF_SIZE);
				// 读取客户端数据
				if(handle_dataV1(fd,jtag_ptr1) == 1)
				{
//					perror("recv failed");
					close(fd);
					FD_CLR(fd, &read_fds);
					if (fd == max_fd) 
					{
						while (max_fd > 0 && !FD_ISSET(max_fd, &read_fds)) 
						{
							max_fd--;
						}
					}
				}
#if 0
				ssize_t recv_len = recv(fd, buf, BUF_SIZE - 1, 0);
				if (recv_len > 0) 
				{
					// 成功接收数据，打印并回显（简单处理）
					printf("Recv from fd=%d: %s\n", fd, buf);
					send(fd, buf, recv_len, 0);  // 回显数据给客户端
				} 
				// recv 返回 0：客户端正常关闭连接
				else if (recv_len == 0) 
				{
					printf("Client fd=%d disconnected\n", fd);
					close(fd);                      // 关闭客户端 fd
					FD_CLR(fd, &read_fds);          // 从监听集合中移除
					// 若关闭的是最大 fd，更新 max_fd（优化遍历效率）
					if (fd == max_fd) 
					{
						while (max_fd > 0 && !FD_ISSET(max_fd, &read_fds)) 
						{
							max_fd--;
						}
					}
				} 
#endif 
#if 0
				// recv 返回 -1：读取失败
				else 
				{
					perror("recv failed");
					close(fd);
					FD_CLR(fd, &read_fds);
					if (fd == max_fd) 
					{
						while (max_fd > 0 && !FD_ISSET(max_fd, &read_fds)) 
						{
							max_fd--;
						}
					}
				}
#endif
			}
		}
	}

	// 10. 关闭监听 socket（程序退出时）
	close(listen_fd);
	return ;
}

void xvcServerTask2()
{
	int listen_fd, client_fd;
	int fd;
	struct sockaddr_in server_addr, client_addr;
	socklen_t client_addr_len = sizeof(client_addr);
	char buf[BUF_SIZE];
	fd_set read_fds, tmp_fds;  // read_fds：监听集合；tmp_fds：临时集合（避免每次重建）
	int max_fd;                // 记录当前最大文件描述符（供 select 使用）

	// 1. 创建监听 socket（TCP）
	if((listen_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) 
	{
		perror("socket create failed");
		exit(EXIT_FAILURE);
	}

	// 2. 设置端口复用（避免 TIME_WAIT 导致端口占用）
	int reuse = 1;
	if(setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) == -1) 
	{
		perror("setsockopt failed");
		close(listen_fd);
		exit(EXIT_FAILURE);
	}

	// 3. 绑定端口与IP
	memset(&server_addr, 0, sizeof(server_addr));
	server_addr.sin_family = AF_INET;                  // IPv4
	server_addr.sin_addr.s_addr = htonl(INADDR_ANY);   // 监听所有网卡IP
	server_addr.sin_port = htons(XVC_PORT2);                // 端口转换为网络字节序

	if(bind(listen_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) 
	{
		perror("bind failed");
		close(listen_fd);
		exit(EXIT_FAILURE);
	}

	// 4. 开始监听（最大等待队列长度为5）
	if(listen(listen_fd, 5) == -1) 
	{
		perror("listen failed");
		close(listen_fd);
		exit(EXIT_FAILURE);
	}
	printf("Server start, listen port: %d\n", XVC_PORT2);

	// 5. 初始化 select 监听集合
	FD_ZERO(&read_fds);                // 清空集合
	FD_SET(listen_fd, &read_fds);      // 将监听 socket 加入可读集合
	max_fd = listen_fd;                // 初始最大 fd 为监听 fd

	// 6. 循环等待事件（select 核心逻辑）
	while(1)
	{
		tmp_fds = read_fds;  // 复制监听集合（select 会修改原集合，需用临时集合）

		// 调用 select，阻塞等待可读事件（无超时，永久阻塞）
		int ready_num = select(max_fd + 1, &tmp_fds, NULL, NULL, NULL);
		if(ready_num == -1) 
		{
			perror("select failed");
			break;
		} 
		else if(ready_num == 0) 
		{
			continue;  // 超时（本示例无超时，此分支不会触发）
		}

		// 7. 遍历所有可能的 fd，判断是否就绪
		for(fd = 0; fd <= max_fd; fd++) 
		{
			// 跳过未在就绪集合中的 fd
			if(!FD_ISSET(fd, &tmp_fds)) 
			{
				continue;
			}

			// 8. 处理就绪事件：若为监听 fd，说明有新客户端连接
			if(fd == listen_fd) 
			{
				// 接受客户端连接
				client_fd = accept(listen_fd, (struct sockaddr*)&client_addr, &client_addr_len);
				if(client_fd == -1) 
				{
					perror("accept failed");
					continue;
				}

				// 检查客户端数量是否超限
				if(client_fd > max_fd) 
				{
					max_fd = client_fd;  // 更新最大 fd
				}
				FD_SET(client_fd, &read_fds);  // 将新客户端 fd 加入监听集合
				printf("New client connected: %s:%d (fd=%d)\n",
						inet_ntoa(client_addr.sin_addr),  // 客户端IP
						ntohs(client_addr.sin_port),      // 客户端端口
						client_fd);                      // 客户端 fd
			} 
			// 9. 若为客户端 fd，说明有数据可读或连接关闭
			else 
			{
				memset(buf, 0, BUF_SIZE);
				// 读取客户端数据
				if(handle_dataV1(fd,jtag_ptr2) == 1)
				{
					perror("recv failed");
					close(fd);
					FD_CLR(fd, &read_fds);
					if (fd == max_fd) 
					{
						while (max_fd > 0 && !FD_ISSET(max_fd, &read_fds)) 
						{
							max_fd--;
						}
					}
				}
#if 0
				ssize_t recv_len = recv(fd, buf, BUF_SIZE - 1, 0);
				if(recv_len > 0) 
				{
					// 成功接收数据，打印并回显（简单处理）
					printf("Recv from fd=%d: %s\n", fd, buf);
					send(fd, buf, recv_len, 0);  // 回显数据给客户端
				} 
				// recv 返回 0：客户端正常关闭连接
				else if(recv_len == 0) 
				{
					printf("Client fd=%d disconnected\n", fd);
					close(fd);                      // 关闭客户端 fd
					FD_CLR(fd, &read_fds);          // 从监听集合中移除
					// 若关闭的是最大 fd，更新 max_fd（优化遍历效率）
					if(fd == max_fd) 
					{
						while (max_fd > 0 && !FD_ISSET(max_fd, &read_fds)) 
						{
							max_fd--;
						}
					}
				} 
#endif 
#if 0
				// recv 返回 -1：读取失败
				else 
				{
					perror("recv failed");
					close(fd);
					FD_CLR(fd, &read_fds);
					if (fd == max_fd) 
					{
						while (max_fd > 0 && !FD_ISSET(max_fd, &read_fds)) 
						{
							max_fd--;
						}
					}
				}
#endif
			}
		}
	}

	// 10. 关闭监听 socket（程序退出时）
	close(listen_fd);
	return ;
}

static int sread(int fd,void* target,int len)
{
	unsigned char* t = target;
	while(len)  //收满len个字节的数据退出
	{
		int r = read(fd,t,len);

		//printf("recvLen:%d,%x,%x\n",r,t[0],t[1]);
		if(r <= 0)
		{
			return r;
		}
		t = t + r;
		len = len - r;
	}
	return 1;
}
int handle_dataV1(int fd, volatile jtag_t* ptr)
{

	const char xvcInfo[] = "xvcServer_v1.0:2048\n"; 

	do 
	{
		char cmd[16];
		unsigned char buffer[8192], result[1024];
		memset(cmd, 0, 16);

		if(sread(fd, cmd, 2) != 1)
			return 1;

		if(memcmp(cmd, "ge", 2) == 0) 
		{
			if (sread(fd, cmd, 6) != 1)
				return 1;
			memcpy(result, xvcInfo, strlen(xvcInfo));
			if (write(fd, result, strlen(xvcInfo)) != strlen(xvcInfo)) 
			{
//				perror("write");
				return 1;
			}
			if (verbose) 
			{
//				printf("%u : Received command: 'getinfo'\n", (int)time(NULL));
//				printf("\t Replied with %s\n", xvcInfo);
			}
			break;
		} 
		else if(memcmp(cmd, "se", 2) == 0) 
		{
			if(sread(fd, cmd, 9) != 1)
				return 1;
			memcpy(result, cmd + 5, 4);
			if(write(fd, result, 4) != 4) 
			{
//				perror("write");
				return 1;
			}
			if(verbose) 
			{
//				printf("%u : Received command: 'settck'\n", (int)time(NULL));
//				printf("\t Replied with '%.*s'\n\n", 4, cmd + 5);
			}
			break;
		} 
		else if(memcmp(cmd, "sh", 2) == 0) 
		{
			if(sread(fd, cmd, 4) != 1)
				return 1;
			if(verbose) 
			{
//				printf("%u : Received command: 'shift'\n", (int)time(NULL));
			}
		} 
		else 
		{
//			fprintf(stderr, "invalid cmd '%s'\n", cmd);
			return 1;
		}

		int len;
		if (sread(fd, &len, 4) != 1) 
		{
//			fprintf(stderr, "reading length failed\n");
			return 1;
		}

		int nr_bytes = (len + 7) / 8;
		if (nr_bytes * 2 > sizeof(buffer)) 
		{
//			fprintf(stderr, "buffer size exceeded\n");
			return 1;
		}

		if (sread(fd, buffer, nr_bytes * 2) != 1) 
		{
//			fprintf(stderr, "reading data failed\n");
			return 1;
		}
		memset(result, 0, nr_bytes);

		if (verbose) 
		{
//			printf("\tNumber of Bits  : %d\n", len);
//			printf("\tNumber of Bytes : %d \n", nr_bytes);
//			printf("\n");
		}

			int bytesLeft = nr_bytes;
			int bitsLeft = len;
			int byteIndex = 0;
			int tdi, tms, tdo;

			while (bytesLeft > 0) 
			{
				tms = 0;
				tdi = 0;
				tdo = 0;
				if (bytesLeft >= 4) 
				{
					memcpy(&tms, &buffer[byteIndex], 4);
					memcpy(&tdi, &buffer[byteIndex + nr_bytes], 4);
					
					ptr->length_offset = 32;        
					dsb(st);
					ptr->tms_offset = tms;         
					dsb(st);
					ptr->tdi_offset = tdi;       
					dsb(st);
					ptr->ctrl_offset = 0x01;

					/* Switch this to interrupt in next revision */
					while (ptr->ctrl_offset)
					{
						 
					}
					
					tdo = ptr->tdo_offset;
					memcpy(&result[byteIndex], &tdo, 4);

					bytesLeft -= 4;
					bitsLeft -= 32;         
					byteIndex += 4;

					if (verbose) 
					{
//						printf("LEN : 0x%08x\n", 32);
//						printf("TMS : 0x%08x\n", tms);
//						printf("TDI : 0x%08x\n", tdi);
//						printf("TDO : 0x%08x\n", tdo);
					}

				} 
				else 
				{
					memcpy(&tms, &buffer[byteIndex], bytesLeft);
					memcpy(&tdi, &buffer[byteIndex + nr_bytes], bytesLeft);
          
					ptr->length_offset = bitsLeft;        
					dsb(st);
					ptr->tms_offset = tms;         
					dsb(st);
					ptr->tdi_offset = tdi;       
					dsb(st);
					ptr->ctrl_offset = 0x01;
					/* Switch this to interrupt in next revision */
					while (ptr->ctrl_offset)
					{
						
					}

					tdo = ptr->tdo_offset;
          
					memcpy(&result[byteIndex], &tdo, bytesLeft);

					if (verbose) 
					{
//						printf("LEN : 0x%08x\n", bitsLeft);
//						printf("TMS : 0x%08x\n", tms);
//						printf("TDI : 0x%08x\n", tdi);
//						printf("TDO : 0x%08x\n", tdo);
					}
					break;
				}
			}
		if (write(fd, result, nr_bytes) != nr_bytes) 
		{
//			perror("write");
			return 1;
		}

	} while (1);
	/* Note: Need to fix JTAG state updates, until then no exit is allowed */
	return 0;
}

