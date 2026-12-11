#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DEVICES 32
#define SLOTS_PER_PHASE 3200
#define TOTAL_SLOTS (SLOTS_PER_PHASE * 6)
#define SLOTS_PER_BLOCK 100
#define BLOCKS_PER_PHASE 32
#define POWER_ON_WINDOW 19200 /* 9.6 seconds = 19200 time slots */

/* Device state structure */
typedef struct {
    int id;                 /* Device ID (1-32) */
    int power_on_time;      /* Power-on time relative to first device */
    int internal_slot;      /* Internal slot counter */
    int candidate;          /* Whether device considers itself candidate master */
    int my_leader;          /* Currently recognized master device ID */
    int active;             /* Whether device participates in election (powered on within 9.6s) */
} Device;

/* Global variables */
Device devices[MAX_DEVICES];
int global_physical_time = 0;
int first_device_power_time = -1; /* Physical power-on time of first device */

/* Transmission record structure */
typedef struct {
    int sender_id;          /* Sending device ID */
    char msg_type;          /* Message type: P=Primary, S=Support, C=Confirm, F=Final, B=Backup, E=End */
    int physical_start_slot;/* Physical time slot when transmission started */
} Transmission;

Transmission current_transmissions[MAX_DEVICES];
int tx_count = 0;

/* Initialize simulation with random device power-on times */
void initialize_simulation() {
    /* Initialize all devices */
    for (int i = 0; i < MAX_DEVICES; i++) {
        devices[i].id = i + 1;
        devices[i].power_on_time = -1; /* Not powered on */
        devices[i].internal_slot = 0;
        devices[i].candidate = 1;
        devices[i].my_leader = i + 1;
        devices[i].active = 0;
    }
    
    /* All devices power on randomly within 9.6 seconds after first device */
    int device_count = 1 + rand() % MAX_DEVICES; /* 1-32 devices */
    printf("Total devices: %d\n", device_count);
    
    /* First device powers on at time 0 */
    int first_id = rand() % MAX_DEVICES;
    devices[first_id].power_on_time = 0;
    devices[first_id].active = 1;
    first_device_power_time = 0;
    printf("First device: ID=%d powered on at time 0\n", devices[first_id].id);
    
    /* Other devices power on randomly within 9.6 seconds */
    for (int i = 1; i < device_count; i++) {
        int device_id;
        do {
            device_id = rand() % MAX_DEVICES;
        } while (devices[device_id].power_on_time != -1);
        
        devices[device_id].power_on_time = rand() % (POWER_ON_WINDOW + 1);
        devices[device_id].active = 1;
        printf("Device ID=%2d powered on at %.3fs\n", 
               devices[device_id].id, devices[device_id].power_on_time * 0.0005);
    }
}

/* Check if device should send in current phase and block */
int is_device_sending(int device_id, int phase, int block) {
    Device* dev = &devices[device_id];
    
    if (!dev->active || global_physical_time < dev->power_on_time) {
        return 0;
    }
    
    switch (phase) {
        case 0: return 0; /* Phase 1: always receive */
        case 1: return dev->candidate; /* Phase 2: candidates send */
        case 2: return !dev->candidate; /* Phase 3: non-candidates send */
        case 3: return 1; /* Phase 4: always send */
        case 4: /* Phase 5: strict backoff */
            if (dev->my_leader == dev->id) { /* Self-considered master */
                if (dev->id == 1) return 1; /* ID=1: always send */
                return (block >= dev->id); /* k >= ID: send */
            } else {
                return (block >= dev->my_leader); /* k >= master ID: send support */
            }
        case 5: return 1; /* Phase 6: always send */
        default: return 0;
    }
}

/* Check if device should receive in current phase and block */
int is_device_receiving(int device_id, int phase, int block) {
    Device* dev = &devices[device_id];
    
    if (!dev->active || global_physical_time < dev->power_on_time) {
        return 0;
    }
    
    switch (phase) {
        case 0: return 1;  /* Phase 1: always receive */
        case 1: return !dev->candidate; /* Phase 2: non-candidates receive */
        case 2: return dev->candidate;  /* Phase 3: candidates receive */
        case 3: return 0; /* Phase 4: always send */
        case 4: /* Phase 5: strict backoff */
            if (dev->my_leader == dev->id) { /* Self-considered master */
                if (dev->id == 1) return 0; /* ID=1: always send */
                return (block < dev->id); /* k < ID: receive */
            } else {
                return (block < dev->my_leader); /* k < master ID: receive */
            }
        case 5: return 0; /* Phase 6: always send */
        default: return 1;
    }
}

/* Process one time slot for a single device */
void process_device_slot(int device_id) {
    Device* dev = &devices[device_id];
    
    if (!dev->active || global_physical_time < dev->power_on_time) {
        return;
    }
    
    dev->internal_slot++;
    int phase = (dev->internal_slot - 1) / SLOTS_PER_PHASE;
    
    if (phase >= 6) return; /* Protocol completed */
    
    int slot_in_phase = (dev->internal_slot - 1) % SLOTS_PER_PHASE;
    int block = (slot_in_phase / SLOTS_PER_BLOCK) + 1; /* Block number 1-32 */
    
    /* If device is in sending state, record transmission */
    if (is_device_sending(device_id, phase, block)) {
        char msg_type;
        int send_id;
        
        switch (phase) {
            case 1: msg_type = 'P'; send_id = dev->id; break; /* Primary declaration */
            case 2: msg_type = 'S'; send_id = dev->my_leader; break; /* Support information */
            case 3: msg_type = 'C'; send_id = dev->my_leader; break; /* Confirmation information */
            case 4: 
                if (dev->my_leader == dev->id) {
                    msg_type = 'F'; send_id = dev->id; /* Final declaration */
                } else {
                    msg_type = 'B'; send_id = dev->my_leader; /* Backup support */
                }
                break;
            case 5: msg_type = 'E'; send_id = dev->my_leader; break; /* Final confirmation */
            default: return;
        }
        
        current_transmissions[tx_count].sender_id = send_id;
        current_transmissions[tx_count].msg_type = msg_type;
        current_transmissions[tx_count].physical_start_slot = global_physical_time;
        tx_count++;
    }
}

/* Process all communications in current time slot */
void process_communications() {
    /* Each device checks if in receiving state and processes received messages */
    for (int i = 0; i < MAX_DEVICES; i++) {
        Device* receiver = &devices[i];
        
        if (!receiver->active || global_physical_time < receiver->power_on_time) {
            continue;
        }
        
        int phase = (receiver->internal_slot - 1) / SLOTS_PER_PHASE;
        int slot_in_phase = (receiver->internal_slot - 1) % SLOTS_PER_PHASE;
        int block = (slot_in_phase / SLOTS_PER_BLOCK) + 1;
        
        if (!is_device_receiving(i, phase, block)) {
            continue;
        }
        
        /* Process all transmission messages */
        for (int j = 0; j < tx_count; j++) {
            Transmission* tx = &current_transmissions[j];
            
            if (tx->sender_id == receiver->id) {
                continue; /* Don't receive own messages */
            }
            
            /* Key: check if in same 100-slot block */
            int tx_block = tx->physical_start_slot / SLOTS_PER_BLOCK;
            int rx_block = global_physical_time / SLOTS_PER_BLOCK;
            
            if (tx_block == rx_block) { /* In same 100-slot block, communication successful */
                int heard_id = tx->sender_id;
                
                switch (tx->msg_type) {
                    case 'P': /* Primary declaration */
                        if (heard_id < receiver->my_leader) {
                            receiver->my_leader = heard_id;
                            receiver->candidate = 0;
                        }
                        break;
                        
                    case 'S': /* Support information */
                        if (receiver->candidate && heard_id < receiver->id) {
                            receiver->candidate = 0;
                            receiver->my_leader = heard_id;
                        }
                        break;
                        
                    case 'C': /* Confirmation information */
                    case 'B': /* Backup support */
                    case 'E': /* Final confirmation */
                    case 'F': /* Final declaration */
                        if (heard_id < receiver->my_leader) {
                            receiver->my_leader = heard_id;
                            if (receiver->candidate && heard_id < receiver->id) {
                                receiver->candidate = 0;
                            }
                        }
                        break;
                }
            }
        }
    }
}

/* Main simulation loop */
void run_simulation() {
    printf("\nStarting election protocol simulation...\n");
    
    for (global_physical_time = 0; global_physical_time < TOTAL_SLOTS; global_physical_time++) {
        /* Clear transmission records for current time slot */
        tx_count = 0;
        
        /* Each device processes current time slot */
        for (int i = 0; i < MAX_DEVICES; i++) {
            process_device_slot(i);
        }
        
        /* Process communications */
        process_communications();
        
        /* Phase completion notification */
        if ((global_physical_time + 1) % SLOTS_PER_PHASE == 0) {
            int completed_phase = (global_physical_time + 1) / SLOTS_PER_PHASE;
            printf("Physical time %.1fs: Completed phase %d\n", 
                   (global_physical_time + 1) * 0.0005, completed_phase);
        }
    }
}

/* Print final election results */
void print_results() {
    printf("\n=== Final Election Results ===\n");
    
    int leader_votes[MAX_DEVICES + 1] = {0};
    int active_count = 0;
    int min_active_id = MAX_DEVICES + 1;
    
    /* Count participating devices */
    for (int i = 0; i < MAX_DEVICES; i++) {
        if (devices[i].active) {
            active_count++;
            leader_votes[devices[i].my_leader]++;
            
            if (devices[i].id < min_active_id) {
                min_active_id = devices[i].id;
            }
            
            printf("Device ID=%2d: Power-on=%.3fs, Master=%2d, %s\n",
                   devices[i].id,
                   devices[i].power_on_time * 0.0005,
                   devices[i].my_leader,
                   devices[i].candidate ? "Candidate" : "Non-candidate");
        }
    }
    
    /* Find leader with most votes */
    int elected_leader = -1;
    int max_votes = 0;
    for (int i = 1; i <= MAX_DEVICES; i++) {
        if (leader_votes[i] > max_votes) {
            max_votes = leader_votes[i];
            elected_leader = i;
        }
    }
    
    printf("\nElection Statistics:\n");
    printf("Participating devices: %d, Minimum participating ID: %d\n", active_count, min_active_id);
    printf("Elected master: ID=%d (Received %d/%d votes)\n", elected_leader, max_votes, active_count);
    
    if (max_votes == active_count) {
        printf("Perfect consensus! All devices recognize the same master\n");
    } else {
        printf("Consensus failed\n");
    }
    
    /* Verify if correct minimum ID was elected */
    if (elected_leader == min_active_id) {
        printf("Correctly elected minimum participating ID\n");
    } else {
        printf("Failed to elect minimum participating ID (Should be ID=%d)\n", min_active_id);
    }
}

/* Main function */
int main() {
    srand(time(NULL));
    
    initialize_simulation();
    run_simulation();
    print_results();
    
    return 0;
}
