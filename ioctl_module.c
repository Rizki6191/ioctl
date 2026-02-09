#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/device.h>
#include <linux/uaccess.h>

#define DEVICE_NAME "ioctl_dev"
#define CLASS_NAME "ioctl_class"
#define IOCTL_MAGIC 0xc0487213

static int major;
static struct class* ioctl_class = NULL;
static struct device* ioctl_dev = NULL;

static long ioctl_handler(struct file *file, unsigned int cmd, unsigned long arg) {
    uint32_t data[18];

    if (cmd == IOCTL_MAGIC) {
        if (copy_from_user(data, (void __user *)arg, 0x48)) return -EFAULT;

        if (data[0] == 0x1337dead && data[1] == 0xcafebabe) {
            strncpy((char*)&data[2], "ROOTKIT{FAKE_FLAG}", 0x1b);
            if (copy_to_user((void __user *)arg, data, 0x48)) return -EFAULT;
        }
    }
    return 0;
}

static struct file_operations fops = {
    .unlocked_ioctl = ioctl_handler,
};

static int __init init_ioctl_module(void) {
    major = register_chrdev(0, DEVICE_NAME, &fops);
    ioctl_class = class_create(CLASS_NAME);
    ioctl_dev = device_create(ioctl_class, NULL, MKDEV(major, 0), NULL, DEVICE_NAME);
    printk(KERN_INFO "Driver Loaded: /dev/%s\n", DEVICE_NAME);
    return 0;
}

static void __exit exit_ioctl_module(void) {
    device_destroy(ioctl_class, MKDEV(major, 0));
    class_unregister(ioctl_class);
    class_destroy(ioctl_class);
    unregister_chrdev(major, DEVICE_NAME);
}

module_init(init_ioctl_module);
module_exit(exit_ioctl_module);
MODULE_LICENSE("GPL");