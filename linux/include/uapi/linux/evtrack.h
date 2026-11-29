/* SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note */
#ifndef _LINUX_EVTRACK_IOCTLS_H
#define _LINUX_EVTRACK_IOCTLS_H

#include <linux/types.h>
#include <linux/rbtree.h>
#include <linux/atomic.h>

#define EVTRACK_INIT_TRACK                     _IOR('c', 1, unsigned long)
#define EVTRACK_ENABLE                     _IO('c', 100)
#define EVTRACK_DISABLE                            _IO('c', 101)
#define EVTRACK_DEBUG                      _IO('c', 102)
#define EVTRACK_STOP                       _IO('c', 103)

/* Maximum number of stack trace entries in the context stored */
#define NR_MAX_TRACE_ENTRIES        32

enum {
       /* Track all the allocations */
       EVTRACK_TRACK_ALL = 0
};

enum evtrack_event_types {
       /* Heap allocations, e.g. kmalloc() */
       EVTRACK_EVENT_HEAP_ALLOCATION = 1,

       /* Heap deallocations, e.g. kfree() */
       EVTRACK_EVENT_HEAP_DEALLOCATION = 2,

       /* Reading from heap buffer */
       EVTRACK_EVENT_HEAP_READ = 3,

       /* Writing to heap buffer */
       EVTRACK_EVENT_HEAP_WRITE = 4
};

struct evtrack_event {
       unsigned int event_id;                    // Monotonically increasing event id
       enum evtrack_event_types type;    // Type of the event
       const void* ptr;                  // Pointer associated to the event
       size_t size;                      // Size associated to the event
       unsigned int nr_trace;                    // Number of entries in the stack trace
       /*
        * Ref: http://static.lwn.net/images/pdf/LDD3/ch11.pdf
        * If a user-space program needs to use these types, it can prefix the names
        * with a double underscore: __u8 and the other types are defined independent
        * of __KERNEL__. If, for example, a driver needs to exchange binary structures
        * with a program running in user space by means of ioctl, the header files
        * should declare 32-bit fields in the structures as __u32.
        */
       __u64 timestamp;                                // Monotonically increasing pseudo timestamp
       unsigned int obj_id     ;                       // The event_id of the object this event is related to
       unsigned long instr_id;                         // The id of the instruction that triggers this event, e.g., calls kfree
       unsigned long trace[NR_MAX_TRACE_ENTRIES];      // Stack-trace leading to the event, starting at the syscall
};

struct ev_rbtree_node {
       struct rb_node node;    // rb_tree node for the rb_tree interface
       char *ptr;              // Pointer of the allocation, also used as key for sorting
       size_t size;            // size of allocation
       atomic64_t r_timestamp; // timestamp of the most recently recorded read
       atomic64_t w_timestamp; // timestamp of the most recently recorded write
};

#endif /* _LINUX_EVTRACK_IOCTLS_H */
