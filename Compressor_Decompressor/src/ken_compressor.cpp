#include <cstdlib>
#include <iostream>

#include "misc/Compression.h"
#include "misc/FileComparer.h"

namespace
{
    void displayErrorOnProgramUsage()
    {
        std::cerr << "無効なプログラムの使い方です！" << "\n";
        std::cout << "使用方法: ken_compressor.exe <モード> <file_name_1> <file_name_2>(任意)" << "\n";
        std::cout << "モード:\n-c (<file_1>を圧縮)\n-d (<file_1>を解凍)\n-h (<file_1> が <file_2> と完全に一致するか確認)" << "\n";
        std::cout << "すべてのファイルを ken_compressor.exe と同じフォルダに配置してください。" << "\n";
    }
};

int main(int argc, char* argv[])
{
    if (argc <= 2 || argc > 4)
    {
        displayErrorOnProgramUsage();
        return 1;
    }

    if (std::string(argv[1]) == "-c")
    {
        Compression::compress(std::string(argv[2]).c_str());
    }
    else if (std::string(argv[1]) == "-d")
    {
        Compression::decompress(std::string(argv[2]).c_str());
    }
    else if (std::string(argv[1]) == "-h")
    {
        bool files_matches = FileComparer::compareFiles(std::string(argv[2]).c_str(), std::string(argv[3]).c_str());
        printf("%s", files_matches ? "当たっています！" : "残念ながら当たってないです！");
    }
    else
    {
        displayErrorOnProgramUsage();
        return 1;
    }
    return 0;
}
