
/*
 * Copyright (c) 2017, GlobalLogic Ukraine LLC
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. All advertising materials mentioning features or use of this software
 *    must display the following acknowledgement:
 *    This product includes software developed by the GlobalLogic.
 * 4. Neither the name of the GlobalLogic nor the
 *    names of its contributors may be used to endorse or promote products
 *    derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY GLOBALLOGIC UKRAINE LLC ``AS IS`` AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL GLOBALLOGIC UKRAINE LLC BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/list.h>
#include <linux/ktime.h>
#include <linux/slab.h>
#include <linux/errno.h>

#include "hello1.h"

MODULE_AUTHOR("Denys Shkurlativskiy <shkurlativskyi.denys_io46@edu.kpi.ua>");
MODULE_DESCRIPTION("Hello, world in Linux Kernel Lab5(module 1)");
MODULE_LICENSE("Dual BSD/GPL");

struct hello_time {
	struct list_head list;
	ktime_t startT;
	ktime_t endT;
};

static LIST_HEAD(hello_list);

int print_hello(void)
{
        struct hello_time *ptr;
        
        ptr = kmalloc(sizeof(*ptr), GFP_KERNEL);
	if (!ptr) {
		pr_err("Помилка виділення пам'яті!\n");
		return -ENOMEM;
	}
	
        ptr->startT=ktime_get();
        pr_info("Hello, world!\n");
        ptr->endT=ktime_get();
        
        list_add_tail(&ptr->list, &hello_list);
	return 0;   
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void)
{
        pr_info("hello1 завантажено\n");
        return 0;
}

static void __exit hello1_exit(void)
{
        struct hello_time *entry, *tmp;
        ktime_t duration;
        
        list_for_each_entry_safe(entry, tmp, &hello_list, list) {
                duration = ktime_sub(entry->endT, entry->startT);
	        pr_info("Час події: %lld ns\n", (long long)ktime_to_ns(duration));
		list_del(&entry->list);
		kfree(entry);
        }
        pr_info("hello1 вивантажено\n");
}

module_init(hello1_init);
module_exit(hello1_exit);
