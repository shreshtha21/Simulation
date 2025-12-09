#include <algorithm>
#include <iterator>
#include "sampler.h"
#include "cache.h"
#include "util.h"

extern DeadBlockPredictor dp_predictor;
extern std::vector<uint32_t> observers;

// inline bool is_obs_set(uint32_t set){
//   return std::find(observers.begin(), observers.end(), set)!= observers.end();
// }

void CACHE::initialize_replacement() {}

// find replacement victim
uint32_t CACHE::find_victim(uint32_t cpu, uint64_t instr_id, uint32_t set, const BLOCK* current_set, uint64_t ip, uint64_t full_addr, uint32_t type)
{
  bool found=false;
  uint32_t best_vic=0;
  uint32_t best_lru=0;
  if(warmup_complete[cpu]){
    for(uint32_t i=0;i<NUM_WAY;i++){
      if(!current_set[i].valid) continue;
      if(dp_predictor.predict_to_be_dead(current_set[i].ip)){
        uint32_t curr=current_set[i].lru;
        if(!found || curr>best_lru){
          found=true;
          best_vic=i;
          best_lru=curr;
        }
      }
    }
  }

  if(!found){
    const BLOCK* maxm=std::max_element(current_set, current_set+NUM_WAY, [](const BLOCK &a, const BLOCK &b){
      return b.lru>a.lru;
    });
    best_vic=static_cast<uint32_t>(std::distance(current_set,maxm));
  }

    // if(!warmup_complete[0]) 
    //     return std::distance(current_set, std::max_element(current_set, std::next(current_set, NUM_WAY), lru_comparator<BLOCK, BLOCK>()));

    // for(uint32_t way=0;way<NUM_WAY; way++){
    //     const BLOCK& b=this->block[set*NUM_WAY + way];
    //     if(dp_predictor.predict_to_be_dead((uint32_t)b.ip)){
    //         return way;
    //     }
    // }
    // return std::distance(current_set, std::max_element(current_set, std::next(current_set, NUM_WAY), lru_comparator<BLOCK, BLOCK>()));
  return best_vic;
}


// called on every cache hit and cache fill
void CACHE::update_replacement_state(uint32_t cpu, uint32_t set, uint32_t way, uint64_t full_addr, uint64_t ip, uint64_t victim_addr, uint32_t type,
                                     uint8_t hit)
{
    // if(NAME=="LLC" && is_obs_set(set)){
    //     BLOCK &b =block[set * NUM_WAY +way];
    //     if(hit) dp_predictor.update((uint32_t)b.ip,false);
    //     else 
    //       dp_predictor.update((uint32_t)b.ip,true);
    //       b.ip=ip;
    // }
  if (hit && type == WRITEBACK)
    return;

  // uint32_t pc=this->block[set*NUM_WAY +way].ip;
  // dp_predictor.update(pc,false);

  auto begin = std::next(block.begin(), set * NUM_WAY);
  auto end = std::next(begin, NUM_WAY);
  uint32_t hit_lru = std::next(begin, way)->lru;
  std::for_each(begin, end, [hit_lru](BLOCK& x) {
    if (x.lru <= hit_lru)
      x.lru++;
  });
  std::next(begin, way)->lru = 0; // promote to the MRU position
}

void CACHE::replacement_final_stats() {}
