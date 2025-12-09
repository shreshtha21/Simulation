#include <algorithm>
#include <iterator>
#include <map>
#include <cstdlib>
#include <cstdint>

#include "cache.h"
#include "util.h"

std::map<CACHE*, std::vector<uint32_t>> rripbits;

void CACHE::initialize_replacement() {
  rripbits[this] = std::vector<uint32_t>(NUM_SET * NUM_WAY);
  for (uint32_t i = 0; i < NUM_SET * NUM_WAY; i++) {
    rripbits[this][i] =1; 
  }
}

// find replacement victim
uint32_t CACHE::find_victim(uint32_t cpu, uint64_t instr_id, uint32_t set,
                            const BLOCK* current_set, uint64_t ip, uint64_t full_addr, uint32_t type)
{
  std::vector<uint32_t> cand;
  for (uint32_t i = 0; i < NUM_WAY; i++) {
    if(rripbits[this][set *NUM_WAY + i] ==0) cand.push_back(i);
  }

  if(cand.empty()){
    uint32_t minVal=8;
    for(uint32_t i=0; i<NUM_WAY; i++){
      minVal =std::min(minVal, rripbits[this][set*NUM_WAY + i]);
    }

    for(uint32_t i=0; i<NUM_WAY;i++){
      rripbits[this][set*NUM_WAY + i] -=minVal;
    }

    for(uint32_t i=0; i<NUM_WAY;i++){
      if(rripbits[this][set*NUM_WAY + i] ==0) cand.push_back(i);
    }
  }

  uint32_t victim=cand[rand() %cand.size()];
  return victim;
}

// called on every cache hit and cache fill
void CACHE::update_replacement_state(uint32_t cpu, uint32_t set, uint32_t way,
                                     uint64_t full_addr, uint64_t ip, uint64_t victim_addr,
                                     uint32_t type, uint8_t hit)
{
  if(hit && type == WRITEBACK){
    return;
  }

  uint32_t idx= set*NUM_WAY + way;

  if(hit) rripbits[this][idx]=7;
  else rripbits[this][idx]=1;
}

void CACHE::replacement_final_stats() {}
