#ifndef __ICACHE_V1_H
#define __ICACHE_V1_H

#include "multicycle_pipeline_ip.h"
#include "ap_int.h"
#include <stdio.h> // 增加 printf 支持

#ifndef ICACHE_INDEX_BITS
  #define ICACHE_INDEX_BITS 6
#endif
#define ICACHE_SIZE       (1 << ICACHE_INDEX_BITS)

struct icache_line_t {
    bit_t          valid; 
    ap_uint<32>    tag;   
    instruction_t  data;  
};

class ICache {
private:
    icache_line_t lines[ICACHE_SIZE];

    // 统计计数器 (仅在仿真时生效)
#ifndef __SYNTHESIS__
    unsigned int total_access;
    unsigned int hits;
    unsigned int misses;
#endif

public:
    ICache() {
        #pragma HLS ARRAY_PARTITION variable=lines dim=1 complete
        for (int i = 0; i < ICACHE_SIZE; i++) {
            lines[i].valid = 0;
            lines[i].tag = 0;
            lines[i].data = 0;
        }
        
#ifndef __SYNTHESIS__
        total_access = 0;
        hits = 0;
        misses = 0;
#endif
    }

    // 析构函数：打印最终统计报告
    ~ICache() {
#ifndef __SYNTHESIS__
    //    printf("\n[I-Cache Stats] Total Access: %d, Hits: %d, Misses: %d\n", 
     ///          total_access, hits, misses);
     //   if (total_access > 0)
  //          printf("[I-Cache] Hit Rate: %.2f%%\n", (float)hits / total_access * 100);
#endif
    }

    instruction_t access(code_address_t pc_in, unsigned int *code_ram, bit_t *hit) {
        #pragma HLS INLINE
        
#ifndef __SYNTHESIS__
        total_access++;
#endif

        unsigned int addr = (unsigned int)pc_in; 
        unsigned int index = addr & (ICACHE_SIZE - 1);
        unsigned int tag = addr >> ICACHE_INDEX_BITS; 
        
        icache_line_t line = lines[index];
        instruction_t inst;

        if (line.valid && (line.tag == tag)) {
            // Hit
            inst = line.data;
            *hit = 1;
            
#ifndef __SYNTHESIS__
            hits++;
            // 调试打印：命中
            printf("  [ICache] READ  PC=0x%04x INST=0x%08x [HIT]\n", pc_in<<2, inst);
#endif
        } else {
            // Miss
            inst = code_ram[pc_in]; 
            lines[index].valid = 1;
            lines[index].tag   = tag;
            lines[index].data  = inst;
            *hit = 0;
            
#ifndef __SYNTHESIS__
            misses++;
            // 调试打印：未命中
//            printf("  [ICache] READ  PC=0x%04x INST=0x%08x [MISS]\n", pc_in<<2, inst);
#endif
        }
        
        return inst;
    }
};

#endif

