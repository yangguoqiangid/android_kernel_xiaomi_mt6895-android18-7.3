// SPDX-License-Identifier: GPL-2.0
/*
 * MediaTek GKI compatibility shim.
 *
 * Vendor drivers still call compat_alloc_user_space(), which the vendor
 * 5.10 tree exported from the core but a stock GKI kernel no longer
 * provides for arm64:
 *
 *   compat_alloc_user_space()   cameraisp / jpeg / ccu / vcu / vow compat ioctls
 *
 * (dcache_clean_poc(), get_task_exe_file() and kernfs_get_parent() are now
 * provided by the android18-7.3 core itself, so they are no longer shimmed
 * here -- redefining them would collide with vmlinux.)
 */

#include <linux/module.h>
#include <linux/compat.h>
#include <linux/fs.h>
#include <linux/kernfs.h>
#include <linux/rcupdate.h>
#include <linux/sched.h>
#include <linux/sched/task.h>
#include <linux/sched/task_stack.h>
#include <linux/uaccess.h>
#include <asm/barrier.h>
#include <asm/cacheflush.h>
#include <asm/ptrace.h>
#include <asm/sysreg.h>

void __user *compat_alloc_user_space(unsigned long len)
{
	void __user *ptr;

	/* If len would occupy more than half of the entire compat space... */
	if (unlikely(len > (((compat_uptr_t)~0) >> 1)))
		return NULL;

	ptr = (void __user *)user_stack_pointer(task_pt_regs(current)) - len;

	if (unlikely(!access_ok(ptr, len)))
		return NULL;

	return ptr;
}
EXPORT_SYMBOL_GPL(compat_alloc_user_space);

MODULE_DESCRIPTION("MediaTek GKI compatibility shim");
MODULE_LICENSE("GPL");