# misrac_cppcheck工具
    使用Cppcheck中的misra检测功能对代码进行静态检查。

## 环境搭建与使用步骤
- 该工具已在 Ubuntu22.04 上进行测试使用

1. 安装Cppcheck工具
```
$ sudo apt-get install cppcheck
```

2. 修改需要检测的代码目录`FILES_PATH_TO_RUN_MISRAC_CHECK`, 屏蔽检测的目录`DIRECTORIES_TO_IGNORE`, 以及需要检测的`MISRAC_RULE`

![misrac_rule_and_check_path](./fig/misrac_rule_and_check_path.png)

3. 运行脚本工具进行检测
```
$ python3 misrac_cppcheck.py
```

注:执行脚本时会拉取[Cppcheck Gitee社区](https://gitee.com/mirrors/cppcheck.git)Cppcheck Gitee社区代码，请确保网络环境支持或手动下载代码放置在`misrac_cppcheck/cppcheck/`目录下

4. 查看`output.txt`文件，获取检测结果

![output](./fig/output.png)

