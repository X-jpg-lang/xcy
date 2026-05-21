#ifndef __MEM_ACCESS
#define __MEM_ACCESS
#include "multicycle_pipeline_ip.h"

// 前置声明
class DCache;

void mem_access(
  from_e_to_m_t  m_from_e,
  int           *data_ram,
  from_m_to_w_t *m_to_w,
  DCache        &dcache);
#endif
