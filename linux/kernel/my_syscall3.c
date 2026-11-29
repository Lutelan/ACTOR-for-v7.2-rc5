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

SYSCALL_DEFINE0(mycall3)
{

	volatile unsigned long* heap_write_ptr;
	volatile unsigned long my_val;
	volatile char *heap_ptr = get_my_pointer();
	printk("sys_mycall3: get_my_pointer(): %px\n", heap_ptr);
	heap_write_ptr = (unsigned long*)(heap_ptr + 0x10);
	my_val = *heap_write_ptr;
	printk("sys_mycall3: read value %lx\n", my_val);
	*heap_write_ptr = 0xcafebabe;
	printk("sys_mycall3: new value %lx\n", *heap_write_ptr);

	kfree((void*)heap_ptr);
	return 0;
}
// #pragma GCC pop_options
