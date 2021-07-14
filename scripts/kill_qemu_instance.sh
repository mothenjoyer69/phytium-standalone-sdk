###
 # @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 #  
 # SPDX-License-Identifier: Apache-2.0.
 # 
 # @Date: 2021-05-24 14:38:37
 # @LastEditTime: 2021-05-25 11:11:50
 # @Description:  This files is for 
 # 
 # @Modify History: 
 #  Ver Who Date Changes
 # ----- ------ -------- --------------------------------------
### 
#!/bin/sh

ps -a | grep qemu-system-arm | awk '{print $1}' | xargs sudo kill -9