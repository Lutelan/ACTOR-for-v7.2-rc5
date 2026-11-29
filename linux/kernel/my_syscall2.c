#include <linux/kernel.h>
#include <linux/syscalls.h>
#include <linux/mycall.h>

/*
 * Using the the following pragmas to prevent gcc optimize
 * out `ptr` had the unintended side effect of printk()
 * not printing raw kernel addresses any more. If the
 * pramgas are used, dmesg contains the following:
 * sys_mycall: ptr = 0000000000000010
 * Ref: https://github.com/torvalds/linux/blob/master/Documentation/core-api/printk-formats.rst
 * According to the doc above, "%px" is supposed to
 * print unmodified kernel address, albeit unsafe.
 * To workaround the gcc optimization issue, we
 * mark the pointer as `volatile`
 */

// #pragma GCC push_options
// #pragma GCC optimize("O0")

#define NR_MAX_TRACE_ENTRIES 32

static char *heap_ptr;

SYSCALL_DEFINE0(mycall2)
{
	volatile unsigned long* heap_write_ptr;

	heap_ptr = (char*)kmalloc(32, GFP_KERNEL);

	heap_write_ptr = (unsigned long*)(heap_ptr + 0x10);
	*heap_write_ptr = 0xdeadbeef;
	printk("sys_mycall2: wrote value %lx\n", *heap_write_ptr);

	return 0;
}

char *get_my_pointer(void) {
	return heap_ptr;
}

// #pragma GCC pop_options
