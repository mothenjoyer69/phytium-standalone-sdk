#!/usr/bin/env python3
# ./export_rtt_bsp.py --input=<git-url> --output=../../rtt_bsp

# export BSP from git url
# ./export_rtt_bsp.py --output=/mnt/d/proj/rt-thread-e2000/rt-thread/bsp/phytium/libraries/standalone

# export BSP from local folder
# cd ../ && git add . && git commit -m 'update'&& cd tools
# ./export_rtt_bsp.py -i=https://gitlab.phytium.com.cn/liqiaozhong1404/phytium-standalone-sdk.git -b=work_221229  
#                     -o=/mnt/d/Phytium_work/rt_thead/rt-thread_add_drivers/bsp/phytium/libraries/standalone
# ./export_rtt_bsp.py -i=../ 
#                     -o=/mnt/d/proj/rt-thread-e2000/rt-thread/bsp/phytium/libraries/standalone


import os
import sys
import argparse
import shutil

sparse_ck = r'.git/info/sparse-checkout'
gitinfo = r'gitinfo'

# add file or folder you need
def append_sparse_path(path):
    os.system("echo \"{}\" >> {}".format(path, sparse_ck))

# remove file or folder you do not need
def remove_sparse_path(path):
    os.system("echo \"!{}\" >> {}".format(path, sparse_ck))

parser = argparse.ArgumentParser()
parser.description='please enter two parameters <git-URL> <git-BRANCH> and <export-PATH> ...'
parser.add_argument("-i", "--input", help="git URL for input", type=str, default="https://gitee.com/phytium_embedded/phytium-standalone-sdk.git")
parser.add_argument("-b", "--branch", help="git branch for input", type=str, default="rtt_base_1020")
parser.add_argument("-o", "--output", help="export PATH for RTT",  type=str, default="./standalone")
args = parser.parse_args()

sdk_url = args.input
sdk_branch = args.branch
rtt_bsp_path = args.output

print("==== Exporting RT-Thread BSP ====")


if os.path.exists(rtt_bsp_path):
    shutil.rmtree(rtt_bsp_path)

if str(sdk_url).endswith(r'.git'):
    print("git URL is :",  sdk_url)
    print("git branch is :", sdk_branch)
    print("export path is :", rtt_bsp_path)
    os.system("git clone -b {} {} {}".format(sdk_branch, sdk_url, rtt_bsp_path))
else:
    print("source path is :",  sdk_url)
    print("export path is :", rtt_bsp_path)
    shutil.copytree(sdk_url, rtt_bsp_path)

os.chdir(rtt_bsp_path) # change to standalone folder

os.system("git config core.sparsecheckout true")
os.system("git config advice.detachedHead false")

# overall
append_sparse_path(r'/README.md')
append_sparse_path(r'/LICENSE')

# aarch
append_sparse_path(r'arch/common/fkernel.h')

# aarch32
append_sparse_path(r'arch/armv8/aarch32/gcc/fsmccc_call.S')
append_sparse_path(r'arch/armv8/aarch32/fgeneric_timer.*')
append_sparse_path(r'arch/armv8/aarch32/fpsci.*')
append_sparse_path(r'arch/armv8/aarch32/faarch32.h')
append_sparse_path(r'arch/armv8/aarch32/fsmc.h')
append_sparse_path(r'arch/armv8/aarch32/fmmu.h')

# aarch64
append_sparse_path(r'arch/armv8/aarch64/farm_smccc.h')
append_sparse_path(r'arch/armv8/aarch64/fpsci.*')
append_sparse_path(r'arch/armv8/aarch64/gcc/fsmccc_call.S')
append_sparse_path(r'arch/armv8/aarch64/fmmu.h')

# board
append_sparse_path(r'board/e2000/*')
append_sparse_path(r'board/d2000/*')
append_sparse_path(r'board/ft2004/*')
append_sparse_path(r'board/Kconfig')
append_sparse_path(r'board/common/*')
remove_sparse_path(r'board/*/fparameters.c') 
remove_sparse_path(r'board/common/fsmp.c') 

# common
append_sparse_path(r'common/*')
remove_sparse_path(r'common/finterrupt.*') 
remove_sparse_path(r'common/fsleep.c')
remove_sparse_path(r'common/felf.*')
remove_sparse_path(r'common/fexception.*') 

# drivers
append_sparse_path(r'drivers/*')

# doc
append_sparse_path(r'doc/*')

# record latest commit id
os.system("echo [commit-id]: >> {}".format(gitinfo))
os.system("git rev-parse HEAD >> {}".format(gitinfo))
os.system("echo [branch]: >> {}".format(gitinfo))
os.system("git symbolic-ref --short HEAD >> {}".format(gitinfo))

os.system("git checkout --detach")

# remove .git 
if os.path.exists(r'.git'):
    shutil.rmtree(r'.git')

print("==== Exporting RT-Thread BSP Done ====")