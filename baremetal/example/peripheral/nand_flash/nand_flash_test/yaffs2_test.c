/*
 * @Author: your name
 * @Date: 2021-09-23 16:56:00
 * @LastEditTime: 2021-10-12 16:01:24
 * @LastEditors: Please set LastEditors
 * @Description: In User Settings Edit
 * @FilePath: \phytium-standalone-sdk\baremetal\example\fnand_flash_test\yaffs2_test.c
 */

#include "yaffsfs.h"

#include "yaffs_guts.h" /* Only for dumping device innards */

extern int yaffs_trace_mask;

#include "ft_debug.h"
#define YAFFS2_TEST_DEBUG_TAG "YAFFS2_TEST"
#define YAFFS2_TEST_ERROR(format, ...) FT_DEBUG_PRINT_E(YAFFS2_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define YAFFS2_TEST_DEBUG_I(format, ...) FT_DEBUG_PRINT_I(YAFFS2_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define YAFFS2_TEST_DEBUG_W(format, ...) FT_DEBUG_PRINT_W(YAFFS2_TEST_DEBUG_TAG, format, ##__VA_ARGS__)
#define YAFFS2_TEST_DEBUG_E(format, ...) FT_DEBUG_PRINT_E(YAFFS2_TEST_DEBUG_TAG, format, ##__VA_ARGS__)

void dump_dev_stats(struct yaffs_dev *dev, const char *str)
{
	printf("%s\n", str);
	printf("space free %d erased %d "
		   "nand reads %d writes %d erases %d "
		   "gc all %d passive %d oldestdirty %d blocks %d copies %d \n",
		   dev->n_free_chunks, dev->n_erased_blocks * dev->param.chunks_per_block,
		   dev->n_page_reads, dev->n_page_writes, dev->n_erasures,
		   dev->all_gcs, dev->passive_gc_count, dev->oldest_dirty_gc_count, dev->n_gc_blocks, dev->n_gc_copies);
}

void create_file_of_size(const char *fn, int syze)
{
	int h;
	int n;
	int result;
	int iteration = 0;
	char xx[200];

	h = yaffs_open(fn, O_CREAT | O_RDWR | O_TRUNC, S_IREAD | S_IWRITE);

	while (syze > 0)
	{
		sprintf(xx, "%s %8d", fn, iteration);
		n = strlen(xx);
		result = yaffs_write(h, xx, n);
		if (result != n)
		{
			printf("Wrote %d, should have been %d. syze is %d\n", result, n, syze);
			syze = 0;
		}
		else
			syze -= n;
		iteration++;
	}
	yaffs_close(h);
}

int overwrite_test(const char *path)
{
	char aname[100];
	char bname[100];
	int i;
	int j;
	int a;
	int b;
	yaffs_start_up();

	yaffs_mount(path);

	sprintf(aname, "%s%s", path, "/a");
	sprintf(bname, "%s%s", path, "/b");

	b = yaffs_open(bname, O_CREAT | O_TRUNC | O_RDWR, S_IREAD | S_IWRITE);
	for (j = 0; j < 500; j++)
	{
		yaffs_write(b, bname, 100);
		a = yaffs_open(aname, O_CREAT | O_TRUNC | O_RDWR, S_IREAD | S_IWRITE);
		for (i = 0; i < rand() % 20000; i++)
			yaffs_write(a, &a, sizeof(a));
		yaffs_close(a);
	}

	return 0;
}

void link_test1(const char *mountpt)
{
	int i;
	int h;
	char a[100];
	char b[100];
	char c[100];
	int ret = 0;

	sprintf(a, "%s/aaa", mountpt);
	sprintf(b, "%s/bbb", mountpt);
	sprintf(c, "%s/ccc", mountpt);

	yaffs_start_up();

	ret = yaffs_mount(mountpt);
	if (ret != 0)
	{
		YAFFS2_TEST_DEBUG_E("yaffs_mount is error , %s", mountpt);
		return;
	}

	h = yaffs_open(a, O_CREAT | O_TRUNC | O_RDWR, S_IREAD | S_IWRITE);
	if (h == -1)
	{
		YAFFS2_TEST_DEBUG_E("yaffs_open is error , %s", a);
		return;
	}

	for (i = 0; i < 100; i++)
	{
		ret = yaffs_write(h, c, 100);
		if (ret == -1)
		{
			YAFFS2_TEST_DEBUG_E("yaffs_write is error , %s", c);
			yaffs_close(h);
			yaffs_unmount(mountpt);
			return;
		}
	}

	ret = yaffs_close(h);
	printf("0 \r\n");
	if (ret == -1)
	{
		YAFFS2_TEST_DEBUG_E("yaffs_close is error , %s", c);
		yaffs_unmount(mountpt);
		return;
	}
	printf("1 \r\n");

	ret = yaffs_link(a, b);

	if (ret == -1)
	{
		YAFFS2_TEST_DEBUG_E("yaffs_link is error , %s %s", a, b);
		yaffs_unmount(mountpt);
		return;
	}

	ret = yaffs_link(a, c);

	if (ret == -1)
	{
		YAFFS2_TEST_DEBUG_E("yaffs_link is error , %s %s", a, c);
		yaffs_unmount(mountpt);
		return;
	}

	ret = yaffs_unlink(b);

	if (ret == -1)
	{
		YAFFS2_TEST_DEBUG_E("yaffs_unlink is error , %s", b);
		yaffs_unmount(mountpt);
		return;
	}
	printf("2 \r\n");

	ret = yaffs_unlink(c);

	if (ret == -1)
	{
		YAFFS2_TEST_DEBUG_E("yaffs_unlink is error , %s", c);
		yaffs_unmount(mountpt);
		return;
	}
	printf("3 \r\n");

	ret = yaffs_link(a, b);

	if (ret == -1)
	{
		YAFFS2_TEST_DEBUG_E("yaffs_link is error , %s %s", a, b);
		yaffs_unmount(mountpt);
		return;
	}

	ret = yaffs_link(a, c);

	if (ret == -1)
	{
		YAFFS2_TEST_DEBUG_E("yaffs_link is error , %s %s", a, c);
		yaffs_unmount(mountpt);
		return;
	}

	ret = yaffs_unlink(b);

	if (ret == -1)
	{
		YAFFS2_TEST_DEBUG_E("yaffs_unlink is error , %s", b);
		yaffs_unmount(mountpt);
		return;
	}
	printf("4 \r\n");
	ret = yaffs_unlink(c);

	if (ret == -1)
	{
		YAFFS2_TEST_DEBUG_E("yaffs_unlink is error , %s", c);
		yaffs_unmount(mountpt);
		return;
	}
	printf("5 \r\n");
	ret = yaffs_unlink(a);

	if (ret == -1)
	{
		YAFFS2_TEST_DEBUG_E("yaffs_unlink is error , %s", a);
		yaffs_unmount(mountpt);
		return;
	}

	ret = yaffs_unmount(mountpt);

	if (ret == -1)
	{
		YAFFS2_TEST_DEBUG_E("yaffs_unmount is error , %s", mountpt);
		return;
	}

	printf("link test done\n");
}

void handle_test(const char *mountpt)
{
	int i;
	int h;
	int cycle;
	char a[100];
	int ret = 0;

	sprintf(a, "%s/aaa", mountpt);

	yaffs_start_up();

	ret = yaffs_mount(mountpt);

	if (ret != 0)
	{
		YAFFS2_TEST_DEBUG_E("yaffs_mount is error , %s", mountpt);
		return;
	}

	for (cycle = 0; cycle < 5; cycle++)
	{
		printf("Start cycle %d\n", cycle);
		i = 0;
		do
		{
			h = yaffs_open(a, O_CREAT | O_TRUNC | O_RDWR, S_IREAD | S_IWRITE);
			printf("%d  handle %d\n", i, h);
			i++;
		} while (h >= 0);

		while (i >= -1)
		{
			yaffs_close(i);
			i--;
		}
	}

	yaffs_unmount(mountpt);
}

void null_name_test(const char *path)
{
	char fn[100];
	int h;
	yaffs_start_up();

	yaffs_mount(path);

	sprintf(fn, "%s", path);

	h = yaffs_open(fn, O_CREAT | O_TRUNC | O_RDWR, 0666);

	printf("%d\n", h);
}

void test_flash_traffic(const char *mountpt)
{
	char name0[100];
	char name1[100];
	int i;
	struct yaffs_dev *dev;

	yaffs_trace_mask = 0;

	yaffs_start_up();

	yaffs_mount(mountpt);

	dev = yaffs_getdev(mountpt);

	strcpy(name0, mountpt);
	strcat(name0, "/x");

	strcpy(name1, mountpt);
	strcat(name1, "/y");

	dump_dev_stats(dev, "start");
	create_file_of_size(name0, 32 * 1024 * 1024);
	dump_dev_stats(dev, "32MB written");
	for (i = 0; i < 20; i++)
		create_file_of_size(name1, 1024 * 1024);
	dump_dev_stats(dev, "20x 1MB files written");
}

void FNandYaffTest(void)
{
	//overwrite_test("/nand") ;
	link_test1("/yaffs2");
	handle_test("/yaffs2");
	test_flash_traffic("/yaffs2");
}
