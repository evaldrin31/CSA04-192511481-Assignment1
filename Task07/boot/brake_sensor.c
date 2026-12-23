/* brake_sensor.c - a loadable kernel module: adds the file /proc/brake_sensor to a running kernel (simulated sensor) */
#include <linux/module.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
static int limit=50, reads;
module_param(limit,int,0444);
MODULE_PARM_DESC(limit,"distance in metres below which the hazard flag is set");
static int show(struct seq_file *m,void *v){
    int metres=120-20*(reads++%6);
    seq_printf(m,"distance %d m, hazard %d\n",metres,metres<limit);
    return 0;
}
static int open_sensor(struct inode *i,struct file *f){ return single_open(f,show,NULL); }
static const struct proc_ops ops={.proc_open=open_sensor,.proc_read=seq_read,.proc_lseek=seq_lseek,.proc_release=single_release};
static int __init start(void){
    if(!proc_create("brake_sensor",0444,NULL,&ops)) return -ENOMEM;
    pr_info("brake_sensor: loaded, hazard below %d m\n",limit);
    return 0;
}
static void __exit stop(void){
    remove_proc_entry("brake_sensor",NULL);
    pr_info("brake_sensor: removed\n");
}
module_init(start);
module_exit(stop);
MODULE_LICENSE("GPL");
MODULE_AUTHOR("Vino Aldrin E");
MODULE_DESCRIPTION("simulated brake sensor of the train-control unit");
