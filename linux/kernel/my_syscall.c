#include <linux/kernel.h>
#include <linux/syscalls.h>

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

SYSCALL_DEFINE0(mycall)
{
    volatile char* heap_ptr;
    volatile unsigned long* heap_write_ptr;
    volatile unsigned long stack_var;
    /*
    unsigned int nr_trace, i;
    unsigned long trace[NR_MAX_TRACE_ENTRIES];
    */

    /* printk("sys_mycall: stack-trace\n");
    // Print stack-trace
    nr_trace = stack_trace_save(trace, NR_MAX_TRACE_ENTRIES, 0);
    nr_trace = (nr_trace <= NR_MAX_TRACE_ENTRIES) ? nr_trace : NR_MAX_TRACE_ENTRIES;
    for(i = 0; i < nr_trace; i++)
        printk("|----> (%d) %lx\n", i, trace[i]); */

    heap_ptr = (char*)kmalloc(2048, GFP_KERNEL);
    // printk("sys_mycall: kmalloc=%px\n", heap_ptr);

    // Test if __asan_loadN/__asan_storeN instruments both stack and heap load/store
    stack_var = 0xcafebabe;
    heap_write_ptr = (unsigned long*)(heap_ptr + 0x10);
    *heap_write_ptr = 0xdeadbeef;
    printk("sys_mycall: stack_write=%px, heap_write=%px\n", &stack_var, heap_write_ptr);

    // Casting was necessary to suppress kfree() warning about volatile pointer
    kfree((void*)heap_ptr);
    // printk("sys_mycall: kfree=%px\n", heap_ptr);

    return 0;
}

// #pragma GCC pop_options
