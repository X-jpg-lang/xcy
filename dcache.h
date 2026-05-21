#ifndef __DCACHE_H
#define __DCACHE_H

#include "config.h"

// 根据配置选择不同的实现
#if DCACHE_ENABLE == 1
    // 开启：使用当前调试好的 D-Cache
    // 注意：你需要将原本 dcache.h 里的类定义代码移动到 dcache_v1.h 中
    #include "dcache_v1.h" 
#else
    // 关闭：使用空壳 D-Cache (直通 RAM)
    #include "dcache_null.h"
#endif

#endif

