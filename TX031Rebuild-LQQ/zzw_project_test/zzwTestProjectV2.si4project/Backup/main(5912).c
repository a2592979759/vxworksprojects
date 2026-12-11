#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DEVICES 32
#define SLOTS_PER_PHASE 3200
#define PHASE_COUNT 6
#define SLOTS_PER_BLOCK 100
#define BLOCKS_PER_PHASE 32
#define POWER_ON_WINDOW 19200  // 9.6秒 = 19200时隙
#define MAX_SIMULATION_SLOTS (2 * PHASE_COUNT * SLOTS_PER_PHASE)  // 19.2秒

typedef struct {
    int id;
    int power_on_time;      // 开机时间（物理时隙）
    int is_active;          // 是否参与选举（开机时间≤9.6秒）
    int candidate;          // 是否候选主
    int my_leader;          // 认可的主ID
    int internal_slot;      // 内部时隙计数
} Device;

Device devices[MAX_DEVICES];
int global_physical_time = 0;

void initialize_simulation(int run_id) {
    unsigned int seed = (unsigned int)(time(NULL) ^ (run_id * 12345));
    srand(seed);
    
    // 重置所有设备
    for (int i = 0; i < MAX_DEVICES; i++) {
        devices[i].id = i + 1;
        devices[i].power_on_time = -1;
        devices[i].is_active = 0;
        devices[i].candidate = 1;
        devices[i].my_leader = i + 1;
        devices[i].internal_slot = 0;
    }
    
    // 随机选择活跃设备（至少1台）
    int device_count = 1 + rand() % MAX_DEVICES;
    
    // 第一台设备在t=0开机
    int first_id = rand() % MAX_DEVICES;
    devices[first_id].power_on_time = 0;
    devices[first_id].is_active = 1;
    
    // 其他设备随机开机时间
    for (int i = 1; i < device_count; i++) {
        int device_id;
        do {
            device_id = rand() % MAX_DEVICES;
        } while (devices[device_id].power_on_time != -1);
        
        int power_on_time = rand() % (POWER_ON_WINDOW + 1);
        devices[device_id].power_on_time = power_on_time;
        devices[device_id].is_active = 1;
        
        // 晚于9.6秒开机的设备不参与选举
        if (power_on_time > POWER_ON_WINDOW) {
            devices[device_id].is_active = 0;
            devices[device_id].candidate = 0;
            devices[device_id].my_leader = 1;  // 默认认可ID=1
        }
    }
    
    // 打印初始化信息
    printf("\n=== Run %d Initialization ===\n", run_id + 1);
    printf("Active devices: ");
    for (int i = 0; i < MAX_DEVICES; i++) {
        if (devices[i].is_active) {
            printf("ID=%d(PowerOn=%.3fs) ", devices[i].id, devices[i].power_on_time * 0.0005);
        }
    }
    printf("\n");
}

int is_device_active_at_slot(int device_id, int physical_slot) {
    return devices[device_id].is_active && physical_slot >= devices[device_id].power_on_time;
}

int get_device_phase(int device_id, int physical_slot) {
    if (!is_device_active_at_slot(device_id, physical_slot)) return -1;
    
    int local_time = physical_slot - devices[device_id].power_on_time;
    if (local_time >= PHASE_COUNT * SLOTS_PER_PHASE) return PHASE_COUNT;
    
    return local_time / SLOTS_PER_PHASE;
}

int get_block_in_phase(int device_id, int physical_slot) {
    if (!is_device_active_at_slot(device_id, physical_slot)) return -1;
    
    int local_time = physical_slot - devices[device_id].power_on_time;
    int slot_in_phase = local_time % SLOTS_PER_PHASE;
    return slot_in_phase / SLOTS_PER_BLOCK;
}

int should_device_send(int device_id, int physical_slot) {
    if (!is_device_active_at_slot(device_id, physical_slot)) return 0;
    
    int phase = get_device_phase(device_id, physical_slot);
    int block = get_block_in_phase(device_id, physical_slot);
    
    if (phase < 0 || phase >= PHASE_COUNT) return 0;
    
    switch (phase) {
        case 0: return 0;  // Phase 1: 只接收
        case 1: return devices[device_id].candidate;  // Phase 2: 候选节点发送
        case 2: return !devices[device_id].candidate; // Phase 3: 非候选节点发送
        case 3: return 1;  // Phase 4: 所有节点发送
        case 4:  // Phase 5: 严格退让
            if (devices[device_id].my_leader == devices[device_id].id) {
                // 自认为主的设备
                if (devices[device_id].id == 1) return 1;  // ID=1全程发送
                return (block >= devices[device_id].id);   // 其他ID在block>=ID时发送
            } else {
                // 支持其他主的设备
                return (block >= devices[device_id].my_leader);
            }
        case 5: return 1;  // Phase 6: 所有节点发送
        default: return 0;
    }
}

int should_device_receive(int device_id, int physical_slot) {
    if (!is_device_active_at_slot(device_id, physical_slot)) return 0;
    
    int phase = get_device_phase(device_id, physical_slot);
    int block = get_block_in_phase(device_id, physical_slot);
    
    if (phase < 0 || phase >= PHASE_COUNT) return 0;
    
    switch (phase) {
        case 0: return 1;  // Phase 1: 只接收
        case 1: return !devices[device_id].candidate;  // Phase 2: 非候选节点接收
        case 2: return devices[device_id].candidate;   // Phase 3: 候选节点接收
        case 3: return 0;  // Phase 4: 只发送
        case 4:  // Phase 5: 严格退让
            if (devices[device_id].my_leader == devices[device_id].id) {
                // 自认为主的设备
                if (devices[device_id].id == 1) return 0;  // ID=1全程发送，不接收
                return (block < devices[device_id].id);    // 其他ID在block<ID时接收
            } else {
                // 支持其他主的设备
                return (block < devices[device_id].my_leader);
            }
        case 5: return 0;  // Phase 6: 只发送
        default: return 1;
    }
}

void simulate_communication_at_slot(int physical_slot) {
    // 收集当前时隙的所有发送设备
    int sending_devices[MAX_DEVICES];
    int send_count = 0;
    
    for (int i = 0; i < MAX_DEVICES; i++) {
        if (should_device_send(i, physical_slot)) {
            sending_devices[send_count++] = i;
        }
    }
    
    // 处理所有接收设备的逻辑
    for (int rx_id = 0; rx_id < MAX_DEVICES; rx_id++) {
        if (!should_device_receive(rx_id, physical_slot)) continue;
        
        int phase = get_device_phase(rx_id, physical_slot);
        int block = get_block_in_phase(rx_id, physical_slot);
        
        // 检查同block内的所有发送
        for (int s = 0; s < send_count; s++) {
            int tx_id = sending_devices[s];
            if (tx_id == rx_id) continue;
            
            int tx_block = get_block_in_phase(tx_id, physical_slot);
            if (tx_block != block) continue;
            
            // Phase 1: 收到任何消息就退出候选，更新最小ID
            if (phase == 0) {
                devices[rx_id].candidate = 0;
                if (devices[tx_id].id < devices[rx_id].my_leader) {
                    devices[rx_id].my_leader = devices[tx_id].id;
                }
            }
            // Phase 2: 非候选节点接收候选节点的ID，更新最小ID
            else if (phase == 1 && !devices[rx_id].candidate && devices[tx_id].candidate) {
                if (devices[tx_id].id < devices[rx_id].my_leader) {
                    devices[rx_id].my_leader = devices[tx_id].id;
                }
            }
            // Phase 3: 候选节点接收非候选节点发送的最小ID，如果收到更小ID就退让
            else if (phase == 2 && devices[rx_id].candidate && !devices[tx_id].candidate) {
                if (devices[tx_id].my_leader < devices[rx_id].id) {
                    devices[rx_id].candidate = 0;
                    devices[rx_id].my_leader = devices[tx_id].my_leader;
                }
            }
            // Phase 5: 候选节点接收，如果收到更小ID就退让
            else if (phase == 4 && devices[rx_id].candidate) {
                if (devices[tx_id].my_leader < devices[rx_id].my_leader) {
                    devices[rx_id].candidate = 0;
                    devices[rx_id].my_leader = devices[tx_id].my_leader;
                }
            }
        }
    }
}

void run_single_simulation(int run_id) {
    // 主仿真循环
    for (global_physical_time = 0; global_physical_time < MAX_SIMULATION_SLOTS; global_physical_time++) {
        simulate_communication_at_slot(global_physical_time);
    }
    
    // 收集结果
    int leader_votes[MAX_DEVICES + 1] = {0};
    int active_count = 0;
    int min_active_id = MAX_DEVICES + 1;
    
    for (int i = 0; i < MAX_DEVICES; i++) {
        if (devices[i].is_active) {
            active_count++;
            leader_votes[devices[i].my_leader]++;
            if (devices[i].id < min_active_id) {
                min_active_id = devices[i].id;
            }
        }
    }
    
    // 找出当选的主节点
    int elected_leader = -1;
    int max_votes = 0;
    for (int i = 1; i <= MAX_DEVICES; i++) {
        if (leader_votes[i] > max_votes) {
            max_votes = leader_votes[i];
            elected_leader = i;
        }
    }
    
    // 打印最终结果
    printf("Election Result: ");
    if (max_votes == active_count && elected_leader == min_active_id) {
        printf("? SUCCESS - Unique leader ID=%d elected (min active ID)\n", elected_leader);
    } else if (max_votes == active_count) {
        printf("??  CONSENSUS - Leader ID=%d elected, but min active ID is %d\n", elected_leader, min_active_id);
    } else {
        printf("? FAILED - Leader ID=%d got %d/%d votes, min active ID=%d\n", 
               elected_leader, max_votes, active_count, min_active_id);
        
        // 显示投票分布
        printf("Vote distribution: ");
        for (int i = 1; i <= MAX_DEVICES; i++) {
            if (leader_votes[i] > 0) {
                printf("ID%d=%d ", i, leader_votes[i]);
            }
        }
        printf("\n");
    }
}

int main() {
    int total_runs = 10000;
    int success_count = 0;
    int consensus_count = 0;
    
    printf("Starting %d simulation runs...\n", total_runs);
    
    for (int run = 0; run < total_runs; run++) {
        initialize_simulation(run);
        run_single_simulation(run);
        
        // 统计结果
        int leader_votes[MAX_DEVICES + 1] = {0};
        int active_count = 0;
        int min_active_id = MAX_DEVICES + 1;
        
        for (int i = 0; i < MAX_DEVICES; i++) {
            if (devices[i].is_active) {
                active_count++;
                leader_votes[devices[i].my_leader]++;
                if (devices[i].id < min_active_id) {
                    min_active_id = devices[i].id;
                }
            }
        }
        
        int max_votes = 0;
        int elected_leader = -1;
        for (int i = 1; i <= MAX_DEVICES; i++) {
            if (leader_votes[i] > max_votes) {
                max_votes = leader_votes[i];
                elected_leader = i;
            }
        }
        
        if (max_votes == active_count) {
            if (elected_leader == min_active_id) {
                success_count++;
            } else {
                consensus_count++;
            }
        }
        
        // 进度报告
        if ((run + 1) % 10 == 0) {
            printf("Progress: %d/%d, Perfect: %d, Consensus: %d, Failed: %d\n", 
                   run + 1, total_runs, success_count, consensus_count, (run + 1) - success_count - consensus_count);
        }
    }
    
    // 最终统计
    printf("\n=== Final Results (%d runs) ===\n", total_runs);
    printf("Perfect elections (min ID): %d (%.1f%%)\n", success_count, (success_count * 100.0) / total_runs);
    printf("Consensus (non-min ID): %d (%.1f%%)\n", consensus_count, (consensus_count * 100.0) / total_runs);
    printf("Failed elections: %d (%.1f%%)\n", 
           total_runs - success_count - consensus_count, 
           ((total_runs - success_count - consensus_count) * 100.0) / total_runs);
    
    return 0;
}
