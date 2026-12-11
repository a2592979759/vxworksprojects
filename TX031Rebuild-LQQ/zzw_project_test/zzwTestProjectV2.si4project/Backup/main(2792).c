#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DEVICES 32
#define SLOTS_PER_PHASE 3200
#define PHASE_COUNT 6
#define SLOTS_PER_BLOCK 100
#define BLOCKS_PER_PHASE 32
#define POWER_ON_WINDOW 19200 /* 9.6 seconds = 19200 time slots */
#define MAX_SIMULATION_SLOTS (2 * PHASE_COUNT * SLOTS_PER_PHASE) /* 38400 slots = 19.2 seconds */
#define SIMULATION_RUNS 500

typedef struct {
    int id;
    int power_on_time;
    int internal_slot;
    int candidate;
    int my_leader;
    int active;
    int completed_phases;
} Device;

typedef struct {
    int sender_id;
    char msg_type;
    int physical_slot;
    int valid;
} Transmission;

Device devices[MAX_DEVICES];
Transmission current_transmissions[MAX_DEVICES];
int global_physical_time = 0;

typedef struct {
    int total_runs;
    int successful_elections;
    int consensus_failures;
    int min_id_election_failures;
    int incomplete_protocols;
} Statistics;

Statistics stats = {0};

void initialize_simulation(int run_id) {
    unsigned int seed = (unsigned int)(time(NULL) ^ (run_id * 12345));
    srand(seed);
    
    for (int i = 0; i < MAX_DEVICES; i++) {
        devices[i].id = i + 1;
        devices[i].power_on_time = -1;
        devices[i].internal_slot = 0;
        devices[i].candidate = 1;
        devices[i].my_leader = i + 1;
        devices[i].active = 0;
        devices[i].completed_phases = 0;
    }
    
    int device_count = 1 + rand() % MAX_DEVICES;
    int first_id = rand() % MAX_DEVICES;
    devices[first_id].power_on_time = 0;
    devices[first_id].active = 1;
    
    for (int i = 1; i < device_count; i++) {
        int device_id;
        do {
            device_id = rand() % MAX_DEVICES;
        } while (devices[device_id].power_on_time != -1);
        
        devices[device_id].power_on_time = rand() % (POWER_ON_WINDOW + 1);
        devices[device_id].active = 1;
    }
}

int is_device_sending(int device_id, int phase, int block) {
    Device* dev = &devices[device_id];
    
    if (!dev->active || global_physical_time < dev->power_on_time) {
        return 0;
    }
    
    switch (phase) {
        case 0: return 0;
        case 1: return dev->candidate;
        case 2: return !dev->candidate;
        case 3: return 1;
        case 4: 
            if (dev->id == 1) return 1;
            return (block >= dev->id);
        case 5: return 1;
        default: return 0;
    }
}

int is_device_receiving(int device_id, int phase, int block) {
    Device* dev = &devices[device_id];
    
    if (!dev->active || global_physical_time < dev->power_on_time) {
        return 0;
    }
    
    switch (phase) {
        case 0: return 1;
        case 1: return !dev->candidate;
        case 2: return dev->candidate;
        case 3: return 0;
        case 4: 
            if (dev->id == 1) return 0;
            return (block < dev->id);
        case 5: return 0;
        default: return 1;
    }
}

void process_device_communication(int device_id) {
    Device* dev = &devices[device_id];
    
    if (!dev->active || global_physical_time < dev->power_on_time) {
        return;
    }
    
    /* 先增加时隙计数 */
    dev->internal_slot++;
    
    /* 计算当前阶段 */
    int current_phase = (dev->internal_slot - 1) / SLOTS_PER_PHASE;
    
    if (current_phase >= PHASE_COUNT) {
        dev->completed_phases = PHASE_COUNT;
        return;
    }
    
    dev->completed_phases = current_phase + 1;
    
    int slot_in_phase = (dev->internal_slot - 1) % SLOTS_PER_PHASE;
    int block = (slot_in_phase / SLOTS_PER_BLOCK) + 1;
    
    /* === 阶段5专用退让逻辑 === */
    if (current_phase == 4) { /* 阶段5 */
        if (dev->candidate) {
            /* 候选主设备在阶段5的退让策略 */
            if (is_device_receiving(device_id, current_phase, block)) {
                /* 在接收窗口检查其他候选主 */
                for (int i = 0; i < MAX_DEVICES; i++) {
                    if (i == device_id) continue;
                    
                    Transmission* tx = &current_transmissions[i];
                    if (!tx->valid || tx->physical_slot != global_physical_time) {
                        continue;
                    }
                    
                    int tx_block = tx->physical_slot / SLOTS_PER_BLOCK;
                    int rx_block = global_physical_time / SLOTS_PER_BLOCK;
                    
                    if (tx_block == rx_block && tx->msg_type == 'F') {
                        int heard_id = tx->sender_id;
                        
                        /* 关键退让策略：听到其他候选主就退出 */
                        if (dev->candidate) {
                            dev->candidate = 0;
                            dev->my_leader = heard_id;
                            /* 一旦退出，就不再发送 */
                            break;
                        }
                    }
                }
            }
            
            /* 如果仍然是候选主且在该发送，就发送最终声明 */
            if (dev->candidate && is_device_sending(device_id, current_phase, block)) {
                current_transmissions[device_id].sender_id = dev->id;
                current_transmissions[device_id].msg_type = 'F';
                current_transmissions[device_id].physical_slot = global_physical_time;
                current_transmissions[device_id].valid = 1;
            }
        } else {
            /* 非候选主设备：支持已认可的主 */
            if (is_device_sending(device_id, current_phase, block)) {
                current_transmissions[device_id].sender_id = dev->my_leader;
                current_transmissions[device_id].msg_type = 'B';
                current_transmissions[device_id].physical_slot = global_physical_time;
                current_transmissions[device_id].valid = 1;
            }
        }
    } else {
        /* === 阶段1-4的原有逻辑保持不变 === */
        if (is_device_receiving(device_id, current_phase, block)) {
            for (int i = 0; i < MAX_DEVICES; i++) {
                if (i == device_id) continue;
                
                Transmission* tx = &current_transmissions[i];
                if (!tx->valid || tx->physical_slot != global_physical_time) {
                    continue;
                }
                
                int tx_block = tx->physical_slot / SLOTS_PER_BLOCK;
                int rx_block = global_physical_time / SLOTS_PER_BLOCK;
                
                if (tx_block == rx_block) {
                    int heard_id = tx->sender_id;
                    
                    switch (tx->msg_type) {
                        case 'P':
                            if (heard_id < dev->my_leader) {
                                dev->my_leader = heard_id;
                                dev->candidate = 0;
                            }
                            break;
                        case 'S':
                            if (dev->candidate && heard_id < dev->id) {
                                dev->candidate = 0;
                                dev->my_leader = heard_id;
                            }
                            break;
                        case 'C': case 'B': case 'E': case 'F':
                            if (heard_id < dev->my_leader) {
                                dev->my_leader = heard_id;
                                if (dev->candidate && heard_id < dev->id) {
                                    dev->candidate = 0;
                                }
                            }
                            break;
                    }
                }
            }
        }
        
        if (is_device_sending(device_id, current_phase, block)) {
            char msg_type;
            int send_id;
            
            switch (current_phase) {
                case 0: msg_type = 'P'; send_id = dev->id; break;
                case 1: msg_type = 'S'; send_id = dev->my_leader; break;
                case 2: msg_type = 'C'; send_id = dev->my_leader; break;
                case 3: 
                    if (dev->my_leader == dev->id) {
                        msg_type = 'F'; send_id = dev->id;
                    } else {
                        msg_type = 'B'; send_id = dev->my_leader;
                    }
                    break;
                case 4: msg_type = 'E'; send_id = dev->my_leader; break;
                default: return;
            }
            
            current_transmissions[device_id].sender_id = send_id;
            current_transmissions[device_id].msg_type = msg_type;
            current_transmissions[device_id].physical_slot = global_physical_time;
            current_transmissions[device_id].valid = 1;
        }
    }
}



void print_election_result(int run_id, int elected_leader, int max_votes, int active_count, 
                          int min_active_id, int all_completed) {
    printf("\n--- Election Result Run %d ---\n", run_id + 1);
    
    /* Print active devices and their choices */
    printf("Active devices: ");
    for (int i = 0; i < MAX_DEVICES; i++) {
        if (devices[i].active) {
            printf("ID=%d(Leader=%d) ", devices[i].id, devices[i].my_leader);
        }
    }
    printf("\n");
    
    /* Print detailed device states */
    printf("Device details:\n");
    for (int i = 0; i < MAX_DEVICES; i++) {
        if (devices[i].active) {
            printf("  ID=%2d: PowerOn=%.3fs, Leader=%2d, %s, Phases=%d/6\n",
                   devices[i].id,
                   devices[i].power_on_time * 0.0005,
                   devices[i].my_leader,
                   devices[i].candidate ? "Candidate" : "Non-candidate",
                   devices[i].completed_phases);
        }
    }
    
    /* Print election summary */
    printf("Election Summary:\n");
    printf("  Total active devices: %d\n", active_count);
    printf("  Minimum active ID: %d\n", min_active_id);
    printf("  Elected leader: ID=%d (Received %d/%d votes)\n", elected_leader, max_votes, active_count);
    printf("  All devices completed protocol: %s\n", all_completed ? "Yes" : "No");
    
    /* Print result status */
    if (!all_completed) {
        printf("RESULT: Protocol incomplete\n");
    } else if (max_votes != active_count) {
        printf("RESULT: Consensus failed\n");
    } else if (elected_leader != min_active_id) {
        printf("RESULT: Wrong leader elected (should be ID=%d)\n", min_active_id);
    } else {
        printf("RESULT: Success - Correct leader ID=%d elected\n", elected_leader);
    }
}

int run_single_simulation(int run_id) {
    global_physical_time = 0;
    
    for (; global_physical_time < MAX_SIMULATION_SLOTS; global_physical_time++) {
        /* Clear all transmissions at start of each physical slot */
        for (int i = 0; i < MAX_DEVICES; i++) {
            current_transmissions[i].valid = 0;
        }
        
        /* Process all devices in current physical slot */
        for (int i = 0; i < MAX_DEVICES; i++) {
            process_device_communication(i);
        }
    }
    
    /* Check results */
    int leader_votes[MAX_DEVICES + 1] = {0};
    int active_count = 0;
    int min_active_id = MAX_DEVICES + 1;
    int all_completed = 1;
    
    for (int i = 0; i < MAX_DEVICES; i++) {
        if (devices[i].active) {
            active_count++;
            leader_votes[devices[i].my_leader]++;
            
            if (devices[i].id < min_active_id) {
                min_active_id = devices[i].id;
            }
            
            if (devices[i].completed_phases < PHASE_COUNT) {
                all_completed = 0;
            }
        }
    }
    
    int elected_leader = -1;
    int max_votes = 0;
    for (int i = 1; i <= MAX_DEVICES; i++) {
        if (leader_votes[i] > max_votes) {
            max_votes = leader_votes[i];
            elected_leader = i;
        }
    }
    
    /* Print detailed result for this election */
    print_election_result(run_id, elected_leader, max_votes, active_count, min_active_id, all_completed);
    
    stats.total_runs++;
    
    if (!all_completed) {
        stats.incomplete_protocols++;
        return 0;
    }
    
    if (max_votes != active_count) {
        stats.consensus_failures++;
        return 0;
    }
    
    if (elected_leader != min_active_id) {
        stats.min_id_election_failures++;
        return 0;
    }
    
    stats.successful_elections++;
    return 1;
}

void print_statistics() {
    printf("\n=== Final Simulation Statistics (%d runs) ===\n", SIMULATION_RUNS);
    printf("Successful elections: %d (%.2f%%)\n", 
           stats.successful_elections, 
           (stats.successful_elections * 100.0) / stats.total_runs);
    printf("Consensus failures: %d (%.2f%%)\n", 
           stats.consensus_failures, 
           (stats.consensus_failures * 100.0) / stats.total_runs);
    printf("Minimum ID election failures: %d (%.2f%%)\n", 
           stats.min_id_election_failures, 
           (stats.min_id_election_failures * 100.0) / stats.total_runs);
    printf("Incomplete protocols: %d (%.2f%%)\n", 
           stats.incomplete_protocols, 
           (stats.incomplete_protocols * 100.0) / stats.total_runs);
    
    if (stats.successful_elections == stats.total_runs) {
        printf("\nPERFECT: All %d simulations succeeded!\n", stats.total_runs);
    } else if (stats.successful_elections * 10 >= stats.total_runs * 9) {
        printf("\nXCELLENT: Over 90%% success rate\n");
    } else if (stats.successful_elections * 2 >= stats.total_runs) {
        printf("\nACCEPTABLE: Over 50%% success rate\n");
    } else {
        printf("\nPOOR: Less than 50%% success rate\n");
    }
}

int main() {
    printf("Starting %d simulation runs...\n", SIMULATION_RUNS);
    
    for (int run = 0; run < SIMULATION_RUNS; run++) {
        initialize_simulation(run);
        run_single_simulation(run);
        
        if ((run + 1) % 100 == 0) {
            printf("\n=== Progress: Completed %d/%d simulations ===\n", run + 1, SIMULATION_RUNS);
        }
    }
    
    print_statistics();
    return 0;
}
