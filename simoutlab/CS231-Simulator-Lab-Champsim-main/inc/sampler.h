#ifndef SAMPLER_H
#define SAMPLER_H

#include <string>
#include <vector>
#include <algorithm>
#include <cassert>
#include <map>
#include <cstdint>
#include <numeric>

class DeadBlockPredictor {
    private:
        static const int TABLES = 3;
        static const int ENTRIES = 4096;
        static const int THRESHOLD = 8;
        std::vector<std::vector<int>> counters;

        inline uint32_t hash1(uint32_t x)const {
            x ^= (x >> 16);
            x *= 0x7feb352d;
            x ^= (x >> 15);
            return x & 0xFFF;  // 12-bit index (0–4095)
        }

        inline uint32_t hash2(uint32_t x) const{
            x ^= (x >> 13);
            x *= 0x846ca68b;
            x ^= (x >> 16);
            return x & 0xFFF;  
        }

        inline uint32_t hash3(uint32_t x) const{
            x ^= (x << 7);
            x *= 0x165667b1;
            x ^= (x >> 11);
            return x & 0xFFF;
        }

        std::map<uint32_t,uint32_t> num_dead;
        std::map<uint32_t,uint32_t> num_live;
    public:
        DeadBlockPredictor() : counters(TABLES, std::vector<int>(ENTRIES, 0)) {}

        bool predict_to_be_dead(uint32_t signature){
            // Return true if predicted dead, false if live
            uint32_t idx1= hash1(signature);
            uint32_t idx2= hash2(signature);
            uint32_t idx3= hash3(signature);
            int c1=counters[0][idx1];
            int c2=counters[1][idx2];
            int c3=counters[2][idx3];

            int confidence=c1+c2+c3;
            return confidence>THRESHOLD;

        }

        void update(uint32_t signature, bool dead){
            // Update the predictor based on actual outcome for an LLC fill
            // ( Call this on LLC eviction and hit)
            uint32_t idx1= hash1(signature);
            uint32_t idx2= hash2(signature);
            uint32_t idx3= hash3(signature);

            if(dead){
                counters[0][idx1]=std::min(3, counters[0][idx1]+1);
                counters[1][idx2]=std::min(3, counters[1][idx2]+1);
                counters[2][idx3]=std::min(3, counters[2][idx3]+1);
            }
            else{
                counters[0][idx1]=std::max(0, counters[0][idx1]-1);
                counters[1][idx2]=std::max(0, counters[1][idx2]-1);
                counters[2][idx3]=std::max(0, counters[2][idx3]-1);
            }
        }
};
#endif 