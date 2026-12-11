/*
 * zhaorunsen
 * route_table
 *
 */
#include <hm_IAR_route.h>
#include "mac_task_init.h"
#include "main.h"
#include "ap_getcmd.h"
//#include <stdbool.h>
#include <vxWorks.h> 

NeighborTable neighbor_table;
RoutingTable routing_table;
UpdateDecisionState pending_route_table;

extern node_time_para new_time;
extern AP_para_downlink ap_para_downlink;
//u8 test_ADD[50] = 0;
u32 test_route_num = 0;
/*
 * 初始化路由表、邻节点表
 */
void init_routing_tables(uint8_t self_id)
{
	int route_i = 0;

    memset(&routing_table, 0, sizeof(RoutingTable));
    routing_table.self_id = self_id;

	routing_table.entries[route_i].dest_id = my_node_para.my_node_id;
	routing_table.entries[route_i].next_hop = 0;
	routing_table.entries[route_i].hop_count = 0;
	routing_table.entries[route_i].seq_num = 0;
	routing_table.entries[route_i].is_valid = 1;
	routing_table.route_num  = routing_table.route_num  + 1;


}

void init_neighbor_table(uint8_t self_id)
{
	memset(&neighbor_table, 0, sizeof(NeighborTable));
}

void init_cluster_neighbor_list(uint8_t self_id)
{
}


void add_route(uint8_t dest_id, uint8_t next_hop, uint16_t seq_num, uint8_t hop_count)
{
	int i;
    if (dest_id >= MAX_NODES) return;
    
    //AOM_DebugInfo("add_route:dest_id=%d\n", dest_id);
    //AOM_DebugInfo("add_route:next_hop=%d\n", next_hop);
    //AOM_DebugInfo("add_route:seq_num=%d\n", seq_num);
    //AOM_DebugInfo("add_route:hop_count=%d\n", hop_count);
    
    RoutingEntry* existing_entry = NULL;
    int free_index = -1;
    
    for (i = 0; i < 50; i++) 
    {
        RoutingEntry* entry = &routing_table.entries[i];
        
        if (entry->dest_id == dest_id) 
        {
            existing_entry = entry;
            //AOM_DebugInfo("add_route:i=%d\n", i);
            break;
        }
        
        if (free_index == -1 && entry->is_valid == 0) 
        {
        	//AOM_DebugInfo("add_route:free_index=%d\n", free_index);
            free_index = i;
            break;
        }
    }
    
    if (existing_entry != NULL) 
    {
        //AOM_DebugInfo("update_route:entry->seq_num=%d\n", existing_entry->seq_num);
        
        if (seq_num > existing_entry->seq_num || (seq_num == existing_entry->seq_num && hop_count < existing_entry->hop_count))
        {
        	
            if(dest_id == next_hop)
            {
            	
            	existing_entry->next_hop = dest_id;
            	existing_entry->hop_count = 1;
            	existing_entry->seq_num = seq_num;
            	existing_entry->is_valid = 1;


            }
            else if(dest_id == my_node_para.my_node_id)
            {
            	
            	existing_entry->next_hop = my_node_para.my_node_id;
            	existing_entry->hop_count = 0;
                existing_entry->seq_num = seq_num;
                existing_entry->is_valid = 1;
            }
            else
            {
            	//待补充
            	existing_entry->next_hop = next_hop;
            	existing_entry->hop_count = routing_table.entries[next_hop -1].hop_count + hop_count;
            	existing_entry->seq_num = seq_num;
            	existing_entry->is_valid = 1;
            }
        	
        	
            
            if (my_node_para.my_node_state == DT_state) 
            {
                existing_entry->last_update = new_time.superframe_number * 200 + new_time.slot_number;
            }
        }
    } 
    else 
    {
        int target_index = (free_index != -1) ? free_index : routing_table.route_num;
        
        if (target_index >= 50) 
        {
            //AOM_DebugInfo("Routing table full, cannot add new entry\n");
            return;
        }
        
        RoutingEntry* new_entry = &routing_table.entries[target_index];
        new_entry->dest_id = dest_id;
        new_entry->next_hop = next_hop;
        new_entry->seq_num = seq_num;
        new_entry->hop_count = hop_count;
        new_entry->is_valid = 1;
        
        if (my_node_para.my_node_state == DT_state) 
        {
            new_entry->last_update = new_time.superframe_number * 200 + new_time.slot_number;
        }
//        test_ADD[routing_table.route_num -1] = dest_id;//0-1
        routing_table.route_num ++;
        test_route_num = routing_table.route_num;
        
        //AOM_DebugInfo("Add routing_table.route_num %d\n", routing_table.route_num);
    }
}


void delete_route(uint8_t dest_id)
{
	int i;
    if (dest_id >= MAX_NODES)
	{
    	return;
	}

    for (i = 0; i < 50; i++) 
     {
         RoutingEntry* entry = &routing_table.entries[i];
         
         
         if (entry->dest_id == dest_id) 
         {
			 entry->seq_num = entry->seq_num + 1;
			 entry->is_valid = false;
			 routing_table.route_num = routing_table.route_num - 1;
             //AOM_DebugInfo("delete_route:i=%d\n", i);
             break;
         }
     }
}



void update_route(uint8_t dest_id, uint8_t next_hop, uint16_t seq_num, uint8_t hop_count)
{
    if (dest_id >= MAX_NODES)
	{
    	return;
	}

    RoutingEntry* entry = &routing_table.entries[dest_id - 1];

	//AOM_DebugInfo("update_route:dest_id=%d\n",dest_id);
	
    if ((seq_num > entry->seq_num)&&(seq_num % 2 == 0))
    {
        if(dest_id == next_hop)
        {
        	entry->next_hop = dest_id;
        	entry->hop_count = 1;
        	entry->seq_num = seq_num;
        	entry->is_valid = true;
        }
        else if(dest_id == my_node_para.my_node_id)
        {
        	entry->next_hop = my_node_para.my_node_id;
        	entry->hop_count = 0;
        	entry->seq_num = seq_num;
        	entry->is_valid = true;
        }
        else
        {
        	entry->next_hop = next_hop;
        	entry->hop_count = routing_table.entries[next_hop -1].hop_count + hop_count;
        	entry->seq_num = seq_num;
        	entry->is_valid = true;
        }

    	//AOM_DebugInfo("update_route:seq_num=%d\n",seq_num);
    	//AOM_DebugInfo("update_route:entry->seq_num=%d\n",entry->seq_num);
        if(my_node_para.my_node_state == DT_state)
        {
        	entry->last_update = new_time.superframe_number * 1 + new_time.slot_number * 0.0005;
        	//AOM_DebugInfo("update_route:entry->last_update=%f\n",entry->last_update);
        }
        recieve_routing_table_change_for_trans(entry);
    }
    else if(seq_num == entry->seq_num && hop_count < entry->hop_count && (seq_num % 2 == 0))
    {
		entry->hop_count = 1 + hop_count;
		entry->last_update = new_time.superframe_number * 1 + new_time.slot_number * 0.0005;
    	//AOM_DebugInfo("update_route:seq_num=%d\n",seq_num);
    	//AOM_DebugInfo("update_route:entry->seq_num=%d\n",entry->seq_num);
        if(my_node_para.my_node_state == DT_state)
        {
        	entry->last_update = new_time.superframe_number * 1 + new_time.slot_number * 0.0005;
        	//AOM_DebugInfo("update_route:entry->last_update=%f\n",entry->last_update);
        }
        recieve_routing_table_change_for_trans(entry);
    }
    else
    {
        if(my_node_para.my_node_state == DT_state)
        {
        	//AOM_DebugInfo("update_route:seq_num=%d\n",seq_num);
        	//AOM_DebugInfo("update_route:entry->seq_num=%d\n",entry->seq_num);
        	entry->last_update = new_time.superframe_number * 1 + new_time.slot_number * 0.0005;
        	//AOM_DebugInfo("update_route:entry->last_update=%f\n",entry->last_update);
        }
    }
}


void check_link_timeout()
{
	int i_check_link_timeout;
	
    float current_slot = new_time.superframe_number * 1+new_time.slot_number * 0.0005;
    //AOM_DebugInfo("check_link_timeout:routing_table.entries[i_check_link_timeout].last_update=%f\n",routing_table.entries[i_check_link_timeout].last_update);
    //AOM_DebugInfo("check_link_timeout:current_slot=%f\n",current_slot);
    for (i_check_link_timeout = 0; i_check_link_timeout < 32; i_check_link_timeout++)
    {
    	//AOM_DebugInfo("check_link_timeout:routing_table.entries[i_check_link_timeout].dest_id=%d\n",routing_table.entries[i_check_link_timeout].dest_id);
    	//AOM_DebugInfo("check_link_timeout:routing_table.entries[i_check_link_timeout].is_valid=%d\n",routing_table.entries[i_check_link_timeout].is_valid);
    
    	if((routing_table.entries[i_check_link_timeout].dest_id != my_node_para.my_node_id)&&(routing_table.entries[i_check_link_timeout].is_valid == true))
    	{
			if ((current_slot - routing_table.entries[i_check_link_timeout].last_update) >= 3)
			{
				routing_table.entries[i_check_link_timeout].hop_count = INVALID_HOPS;
				routing_table.entries[i_check_link_timeout].seq_num++;
				routing_table.entries[i_check_link_timeout].is_valid = RNB;

			    routing_table.entries[my_node_para.my_node_id - 1].seq_num = routing_table.entries[my_node_para.my_node_id - 1].seq_num + 2;
			}
			check_routing_table_for_updates(&routing_table.entries[i_check_link_timeout]);
    	}
    }

    if(pending_route_table.update_flag == 3)
    {
    	pending_route_table.update_flag = true;
    }
}


void check_routing_table_for_updates(RoutingEntry *entry)
{
	uint8_t hop_changed_to_invalid;
	uint8_t seq_became_odd;
	uint8_t invalid_node_id;
	uint8_t next_hop_changed;
	uint8_t quit_net_valid;

	RoutingEntry *entry_updata = entry;

	hop_changed_to_invalid = entry_updata->hop_count == INVALID_HOPS;
	seq_became_odd = entry_updata->seq_num % 2 == 1;
	invalid_node_id = (entry_updata->dest_id >= MAX_NODES);
	quit_net_valid = ap_para_downlink.quit_net;

	if (hop_changed_to_invalid || seq_became_odd || invalid_node_id)
	{
		pending_route_table.update_flag = true;
		pending_route_table.pending.count ++;
		pending_route_table.pending.WAIT_updata_entries[pending_route_table.pending.count].dest_id = entry_updata->dest_id;
		pending_route_table.pending.WAIT_updata_entries[pending_route_table.pending.count].next_hop = entry_updata->next_hop;
		pending_route_table.pending.WAIT_updata_entries[pending_route_table.pending.count].hop_count = entry_updata->hop_count;
		pending_route_table.pending.WAIT_updata_entries[pending_route_table.pending.count].seq_num = entry_updata->seq_num;
	}

	if(quit_net_valid == 1)
	{
		pending_route_table.update_flag = 2;
	}
}


void recieve_routing_table_change_for_trans(RoutingEntry *entry)
{
	RoutingEntry *entry_updata = entry;

	pending_route_table.update_flag = 3;
	pending_route_table.pending.count ++;
	pending_route_table.pending.WAIT_updata_entries[pending_route_table.pending.count].dest_id = entry_updata->dest_id;
	pending_route_table.pending.WAIT_updata_entries[pending_route_table.pending.count].next_hop = entry_updata->next_hop;
	pending_route_table.pending.WAIT_updata_entries[pending_route_table.pending.count].hop_count = entry_updata->hop_count;
	pending_route_table.pending.WAIT_updata_entries[pending_route_table.pending.count].seq_num = entry_updata->seq_num;
}


uint8_t route_lookup(uint8_t data_dest_addr)
{
	int i;
    if (data_dest_addr >= MAX_NODES)
    {
        return INVALID_NEXT_HOP;
    }


    for ( i = 0; i < 50; i++)
     {
         RoutingEntry* entry = &routing_table.entries[i];
         if( (entry->dest_id == data_dest_addr)&&(entry->is_valid == 1))
         {
        	 return entry->next_hop;
         }
     }

    return INVALID_NEXT_HOP;
}


int add_neighbor(uint8_t node_id,uint8_t link_status,uint8_t link_quality)
{
	uint16_t seq_num;
	//AOM_DebugInfo("1.neighbor_table.Neighber_count = %d\n",neighbor_table.Neighber_count);
	if (neighbor_table.Neighber_count >= MAX_NODES - 1)
	{
		return false;
	}
	
	if (neighbor_table.entries[node_id - 1].is_valid == 1) 
	{
		neighbor_table.entries[node_id - 1].link_quality = link_quality;
		neighbor_table.entries[node_id - 1].link_status = link_status;
		neighbor_table.entries[node_id - 1].is_valid = 1;
		
		if (neighbor_table.entries[node_id - 1].link_status == SYM)
		{
		  //AOM_DebugInfo("add_route\n");
		  seq_num = routing_table.entries[node_id - 1].seq_num + 0x0002;
		  add_route(node_id, node_id, seq_num, 1);
		}
		return true;
	}
	
	if (neighbor_table.Neighber_count >= (MAX_NODES - 1)) 
	{
	return false;  
	}
	
	neighbor_table.entries[node_id-1].node_id = node_id;
	neighbor_table.entries[node_id-1].link_quality = link_quality;
	neighbor_table.entries[node_id-1].link_status = link_status;
	neighbor_table.entries[node_id-1].is_valid = 1;    
	neighbor_table.Neighber_count ++;
	
	//AOM_DebugInfo("neighbor_table.Neighber_count=%d\n",neighbor_table.Neighber_count);
	if (neighbor_table.entries[node_id - 1].link_status == SYM)
	{
		//AOM_DebugInfo("add_route\n");
		seq_num = routing_table.entries[node_id -1].seq_num + 0x0002;
		add_route(node_id, node_id, seq_num, 1);
	}
	
	//AOM_DebugInfo("3.neighbor_table.Neighber_count = %d\n",neighbor_table.Neighber_count);
	return true;
}


void age_neighbor_table(NeighborTable *table) 
{
	int i;
    for ( i = 0; i < table->Neighber_count; i++) 
    {
        if (table->entries[i].is_valid) {
            if (table->entries[i].link_quality > 10) {
                table->entries[i].link_quality -= 5;
            } else {
                table->entries[i].is_valid = 0;
            }
            
            table->entries[i].link_status = 0;
        }
    }
}



int remove_neighbor(uint8_t node_id)
{
	if (neighbor_table.entries[node_id - 1].node_id == node_id)
	{
		memset(&neighbor_table.entries[node_id - 1], 0, sizeof(NeighborEntry));
		neighbor_table.Neighber_count--;
		return true;
	}
    return false;
}


int find_neighbor(uint8_t node_id)
{
	int i;
    for ( i = 0; i < neighbor_table.Neighber_count; i++)
    {
        if (neighbor_table.entries[i].node_id == node_id)
        {
            return neighbor_table.entries[i].node_id;
        }
    }
    return NULL;
}


static int compare_routing_entries(const void* a, const void* b)
{
    const RoutingEntry* entryA = (const RoutingEntry*)a;
    const RoutingEntry* entryB = (const RoutingEntry*)b;
    
    if (entryA->is_valid && !entryB->is_valid) return -1;
    if (!entryA->is_valid && entryB->is_valid) return 1;
    if (!entryA->is_valid && !entryB->is_valid) return 0;
    
    return entryA->dest_id - entryB->dest_id;
}


void sort_routing_table() 
{
    RoutingEntry temp_table[50];
    int valid_count = 0;
    int i;
    
    
    for ( i = 0; i < 50; i++) 
    {
        if (routing_table.entries[i].is_valid) 
        {
            temp_table[valid_count++] = routing_table.entries[i];
        }
    }
    
//    bool swapped;
    BOOL swapped = FALSE; 
    do {
//        swapped = false;
        for ( i = 0; i < valid_count - 1; i++) 
        {
            if (temp_table[i].dest_id > temp_table[i+1].dest_id) {
                RoutingEntry temp = temp_table[i];
                temp_table[i] = temp_table[i+1];
                temp_table[i+1] = temp;
                swapped = TRUE;
            }
        }
    } while (swapped);
    
    int index = 0;
    for ( i = 0; i < valid_count; i++) 
    {
        routing_table.entries[index++] = temp_table[i];
    }
    
    for ( i = 0; i < 50; i++) 
    {
        if (!routing_table.entries[i].is_valid && index < 50) {
            routing_table.entries[index++] = routing_table.entries[i];
        }
    }

}


