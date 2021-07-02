###
 # @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 #  
 # SPDX-License-Identifier: Apache-2.0.
 # 
 # @Date: 2021-07-02 10:54:34
 # @LastEditTime: 2021-07-02 11:02:29
 # @Description:  This files is for 
 # 
 # @Modify History: 
 #  Ver   Who        Date         Changes
 # ----- ------     --------    --------------------------------------
### 
#!/bin/sh

version=v0.0.1
branch=master
git add .
git tag -a $version -m "Release $version"
git commit -m "Release $version"
git push origin $branch --tags