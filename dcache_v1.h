#ifndef __DCACHE_V1_H
#define __DCACHE_V1_H

// 引入必要的类型定义，防止 "does not name a type" 错误
#include "multicycle_pipeline_ip.h"
#include "ap_int.h"
#include <stdio.h>

// 从 config.h 获取参数，或在此定义默认值 (config.h 优先)
#ifndef DCACHE_INDEX_BITS
  #define DCACHE_INDEX_BITS 4
#endif
#define DCACHE_SIZE       (1 << DCACHE_INDEX_BITS)

// D-Cache 行结构
struct dcache_line_t {
    bit_t          valid;
    ap_uint<32>    tag;
    int            data; 
};

class DCache {
private:
    dcache_line_t lines[DCACHE_SIZE];

#ifndef __SYNTHESIS__
    unsigned int read_access;
    unsigned int read_hit;
    unsigned int write_access;
    unsigned int write_hit;
#endif

public:
    DCache() {
        #pragma HLS ARRAY_PARTITION variable=lines dim=1 complete
        for (int i = 0; i < DCACHE_SIZE; i++) {
            lines[i].valid = 0;
            lines[i].tag = 0;
            lines[i].data = 0;
        }
        
#ifndef __SYNTHESIS__
        read_access = 0;
        read_hit = 0;
        write_access = 0;
        write_hit = 0;
#endif
    }

    ~DCache() {
#ifndef __SYNTHESIS__
        printf("\n[D-Cache Stats] Reads: %d (Hits: %d), Writes: %d (Hits: %d)\n", 
               read_access, read_hit, write_access, write_hit);
        if (read_access > 0)
            printf("[D-Cache] Read Hit Rate: %.2f%%\n", (float)read_hit / read_access * 100);
#endif
    }

    int read(code_address_t addr_in, int *data_ram) {
        #pragma HLS INLINE
        
#ifndef __SYNTHESIS__
        read_access++;
#endif
        unsigned int addr = (unsigned int)addr_in;
        unsigned int index = addr & (DCACHE_SIZE - 1);
        unsigned int tag   = addr >> DCACHE_INDEX_BITS;
        
        dcache_line_t line = lines[index];
        int data;

        if (line.valid && (line.tag == tag)) {
            data = line.data;
#ifndef __SYNTHESIS__
            read_hit++;
#endif
        } else {
            data = data_ram[addr_in >> 2]; 
            lines[index].valid = 1;
            lines[index].tag   = tag;
            lines[index].data  = data;
        }
        return data;
    }

    void write(code_address_t addr_in, int data_in, int *data_ram) {
        #pragma HLS INLINE
        
#ifndef __SYNTHESIS__
        write_access++;
//        printf("  [DCache] WRITE Addr=0x%x Data=%d\n", addr_in, data_in);
#endif

        unsigned int addr = (unsigned int)addr_in;
        unsigned int index = addr & (DCACHE_SIZE - 1);
        unsigned int tag   = addr >> DCACHE_INDEX_BITS;
        
        dcache_line_t line = lines[index];

        data_ram[addr_in >> 2] = data_in;

        lines[index].valid = 1;
        lines[index].tag   = tag;
        lines[index].data  = data_in;

        if (lines[index].valid && (lines[index].tag == tag)) {
#ifndef __SYNTHESIS__
            write_hit++;
#endif
        }
    }
};

#endif

