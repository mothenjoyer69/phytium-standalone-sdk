<!--
 * @ : Copyright (c) 2021 Phytium Information Technology, Inc. 
 *  
 * SPDX-License-Identifier: Apache-2.0.
 * 
 * @Date: 2021-07-22 11:46:04
 * @LastEditTime: 2021-07-22 13:38:44
 * @Description:  This files is for 
 * 
 * @Modify History: 
 *  Ver   Who        Date         Changes
 * ----- ------     --------    --------------------------------------
-->

# tar.xz
- 将文件夹xxx压缩成tar.xz格式
```shell
tar -cvf xxx.tar xxx # 生成xxx.tar文件
xz -z xxx.tar        # 生成xxx.tar.xz文件, 耗时较长，压缩效率高
```

- 解压缩tar.xz文件
```shell
tar -xvjf xxx.tar.xz
```

# tar.bz2
- 将文件夹xxx压缩成tar.bz2格式
```
tar -jcvf xxx.tar.bz2 xxx
```

- 解压bz2
```
tar -jxvf xxx.bz2
```