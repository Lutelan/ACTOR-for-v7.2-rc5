/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _LINUX_EVTRACK_H
#define _LINUX_EVTRACK_H

#include <uapi/linux/evtrack.h>

struct task_struct;

#ifdef CONFIG_EVTRACK

enum evtrack_mode {
	/* Coverage collection is not enabled yet. */
	EVTRACK_MODE_DISABLED = 0,
	/* EVTRACK was initialized, but tracing mode hasn't been chosen yet. */
	EVTRACK_MODE_INIT = 1,
	/* Track all the allocations */
	EVTRACK_MODE_TRACK_ALL = 2,
	/* Temporarily stop event tracing */
	EVTRACK_MODE_STOP = 3
};

/*
 * evtrack descriptor (one per opened debugfs file).
 * State transitions of the descriptor:
 *  - initial state after open()
 *  - then there must be a single ioctl(EVTRACK_INIT_TRACE) call
 *  - then, mmap() call (several calls are allowed but not useful)
 *  - then, ioctl(EVTRACK_ENABLE, arg), where arg is
 *  - then, ioctl(EVTRACK_DISABLE) to disable the task.
 * Enabling/disabling ioctls can be repeated (only one task a time allowed).
 */
struct evtrack {
    /*
     * Reference counter. We keep one for:
     *  - opened file descriptor
     *  - task with enabled event tracking (we can't unwire it from another task)
     */
    refcount_t		refcount;
    /* The lock protects mode, nr_events, area and t. */
    spinlock_t		lock;
    enum evtrack_mode		mode;
    /* Number of events to be recorded. */
    unsigned int		nr_events;
    /* Coverage buffer shared with user space. */
    void			*area;
    /* Task for which we collect event, or NULL. */
    struct task_struct	*t;
    /* RB-tree root for storing seen allocations. */
    struct rb_root root;
    /* Timestamp of first event recorded during this system call */
    __u64 timestamp;
};

struct api {
    char name[256];
    unsigned long start, size;
};

void evtrack_task_init(struct task_struct *t);
void evtrack_task_exit(struct task_struct *t);
void record_event(enum evtrack_event_types event_type, const void* ptr, size_t size, bool keep_tag);

#else

static inline void evtrack_task_init(struct task_struct *t) {}
static inline void evtrack_task_exit(struct task_struct *t) {}
static void record_event(enum evtrack_event_types event_type, const void* ptr, size_t size, bool keep_tag) {}

#endif /* CONFIG_EVTRACK */
#endif /* _LINUX_EVTRACK_H */
