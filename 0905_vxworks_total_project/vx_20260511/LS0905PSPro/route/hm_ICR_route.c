/*
 * Author: zhaorunsen
 * Created: 2025-09-05
 * Description: 路由表管理模块，包括邻簇信息维护、簇首选举、网关选择等功能。
 *              Inter-Cluster Routing (ICR) implementation for wireless sensor networks.
 * 
 * Copyright (c) 2025 zhaorunsen. All rights reserved.
 */
#include <hm_ICR_route.h>
#include "mac_task_init.h"
#include "main.h"
#include "ap_getcmd.h"

InterClusterNeighborTable cluster_list;
ICN_Table CH_ICN_table;
uint8_t gw_usage_count[200] = {0};


int add_or_update_cluster_head(uint8_t sender_id,
                               uint8_t cluster_head_id,
                               uint8_t link_quality,        
                               uint16_t sender_lifetime, 
                               uint16_t sync_time)
{
	uint8_t hop_count;
	uint8_t next_hop_node_id;
	int i;
	
    if (link_quality > 100) return -2;
    
    next_hop_node_id = sender_id;
    if(sender_id == cluster_head_id)
    {
    	hop_count = 1;
    }
    else if(sender_id != cluster_head_id)
    {
    	hop_count = 2;
    }
    
    for ( i = 0; i < cluster_list.cluster_count; i++) 
    {
        if ((cluster_list.entries[i].cluster_head_id == cluster_head_id)&&(hop_count < cluster_list.entries[i].hop_count))
        {
        	cluster_list.entries[i].link_quality = link_quality;
            cluster_list.entries[i].hop_count = hop_count;
            cluster_list.entries[i].next_hop_cluster_id = next_hop_node_id;
            cluster_list.entries[i].sender_lifetime = sender_lifetime;
            cluster_list.entries[i].sync_time = 1250 - sender_lifetime + 3;
            cluster_list.entries[i].GW_Node_id = my_node_para.my_node_id;
            return 0;
        }
    }
    
    if (cluster_list.cluster_count < MAX_ADJACENT_CLUSTERS) 
    {
        AdjacentClusterEntry *new_entry = &cluster_list.entries[cluster_list.cluster_count];
       
        new_entry->cluster_head_id = cluster_head_id;
        new_entry->link_quality = link_quality;
        new_entry->hop_count = hop_count;
        new_entry->next_hop_cluster_id = next_hop_node_id;
        new_entry->sender_lifetime = sender_lifetime;
        new_entry->sync_time = 1250 - sender_lifetime + 3;
        new_entry->GW_Node_id = my_node_para.my_node_id;
        cluster_list.cluster_count++;
        return 1;
    }
}


void expire_old_entries(InterClusterNeighborTable *table, 
                        uint32_t current_timestamp, 
                        uint32_t expiration_time)
{
    int write_index = 0;
    int i;
    for ( i = 0; i < table->cluster_count; i++) {
        if ((current_timestamp - table->entries[i].last_updated) > expiration_time) {
            continue;
        }
        
        if (write_index != i) {
            memcpy(&table->entries[write_index], &table->entries[i], sizeof(AdjacentClusterEntry));
        }
        write_index++;
    }
    
    table->cluster_count = write_index;
}


int find_cluster_entry(uint8_t cluster_head_id)
{
	int i;
    for ( i = 0; i < CH_ICN_table.CH_cnt; i++) 
    {
        if (CH_ICN_table.C_infor[i].cluster_head_id == cluster_head_id) 
        {
            return 1;
        }
    }
    return NULL;
}


u8 elect_cluster_head(u8 candidate1, u8 candidate2, u16 sendnode_lifetime, u16 parid_lifetime)
{
    u8 node;
    //AOM_DebugInfo("[elect_cluster_head] sendnode_lifetime %d\n",sendnode_lifetime);
    //AOM_DebugInfo("[elect_cluster_head] parid_lifetime %d\n",parid_lifetime);
    if((sendnode_lifetime + 3)> parid_lifetime)
    {
    	node = candidate1;
    }
    else
    {
    	node = candidate2;
    }
    //AOM_DebugInfo("[elect_cluster_head] node %d\n",node);
   return node;
}


int GatherNeighborClusters(uint8_t sender_id, uint8_t CH_id, uint8_t hop_count) 
{    
	int i;
    for ( i = 0; i < CH_ICN_table.CH_cnt; i++) 
    {
        if ((CH_ICN_table.C_infor[i].cluster_head_id == CH_id) && 
            (CH_ICN_table.C_infor[i].GW_num < MAX_ROLE_GATEWAY))
        {
            int idx = CH_ICN_table.C_infor[i].GW_num;
            
            CH_ICN_table.C_infor[i].GW_node_inf[idx].GW_Node_id = sender_id;
            CH_ICN_table.C_infor[i].GW_node_inf[idx].hop_count = hop_count;
            
            CH_ICN_table.C_infor[i].GW_num++;
            
            return 1;
        }
    }
    
    if (CH_ICN_table.CH_cnt < MAX_ADJACENT_CLUSTERS) 
    {
        int idx = CH_ICN_table.CH_cnt;
        CH_infor *new_entry = &CH_ICN_table.C_infor[idx];
        
        new_entry->cluster_head_id = CH_id;
        new_entry->GW_num = 0;
        
        new_entry->GW_node_inf[0].GW_Node_id = sender_id;
        new_entry->GW_node_inf[0].hop_count = hop_count;
        new_entry->GW_num = 1;
        
        CH_ICN_table.CH_cnt++;
        return 1;
    }
    
    return 0;
}


void select_gateways(ICN_Table *icn_table) 
{
	uint8_t i;
	uint8_t j;
	uint8_t current_usage;
	uint8_t selected_gw_id;
    for ( i = 0; i < icn_table->CH_cnt; i++) 
    {
        CH_infor *cluster = &icn_table->C_infor[i];
        uint8_t best_gw_index = 0;
        uint8_t min_usage = 0xFF;
        uint8_t min_hop = 0xFF;

        for ( j = 0; j < cluster->GW_num; j++) 
        {
            GW_Node_infor *gw = &cluster->GW_node_inf[j];
            current_usage = gw_usage_count[gw->GW_Node_id];

            if (current_usage < min_usage) 
            {
                min_usage = current_usage;
                min_hop = gw->hop_count;
                best_gw_index = j;
            } 
            else if (current_usage == min_usage && gw->hop_count < min_hop) {
                min_hop = gw->hop_count;
                best_gw_index = j;
            }
        }

        selected_gw_id = cluster->GW_node_inf[best_gw_index].GW_Node_id;
        
        gw_usage_count[selected_gw_id]++;
        
        icn_table->C_infor[i].selected_gw_id = selected_gw_id;
    }
}
