#ifndef __CONFIG_H
#define __CONFIG_H

// ============================================================
// 1. I-Cache 配置
// ============================================================
#define ICACHE_ENABLE 0
#define ICACHE_INDEX_BITS 10
#define ICACHE_SIZE (1 << ICACHE_INDEX_BITS)

// ============================================================
// 2. D-Cache 配置
// ============================================================
#define DCACHE_ENABLE 0
#define DCACHE_INDEX_BITS 6
#define DCACHE_SIZE (1 << DCACHE_INDEX_BITS)

// ============================================================
// 3. 分支预测配置
// ============================================================
// 0: 无预测
// 1: 总是不跳转
// 2: 总是跳转
#define BRANCH_PRED_MODE 2 

#endif

