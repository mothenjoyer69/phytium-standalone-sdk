# memory_check.py

import sys
import os
from check_memory_overlap import *

SDK_CONFIG_NAME = "sdkconfig.h"

# 检查文件是否存在
def check_kconfig(path):
    kconfig_file = os.path.join(path, SDK_CONFIG_NAME)
    if not os.path.exists(kconfig_file):
        print("kconfig file does not exist in {}".format(path))
        return -1
    return 0

# 主函数
def main():
    # 获取AMP路径
    amp_paths = sys.argv[1:]
    print(amp_paths)
    config_path_dict = {}
    for path in amp_paths:
        # 检查kconfig文件是否存在
        if check_kconfig(path) == -1:
            print("\033[31m{}\033[0m kconfig is not valid".format(path))
            sys.exit(-1)

        config_path_dict[path] = path + "/"+SDK_CONFIG_NAME
    
    if (memory_check_host(config_path_dict) == -1):
        sys.exit("\033[31mAdjust the code distribution of RAM and ROM as prompted\033[0m")


if __name__ == "__main__":
    main()
