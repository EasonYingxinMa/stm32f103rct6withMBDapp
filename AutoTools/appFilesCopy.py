import os
import shutil
import sys

def copy_c_h_files(source_dir, target_dir):
    """
    将源目录及其子目录下的所有 .c 和 .h 文件复制到目标目录，保留目录结构。
    
    :param source_dir: 源文件夹路径
    :param target_dir: 目标文件夹路径
    """
    # 检查源目录是否存在
    if not os.path.exists(source_dir):
        print(f"错误: 源目录 '{source_dir}' 不存在。")
        return

    # 如果目标目录不存在，则创建它
    if not os.path.exists(target_dir):
        os.makedirs(target_dir)
        print(f"已创建目标目录: {target_dir}")

    copied_count = 0
    skipped_count = 0

    # 遍历源目录
    for root, dirs, files in os.walk(source_dir):
        for file in files:
            # 检查文件扩展名是否为 .c 或 .h
            if file.endswith('.c') or file.endswith('.h'):
                # 构建源文件的完整路径
                source_file_path = os.path.join(root, file)
                
                # 计算相对于源目录的相对路径，以便在目标目录中保留结构
                relative_path = os.path.relpath(root, source_dir)
                target_sub_dir = os.path.join(target_dir, relative_path)
                
                # 构建目标文件的完整路径
                target_file_path = os.path.join(target_sub_dir, file)
                
                # 如果目标子目录不存在，则创建它
                if not os.path.exists(target_sub_dir):
                    os.makedirs(target_sub_dir)
                
                try:
                    # 复制文件，shutil.copy2 会保留元数据（如修改时间）
                    shutil.copy2(source_file_path, target_file_path)
                    copied_count += 1
                    print(f"已复制: {source_file_path} -> {target_file_path}")
                except Exception as e:
                    print(f"复制失败 {source_file_path}: {e}")
                    skipped_count += 1

    print("\n--- 复制完成 ---")
    print(f"成功复制文件数: {copied_count}")
    print(f"跳过/失败文件数: {skipped_count}")

if __name__ == "__main__":
    # 默认路径配置，你可以修改这里，或者通过命令行参数传递
    default_source = "E:\\MATLAB\\STM32_LED_ert_rtw"
    default_target = "E:\\STM32\\code_folder\\FreeRTOS\\freertos_stm32f103rct6\\App"

    if len(sys.argv) == 3:
        src = sys.argv
        dst = sys.argv
    elif len(sys.argv) == 1:
        src = default_source
        dst = default_target
        print(f"未提供参数，使用默认路径:\n源目录: {src}\n目标目录: {dst}")
    else:
        print("用法: python copy_c_h_files.py <源目录> <目标目录>")
        sys.exit(1)

    copy_c_h_files(src, dst)