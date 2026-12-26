#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>

static unsigned int alert_threshold = 10;

module_param(alert_threshold, uint, 0444);

MODULE_PARM_DESC(alert_threshold,
                 "Security alert threshold");

static int __init netguard_init(void)
{
    if (alert_threshold == 0 ||
        alert_threshold > 1000)
    {
        pr_err("NetGuard-RT: Invalid threshold\n");
        return -EINVAL;
    }

    pr_info("NetGuard-RT: Parameter module loaded\n");

    pr_info("NetGuard-RT: Alert threshold = %u\n",
            alert_threshold);

    return 0;
}

static void __exit netguard_exit(void)
{
    pr_info("NetGuard-RT: Parameter module removed\n");
}

module_init(netguard_init);
module_exit(netguard_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Swapnali Rathod");
MODULE_DESCRIPTION("NetGuard-RT Module Parameters");
MODULE_VERSION("1.0");
