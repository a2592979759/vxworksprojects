#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#define MAX_DEVICES 32
#define SLOTS_PER_PHASE 3200
#define PHASE_COUNT 6
#define SLOTS_PER_BLOCK 100
#define BLOCKS_PER_PHASE 32
#define POWER_ON_WINDOW 19200 /* 9.6 seconds = 19200 time slots */
#define MAX_SIMULATION_SLOTS (2 * PHASE_COUNT * SLOTS_PER_PHASE) /* 38400 slots = 19.2 seconds */
#define SIMULATION_RUNS 50000 /* Configurable number of simulation runs */

/* Device state structure */
typedef struct {
    int id;                 /* Device ID (1-32) */
    int power_on_time;      /* Power-on time relative to first device */
    int internal_slot;      /* Internal slot counter */
    int candidate;          /* Whether device considers itself candidate master */
    int my_leader;          /* Currently recognized master device ID */
    int active;             /* Whether device participates in election (powered on within 9.6s) */
    int completed_phases;   /* Number of phases completed */
} Device;

/* Transmission record structure */
typedef struct {
    int sender_id;          /* Sending device ID */
    char msg_type;          /* Message type: P=Primary, S=Support, C=Confirm, F=Final, B=Backup, E=End */
    int physical_start_slot;/* Physical time slot when transmission started */
    int valid;              /* Whether this transmission record is valid */
} Transmission;

/* Global variables */
Device devices[MAX_DEVICES];
Transmission current_transmissions[MAX_DEVICES];
int global_physical_time = 0;

/* Statistics structure */
typedef struct {
    int total_runs;
    int successful_elections;
    int consensus_failures;
    int min_id_election_failures;
    int incomplete_protocols;
} Statistics;

Statistics stats = {0};

/* Initialize simulation with random device power-on times */
void initialize_simulation(int run_id) {
	unsigned int seed = (unsigned int)(time(NULL) ^ (run_id * 12345));
    srand(seed);
    /* Initialize all devices */
    for (int i = 0; i < MAX_DEVICES; i++) {
        devices[i].id = i + 1;
        devices[i].power_on_time = -1; /* Not powered on */
        devices[i].internal_slot = 0;
        devices[i].candidate = 1;
        devices[i].my_leader = i + 1;
        devices[i].active = 0;
        devices[i].completed_phases = 0;
    }
    
    /* All devices power on randomly within 9.6 seconds after first device */
    int device_count = 1 + rand() % MAX_DEVICES; /* 1-32 devices */
    
    /* First device powers on at time 0 */
    int first_id = rand() % MAX_DEVICES;
    devices[first_id].power_on_time = 0;
    devices[first_id].active = 1;
    
    /* Other devices power on randomly within 9.6 seconds */
    for (int i = 1; i < device_count; i++) {
        int device_id;
        do {
            device_id = rand() % MAX_DEVICES;
        } while (devices[device_id].power_on_time != -1);
        
        devices[device_id].power_on_time = rand() % (POWER_ON_WINDOW + 1);
        devices[device_id].active = 1;
    }
}

/* Check if device should send in current phase and block */
int is_device_sending(int device_id, int phase, int block) {
    Device* dev = &devices[device_id];
    
    if (!dev->active || global_physical_time < dev->power_on_time) {
        return 0;
    }
    
    switch (phase) {
        case 0: 
            return 0; /* Phase 1: always receive */
        case 1: 
            return dev->candidate; /* Phase 2: candidates send */
        case 2: 
            return !dev->candidate; /* Phase 3: non-candidates send */
        case 3: 
            return 1; /* Phase 4: always send */
        case 4: /* Phase 5: strict backoff */
            if (dev->id == 1) {
                return 1; /* ID=1: send in all blocks */
            } else {
                return (block >= dev->id); /* Other IDs: send in blocks >= ID */
            }
        case 5: 
            return 1; /* Phase 6: always send */
        default: 
            return 0;
    }
}

/* Check if device should receive in current phase and block */
int is_device_receiving(int device_id, int phase, int block) {
    Device* dev = &devices[device_id];
    
    if (!dev->active || global_physical_time < dev->power_on_time) {
        return 0;
    }
    
    switch (phase) {
        case 0: 
            return 1;  /* Phase 1: always receive */
        case 1: 
            return !dev->candidate; /* Phase 2: non-candidates receive */
        case 2: 
            return dev->candidate;  /* Phase 3: candidates receive */
        case 3: 
            return 0; /* Phase 4: always send */
        case 4: /* Phase 5: strict backoff */
            if (dev->id == 1) {
                return 0; /* ID=1: never receive (always send) */
            } else {
                return (block < dev->id); /* Other IDs: receive in blocks < ID */
            }
        case 5: 
            return 0; /* Phase 6: always send */
        default: 
            return 1;
    }
}

/* Process one time slot for a single device */
void process_device_slot(int device_id) {
    Device* dev = &devices[device_id];
    
    /* Skip if device not active or not yet powered on */
    if (!dev->active || global_physical_time < dev->power_on_time) {
        return;
    }
    
    /* Calculate current phase and progress */
    int phase = dev->completed_phases;
    if (phase >= PHASE_COUNT) {
        return; /* Device has completed all phases */
    }
    
    int slot_in_phase = dev->internal_slot % SLOTS_PER_PHASE;
    int block = (slot_in_phase / SLOTS_PER_BLOCK) + 1; /* Block number 1-32 */
    
    /* If device is in sending state, record transmission */
    if (is_device_sending(device_id, phase, block)) {
        char msg_type;
        int send_id;
        
        switch (phase) {
            case 0: msg_type = 'P'; send_id = dev->id; break; /* Primary declaration */
            case 1: msg_type = 'S'; send_id = dev->my_leader; break; /* Support information */
            case 2: msg_type = 'C'; send_id = dev->my_leader; break; /* Confirmation information */
            case 3: 
                if (dev->my_leader == dev->id) {
                    msg_type = 'F'; send_id = dev->id; /* Final declaration */
                } else {
                    msg_type = 'B'; send_id = dev->my_leader; /* Backup support */
                }
                break;
            case 4: msg_type = 'E'; send_id = dev->my_leader; break; /* Final confirmation */
            default: return;
        }
        
        /* Store transmission using device_id as index */
        current_transmissions[device_id].sender_id = send_id;
        current_transmissions[device_id].msg_type = msg_type;
        current_transmissions[device_id].physical_start_slot = global_physical_time;
        current_transmissions[device_id].valid = 1;
    } else {
        /* Clear transmission record if device is not sending */
        current_transmissions[device_id].valid = 0;
    }
    
    /* Advance internal slot counter */
    dev->internal_slot++;
    
    /* Check if phase completed */
    if (dev->internal_slot % SLOTS_PER_PHASE == 0) {
        dev->completed_phases++;
    }
}

/* Process all communications in current time slot */
void process_communications() {
    /* Each device checks if in receiving state and processes received messages */
    for (int i = 0; i < MAX_DEVICES; i++) {
        Device* receiver = &devices[i];
        
        /* Skip if device not active, not powered on, or has completed all phases */
        if (!receiver->active || global_physical_time < receiver->power_on_time || 
            receiver->completed_phases >= PHASE_COUNT) {
            continue;
        }
        
        int phase = receiver->completed_phases;
        int slot_in_phase = receiver->internal_slot % SLOTS_PER_PHASE;
        int block = (slot_in_phase / SLOTS_PER_BLOCK) + 1;
        
        if (!is_device_receiving(i, phase, block)) {
            continue;
        }
        
        /* Process all transmission messages from other devices */
        for (int j = 0; j < MAX_DEVICES; j++) {
            if (i == j) continue; /* Skip self */
            
            Transmission* tx = &current_transmissions[j];
            
            /* Check if transmission is valid and from current time slot */
            if (!tx->valid || tx->physical_start_slot != global_physical_time) {
                continue;
            }
            
            /* Key: check if in same 100-slot block for reliable communication */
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

/* Run single simulation */
int run_single_simulation() {
    /* Reset global physical time for each simulation run */
    global_physical_time = 0;
    
    for (; global_physical_time < MAX_SIMULATION_SLOTS; global_physical_time++) {
        /* Clear transmission records for current time slot */
        for (int i = 0; i < MAX_DEVICES; i++) {
            current_transmissions[i].valid = 0;
        }
        
        /* Each device processes current time slot */
        for (int i = 0; i < MAX_DEVICES; i++) {
            process_device_slot(i);
        }
        
        /* Process communications */
        process_communications();
    }
    
    /* Check election results */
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
    
    /* Find elected leader */
    int elected_leader = -1;
    int max_votes = 0;
    for (int i = 1; i <= MAX_DEVICES; i++) {
        if (leader_votes[i] > max_votes) {
            max_votes = leader_votes[i];
            elected_leader = i;
        }
    }
    
    /* Update statistics */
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

/* Print final statistics */
void print_statistics() {
    printf("\n=== Simulation Statistics (%d runs) ===\n", SIMULATION_RUNS);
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
        printf("\nEXCELLENT: Over 90%% success rate\n");
    } else if (stats.successful_elections * 2 >= stats.total_runs) {
        printf("\nACCEPTABLE: Over 50%% success rate\n");
    } else {
        printf("\nPOOR: Less than 50%% success rate\n");
    }
}

/* Main function */
int main() {

    printf("Starting %d simulation runs...\n", SIMULATION_RUNS);
    
    for (int run = 0; run < SIMULATION_RUNS; run++) {
        initialize_simulation(run);
        run_single_simulation();
        
        /* Progress indicator */
        if ((run + 1) % 100 == 0) {
            printf("Completed %d/%d simulations...\n", run + 1, SIMULATION_RUNS);
        }
    }
    
    print_statistics();
    return 0;
}
