#!/usr/bin/env python3
###
 # Copyright : (C) 2023 Phytium Information Technology, Inc. 
 # All Rights Reserved.
 #  
 # 用于把SDK示例工程转换成PhyStudio工程
### 
import os
import shutil
import xml.dom.minidom as minidom
import sys
import traceback
import fnmatch

# 把linux下的路径转换成windows的路径
def linux2windows(linuxPath):
    if not linuxPath.startswith("/"):
        return linuxPath
    linuxPathList = linuxPath.split('/')
    del linuxPathList[0]
    linuxPathList[0] = linuxPathList[0] + ':'
    windowsPath = '/'.join(linuxPathList)
    return windowsPath


# 复制模板工程
def copy_template_proj(source, target):
    proj_temp = os.path.basename(source)
    proj_name = os.path.basename(target)
    # 如果存在，先删除，然后创建
    if os.path.exists(target):
        shutil.rmtree(target)
    os.makedirs(target)

    for root, dirs, files in os.walk(source, topdown=True):
        # 将目录中根目录部分换成目标目录
        path = root.replace(source, target)
        # 在目标目录中,建立与源目录一样的目录体系
        for dir in dirs:
            if not os.path.exists(os.path.join(path, dir)):
                os.makedirs(os.path.join(path, dir))
        # 获取文件名依次遍历
        for name in files:
            # 拷贝文件。
            shutil.copy(os.path.join(root, name), os.path.join(path, name))
            if name == ".project" or name == ".cproject" or name.endswith(".launch"):
                change_proj_name(proj_temp, proj_name, os.path.join(path, name))


# 修改工程名
def change_proj_name(oldname, newname, filepath):
    f = open(filepath, "r")
    content = f.read()
    content = content.replace(oldname, newname)
    f = open(filepath, "w")
    f.write(content)
    f.flush()
    f.close()

def deletefile(file_path):
    if os.path.exists(file_path):
        os.remove(file_path)
def is_parent_directory(parent_path, child_path):
    norm_parent = os.path.normpath(parent_path)
    norm_child = os.path.normpath(child_path)
    common_path = os.path.commonpath([norm_parent, norm_child])
    return common_path == norm_parent

def copy_current(dest):

    for root, dirs, files in os.walk(currentPath):
        for file in files:
            if fnmatch.fnmatch(file, "*.h"):
            #if fnmatch.fnmatch(file, "*.c") or fnmatch.fnmatch(file, "*.h"):
                file_path = os.path.join(root, file)
                relative_path = os.path.relpath(file_path, currentPath)
                destination_file = os.path.join(dest, relative_path)
                path = os.path.dirname(destination_file)
                if not os.path.exists(path):
                    os.makedirs(path)
                shutil.copy2(file_path, destination_file)

def copysrc(src, dstpath, islink):
    if is_parent_directory(currentPath, src):
        relativepath = os.path.relpath(src, currentPath)
    elif is_parent_directory(os.path.join(sdkpath, "example"), src):
        directory = os.path.basename(os.path.dirname(src))
        filename = os.path.basename(src)
        relativepath = os.path.join(directory, filename)
    elif is_parent_directory(sdkpath, src):
        if not islink:
            dstpath = os.path.join(dstpath, "SDK")
            relativepath = os.path.relpath(src, sdkpath)
        else:
            return False
    else:
        print("External souce file:", src)
        return False
    depath = os.path.join(dstpath, relativepath)
    path = os.path.dirname(depath)
    if not os.path.exists(path):
        os.makedirs(path)
    shutil.copy(src, depath)
    return True

def copyinc(source_folder, destination_folder):

    if not os.path.exists(source_folder):
        return
    if is_parent_directory(currentPath, source_folder):
        relativepath = os.path.relpath(source_folder, currentPath)
    elif is_parent_directory(sdkpath, source_folder):
        destination_folder = os.path.join(destination_folder, "SDK")
        relativepath = os.path.relpath(source_folder, sdkpath)
    else:
        return

    depath = os.path.join(destination_folder, relativepath)
    # 遍历原文件夹下的所有文件
    for file in os.listdir(source_folder):
        if file.endswith(".h"):
            # 构建源文件的路径
            source_file = os.path.join(source_folder, file)
            # 构建目标文件的路径
            destination_file = os.path.join(depath, file)
            # 复制文件到目标文件夹
            path = os.path.dirname(destination_file)
            if not os.path.exists(path):
                os.makedirs(path)

            shutil.copy2(source_file, destination_file)

# 解析makefile导出的文件
def parsefile(pathfile):
    incs = set()
    f = open(pathfile)
    for line in f.readlines():
        for fl in line.split(" "):

            fl = fl.strip()
            if fl.startswith("[") or len(fl) == 0:
                continue
            fl = fl.replace("\"", "")
            fl = os.path.abspath(fl)
            incs.add(fl)
    f.close()
    return incs

sdkpath = os.getenv("SDK_DIR")
sdkpath = os.path.abspath(sdkpath).replace("\\", "/")
currentPath = os.getcwd().replace("\\", "/").strip()
include_map = "./inc.map"
source_map = "./src.map"

def copy_if_exists(src_file, dest_file):
    if os.path.exists(src_file):
        path = os.path.dirname(dest_file)
        if not os.path.exists(path):
            os.makedirs(path)
        shutil.copy2(src_file, dest_file)

def main():
    win_sdkpath = linux2windows(sdkpath)
    template_path = sdkpath + "/tools/export_ide/templates/template_proj"
    # 通过传参获取工程名，以及是否链接
    islink = False
    example_path = os.path.relpath(currentPath, sdkpath + "/example")
    proj_path = sdkpath + "/../example_ide/" + example_path

    for i in range(len(sys.argv)):
        if sys.argv[i] == "-l":
            islink = True

    # 拷贝模板工程，并修改工程名
    copy_template_proj(template_path, proj_path)
    # 拷贝链接脚本模板
    ldfile = sdkpath + "/tools/build/ld/aarch64_ram.ld"
    ldfile1 = sdkpath + "/tools/build/ld/image_in.ld"
    ldpath = proj_path + "/linkscripts"

    copy_if_exists(ldfile, ldpath + "/aarch64_ram.ld")
    copy_if_exists(ldfile1, ldpath + "/image_in.ld")

    # 源文件夹路径
    source_dir = './'
    # 需要更名的文件路径
    make_file = os.path.join(source_dir, 'makefile')
    config_file = os.path.join(source_dir, 'configs')

    # 如果只想拷贝文件，而不是整个文件夹，可以使用 shutil.copy() 方法
    # 注意：这种方法不能拷贝文件夹结构
    for root, dirs, files in os.walk(source_dir):
        for file in files:
            if file in ["inc.map", "src.map"]:
                continue
            src_file = os.path.join(root, file)
            if os.path.normcase(make_file) == os.path.normcase(src_file):
                dst_file = os.path.join(proj_path, '.mkfile')
            elif os.path.normcase(config_file) == os.path.normcase(root):
                dst_file = os.path.join(proj_path, os.path.join('.configs', file))
            else:
                dst_file = os.path.join(proj_path, os.path.relpath(src_file, source_dir))
            path = os.path.dirname(dst_file)
            if not os.path.exists(path):
                os.makedirs(path)
            shutil.copy(src_file, dst_file)

    # 解析要包含的头文件夹
    inc_paths = parsefile(include_map)
    # 解析所有要添加的源文件
    source_files = parsefile(source_map)
    # 添加当前路径
    inc_paths.add(currentPath)
    inc_paths.add(currentPath+"/inc")

    if os.path.exists(currentPath+"/inc"):
        for root, dirs, files in os.walk(currentPath+"/inc"):
            inc_paths.add(root)

    lib_list = set()
    for element in source_files:
        if element.endswith(".a"):
            lib_list.add(element)

    for libfile in lib_list:
        source_files.remove(libfile)

    deletefile(include_map)
    deletefile(source_map)

    sdk_files = set()
    # 根据参数，判断是复制源文件还是链接源文件
    for source in source_files:
        if not copysrc(source, proj_path, islink):
            sdk_files.add(source)

    if islink:
        projpath = proj_path + "/.project"
        dom = minidom.parse(projpath)
        root = dom.documentElement

        if root:
            variableList = dom.createElement('variableList')
            variable = dom.createElement('variable')
            name = dom.createElement('name')
            name_text = dom.createTextNode('SDK_PATH')
            value = dom.createElement('value')
            #value_text = dom.createTextNode('file:/' + win_sdkpath)
            value_text = dom.createTextNode('$%7BECLIPSE_HOME%7D/' + os.path.basename(win_sdkpath))
            root.appendChild(variableList)
            variableList.appendChild(variable)
            variable.appendChild(name)
            variable.appendChild(value)
            name.appendChild(name_text)
            value.appendChild(value_text)

            linkedResources = dom.createElement('linkedResources')
            root.appendChild(linkedResources)
            for source in sdk_files:

                relativepath = os.path.relpath(source, sdkpath)
                relativepath = relativepath.replace("\\", "/")
                link = dom.createElement('link')
                linkedResources.appendChild(link)

                name = dom.createElement('name')
                name_text = dom.createTextNode("SDK/" + relativepath)
                link.appendChild(name)
                name.appendChild(name_text)

                type = dom.createElement('type')
                type_text = dom.createTextNode('1')
                link.appendChild(type)
                type.appendChild(type_text)
                locationURI = dom.createElement('locationURI')
                locationURI_text = dom.createTextNode('SDK_PATH/' + relativepath)
                link.appendChild(locationURI)
                locationURI.appendChild(locationURI_text)

        f = open(projpath, "w")
        dom.writexml(f, encoding='utf-8')
        f.close()

    cprojpath = proj_path + "/.cproject"
    dom = minidom.parse(cprojpath)
    root = dom.documentElement
    options = root.getElementsByTagName('option')

    # 先拷贝当前路径下的头文件
    for inc in inc_paths:
        if is_parent_directory(currentPath, inc):
            copyinc(inc, proj_path)
        elif not islink:
            copyinc(inc, proj_path)

    if islink:
        macros = root.getElementsByTagName('macros')
        for macro in macros:
            stringMacro = dom.createElement('stringMacro')
            stringMacro.setAttribute('name', 'SDK_PATH')
            stringMacro.setAttribute('type', 'VALUE_PATH_DIR')
            stringMacro.setAttribute('value', win_sdkpath)
            macro.appendChild(stringMacro)

    # 包含头文件
    for option in options:
        if option.hasAttribute('name') and option.getAttribute('name') == "Include paths (-I)":

            hasbuildIn = False
            hasvalue = False
            value = ""
            for s in inc_paths:
                listoption = dom.createElement('listOptionValue')
                if is_parent_directory(currentPath, s):
                    relativepath = os.path.relpath(s, currentPath)
                    relativepath = relativepath.replace("\\", "/")
                    listoption.setAttribute('builtIn', 'false')
                    value = '''"${workspace_loc:/${ProjName}/''' + relativepath + '''}"'''
                elif is_parent_directory(sdkpath, s):
                    hasbuildIn = True
                    relativepath = os.path.relpath(s, sdkpath)
                    relativepath = relativepath.replace("\\", "/")
                    if not islink:
                        relativepath = "SDK/" + relativepath
                        value = '''"${workspace_loc:/${ProjName}/''' + relativepath + '''}"'''
                    else:
                        value = '''${SDK_PATH}/''' + relativepath
                    listoption.setAttribute('builtIn', 'true')
                else:
                    relativepath = linux2windows(s)
                    relativepath = relativepath.replace("\\", "/")
                    listoption.setAttribute('builtIn', 'false')
                    value = relativepath

                # 如果是链接，并且是SDK目录下的文件
                # if not is_parent_directory(currentPath, s) and islink:
                # if is_parent_directory(sdkpath, s) and islink:
                    # value = '''${SDK_PATH}/''' + relativepath
                listoption.setAttribute('value', value)
                option.appendChild(listoption)
            option.setAttribute('IS_BUILTIN_EMPTY', "false" if hasbuildIn else "true")
            option.setAttribute('IS_VALUE_EMPTY', "false" if hasvalue else "true")
        if option.hasAttribute('name') and option.getAttribute('name') == "SDK Libraries":
            for liba in lib_list:

                listoption = dom.createElement('listOptionValue')
                listoption.setAttribute('builtIn', 'false')
                if is_parent_directory(sdkpath, liba):
                    relativepath = os.path.relpath(liba, sdkpath)
                    relativepath = relativepath.replace("\\", "/")
                    value = '''${SDK_PATH}/''' + relativepath
                else:
                    relativepath = linux2windows(liba)
                    relativepath = relativepath.replace("\\", "/")
                    value = relativepath
                listoption.setAttribute('value', value)
                option.appendChild(listoption)
    f = open(cprojpath, "w")
    dom.writexml(f, encoding="utf-8")
    f.close()
    print("Finished creating eclipse project:",proj_path)

class FatalError(RuntimeError):
    """
    Class for runtime errors (not caused by bugs but by user input).
    """
    pass

if __name__ == '__main__':
    try:
        main()
    except FatalError as e:
        deletefile(include_map)
        deletefile(source_map)
        traceback.print_exc()
        print("Failed to creating eclipse project!")
        sys.exit(2)
    except Exception as e:
        deletefile(include_map)
        deletefile(source_map)
        print("Failed to creating eclipse project!")
        traceback.print_exc()
