#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

/* ========== 常量定义 ========== */
#define SUPERFRAME_DURATION_MS       200    /* 超帧周期200毫秒 */
#define BEACON_DURATION_MS           1      /* 信标帧持续时间1毫秒 */
#define HELLO_FRAME_DURATION_MS      2      /* HELLO帧持续时间2毫秒 */
#define ENTRY_SLOT_DURATION_MS       10     /* 每个入网申请时隙的持续时间10毫秒 */
#define MAX_LATE_ENTRY_TIME_MS       401    /* 最大迟入网时间401毫秒 */
#define NETWORK_ENTRY_SLOTS          8      /* 入网申请时隙总数8个 */
#define RANDOM_SLOT_SELECTIONS       2      /* 随机选择的时隙数2个 */
#define COLLISION_BACKOFF_MS         50     /* 冲突后退避基础时间50毫秒 */

/* ========== 帧类型枚举 ========== */
typedef enum {
    FRAME_TYPE_HELLO = 0x01,          		/* HELLO同步帧类型 */
    FRAME_TYPE_ENTRY_REQUEST = 0x02, 		/* 入网请求帧类型 */
    FRAME_TYPE_ENTRY_RESPONSE = 0x03, 		/* 入网应答帧类型 */
} eFrame_type_t;


/* ========== 处理阶段枚举 ========== */
typedef enum{
    Net_handle_type_MAIN_VOTE = 0x01,       /*主节点选举  */
    Net_handle_type_IN_NET 	  = 0x02,  		/*组网  */
    Net_handle_type_LATE_NET  = 0x03, 		/*迟入网*/
    Net_handle_type_OUT_NET   = 0x04   		/*退网  */
}eNet_handle_type_t;


/* ========== 网络帧结构 ========== */
typedef struct {
    eFrame_type_t type;                /* 帧类型 */
    uint16_t source_id;                /* 源节点ID */
    uint16_t cluster_id;               /* 簇ID */
    uint32_t slot_number;              /* 时隙号*/
    uint8_t data[32];                  /* 数据载荷 */
} sNetwork_frame_t;

/* ========== 节点信息结构 ========== */
typedef struct 
{
    uint16_t node_id;                 /* 节点ID */
    uint8_t cluster_id;               /* 所属簇ID */
    uint8_t status;                   /* 状态：0=未入网, 1=已入网 */
    uint8_t neighbor_table[32];       /* 邻节点表 */
    uint8_t neighbor_count;           /* 邻节点数量 */
    uint32_t power_on_time;           /* 开机时间 */
    uint32_t network_entry_time;      /* 入网完成时间 */
} sNode_info_t;

/* ========== 簇首信息结构 ========== */
typedef struct 
{
    uint16_t cluster_id;              /* 簇ID */
    uint8_t member_nodes[64];         /* 簇成员节点列表 */
    uint8_t member_count;             /* 簇成员数量 */
    uint32_t last_hello_time;         /* 最后发送HELLO帧时间 */
    uint32_t last_beacon_time;        /* 最后发送信标时间 */
    int hello_sent_this_slot;         /* 当前时隙是否已发送HELLO帧：0=否, 1=是 */
} sCluster_head_info_t;

/* ========== 迟入网节点结构 ========== */
typedef struct 
{
    node_info_t info;                 /* 节点基本信息 */
    cluster_head_info_t *current_cluster; /* 当前目标簇首指针 */
    uint8_t selected_slots[RANDOM_SLOT_SELECTIONS]; /* 选择的随机时隙 */
    uint8_t slots_attempted;          /* 已尝试的时隙数量 */
    int hello_detected;               /* 是否检测到HELLO帧：0=否, 1=是 */
    int entry_request_sent;           /* 是否已发送入网请求：0=否, 1=是 */
    int waiting_response;             /* 是否等待响应：0=否, 1=是 */
    uint8_t collision_count;          /* 冲突计数 */
    uint32_t backoff_time;            /* 退避剩余时间 */
} sLate_entry_node_t;

/* ========== 网络介质结构 ========== */
typedef struct 
{
    sNetwork_frame_t pending_requests[16]; /* 待处理请求队列 */
    uint8_t request_count;             /* 请求数量 */
    uint32_t current_simulation_time;  /* 当前仿真时间 */
} network_medium_t;

/* ========== 函数声明 ========== */
void late_entry_node_init(late_entry_node_t *node, uint16_t node_id);
void cluster_head_init(cluster_head_info_t *cluster, uint16_t cluster_id);
void network_medium_init(network_medium_t *medium);
int send_hello_frame(cluster_head_info_t *cluster, uint32_t current_time);
int detect_hello_frame(late_entry_node_t *node, cluster_head_info_t *cluster, uint32_t current_time);
void select_random_slots(late_entry_node_t *node);
int send_entry_request(late_entry_node_t *node, uint8_t slot_index, uint32_t current_time, network_medium_t *medium);
int check_collision(network_medium_t *medium, uint8_t slot_index, uint32_t current_time);
void handle_collision(late_entry_node_t *node);
int process_entry_request(cluster_head_info_t *cluster, late_entry_node_t *node, uint32_t current_time);
int send_entry_response(cluster_head_info_t *cluster, late_entry_node_t *node, uint32_t current_time);
int process_entry_confirm(late_entry_node_t *node, cluster_head_info_t *cluster, uint32_t current_time);
void update_cluster_table(cluster_head_info_t *cluster, uint16_t new_node_id);
void update_neighbor_table(late_entry_node_t *node);
void simulate_late_entry_complete(late_entry_node_t *node, network_medium_t *medium);

/* ========== 函数实现 ========== */

/* 初始化迟入网节点 */
void late_entry_node_init(late_entry_node_t *node, uint16_t node_id) {
    memset(node, 0, sizeof(late_entry_node_t));
    node->info.node_id = node_id;
    node->info.status = 0;
    node->info.neighbor_count = 0;
    node->info.power_on_time = rand() % 400;  /* 随机开机时间，模拟不同节点在不同时间开机 */
    node->hello_detected = 0;
    node->entry_request_sent = 0;
    node->waiting_response = 0;
    node->collision_count = 0;
    node->backoff_time = 0;
    
    printf("[Node 0x%04X] Init complete, power on time: %u ms\n", node_id, node->info.power_on_time);
}

/* 初始化簇首节点 */
void cluster_head_init(cluster_head_info_t *cluster, uint16_t cluster_id) {
    memset(cluster, 0, sizeof(cluster_head_info_t));
    cluster->cluster_id = cluster_id;
    cluster->last_hello_time = 0;
    cluster->last_beacon_time = 0;
    cluster->hello_sent_this_slot = 0;
    printf("[Cluster 0x%04X] Init complete\n", cluster_id);
}

/* 初始化网络介质 */
void network_medium_init(network_medium_t *medium) {
    memset(medium, 0, sizeof(network_medium_t));
    medium->current_simulation_time = 0;
}

/* 簇首发送HELLO帧 */
int send_hello_frame(cluster_head_info_t *cluster, uint32_t current_time) {
    /* 在迟入网发送时隙发送HELLO帧 */
    uint32_t time_in_superframe = current_time % SUPERFRAME_DURATION_MS;
    
    /* 假设前50ms是迟入网发送时隙 */
    if (time_in_superframe < 50 && !cluster->hello_sent_this_slot) {
        printf("[Cluster 0x%04X] Send HELLO frame in late entry slot, time: %u ms\n", 
               cluster->cluster_id, current_time);
        cluster->last_hello_time = current_time;
        cluster->hello_sent_this_slot = 1;
        return 1;  
    }
    
    /* 重置HELLO发送标志 */
    if (time_in_superframe >= 50) {
        cluster->hello_sent_this_slot = 0;
    }
    
    return 0;  /* 未发送 */
}

/* 节点检测HELLO帧 */
int detect_hello_frame(late_entry_node_t *node, cluster_head_info_t *cluster, uint32_t current_time) {
    /* 检测HELLO帧（模拟无线接收） */
    uint32_t time_since_last_hello = current_time - cluster->last_hello_time;
    
    if (time_since_last_hello <= HELLO_FRAME_DURATION_MS && cluster->last_hello_time > 0) {
        if (!node->hello_detected) {
            node->hello_detected = 1;
            printf("[Node 0x%04X] Detect HELLO frame, time: %u ms\n", 
                   node->info.node_id, current_time);
        }
        return 1;  /* 检测到HELLO帧 */
    }
    
    return 0;  /* 未检测到HELLO帧 */
}

/* 选择随机时隙 */
void select_random_slots(late_entry_node_t *node) {
    /* 从8个入网申请时隙中随机选择2个 */
    uint8_t available_slots[NETWORK_ENTRY_SLOTS];
    uint8_t available_count = 0;
    
    /* 初始化可用时隙列表 */
    for (uint8_t i = 0; i < NETWORK_ENTRY_SLOTS; i++) {
        available_slots[available_count++] = i;
    }
    
    /* 随机选择2个时隙 */
    for (uint8_t i = 0; i < RANDOM_SLOT_SELECTIONS; i++) {
        if (available_count > 0) {
            uint8_t random_index = rand() % available_count;
            node->selected_slots[i] = available_slots[random_index];
            
            /* 移除已选择的时隙 */
            for (uint8_t j = random_index; j < available_count - 1; j++) {
                available_slots[j] = available_slots[j + 1];
            }
            available_count--;
        }
    }
    printf("[Node 0x%04X] Select random slots: %d, %d\n", 
           node->info.node_id, node->selected_slots[0], node->selected_slots[1]);
}

/* 检查时隙冲突 */
int check_collision(network_medium_t *medium, uint8_t slot_index, uint32_t current_time) {
    /* 检查在当前时隙是否有冲突 */
    int same_slot_requests = 0;
    for (int i = 0; i < medium->request_count; i++) {
        if (medium->pending_requests[i].data[0] == slot_index &&  /* 时隙索引存储在data[0] */
            abs((int)(medium->pending_requests[i].timestamp - current_time)) < 2) {  /* 2ms内视为冲突 */
            same_slot_requests++;
        }
    }
	
    return (same_slot_requests > 1);  /* 多于1个请求在同一时隙即冲突 */
}

/* 处理冲突 */
void handle_collision(late_entry_node_t *node) 
{
    node->collision_count++;
    node->backoff_time = COLLISION_BACKOFF_MS + (rand() % 100);  /* 随机退避时间 */
    
    printf("[Node 0x%04X] Detect collision, count: %d, backoff time: %u ms\n", 
           node->info.node_id, node->collision_count, node->backoff_time);
}

/* 发送入网请求 */
int send_entry_request(late_entry_node_t *node, uint8_t slot_index, uint32_t current_time, network_medium_t *medium) {
    /* 检查是否在退避期 */
    if (node->backoff_time > 0) {
        node->backoff_time--;
        return 0;  /* 退避中，不发送 */
    }
    
    printf("[Node 0x%04X] Send entry request in slot %d, time: %u ms\n", 
           node->info.node_id, slot_index, current_time);
    
    /* 记录请求到网络介质（用于冲突检测） */
    if (medium->request_count < 16) {
        medium->pending_requests[medium->request_count].type = FRAME_TYPE_ENTRY_REQUEST;
        medium->pending_requests[medium->request_count].source_id = node->info.node_id;
        medium->pending_requests[medium->request_count].timestamp = current_time;
        medium->pending_requests[medium->request_count].data[0]   = slot_index;
        medium->request_count++;
    }

    
    /* 检查冲突 */
    if (check_collision(medium, slot_index, current_time)) {
        handle_collision(node);
        return 0;  /* 发生冲突，发送失败 */
    }
    
    node->entry_request_sent = 1;
    node->waiting_response = 1;
    return 1;  /* 发送成功 */
}


/* 处理入网请求 */
int process_entry_request(cluster_head_info_t *cluster, late_entry_node_t *node, uint32_t current_time) {
    printf("[Cluster 0x%04X] Process entry request from node 0x%04X\n", 
           cluster->cluster_id, node->info.node_id);
    
    /* 检查簇首资源 */
    if (cluster->member_count >= 64) {
        printf("[Cluster 0x%04X] Reject entry - cluser full\n", cluster->cluster_id);
        return 0;  /* 资源不足，拒绝入网 */
    }

    /* 批准入网 */
    printf("[Cluster 0x%04X] Approve entry for node 0x%04X\n", cluster->cluster_id, node->info.node_id);
    return send_entry_response(cluster, node, current_time);
}

/* 发送入网响应 */
int send_entry_response(cluster_head_info_t *cluster, late_entry_node_t *node, uint32_t current_time) {
    printf("[Cluster 0x%04X] Send entry response to node 0x%04X\n", 
           cluster->cluster_id, node->info.node_id);
    return 1;  /* 发送成功 */
}

/* 处理入网确认 */
int process_entry_confirm(late_entry_node_t *node, cluster_head_info_t *cluster, uint32_t current_time) {
    /* 节点处理入网确认 */
    printf("[Node 0x%04X] Receive entry confirm, complete entry process\n", node->info.node_id);
    
    /* 更新簇表 */
    update_cluster_table(cluster, node->info.node_id);
    
    /* 更新邻节点表 */
    update_neighbor_table(node);
    
    node->info.network_entry_time = current_time;
    node->info.status = 1;
    node->waiting_response = 0;
    
    return 1;  /* 处理成功 */
}

/* 更新簇内信息表 */
void update_cluster_table(cluster_head_info_t *cluster, uint16_t new_node_id) {
    if (cluster->member_count < 64) {
        cluster->member_nodes[cluster->member_count] = (uint8_t)(new_node_id & 0xFF);
        cluster->member_count++;
        printf("[Cluster 0x%04X] Update cluster table, member count: %d\n", cluster->cluster_id, cluster->member_count);
    }
}

/* 更新邻节点表 */
void update_neighbor_table(late_entry_node_t *node) {
    node->info.status = 1;  /* 置自身状态位为1 */
    
    /* 添加其他簇成员到邻节点表 */
    if (node->current_cluster != NULL) {
        for (uint8_t i = 0; i < node->current_cluster->member_count && i < 32; i++) {
            if (node->current_cluster->member_nodes[i] != (node->info.node_id & 0xFF)) {
                node->info.neighbor_table[node->info.neighbor_count++] = 
                    node->current_cluster->member_nodes[i];
            }
        }
    }
    
    printf("[Node 0x%04X] Update neighbor table, neighbor count: %d, status set to 1\n", 
           node->info.node_id, node->info.neighbor_count);
}

/* 模拟完整的迟入网流程 */
void simulate_late_entry_complete(late_entry_node_t *node, network_medium_t *medium) {
    printf("\n=== Node 0x%04X Late Entry Process Start ===\n", node->info.node_id);
    
    uint32_t current_time = node->info.power_on_time;
    uint32_t entry_start_time = current_time;
    int entry_successful = 0;
    
    /* 持续监测400ms（根据流程图） */
    while ((current_time - entry_start_time) < 400 && !entry_successful) {
        
        /* 簇首在迟入网发送时隙发送HELLO帧 */
        send_hello_frame(node->current_cluster, current_time);
        
        /* 节点检测HELLO帧 */
        if (!node->hello_detected) {
            detect_hello_frame(node, node->current_cluster, current_time);
        }
        
        /* 如果检测到HELLO帧，在入网申请时隙发送请求 */
        if (node->hello_detected && !node->entry_request_sent) {
            if (node->slots_attempted < RANDOM_SLOT_SELECTIONS) {
                uint8_t current_slot = node->selected_slots[node->slots_attempted];
                uint32_t slot_time = current_time + (current_slot * ENTRY_SLOT_DURATION_MS);
                
                if (send_entry_request(node, current_slot, slot_time, medium)) {
                    /* 处理入网请求 */
                    if (process_entry_request(node->current_cluster, node, slot_time)) {
                        /* 处理入网确认 */
                        if (process_entry_confirm(node, node->current_cluster, slot_time + 5)) {
                            entry_successful = 1;
                            uint32_t total_time = node->info.network_entry_time - node->info.power_on_time;
                            
                            printf("[Node 0x%04X] Late entry success! Total time: %u ms", 
                                   node->info.node_id, total_time);
                            
                            if (total_time <= MAX_LATE_ENTRY_TIME_MS) {
                                printf(" Meet technical requirement(<=401ms)\n");
                            } else {
                                printf(" Exceed technical requirement\n");
                            }
                        }
                    }
                    node->slots_attempted++;
                }
            }
        }
        
        current_time += 5; /* 5ms时间步进 */
        medium->current_simulation_time = current_time;
        
        /* 清理过期的请求记录（防止内存无限增长） */
        if (medium->request_count > 0 && 
            (current_time - medium->pending_requests[0].timestamp) > 100) {
            for (int i = 0; i < medium->request_count - 1; i++) {
                medium->pending_requests[i] = medium->pending_requests[i + 1];
            }
            medium->request_count--;
        }
    }
    
    if (!entry_successful) {
        printf("[Node 0x%04X] Late entry failed, attempted slots: %d\n", 
               node->info.node_id, node->slots_attempted);
    }
}

/* ========== 测试代码 ========== */
int main() {
    printf("=== Wireless Network Late Entry Simulation ===\n");
    printf("Technical Requirements:\n");
    printf("- Superframe duration: <=200ms\n");
    printf("- Beacon frame: 1ms\n");
    printf("- HELLO frame: 2ms\n");
    printf("- Max late entry time: <=401ms\n");
    printf("- Network entry slots: 8\n");
    printf("- Random slot selections: 2\n");
    printf("- Collision backoff: %dms\n", COLLISION_BACKOFF_MS);
    
    srand(time(NULL));
    
    /* 初始化网络组件 */
    cluster_head_info_t cluster;
    cluster_head_init(&cluster, 0x0001);
    
    network_medium_t network;
    network_medium_init(&network);
    
    /* 初始化多个迟入网节点（模拟冲突场景） */
    late_entry_node_t nodes[3];
    for (int i = 0; i < 3; i++) {
        late_entry_node_init(&nodes[i], 0x1000 + i);
        nodes[i].current_cluster = &cluster;
        select_random_slots(&nodes[i]);
    }
    
    /* 模拟迟入网过程 */
    for (int i = 0; i < 3; i++) {
        simulate_late_entry_complete(&nodes[i], &network);
    }
    
    /* 显示最终状态 */
    printf("\n=== Final Status ===\n");
    printf("Cluster 0x%04X member count: %d\n", cluster.cluster_id, cluster.member_count);
    for (int i = 0; i < 3; i++) {
        printf("Node 0x%04X status: %s\n", 
               nodes[i].info.node_id, 
               nodes[i].info.status ? "Joined" : "Not Joined");
    }
    
    return 0;
}
