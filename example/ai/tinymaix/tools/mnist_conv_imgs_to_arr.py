from PIL import Image
from croping_img import resize_image
import sys

def pic_to_c_array(pic_file, output_h, size):
    # Open the pic image
    img = Image.open(pic_file)
    # Convert the image to grayscale if it's not already
    if img.mode != 'L':
        img = img.convert('L')

    # img = Image.eval(img, lambda x: 255 - x)

    # Resize the image to 28x28
    img = img.resize((size, size), Image.ANTIALIAS)

    # Get the width and height of the image
    width, height = img.size

    # Initialize a string to store the C array
    array_str = "static uint8_t mnist_pic[%d*%d] = {\n" % (height, width)

    # Iterate over the pixels of the image and convert them into a C array
    for y in range(height):
        row_str = " "  # Adding indentation for better readability
        for x in range(width):
            # Get the pixel's grayscale value
            pixel = img.getpixel((x, y))
            # Format the grayscale value and add it to the row string
            row_str += "{:3d},".format(pixel)
        # Remove the last comma and add a newline
        row_str = row_str[:-1] + ",\n"
        array_str += row_str

    # Close the array declaration
    array_str += "};\n"

    # Save the array to a file
    with open(output_h, 'w') as f:
        f.write(array_str)

if __name__ == '__main__':
    size = int(sys.argv[1])
    input_path = sys.argv[2]  # Replace with your pic image file path
    output_path = sys.argv[3]  
    output_h = 'pic.h'  # Output C array file name
    resize_image(input_path, output_path, size)
    # Convert the pic image to a C array and save it to a file
    pic_to_c_array(input_path, output_h, size)
