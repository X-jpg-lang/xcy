#ifndef __DCACHE_NULL_H
#define __DCACHE_NULL_H

#include "multicycle_pipeline_ip.h"
#include <stdio.h>

// 空壳 D-Cache：直接读写 RAM，无存储逻辑
class DCache {
public:
    DCache() {} // 无需初始化
    ~DCache() {
        #ifndef __SYNTHESIS__
//        printf("[D-Cache] Mode: Disabled (Direct RAM Access)\n");
        #endif
    }

    // 读：直接从 RAM 读取 (注意字节地址转字下标)
    int read(code_address_t addr_in, int *data_ram) {
        return data_ram[addr_in >> 2];
    }

    // 写：直接写入 RAM
    void write(code_address_t addr_in, int data_in, int *data_ram) {
        data_ram[addr_in >> 2] = data_in;
    }
};

#endif

