#pragma once

class Compression
{
public:
    static void compress(const char* file_name);
    static void decompress(const char* file_name);

private:
    static void makeCompressedFileName(const char* original, char* output, size_t output_size);
    static void makeDecompressedFileName(const char* original, char* output, size_t output_size);
};
