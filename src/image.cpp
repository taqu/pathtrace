#include "image.h"
#include "utility.h"
#include "vector.h"
#include <cassert>
#include <cstdlib>
#include <fstream>

namespace path
{
//--- Image
//----------------------------------------------------
Image::Image()
    : width_(0)
    , height_(0)
    , data_(nullptr)
{
}
Image::Image(u32 width, u32 height)
    : width_(width)
    , height_(height)
    , data_(nullptr)
{
    data_ = static_cast<Vector4*>(::malloc(sizeof(Vector4) * width * height));
}
Image::~Image()
{
    ::free(data_);
    data_ = nullptr;
}

Image::Image(Image&& other)
    : width_(other.width_)
    , height_(other.height_)
    , data_(other.data_)
{
    other.width_ = 0;
    other.height_ = 0;
    other.data_ = nullptr;
}

Image& Image::operator=(Image&& other)
{
    if(this != &other) {
        ::free(data_);
        width_ = other.width_;
        height_ = other.height_;
        data_ = other.data_;
        other.width_ = 0;
        other.height_ = 0;
        other.data_ = nullptr;
    }
    return *this;
}

u32 Image::width() const
{
    return width_;
}

u32 Image::height() const
{
    return height_;
}

const Vector4& Image::operator[](u32 index) const
{
    assert(index < width_ * height_);
    return data_[index];
}

Vector4& Image::operator[](u32 index)
{
    assert(index < width_ * height_);
    return data_[index];
}

const Vector4& Image::operator()(u32 col, u32 row) const
{
    assert(col < width_ && row < height_);
    return data_[row * width_ + col];
}

Vector4& Image::operator()(u32 col, u32 row)
{
    assert(col < width_ && row < height_);
    return data_[row * width_ + col];
}

namespace
{
    struct TGAHeader
    {
        u8 idLength_;
        u8 colorMapType_;
        u8 imageType_;
        u8 colorMapOrigin_[2];
        u8 colorMapLength_[2];
        u8 colorMapSize_;
        u8 xOrigin_[2];
        u8 yOrigin_[2];
        u8 width_[2];
        u8 height_[2];
        u8 bitsPerPixel_;
        u8 imageDescriptor_;
    };
} // namespace

bool write_as_tga(const char* filepath, const Image& image)
{
    assert(nullptr != filepath);
    std::ofstream file(filepath, std::ios::binary);
    if(!file.is_open()) {
        return false;
    }
    TGAHeader header = {};
    header.imageType_ = 2;
    header.width_[0] = image.width() & 0xFFU;
    header.width_[1] = (image.width() >> 8) & 0xFFU;
    header.height_[0] = image.height() & 0xFFU;
    header.height_[1] = (image.height() >> 8) & 0xFFU;
    header.bitsPerPixel_ = 32;
    header.imageDescriptor_ = 8;
    file.write(reinterpret_cast<const char*>(&header), sizeof(TGAHeader));
    for(s64 i = image.height() - 1; 0 <= i; --i) {
        u32 row = static_cast<u32>(i) * image.width();
        for(u32 j = 0; j < image.width(); ++j) {
            const Vector4& x = image[row + j];
            u8 pixel[4];
            pixel[2] = toU8(x.x_);
            pixel[1] = toU8(x.y_);
            pixel[0] = toU8(x.z_);
            pixel[3] = toU8(x.w_);
            file.write(reinterpret_cast<const char*>(pixel), 4);
        }
    }
    file.close();
    return true;
}

} // namespace path
