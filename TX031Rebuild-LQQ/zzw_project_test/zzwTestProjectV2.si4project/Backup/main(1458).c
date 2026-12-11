#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DEVICES 32
#define SLOTS_PER_PHASE 3200
#define PHASE_COUNT 6
#define SLOTS_PER_BLOCK 100
#define POWER_ON_WINDOW 19200

typedef struct {
    int id;
    int power_on_time;
    int is_active;
    int candidate;
    int my_leader;
} Device;

Device devices[MAX_DEVICES];

void initialize_simulation(int run_id) {
    unsigned int seed = (unsigned int)(time(NULL) ^ (run_id * 12345));
    srand(seed);
    
    for (int i = 0; i < MAX_DEVICES; i++) {
        devices[i].id = i + 1;
        devices[i].power_on_time = -1;
        devices[i].is_active = 0;
        devices[i].candidate = 1;
        devices[i].my_leader = i + 1;
    }
    
    int device_count = 1 + rand() % MAX_DEVICES;
    int first_id = rand() % MAX_DEVICES;
    devices[first_id].power_on_time = 0;
    devices[first_id].is_active = 1;
    
    for (int i = 1; i < device_count; i++) {
        int device_id;
        do {
            device_id = rand() % MAX_DEVICES;
        } while (devices[device_id].power_on_time != -1);
        
        int power_on_time = rand() % (POWER_ON_WINDOW + 1);
        devices[device_id].power_on_time = power_on_time;
        devices[device_id].is_active = (power_on_time <= POWER_ON_WINDOW);
        
        if (!devices[device_id].is_active) {
            devices[device_id].candidate = 0;
            devices[device_id].my_leader = 1;
        }
    }
    
    printf("\n=== Simulation Run %d ===\n", run_id + 1);
    printf("Active devices: ");
    for (int i = 0; i < MAX_DEVICES; i++) {
        if (devices[i].is_active) {
            printf("ID=%d(PowerOn=%.3fs) ", devices[i].id, devices[i].power_on_time * 0.0005);
        }
    }
    printf("\n");
}

void run_single_simulation(int run_id) {
    printf("\nProtocol execution:\n");
    
    // Execute protocol for each active device in power-on order
    for (int time_offset = 0; time_offset <= POWER_ON_WINDOW; time_offset++) {
        for (int i = 0; i < MAX_DEVICES; i++) {
            if (devices[i].is_active && devices[i].power_on_time == time_offset) {
                execute_device_protocol(i);
            }
        }
    }
    
    // Analyze results
    printf("\nElection result:\n");
    int candidate_count = 0;
    int elected_leader = -1;
    
    for (int i = 0; i < MAX_DEVICES; i++) {
        if (devices[i].is_active && devices[i].candidate) {
            candidate_count++;
            elected_leader = devices[i].id;
            printf("  Candidate: ID=%d\n", devices[i].id);
        }
    }
    
    if (candidate_count == 1) {
        printf("? SUCCESS: Leader ID=%d elected\n", elected_leader);
    } else {
        printf("? FAILED: %d candidates remain\n", candidate_count);
    }
}

int main() {
    int total_runs = 10;
    int success_count = 0;
    
    printf("Starting %d simulation runs...\n", total_runs);
    
    for (int run = 0; run < total_runs; run++) {
        initialize_simulation(run);
        run_single_simulation(run);
        
        // Count success
        int candidate_count = 0;
        for (int i = 0; i < MAX_DEVICES; i++) {
            if (devices[i].is_active && devices[i].candidate) {
                candidate_count++;
            }
        }
        if (candidate_count == 1) {
            success_count++;
        }
        
        if ((run + 1) % 5 == 0) {
            printf("\nProgress: %d/%d, Success: %d/%.1f%%\n", 
                   run + 1, total_runs, success_count, (success_count * 100.0) / (run + 1));
        }
    }
    
    printf("\n=== Final ===\n");
    printf("Runs: %d, Success: %d (%.1f%%)\n", 
           total_runs, success_count, (success_count * 100.0) / total_runs);
    
    return 0;
}
