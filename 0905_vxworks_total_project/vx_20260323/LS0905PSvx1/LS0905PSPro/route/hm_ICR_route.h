/*
 * zhaorunsen
 * route_table
 *
 */

#ifndef hm_ICR_route_h
#define hm_ICR_route_h

#include "commonvx.h"
#include "main.h"
#include "commen.h"






typedef struct {
    uint8_t cluster_id;            
    uint8_t cluster_head_id;       
    uint8_t GW_Node_id;			   
    
    uint8_t link_quality;           
    uint8_t hop_count;              
    uint32_t last_updated;          
    
    
    
    uint32_t next_hop_cluster_id;    
    uint16_t sender_lifetime;         
    uint16_t sync_time;         
} AdjacentClusterEntry;


typedef struct {
    AdjacentClusterEntry entries[MAX_ADJACENT_CLUSTERS];  
    uint8_t cluster_count;           
} InterClusterNeighborTable;


typedef struct {
    uint8_t GW_Node_id;			   
    uint8_t hop_count;              
} GW_Node_infor;


typedef struct {
    uint8_t cluster_id;            
    uint8_t cluster_head_id;       
    GW_Node_infor GW_node_inf[10];			   
    uint8_t GW_num;					
    uint8_t selected_gw_id; 
} CH_infor;



typedef struct {
    CH_infor C_infor[MAX_ADJACENT_CLUSTERS];  
    uint8_t CH_cnt;           
} ICN_Table;

int add_or_update_cluster_head(uint8_t sender_id,
                               uint8_t cluster_head_id,
                               uint8_t link_quality,        
                               uint16_t sender_lifetime, 
                               uint16_t sync_time);
u8 elect_cluster_head(u8 candidate1, u8 candidate2, u16 sendnode_lifetime, u16 parid_lifetime);
void expire_old_entries(InterClusterNeighborTable *table, 
                        uint32_t current_timestamp, 
                        uint32_t expiration_time);
int find_cluster_entry(uint8_t cluster_head_id);
void update_cluster_transition_time(u8 cluster_head, u32 transition_time);
int GatherNeighborClusters( uint8_t sender_id,
        					uint8_t CH_id,
							uint8_t hop_count);
void select_gateways(ICN_Table *icn_table);

#endif /*hm_ICR_route_h*/
