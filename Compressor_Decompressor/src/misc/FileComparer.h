#pragma once
#include <cstdio>

class FileComparer
{
public:
    static bool compareFiles(const char* file_name_1, const char* file_name_2);
    static long getFileSize(FILE* file_pointer);
    ;
};
