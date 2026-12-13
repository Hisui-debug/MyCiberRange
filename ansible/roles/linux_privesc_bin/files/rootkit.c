// Módulo de kernel educativo básico (LKM) para ocultar procesos (simulado)
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("CyberRange");
MODULE_DESCRIPTION("Rootkit educativo");

static int __init rootkit_init(void) {
    printk(KERN_INFO "Rootkit educativo cargado. PoC: Ocultar PID 1337.\n");
    return 0;
}
static void __exit rootkit_exit(void) {
    printk(KERN_INFO "Rootkit educativo descargado.\n");
}
module_init(rootkit_init);
module_exit(rootkit_exit);