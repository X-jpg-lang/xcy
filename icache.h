#ifndef __ICACHE_H
#define __ICACHE_H

#include "config.h"

#if ICACHE_ENABLE == 1
    // 开启：使用当前 I-Cache
    // 注意：你需要将原本 icache.h 里的类定义代码移动到 icache_v1.h 中
    #include "icache_v1.h"
#else
    // 关闭：使用空壳 I-Cache
    #include "icache_null.h"
#endif

#endif

