#include "debug_multicycle_pipeline_ip.h"
#include "multicycle_pipeline_ip.h"
#include "fetch.h"
#include "decode.h"
#include "issue.h"
#include "execute.h"
#include "mem_access.h"
#include "wb.h"
#ifndef __SYNTHESIS__
#ifdef DEBUG_PIPELINE
#include <stdio.h>
#endif
#endif
#ifndef __SYNTHESIS__
#ifdef DEBUG_REG_FILE
#include "print.h"
#endif
#endif
static void init_reg_file(
  int   *reg_file,
  bit_t *is_reg_computed){
  reg_num_p1_t r;
  for (r=0; r<NB_REGISTER; r++){
    is_reg_computed[r] = 0;
    reg_file       [r] = 0;
  }
}
static void running_cond_update(
  from_m_to_w_t w_from_m,
  bit_t        *is_running){
  *is_running =
    !w_from_m.is_valid ||
    !w_from_m.is_ret   ||
     w_from_m.value != 0;

//#ifndef __SYNTHESIS__
//#ifdef DEBUG_PIPELINE
  printf("  [TOP] running_cond_update: is_valid=%d, is_ret=%d, value=%d, is_running=%d\n",
         w_from_m.is_valid, w_from_m.is_ret, w_from_m.value, *is_running);
//#endif
//#endif
}

static void statistic_update(
  from_i_to_e_t e_from_i,
  counter_t    *nbi,
  counter_t    *nbc){
  *nbi = *nbi + (unsigned int)(e_from_i.is_valid);
  *nbc = *nbc + 1;
}
void multicycle_pipeline_ip(
  unsigned int  start_pc,
  unsigned int  code_ram[CODE_RAM_SIZE],
  int           data_ram[DATA_RAM_SIZE],
  unsigned int *nb_instruction,
  unsigned int *nb_cycle){
#pragma HLS INTERFACE s_axilite port=start_pc
#pragma HLS INTERFACE s_axilite port=code_ram
#pragma HLS INTERFACE s_axilite port=data_ram
#pragma HLS INTERFACE s_axilite port=nb_instruction
#pragma HLS INTERFACE s_axilite port=nb_cycle
#pragma HLS INTERFACE s_axilite port=return
#pragma HLS INLINE recursive
  int           reg_file       [NB_REGISTER];
#pragma HLS ARRAY_PARTITION variable=reg_file        dim=1 complete
  bit_t         is_reg_computed[NB_REGISTER];
#pragma HLS ARRAY_PARTITION variable=is_reg_computed dim=1 complete
  from_f_to_f_t f_to_f;
  from_f_to_d_t f_to_d;
  from_d_to_f_t d_to_f;
  from_d_to_i_t d_to_i;
  bit_t         i_wait;
  i_safe_t      i_safe;
  from_i_to_e_t i_to_e;
  from_e_to_f_t e_to_f;
  from_e_to_m_t e_to_m;
  from_m_to_w_t m_to_w;
  bit_t         is_running;
  counter_t     nbi;
  counter_t     nbc;
  init_reg_file (reg_file, is_reg_computed);

  // 定义仿真的指令上限
#ifndef __SYNTHESIS__
  const unsigned int MAX_CYCLES = 500; // 设置一个足够大的安全值
  unsigned int cycle_counter = 0;
#endif

  f_to_f.is_valid  = 1;
  f_to_f.next_pc   = start_pc;
  f_to_d.is_valid  = 0;
  d_to_f.is_valid  = 0;
  d_to_i.is_valid  = 0;
  i_to_e.is_valid  = 0;
  e_to_f.is_valid  = 0;
  e_to_m.is_valid  = 0;
  m_to_w.is_valid  = 0;
  i_wait           = 0;
  i_safe.is_full   = 0;
  nbi              = 0;
  nbc              = 0;
    do{
#pragma HLS PIPELINE II=2
#pragma HLS LATENCY max=1

#ifndef __SYNTHESIS__
    // --- 安全保护逻辑：仅在仿真时生效 ---
    cycle_counter++;
    if (cycle_counter > MAX_CYCLES) {
        printf("[SIM] Reached max cycles (%d). Forcing exit to prevent infinite loop.\n", MAX_CYCLES);
        is_running = 0; // 强制退出循环
        break;
    }
    // ------------------------------------
#endif

#ifndef __SYNTHESIS__
#ifdef DEBUG_PIPELINE
    printf("=============================================\n");
    printf("cycle %d\n", (int)nbc);
#endif
#endif

    // 0. 变量声明 (必须放在块的开头)
    from_d_to_i_t d_to_i_safe;

    statistic_update(i_to_e, &nbi, &nbc);
    running_cond_update(m_to_w, &is_running);
    write_back(m_to_w, reg_file, is_reg_computed);
    mem_access(e_to_m, data_ram, &m_to_w);

        // 1. Execute (先执行)
    execute(i_to_e,
#ifndef __SYNTHESIS__
#ifdef DEBUG_PIPELINE
            reg_file,
#endif
#endif
           &e_to_f, &e_to_m);

    // 2. Statistic & WB (并行进行)
    statistic_update(i_to_e, &nbi, &nbc);
    running_cond_update(m_to_w, &is_running);
    write_back(m_to_w, reg_file, is_reg_computed);
    mem_access(e_to_m, data_ram, &m_to_w);

    // 3. Issue & Decode (正常发射)
    // 注意：这里使用 d_to_i (原始值)，因为冲刷发生在 Fetch 阶段
    issue(d_to_i, reg_file, is_reg_computed, &i_safe, &i_to_e, &i_wait);
    decode(f_to_d, i_wait, &d_to_f, &d_to_i);

    // 4. Fetch (取指)
    // 如果上一周期 Execute 发生了跳转 (e_to_f.is_valid=1)，Fetch 会自动使用 e_to_f.next_pc
    // 同时，我们需要"杀掉"当前正在 Fetch 和 Decode 的气泡
    if (e_to_f.is_valid) {
        // 既然 Fetch 会根据 e_to_f 更新 PC，我们只需要把当前流水线中的气泡作废
        // 作废 Decode 输出
        d_to_f.is_valid = 0;
        // 作废 Fetch 输出 (通过让 Fetch 模块逻辑处理，或者手动清零 f_to_d)
        // 但在 HLS pipeline 中，最好的办法是让 Fetch 模块看到 e_to_f 并清零 f_to_d
        // 这里为了保险，手动清零 f_to_d
        f_to_d.is_valid = 0;
        printf("  [TOP] FLUSH! Pipeline cleared.\n");
    }

    fetch(f_to_f, d_to_f, e_to_f, i_wait, code_ram, &f_to_f, &f_to_d);

	 // 6. 终极调试：打印所有阶段的 PC 和 Valid 状态
#ifndef __SYNTHESIS__
#ifdef DEBUG_PIPELINE
    printf("  [DBG] F: PC=%d V=%d | D: PC=%d V=%d | I: PC=%d V=%d | E: PC=%d V=%d | M: V=%d\n",
           f_to_f.next_pc, f_to_f.is_valid,        // Fetch 输出
           d_to_i.pc, d_to_i.is_valid,             // Decode 输出
           i_to_e.pc, i_to_e.is_valid,             // Issue 输出
           e_to_m.pc, e_to_m.is_valid,             // Execute 输出
           m_to_w.is_valid);                       // Memory 输出
#endif
#endif

  } while (is_running);

#ifndef __SYNTHESIS__
#ifdef DEBUG_PIPELINE
  printf("=============================================\n");
#endif
#endif
  *nb_cycle       = nbc;
  *nb_instruction = nbi;
#ifndef __SYNTHESIS__
#ifdef DEBUG_REG_FILE
  print_reg(reg_file);
#endif
#endif
}


