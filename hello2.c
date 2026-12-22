#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/errno.h>

#include "hello1.h"

MODULE_AUTHOR("Denys Shkurlativskiy <shkurlativskyi.denys_io46@edu.kpi.ua>");
MODULE_DESCRIPTION("Hello, world in Linux Kernel Lab5(module 2)");
MODULE_LICENSE("Dual BSD/GPL");

static uint printCount=1;
module_param(printCount, uint, 0444);
MODULE_PARM_DESC(printCount, "Кількість повідомлень 'Hello, world!'");

static int __init hello2_init(void)
{
        pr_info("hello2 завантажено\n");
        uint i;
         
        if (printCount == 0 || (printCount >= 5 && printCount<=10))
              pr_warn("Попередження! printCount = %u\n", printCount);
        
        if (printCount > 10)
        {
                pr_err("Помилка! printCount > 10\n");
                return -EINVAL;
        }
         
         for (i = 0; i < printCount; i++) {
                ret = print_hello();
                if (ret)
                        return ret;
         }
         return 0;
}

static void __exit hello2_exit(void)
        pr_info("hello2 вивантажено\n");

module_init(hello2_init);
module_exit(hello2_exit);
