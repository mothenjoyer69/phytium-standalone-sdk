#ifndef  FF_UTILS_H
#define  FF_UTILS_H

#ifdef __cplusplus
extern "C"
{
#endif

/* file system */
#include "ff.h"

typedef struct
{
    FATFS fs;
    BYTE  work[FF_MAX_SS]; /* working buffer used for format process */
    DWORD is_ready;
} ff_fatfs;

FRESULT ff_setup(ff_fatfs *fatfs, const TCHAR *mount_point, const MKFS_PARM *opt, UINT force_format);
void ff_dump_info(const TCHAR *mount_point);
FRESULT ff_append_test (const TCHAR* path);
FRESULT ff_read_test (const TCHAR* path);
FRESULT ff_delete_test (const TCHAR* path);
FRESULT ff_list_test (TCHAR* path);

FRESULT ff_basic_test (const TCHAR* mount_point, const TCHAR* file_name);
int ff_cycle_test (const TCHAR *mount_point, UINT ncyc);
int ff_speed_bench(const TCHAR *mount_point, DWORD sectors);
FRESULT ff_big_file_test(const TCHAR* path, UINT sz_mb);

#ifdef __cplusplus
}
#endif

#endif