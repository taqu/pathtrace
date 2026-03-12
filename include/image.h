#ifndef INC_PATH_IMAGE_H_
#define INC_PATH_IMAGE_H_
#include "path.h"
#include "vector.h"
#include <cassert>

namespace path
{
class Stream;

//--- Image
//----------------------------------------------------
class Image
{
public:
    Image();
    Image(u32 width, u32 height);
    ~Image();
    Image(Image&& other);
    Image& operator=(Image&& other);

    u32 width() const;
    u32 height() const;
    const Vector4& operator[](u32 index) const;
    Vector4& operator[](u32 index);
    const Vector4& operator()(u32 col, u32 row) const;
    Vector4& operator()(u32 col, u32 row);

private:
    Image(const Image&) = delete;
    Image& operator=(const Image&) = delete;
    uint32_t width_;
    uint32_t height_;
    Vector4* data_;
};

bool write_as_tga(const char* filepath, const Image& image);

} // namespace path

#endif // INC_PATH_IMAGE_H_