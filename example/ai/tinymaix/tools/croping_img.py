from PIL import Image
import sys

def resize_image(input_path, output_path, size):
    try:
        with Image.open(input_path) as img:
            # 获取图片的宽度和高度
            width, height = img.size
            
            # 计算裁剪为方形的新边界
            new_edge = min(width, height)
            
            left = (width - new_edge) / 2
            top = (height - new_edge) / 2
            right = (width + new_edge) / 2
            bottom = (height + new_edge) / 2

            # 裁剪为方形
            img = img.crop((left, top, right, bottom))
            out_size = (size, size)
            # 调整图片大小
            img = img.resize(out_size, Image.ANTIALIAS)

            # 保存调整后的图片
            img.save(output_path)
            print(f"图片已经裁剪并调整为{out_size}分辨率，并保存到：'{output_path}'")
    except Exception as e:
        print(f"转换图片时出错：{e}")

if __name__ == '__main__':
    if len(sys.argv) > 3:
        size = int(sys.argv[1])
        input_path = sys.argv[2]  # 使用命令行参数作为输入图片路径
        output_path = sys.argv[3]  # 转换后的图片存储路径
        resize_image(input_path, output_path, size)
    else:
        print("请输入参数: 裁剪大小 输入图片路径 输出图片路径")
