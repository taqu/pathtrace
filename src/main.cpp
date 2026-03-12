#include <filesystem>
#include "path.h"
#include "image.h"

int main(void)
{
    using namespace path;
    Image image(2,2);
    image[0] = {1.0f, 0.0f, 0.0f, 1.0f};
    image[1] = {0.0f, 1.0f, 0.0f, 1.0f};
    image[2] = {0.0f, 0.0f, 1.0f, 1.0f};
    image[3] = {1.0f, 1.0f, 0.0f, 0.5f};
    write_as_tga("test.tga", image);
    return 0;
}
