#include <map>
#include <vector>

#include "cache.h"

#define maxRRPV 3

// TODO 1 Task 1: define a structure here that holds one RRPV for every block of the cache
std::map<CACHE*, std::vector<std::vector<uint32_t>>> rrpvTable;

// called once before the simulation starts
void CACHE::initialize_replacement()
{
  // TODO 2 Task 1: give every block its starting RRPV
  rrpvTable[this] = std::vector<std::vector<uint32_t>>(NUM_SET,std::vector<uint32_t>(NUM_WAY,maxRRPV));
}

// called when the set is full: return the way to evict
uint32_t CACHE::find_victim(uint32_t cpu, uint64_t instr_id, uint32_t set, const BLOCK* current_set, uint64_t ip, uint64_t full_addr, uint32_t type)
{
  // TODO 3 Task 1: victim selection logic
  while (true) //i gguess we need this to keep aging the given set
  {
    for(uint32_t way=0;way<NUM_WAY;way++)
      if(rrpvTable[this][set][way]==maxRRPV) return way;
    
    for(uint32_t way=0;way<NUM_WAY;way++)
      rrpvTable[this][set][way]++;
  }
  
  assert(false);

  return 0;
}

// called on every hit (hit = 1) and every fill (hit = 0) of the block in (set, way)
void CACHE::update_replacement_state(uint32_t cpu, uint32_t set, uint32_t way, uint64_t full_addr, uint64_t ip, uint64_t victim_addr, uint32_t type,
                                     uint8_t hit)
{
  // TODO 4 Task 1: promotion and insertion logic; handle writebacks as well
  if(hit && type == WRITEBACK)
    return;

  if(hit){
    rrpvTable[this][set][way]=0;
  }
  else if(type==WRITEBACK)
    rrpvTable[this][set][way] = maxRRPV;
  else
    rrpvTable[this][set][way] = maxRRPV-1;
  
  
}

void CACHE::replacement_final_stats() {}
