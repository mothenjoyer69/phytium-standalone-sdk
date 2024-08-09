import os
import subprocess
import glob
from pathlib import Path

def clear_output_file(filename):
    """Clear the output file"""
    with open(filename, 'w') as f:
        pass

def clone_repo_at_commit(repo_url, branch, commit_hash, target_dir):
    original_dir = os.getcwd()  # Save the current working directory

    try:
        if not os.path.exists(target_dir):
            os.makedirs(target_dir)
        elif os.listdir(target_dir):
            print(f"The directory {target_dir} already exists and is not empty, skip cloning operation.\n")
            return
        # 执行 git clone 命令
        subprocess.run(['git', 'clone', '--branch', branch, '--single-branch', repo_url, target_dir], stderr=subprocess.STDOUT, text=True)
        os.chdir(target_dir)
        # 执行 git checkout 命令
        subprocess.run(['git', 'checkout', commit_hash], stderr=subprocess.STDOUT, text=True)
        print(f"Cloned {repo_url} to {target_dir} and checked out branch {branch}, commit {commit_hash}\n")
    
    finally:
        os.chdir(original_dir)  # Change back to the original directory

def find_header_directories(directory, ignore_dirs):
    header_dirs = set()

    # 遍历给定目录及其子目录
    for root, dirs, files in os.walk(directory):
        # 检查当前目录是否在忽略列表中
        if any(ignored in root for ignored in ignore_dirs):
            continue

        for file in files:
            # 检查文件扩展名是否为 .h
            if file.endswith('.h'):
                # 获取上一层文件夹路径
                header_dirs.add(root)

    return header_dirs

def run_cppcheck(path, include_dirs, ignore_dirs, output_file):
    """运行 cppcheck 命令"""
    cmd = ['cppcheck', '--dump', '--quiet', '-j8']

    for dir in ignore_dirs:
        cmd.extend(['-i', dir.rstrip('/') + '/'])

    for dir in include_dirs:
        cmd.extend(['-I', dir.rstrip('/') + '/'])

    cmd.append(path)

    print("执行命令:")
    print(" ".join(cmd))

    # 执行 cppcheck 命令
    with open(output_file, 'a') as f:
        subprocess.run(cmd, stdout=f, stderr=subprocess.STDOUT, text=True)

def run_misra_check(path, output_file):
    dump_files = glob.glob(os.path.join(path, '**', '*.dump'), recursive=True)
    if not dump_files:
        with open(output_file, 'a') as f:
            f.write(f"'.dump' file not found in {path}\n")
        return
    
    # 执行 misra.py 命令
    command = ['python3', './cppcheck/addons/misra.py', '--rule-texts=./MISRA_C_2012.txt'] + dump_files
    with open(output_file, 'a') as f:
        subprocess.run(command, stdout=f, stderr=subprocess.STDOUT, text=True)

def filter_output_file(filename, MISRAC_RULE):
    # Read file content and filter
    with open(filename, 'r') as infile:
        lines = infile.readlines()

    filtered_lines = [line for line in lines if any(keyword in line for keyword in MISRAC_RULE)]

    # Write filtered content back to file
    with open(filename, 'w') as outfile:
        outfile.writelines(filtered_lines)

def cleanup_files(directory, extensions):
    dir_path = Path(directory)
    for ext in extensions:
        for file in dir_path.rglob(f'*{ext}'):
            if file.is_file():
                file.unlink()

if __name__ == "__main__":
    REPO_URL = "https://gitee.com/mirrors/cppcheck.git"
    BRANCH = "main"
    COMMIT_HASH = "e7811ed9d312d66c0fc2c4c0a0d1f1bfd9b6a27c"
    TARGET_DIR = "./cppcheck"
    OUTPUT_FILE = 'output.txt'
    FILES_PATH_TO_RUN_CPP_CHECK = '../../../'

    FILES_PATH_TO_RUN_MISRAC_CHECK = [
        '../../../arch/',
    ]
    
    DIRECTORIES_TO_IGNORE = [
        '../../../lib/', 
        '../../../third-party/', 
        '../../../tools/', 
        '../../../doc/',
        '../../../scripts/',
    ]

    MISRAC_RULE = [
        'misra-c2012-10.3',
    ]

    # Clear the output.txt file
    clear_output_file(OUTPUT_FILE)
    # Clone the repository and check out the specified commit
    clone_repo_at_commit(REPO_URL, BRANCH, COMMIT_HASH, TARGET_DIR)

    header_dirs = find_header_directories(FILES_PATH_TO_RUN_CPP_CHECK, DIRECTORIES_TO_IGNORE)
    # Run cppcheck
    for path in FILES_PATH_TO_RUN_MISRAC_CHECK:
        run_cppcheck(path, header_dirs, DIRECTORIES_TO_IGNORE, OUTPUT_FILE)
    # Run misra check
    for path in FILES_PATH_TO_RUN_MISRAC_CHECK:
        run_misra_check(path, OUTPUT_FILE)
    # Filter output.txt file
    filter_output_file(OUTPUT_FILE, MISRAC_RULE)
    # Cleanup .ctu-info and .dump files
    cleanup_files(FILES_PATH_TO_RUN_CPP_CHECK, ['.ctu-info', '.dump'])
