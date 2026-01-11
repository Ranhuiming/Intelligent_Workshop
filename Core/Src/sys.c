#include "sys.h"

void WFI_SET(void)
{
	__ASM volatile("wfi");
}
// 关闭所有中断
void INTX_DISABLE(void)
{
	__ASM volatile("cpsid i");
}
// 开启所有中断
void INTX_ENABLE(void)
{
	__ASM volatile("cpsie i");
}
// 设置栈顶地址
// addr:栈顶地址
__attribute__((naked)) void MSR_MSP(uint32_t addr)
{
	__asm volatile(
		"MSR MSP, %0\n\t" // 将参数写入MSP
		"BX lr"			  // 返回
		:				  // 无输出操作数
		: "r"(addr)		  // 输入：addr存入寄存器
		:				  // 无破坏的寄存器
	);
}
