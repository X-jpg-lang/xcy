#ifndef __FETCH_H
#define __FETCH_H

#include "multicycle_pipeline_ip.h"

// 1. 删除 #include "icache.h"，防止循环依赖
// 2. 添加前置声明，告诉编译器 ICache 是一个类
class ICache; 

void fetch(
  from_f_to_f_t  f_from_f,
  from_d_to_f_t  f_from_d,
  from_e_to_f_t  f_from_e,
  bit_t          i_wait,
  ICache        &icache,      // 这里可以使用前置声明的类引用
  instruction_t *code_ram,
  from_f_to_f_t *f_to_f,
  from_f_to_d_t *f_to_d);

#endif
