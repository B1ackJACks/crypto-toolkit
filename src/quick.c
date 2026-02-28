#include <linux/init.h>
#include <linux/module.h>
#include <linux/list.h>
#include <linux/kernel.h>

define HASH_SIZE 16

struct data_item
{
    struct hlist_node hash;
    int key;
    char value[32];
}

static struct hlist_head hash_table[HASH_SIZE];

static int __init hash_init(void)
{
    for(int i = 0;i<HASH_SIZE;i++)
        INIT_HLIST_HEAD(&head_table[i]);

        struct data_item *item = kmalloc(sizeof(*item),GFP_KERNEL);
        item->key = 10;
        strcpy(item->value,"Security Event");
        hlist_add_head(&item->hash, &hash_table[item->key%HASH_SIZE]);

        struct data_item *pos;
        hlist_for_each_entry(pos, &hash_table[10],hash) {
             printk(KERN_INFO "Found: key=%d, value=%s\n", pos->key, pos->value);
        }
    
    hlist_del(&item->hash);
    kfree(item);
    return 0;
}

module_init(hash_init);
module_exit(hash_exit);
MODULE_LICENSE("GPL");