#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/moduleparam.h>
#include <linux/slab.h>
#include <linux/list.h>
#include <linux/ktime.h>
#include <linux/errno.h>
#include <linux/bug.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Pavlo");
MODULE_DESCRIPTION("Hello_my_version: parameterized hello with timestamp list");
MODULE_VERSION("1.0");

static unsigned int count = 1;
module_param(count, uint, 0644);
MODULE_PARM_DESC(count, "How many times to print 'Hello, world!' (default 1)");

static unsigned int fail_idx = 7;
module_param(fail_idx, uint, 0644);

struct Hello_my_version {
	struct list_head list;
	ktime_t ts;
};

static LIST_HEAD(hello_list);

static inline bool is_unusual(unsigned int c)
{
	return (c == 0) || (c >= 5 && c <= 10);
}

static int __init Hello_my_version_init(void)
{
	unsigned int i;

	if (is_unusual(count))
		pr_warn("[Hello_my_version] count=%u unusual (0 or 5..10)\n", count);

	BUG_ON(count > 10);

	pr_info("[Hello_my_version] begin: N=%u\n", count);

	for (i = 1; i <= count; i++) {
		struct Hello_my_version *ev = kmalloc(sizeof(*ev), GFP_KERNEL);

		if (fail_idx != 0 && i == fail_idx)
			ev = NULL;

		ev->ts = ktime_get();
		list_add(&ev->list, &hello_list);
		pr_info("[Hello_my_version] (#%u of %u) Hello, world!\n", i, count);
	}
	return 0;
}

static void __exit Hello_my_version_exit(void)
{
	struct Hello_my_version *pos, *n;
	unsigned int idx = 0;

	pr_info("[Hello_my_version] timestamps (ns), reverse order:\n");

	list_for_each_entry_safe(pos, n, &hello_list, list) {
		idx++;
		pr_info("[Hello_my_version] [%u] t=%lld\n",
			idx, (long long)ktime_to_ns(pos->ts));
		list_del(&pos->list);
		kfree(pos);
	}
	pr_info("[Hello_my_version] end.\n");
}

module_init(Hello_my_version_init);
module_exit(Hello_my_version_exit);

