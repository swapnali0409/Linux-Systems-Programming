#include <linux/module.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/miscdevice.h>
#include <linux/uaccess.h>
#include <linux/mutex.h>
#include <linux/string.h>
#include <linux/errno.h>

#define BUFFER_SIZE 128

static char event_buffer[BUFFER_SIZE] =
    "No security event recorded\n";

static size_t event_length =
    sizeof("No security event recorded\n") - 1;

static DEFINE_MUTEX(event_lock);

static ssize_t netguard_read(
    struct file *file,
    char __user *buf,
    size_t count,
    loff_t *offset)
{
    ssize_t ret;

    mutex_lock(&event_lock);

    ret = simple_read_from_buffer(
        buf, count, offset,
        event_buffer, event_length);

    mutex_unlock(&event_lock);

    return ret;
}

static ssize_t netguard_write(
    struct file *file,
    const char __user *buf,
    size_t count,
    loff_t *offset)
{
    char input[BUFFER_SIZE];

    if (count == 0)
        return 0;

    if (count > BUFFER_SIZE)
        return -EMSGSIZE;

    if (copy_from_user(input, buf, count))
        return -EFAULT;

    mutex_lock(&event_lock);

    memcpy(event_buffer, input, count);
    event_length = count;

    mutex_unlock(&event_lock);

    pr_info("NetGuard-RT: Event received (%zu bytes)\n",
            count);

    return count;
}

static const struct file_operations netguard_fops = {
    .owner = THIS_MODULE,
    .read = netguard_read,
    .write = netguard_write,
};

static struct miscdevice netguard_device = {
    .minor = MISC_DYNAMIC_MINOR,
    .name = "netguard_message",
    .fops = &netguard_fops,
    .mode = 0600,
};

static int __init netguard_init(void)
{
    return misc_register(&netguard_device);
}

static void __exit netguard_exit(void)
{
    misc_deregister(&netguard_device);
}

module_init(netguard_init);
module_exit(netguard_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Swapnali Rathod");
MODULE_DESCRIPTION("NetGuard-RT Read Write Driver");
MODULE_VERSION("1.0");
