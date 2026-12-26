#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/miscdevice.h>

static const char message[] =
    "NetGuard-RT: Kernel driver operational\n";

static ssize_t netguard_read(
    struct file *file,
    char __user *buf,
    size_t count,
    loff_t *offset)
{
    return simple_read_from_buffer(
        buf,
        count,
        offset,
        message,
        sizeof(message) - 1);
}

static const struct file_operations netguard_fops = {
    .owner = THIS_MODULE,
    .read = netguard_read,
};

static struct miscdevice netguard_device = {
    .minor = MISC_DYNAMIC_MINOR,
    .name = "netguard_status",
    .fops = &netguard_fops,
    .mode = 0444,
};

static int __init netguard_init(void)
{
    int ret;

    ret = misc_register(&netguard_device);

    if (ret)
    {
        pr_err("NetGuard-RT: Registration failed\n");
        return ret;
    }

    pr_info("NetGuard-RT: Character driver registered\n");

    return 0;
}

static void __exit netguard_exit(void)
{
    misc_deregister(&netguard_device);

    pr_info("NetGuard-RT: Character driver removed\n");
}

module_init(netguard_init);
module_exit(netguard_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Swapnali Rathod");
MODULE_DESCRIPTION("NetGuard-RT Character Device Driver");
MODULE_VERSION("1.0");
