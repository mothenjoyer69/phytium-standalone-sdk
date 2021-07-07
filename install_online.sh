###
 # @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 #  
 # SPDX-License-Identifier: Apache-2.0.
 # 
 # @Date: 2021-07-07 13:57:31
 # @LastEditTime: 2021-07-07 14:49:48
 # @Description:  This files is for 
 # 
 # @Modify History: 
 #  Ver   Who        Date         Changes
 # ----- ------     --------    --------------------------------------
### 
#!/bin/sh

make uninstall -s
make setup -s
make a32cc_online -s 
make a32cc_register -s
make a64cc_online -s 
make a64cc_register -s
make register -s