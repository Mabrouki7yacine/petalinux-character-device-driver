#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/delay.h>
#include <linux/ide.h>
#include <linux/init.h>
#include <linux/module.h>

#define DEV_MAJOR 200
#define DEV_NAME "chardev"

static char read_buf[128] = {0};
static char write_buf[128] = {0};

/*
 * @description: Open device
 * @param - inode: inode passed to the driver
 * @param - filp: device file; the file structure has a member variable called private_data
 *
 * @return
 * Generally, when opening the device, private_data is made to point to the device structure.
 * : 0 success; other values failure
 */
static int chardevbase_open(struct inode *inode, struct file *filp){
    printk("chardevbase_open is called\n");
    return 0;
}

/*
 * @description: Read from device
 * @param - filp: device file; the file structure has a member variable called private_data
 * @param - buf: buffer to store data read from the device, which is passed by the user space program
 * @param - cnt: number of bytes to read
 * @param - offt: offset of the file pointer, which is passed by the user space program
 *
 * @return
 * : number of bytes successfully read; other values failure
 */
static ssize_t chardevbase_read(struct file *filp, char __user *buf, size_t cnt, loff_t *offt){
    if (cnt > sizeof(read_buf) - 1) {
        printk("Read count exceeds buffer size\n");
        return -EINVAL;
    }
    memset(read_buf, 0, sizeof(read_buf));
    memcpy(read_buf, write_buf, cnt);
    read_buf[cnt] = '\0';
    if (copy_to_user(buf, read_buf, cnt) == 0) {
        printk("copy_to_user is successful\n");
    } else  {
        printk("copy_to_user failed\n");
        return -EFAULT;
    }
    printk("chardevbase_read is called\n");
    return 0;
}

/*
 * @description: Write data to device
 * @param - filp: device file; the file structure has a member variable called private_data
 * @param - buf: buffer storing data to be written to the device, which is passed by the user space program
 * @param - cnt: number of bytes to write
 * @param - offt: offset of the file pointer, which is passed by the user space program
 *
 * @return
 * : number of bytes successfully written; other values failure
 */
static ssize_t chardevbase_write(struct file *filp, const char __user *buf, size_t cnt, loff_t *offt){
    if (cnt > sizeof(write_buf) - 1) {
        printk("Write count exceeds buffer size\n");
        return -EINVAL;
    }
    memset(write_buf, 0, sizeof(write_buf));
    if (copy_from_user(write_buf, buf, cnt) == 0) {
        printk("copy_from_user is successful\n");
    } else  {
        printk("copy_from_user failed\n");
        return -EFAULT;
    }
    printk("chardevbase_write is called\n");
    printk("received data: %s\n", write_buf);
    return 0;
}

static int chardevbase_release(struct inode *inode, struct file *filp){
    printk("chardevbase_release is called\n");
    return 0;
}

static struct file_operations test_fops = {
    .owner = THIS_MODULE,
    .open = chardevbase_open,
    .read = chardevbase_read,
    .write = chardevbase_write,
    .release = chardevbase_release,
};

static __init int chardevbase_init(void)
{
    int ret = register_chrdev(DEV_MAJOR, DEV_NAME, &test_fops);
    if (ret < 0) {
        printk("Failed to register character device\n");
        return ret;
    }
    return 0;
}

static __exit void chardevbase_exit(void)
{
    unregister_chrdev(DEV_MAJOR, DEV_NAME); 
}

module_init(chardevbase_init);
module_exit(chardevbase_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Yacine");