#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>

static int __init netguard_init(void)
{
    pr_info("NetGuard-RT: Kernel module loaded\n");

    return 0;
}

static void __exit netguard_exit(void)
{
    pr_info("NetGuard-RT: Kernel module removed\n");
}

module_init(netguard_init);
module_exit(netguard_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Swapnali Rathod");
MODULE_DESCRIPTION("NetGuard-RT First Kernel Module");
MODULE_VERSION("1.0");
