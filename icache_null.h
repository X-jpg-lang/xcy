#ifndef __ICACHE_NULL_H
#define __ICACHE_NULL_H

#include "multicycle_pipeline_ip.h"

// 空壳 I-Cache：直接读取 Code RAM
class ICache {
public:
    ICache() {} // 无需初始化

    // access: 直接返回 RAM 指令
    // 参数 hit 永远设为 1 (因为直接取指永远"命中")
    instruction_t access(code_address_t pc_in, unsigned int *code_ram, bit_t *hit) {
        *hit = 1; 
        return code_ram[pc_in]; // pc_in 已经是字地址，无需移位
    }
};

#endif

