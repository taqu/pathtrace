#include "utility.h"
#include <algorithm>
#include <cassert>
#include <cstdio>
#include <malloc.h>
#include <sys/stat.h>
#include <sys/types.h>

namespace path
{
Buffer::Buffer()
    : size_(0)
    , data_(nullptr)
{
}

Buffer::Buffer(u64 size)
    : size_(size)
{
    data_ = (u8*)::malloc(size);
}

Buffer::Buffer(u64 size, u8* data)
    : size_(size)
    , data_(data)
{
}

Buffer::~Buffer()
{
    ::free(data_);
    data_ = nullptr;
    size_ = 0;
}

Buffer::Buffer(Buffer&& other)
    : size_(other.size_)
    , data_(other.data_)
{
    other.size_ = 0;
    other.data_ = nullptr;
}

Buffer& Buffer::operator=(Buffer&& other)
{
    if(this != &other) {
        ::free(data_);
        size_ = other.size_;
        data_ = other.data_;
        other.size_ = 0;
        other.data_ = nullptr;
    }
    return *this;
}

u64 Buffer::size() const
{
    return size_;
}

const u8& Buffer::operator[](u64 index) const
{
    assert(index < size_);
    return data_[index];
}

u8& Buffer::operator[](u64 index)
{
    assert(index < size_);
    return data_[index];
}

Buffer::Buffer(Stream&& stream)
    : size_(stream.buffer_.size_)
    , data_(stream.buffer_.data_)
{
    stream.buffer_.size_ = 0;
    stream.buffer_.data_ = nullptr;
}

Buffer& Buffer::operator=(Stream&& stream)
{
    if(this != &stream.buffer_) {
        ::free(data_);
        size_ = stream.buffer_.size_;
        data_ = stream.buffer_.data_;
        stream.buffer_.size_ = 0;
        stream.buffer_.data_ = nullptr;
    }
    return *this;
}

void Buffer::resize(u64 size)
{
    assert(size_ <= size);
    u8* data = (u8*)::malloc(size);
    ::memcpy(data, data_, size_);
    ::free(data_);
    size_ = size;
    data_ = data;
}

Stream::Stream()
    : position_(0)
{
}

Stream::~Stream()
{
}

Stream::Stream(Stream&& other)
    : position_(0)
    , buffer_(std::move(other.buffer_))
{
}

Stream& Stream::operator=(Stream&& other)
{
    if(this != &other) {
        position_ = 0;
        buffer_ = std::move(other.buffer_);
    }
    return *this;
}

Stream::Stream(Buffer&& buffer)
    : position_(0)
    , buffer_(std::move(buffer))
{
}

Stream& Stream::operator=(Buffer&& buffer)
{
    position_ = 0;
    buffer_ = std::move(buffer);
    return *this;
}

bool Stream::valid() const
{
    return 0 < buffer_.size();
}

u64 Stream::size() const
{
    return buffer_.size();
}

u64 Stream::tell() const
{
    return position_;
}

void Stream::seek(s64 of, Seek set)
{
    s64 pos = 0;
    switch(set) {
    case Seek::Beg:
        pos = of;
        break;
    case Seek::Cur:
        pos = static_cast<s64>(position_) + of;
        break;
    case Seek::End:
        pos = static_cast<s64>(buffer_.size()) - of;
        break;
    }
    position_ = static_cast<u64>(std::clamp(pos, 0LL, static_cast<s64>(buffer_.size())));
}

u64 Stream::read(u64 size, void* data)
{
    assert(position_ <= buffer_.size());
    size = (std::min)(size, buffer_.size() - position_);
    if(0 < size) {
        assert(nullptr != data);
        ::memcpy(data, &buffer_[position_], size);
        position_ += size;
    }
    return size;
}

u64 Stream::write(u64 size, const void* data)
{
    assert(position_ <= buffer_.size());
    u64 newSize = size + position_;
    if(buffer_.size() < newSize) {
        newSize = (newSize + 1023ULL) & ~1023ULL;
        buffer_.resize(newSize);
    }
    assert(newSize <= buffer_.size());
    assert(position_ <= buffer_.size());
    if(0 < size) {
        assert(nullptr != data);
        ::memcpy(&buffer_[position_], data, size);
        position_ += size;
    }
    return size;
}

Buffer File::readAll(const char* path)
{
    assert(nullptr != path);
    FILE* file = nullptr;
#ifdef _MSC_VER
    fopen_s(&file, path, "rb");
#else
    file = fopen(path, "rb");
#endif
    if(nullptr == file) {
        return Buffer();
    }
    struct _stati64 st;
    if(_fstat64(_fileno(file), &st) < 0) {
        fclose(file);
        return Buffer();
    }
    u64 size = st.st_size;
    u8* data = (u8*)::malloc(size);
    fread(data, 1, size, file);
    fclose(file);
    return Buffer(size, data);
}

Stream File::readAllStream(const char* path)
{
    Buffer buffer = readAll(path);
    return std::move(Stream(std::move(buffer)));
}

bool File::writeAll(const char* path, const Stream& stream)
{
    assert(nullptr != path);
    FILE* file = nullptr;
#ifdef _MSC_VER
    fopen_s(&file, path, "rb");
#else
    file = fopen(path, "rb");
#endif
    if(nullptr == file) {
        return false;
    }
    fwrite(stream.buffer_.data_, 1, stream.position_, file);
    fclose(file);
    return true;
}
} // namespace path
