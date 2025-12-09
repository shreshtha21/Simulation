#include <algorithm>
#include <iterator>
#include <map>
#include <cstdlib>
#include <cstdint>

#include "cache.h"
#include "util.h"

std::map<CACHE*, std::vector<uint32_t>> plruBits;

void CACHE::initialize_replacement()
{
  plruBits[this] = std::vector<uint32_t>(NUM_SET * NUM_WAY);
  for(int i=0; i < NUM_SET*NUM_WAY;i++){
    plruBits[this][i]=0;
  }
}

// find replacement victim
uint32_t CACHE::find_victim(uint32_t cpu, uint64_t instr_id, uint32_t set, const BLOCK* current_set, uint64_t ip, uint64_t full_addr, uint32_t type)
{
  for(uint32_t i=0; i<NUM_WAY; i++){
    if(current_set[i].valid==false) return i; 
  }

  int minm=NUM_WAY;
  int minmk=0;
  for(uint32_t i=0; i<NUM_WAY;i++){
    if(plruBits[this][set*NUM_WAY + i] <minm){
      minm=plruBits[this][set*NUM_WAY + i];
      minmk=i;
    }
  }
  return minmk;
}

// called on every cache hit and cache fill
void CACHE::update_replacement_state(uint32_t cpu, uint32_t set, uint32_t way, uint64_t full_addr, uint64_t ip, uint64_t victim_addr, uint32_t type, uint8_t hit)
{
  if (hit && type == WRITEBACK) {
    return;
  }

  uint32_t curr=plruBits[this][set*NUM_WAY + way];
  if(hit){
    for(uint32_t i=0; i<NUM_WAY;i++){
      if(curr<plruBits[this][set*NUM_WAY + i] && plruBits[this][set*NUM_WAY + i]!=0) plruBits[this][set*NUM_WAY + i]--;
    }
    plruBits[this][set*NUM_WAY + way] =NUM_WAY-1;
  } 
  else{
    double rndom=double(rand() % 100) /100.0;
    if(rndom<0.5){
      for(uint32_t i=0; i<NUM_WAY; i++){
        if(curr> plruBits[this][set*NUM_WAY + i]) plruBits[this][set*NUM_WAY + i]++;
      }
      plruBits[this][set*NUM_WAY + way]=0;
    } 
    else{
      for(uint32_t i= 0; i<NUM_WAY; i++){
            if(curr <plruBits[this][set*NUM_WAY + i] && plruBits[this][set*NUM_WAY + i] !=0) plruBits[this][set*NUM_WAY + i]--;
        }
        plruBits[this][set*NUM_WAY + way] = NUM_WAY-1;
    }
  }
}

void CACHE::replacement_final_stats() {}

