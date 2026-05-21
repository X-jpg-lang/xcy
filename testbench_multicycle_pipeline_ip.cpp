#include <stdio.h>
#include "multicycle_pipeline_ip.h"

int          data_ram[DATA_RAM_SIZE];
unsigned int code_ram[CODE_RAM_SIZE]={
#include "test_mem_1_text.hex"
};

int main() {
  unsigned int  nbi;
  unsigned int  nbc;
  int           w;

  // 运行仿真
  multicycle_pipeline_ip(0, code_ram, data_ram, &nbi, &nbc);

  printf("\n================ REPORT ================\n");
  printf("Instructions: %d\n", nbi);
  printf("Cycles:       %d\n", nbc);
  printf("IPC:          %2.2f\n", ((float)nbi)/nbc);

  printf("\n--- Memory Verification ---\n");

  // 验证 mem[0] (预期值：10，即循环累加和 1+2+3+4)
  w = data_ram[0];
  printf("mem[0x00] (Loop Sum):  Expected=10, Got=%d -> %s\n", w, w==10?"PASS":"FAIL");

  // 验证 mem[1] (预期值：123，即函数调用赋值)
  w = data_ram[1]; // data_ram 是 int 数组，index 1 对应地址 0x04
  printf("mem[0x04] (Func Ret):  Expected=123, Got=%d -> %s\n", w, w==123?"PASS":"FAIL");

  return 0;
}
