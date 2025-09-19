#include <iostream>

// The stb libraries are "single-file" headers. To use them, you must define
// these macros in ONLY ONE .cpp file before including them. This tells the
// preprocessor to include the actual implementation code.
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_RESIZE_IMPLEMENTATION
#include "stb_image_resize.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

int main(int argc, char** argv) {
    // 1. Check for the correct number of command-line arguments.
    // We need the program name, an input path, and an output path.
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <input_image> <output_image>\n";
        return 1;
    }

    const char* input_path = argv[1];
    const char* output_path = argv[2];

    // 2. Load the input image.
    // We need variables to store the image's width, height, and channels.
    int width, height, channels;
    // stbi_load reads the image file and returns a pointer to the pixel data.
    // The last argument '0' asks the library to keep the original number of channels.
    unsigned char* img = stbi_load(input_path, &width, &height, &channels, 0);

    if (img == nullptr) {
        std::cerr << "Error: Could not load image " << input_path << "\n";
        return 1;
    }
    std::cout << "Loaded image: " << width << "x" << height << " with " << channels << " channels.\n";

    // 3. Define the new size and resize the image.
    // For this example, we'll resize it to half its original dimensions.
    int new_width = width / 2;
    int new_height = height / 2;

    // Allocate memory for the new resized image.
    // The total size is new_width * new_height * number of color channels.
    unsigned char* resized_img = new unsigned char[new_width * new_height * channels];

    // stbir_resize_uint8 performs the resize operation.
    // It takes the source image data and dimensions and writes to the destination buffer.
    stbir_resize_uint8(img, width, height, 0, resized_img, new_width, new_height, 0, channels);
    std::cout << "Resized image to: " << new_width << "x" << new_height << "\n";

    // 4. Save the new pixel array as an image.
    // stbi_write_jpg saves the pixel data in 'resized_img' to the specified path.
    // The '100' at the end is the JPEG quality (from 1-100).
    stbi_write_jpg(output_path, new_width, new_height, channels, resized_img, 100);
    std::cout << "Successfully saved resized image to " << output_path << "\n";

    // 5. Clean up.
    // It's crucial to free the memory allocated by stbi_load and our own allocations.
    stbi_image_free(img);
    delete[] resized_img;

    return 0;
}