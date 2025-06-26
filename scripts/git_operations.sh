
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
 # FilePath: git_operations.sh
 # Date: 2022-02-10 14:53:42
 # LastEditTime: 2022-02-25 11:47:08
 # Description:  This file is for 
 # 
 # Modify History: 
 #  Ver   Who        Date         Changes
 # ----- ------     --------    --------------------------------------
### 
#!/bin/sh

git update-index --chmod=+x ./install.sh
git update-index --chmod=+x ./*.sh
git update-index --chmod=+x ./scripts/*.sh
git update-index --chmod=+x ./make/*.mk
git update-index --chmod=+x ./lib/Kconfiglib/*.py

# 合并其它仓库的分支
git remote -v
git remote add pub-gitlab https://gitlab.phytium.com.cn/embedded/phytium-standalone-sdk.git
git remote -v
git fetch pub-gitlab
git checkout -b E2000_0620  pub-gitlab/E2000_TEST
git checkout E2000_TEST
git merge E2000_0620

# 合并同一仓库的分支
git checkout master
git merge usb-0124
