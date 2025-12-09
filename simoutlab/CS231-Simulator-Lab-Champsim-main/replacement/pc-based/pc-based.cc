#include <algorithm>
#include <iterator>
#include <map>

#include "cache.h"
#include "util.h"

std::map<uint16_t,uint8_t> ctr;

void CACHE::initialize_replacement() {
  ctr.clear();
}

// find replacement victim
uint32_t CACHE::find_victim(uint32_t cpu, uint64_t instr_id, uint32_t set, const BLOCK* current_set, uint64_t ip, uint64_t full_addr, uint32_t type)
{
  uint8_t minm=255;
  int victim=0;
  for(int i=0; i < NUM_WAY; i++){
    uint16_t addresss=this->block[set*NUM_WAY + i].ip & 0xFFFF;
    uint8_t cnt =ctr[addresss];
    if(cnt <minm){
        minm = cnt;
        victim=i;
    }
  }
  return victim;
}

// called on every cache hit and cache fill
void CACHE::update_replacement_state(uint32_t cpu, uint32_t set, uint32_t way, uint64_t full_addr, uint64_t ip, uint64_t victim_addr, uint32_t type, uint8_t hit)
{
    uint16_t hmm=this->block[set*NUM_WAY + way].ip & 0xFFFF;
    if(hit){
        if(ctr[hmm]< 255) ctr[hmm]++;
    }
    else{
        if(ctr[hmm] >0) ctr[hmm]--;
    }
}

void CACHE::replacement_final_stats() {}