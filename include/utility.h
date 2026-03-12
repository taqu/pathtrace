#ifndef INC_PATH_UTILITY_H_
#define INC_PATH_UTILITY_H_
#include "path.h"
namespace path
{
class Buffer;
class Stream;

class Buffer
{
public:
    Buffer();
    explicit Buffer(u64 size);
    Buffer(u64 size, u8* data);
    ~Buffer();
    Buffer(Buffer&& other);
    Buffer& operator=(Buffer&& other);

    u64 size() const;
    const u8& operator[](u64 index) const;
    u8& operator[](u64 index);

    Buffer(Stream&& stream);
    Buffer& operator=(Stream&& stream);

private:
    friend class Stream;
    friend class File;
    Buffer(const Buffer&) = delete;
    Buffer& operator=(const Buffer&) = delete;

    void resize(u64 size);
    u64 size_;
    u8* data_;
};

enum class Seek {
    Beg,
    Cur,
    End,
};

class Stream
{
public:
    Stream();
    ~Stream();
    Stream(Stream&& other);
    Stream& operator=(Stream&& other);

    Stream(Buffer&& buffer);
    Stream& operator=(Buffer&& buffer);

    bool valid() const;

    u64 size() const;
    u64 tell() const;
    void seek(s64 of, Seek set);
    u64 read(u64 size, void* data);
    u64 write(u64 size, const void* data);

private:
    friend class Buffer;
    friend class File;
    Stream(const Stream&) = delete;
    Stream& operator=(const Stream&) = delete;
    u64 position_;
    Buffer buffer_;
};

class File
{
public:
    static Buffer readAll(const char* path);
    static Stream readAllStream(const char* path);
    static bool writeAll(const char* path, const Stream& stream);
};
} // namespace path
#endif // INC_PATH_UTILITY_H_
