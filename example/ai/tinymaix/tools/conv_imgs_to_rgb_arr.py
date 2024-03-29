# Copyright 2022 Sipeed Technology Co., Ltd. All Rights Reserved.
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
# ==============================================================================

from PIL import Image
from croping_img import resize_image
import os,sys
import numpy as np

def conv_imgs_to_rgb_arr(img_name):
    img = Image.open(img_name)
    img = img.convert("RGB")
    img = np.array(img)
    fw = open("pic.h", "w")
    fw.writelines("const unsigned char pic[%d*%d*%d]={\\\n"%(img.shape[0],img.shape[1],img.shape[2]))
    for y in range(img.shape[0]):
        for x in range(img.shape[1]):
            for c in range(img.shape[2]):
                fw.writelines("%3d,"%(img[y,x,c]))
            fw.writelines(" ")
        fw.writelines("\n")
    fw.writelines("};\n")
    fw.close()
    print("Done!")

# python3 resize_img.py imagenet quant_imagenet 224,224,3
if __name__ == '__main__':
    size = int(sys.argv[1])
    img_name  = sys.argv[2]
    output_path = sys.argv[3]
    resize_image(img_name, output_path, size)
    conv_imgs_to_rgb_arr(output_path)




