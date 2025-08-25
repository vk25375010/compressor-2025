#include "FileComparer.h"

#include <iostream>
#include <__msvc_ostream.hpp>

bool FileComparer::compareFiles(const char* file_name_1, const char* file_name_2)
{
    FILE* file1;
    FILE* file2;
    if ((fopen_s(&file1, file_name_1, "rb")) == 0)
    {
        int f1_byte, f2_byte;
        long f1_size, f2_size;
        if ((fopen_s(&file2, file_name_2, "rb")) == 0)
        {
            // check size
            f1_size = getFileSize(file1);
            f2_size = getFileSize(file2);
            if (f1_size != f2_size)
            {
                return false;       // return false if size does not match 
            }

            // check contents
            while ((f1_byte = fgetc(file1)) != EOF && (f2_byte = fgetc(file2)) != EOF)
            {
                if (f1_byte != f2_byte)
                {
                    return false;   // return false if does not match
                }
            }
            
            // check is over
            return true;
        }
        else
        {
            std::cerr << "[ERROR]: could not open file 2 to compare!" << "\n";
            return false;
        }
    }
    else
    {
        std::cerr << "[ERROR]: could not open file 1 to compare!" << "\n";
        return false;
    }
}

long FileComparer::getFileSize(FILE* file_pointer)
{
    if ((fseek(file_pointer, 0, SEEK_END)) == 0)
    {
        long file_size = ftell(file_pointer);
        (void)fseek(file_pointer, 0, SEEK_SET);
        return file_size;
    }
    else
    {
        std::cerr << "[ERROR]: could not open file to get its size!" << "\n";
        return 0;
    }
}
