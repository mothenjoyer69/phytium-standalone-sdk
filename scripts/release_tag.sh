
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
 # FilePath: release_tag.sh
 # Date: 2022-02-10 14:53:42
 # LastEditTime: 2022-02-25 11:47:04
 # Description:  This file is for 
 # 
 # Modify History: 
 #  Ver   Who        Date         Changes
 # ----- ------     --------    --------------------------------------
### 
#!/bin/sh

version=v0.0.7
branch=master
git add .
git tag -a $version -m "Release $version"
git commit -m "Release $version"
git push origin $branch --tags