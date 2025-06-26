 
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
 # FilePath: diffdir.sh
 # Date: 2022-02-10 14:53:42
 # LastEditTime: 2022-02-25 11:45:21
 # Description:  This file is for 
 # 
 # Modify History: 
 #  Ver   Who        Date         Changes
 # ----- ------     --------    --------------------------------------
### 

#!/bin/bash

if [[ ! -n $1 || ! -n $2 ]];then
    echo "Error:you should input two dir!"
    exit
fi

# get diff files list (use '|' sign a pair of files)
diff_file_list_str=`diff -ruNaq $1 $2 | awk '{print $2 " " $4 "|"}'`;

# split list by '|'
OLD_IFS="$IFS"
IFS="|"
diff_file_list=($diff_file_list_str)
IFS="$OLD_IFS"

# use vimdiff compare files from diff dir
i=0
while [ $i -lt ${#diff_file_list[*]} ]
do
   vimdiff ${diff_file_list[$((i++))]}
done
