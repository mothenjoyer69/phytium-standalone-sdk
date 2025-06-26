
###
# Copyright (C) 2022, Phytium Technology Co., Ltd.   All Rights Reserved.
#
# Licensed under the BSD 3-Clause License (the "License"); you may not use
# this file except in compliance with the License. You may obtain a copy of
# the License at
#
#     https://opensource.org/licenses/BSD-3-Clause
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
#
#
 # FilePath: update_dev_path.sh
 # Date: 2022-02-10 14:53:42
 # LastEditTime: 2022-02-25 11:45:32
 # Description:  This file is for 
 # 
 # Modify History: 
 #  Ver   Who        Date         Changes
 # ----- ------     --------    --------------------------------------
### 

# 指定sdk profle文件
export sdk_profile=/etc/profile.d/phytium_standalone_sdk.sh
# 检查sdk profile文件是否存在
ls $sdk_profile -l
# 删除profile文件可能存在的DEV目录
sudo sed -i "/export PHYTIUM_DEV_PATH=/d" $sdk_profile
# 将PHYTIUM_DEV_PATH记录在Profile中
echo "export PHYTIUM_DEV_PATH=/mnt/d/phytium-dev" >> $sdk_profile
# 检查DEV目录环境变量是否已定义
cat $sdk_profile | grep PHYTIUM_DEV_PATH
# 在当前控制台窗口中生效PHYTIUM_DEV_PATH
source $sdk_profile
# 检查DEV目录
echo $PHYTIUM_DEV_PATH