/*
 * zhaorunsen
 * route_table
 *
 */

#ifndef hm_route_h
#define hm_route_h

#include "commonvx.h"
#include "main.h"
#include "stdint.h"

#define INVALID_HOPS 255
#define RNB          2                  
#define MAX_UPDATE_ENTRIES 31


#define A_ASYM       0	//未知
#define B_ASYM       1 
#define SYM          2 
#define INVALID_NEXT_HOP 0xFF




typedef struct {
    uint8_t node_id;         
    uint8_t link_quality;    
    uint8_t link_status;  
    uint8_t is_valid;     
} NeighborEntry;


typedef struct {
    NeighborEntry entries[MAX_NODES - 1];  
    uint8_t Neighber_count;          
} NeighborTable;


typedef struct {
    uint8_t dest_id;        
    uint8_t next_hop;       
    uint16_t seq_num;       
    uint8_t hop_count;      
    uint8_t is_valid;       
    uint8_t back_sure;
    float last_update;    
} RoutingEntry;


typedef struct {
    RoutingEntry entries[50];  
    uint8_t self_id;        
    uint8_t route_num; 
} RoutingTable;


typedef struct {

	uint8_t dest_id;     
    uint8_t next_hop;      
    uint8_t hop_count;      
    uint8_t seq_num;       
    //4B
} Route_table;



typedef struct {
	Route_table WAIT_updata_entries[MAX_UPDATE_ENTRIES]; 
    uint8_t count;                            
} PendingUpdates;


typedef struct {
    PendingUpdates pending;      
    uint8_t update_flag;            
} UpdateDecisionState;































/*
 * 函数定义
 */
void init_routing_tables(uint8_t self_id);
void init_neighbor_table(uint8_t self_id);
void init_cluster_neighbor_list(uint8_t self_id);



int add_neighbor(uint8_t node_id,uint8_t link_status,uint8_t link_quality);
int add_neighbor_gps(uint8_t node_id, float x,float y,float z,uint8_t beam);
int update_beam_neighbor(uint8_t node_id, uint8_t tx_beam, uint8_t rx_beam, uint8_t quality);
int beam_gps_design(uint8_t node_id, float x,float y,float z);
int update_gps_neighbor(uint8_t node_id, float x, float y, float z);
int remove_neighbor(uint8_t node_id);
int find_neighbor(uint8_t node_id);
void sort_routing_table();
static int compare_routing_entries(const void* a, const void* b);
void update_beam_quality(uint8_t neighbor_id, uint8_t tx_beam, uint8_t rx_beam, uint8_t quality);
uint8_t get_best_tx_beam(uint8_t neighbor_id);


void update_route(uint8_t dest_id, uint8_t next_hop, uint16_t seq_num, uint8_t hop_count);
uint8_t route_lookup(uint8_t data_dest_addr);
void recieve_routing_table_change_for_trans(RoutingEntry *entry);
void check_routing_table_for_updates(RoutingEntry *entry);
void check_link_timeout();
void delete_route(uint8_t dest_id, uint8_t next_hop, uint16_t seq_num, uint8_t hop_count);
void add_route(uint8_t dest_id, uint8_t next_hop, uint16_t seq_num, uint8_t hop_count);




#endif /*hm_route_h*/
