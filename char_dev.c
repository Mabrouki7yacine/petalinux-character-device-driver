#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/string.h>

#define DEV_MAJOR 200
#define DEV_NAME  "chardev"

static char device_buf[128] = {0};
static size_t device_buf_len = 0;

static int chardevbase_open(struct inode *inode, struct file *filp)
{
    printk(KERN_INFO "chardevbase_open is called\n");
    return 0;
}

static ssize_t chardevbase_read(struct file *filp, char __user *buf,
                                size_t cnt, loff_t *offt)
{
    size_t bytes_to_read;

    if (*offt >= device_buf_len) {
        return 0;
    }

    bytes_to_read = min(cnt, device_buf_len - (size_t)*offt);

    if (copy_to_user(buf, device_buf + *offt, bytes_to_read)) {
        printk(KERN_ERR "copy_to_user failed\n");
        return -EFAULT;
    }

    *offt += bytes_to_read;

    printk(KERN_INFO "copy_to_user is successful\n");
    printk(KERN_INFO "chardevbase_read is called\n");

    return bytes_to_read;
}

static ssize_t chardevbase_write(struct file *filp, const char __user *buf,
                                 size_t cnt, loff_t *offt)
{
    size_t bytes_to_write;

    bytes_to_write = min(cnt, sizeof(device_buf) - 1);

    memset(device_buf, 0, sizeof(device_buf));

    if (copy_from_user(device_buf, buf, bytes_to_write)) {
        printk(KERN_ERR "copy_from_user failed\n");
        return -EFAULT;
    }

    device_buf[bytes_to_write] = '\0';
    device_buf_len = bytes_to_write;

    printk(KERN_INFO "copy_from_user is successful\n");
    printk(KERN_INFO "chardevbase_write is called\n");
    printk(KERN_INFO "received data: %s\n", device_buf);

    return bytes_to_write;
}

static int chardevbase_release(struct inode *inode, struct file *filp)
{
    printk(KERN_INFO "chardevbase_release is called\n");
    return 0;
}

static struct file_operations test_fops = {
    .owner = THIS_MODULE,
    .open = chardevbase_open,
    .read = chardevbase_read,
    .write = chardevbase_write,
    .release = chardevbase_release,
};

static int __init chardevbase_init(void)
{
    int ret;

    ret = register_chrdev(DEV_MAJOR, DEV_NAME, &test_fops);
    if (ret < 0) {
        printk(KERN_ERR "Failed to register character device\n");
        return ret;
    }

    printk(KERN_INFO "chardevbase driver registered\n");
    return 0;
}

static void __exit chardevbase_exit(void)
{
    unregister_chrdev(DEV_MAJOR, DEV_NAME);
    printk(KERN_INFO "chardevbase driver unregistered\n");
}

module_init(chardevbase_init);
module_exit(chardevbase_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Yacine");
