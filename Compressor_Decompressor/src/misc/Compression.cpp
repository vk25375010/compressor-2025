#include "Compression.h"

#include <iostream>

void Compression::compress(const char* file_name)
{
    // Declare variables
    FILE* original_file_pointer;
    FILE* compressed_file_pointer;
    char compressed_file_name[255];
    makeCompressedFileName(file_name,
                           compressed_file_name,
                           sizeof(compressed_file_name)
    );

    original_file_pointer = nullptr;

    // open file
    if (fopen_s(&original_file_pointer, file_name, "rb") == 0)
    {
        // bytes to cycle with
        int new_byte, previous_byte = 0, counter = 0;
        bool isFirstByte = true;

        if ((fopen_s(&compressed_file_pointer, compressed_file_name, "wb")) != 0)
        {
            std::cerr << "Could not open compressed file for writing" << "\n";
        }

        // main loop
        while ((new_byte = fgetc(original_file_pointer)) != EOF)
        {
            // Skip comparision if it is first step of cycle
            if (isFirstByte)
            {
                counter++;
                previous_byte = new_byte;
                isFirstByte = false;
                continue;
            }
            // TO DO: Find repeated byte
            // printf("%02X ", new_byte);

            // If previous byte matches
            if (new_byte == previous_byte)
            {
                counter++;
                continue;

                // TO DO: Check if current counter > 255 ?
            }

            // if previous byte does NOT match
            else
            {
                // Try to write into a file
                (void)fputc(previous_byte, compressed_file_pointer);                    // Write byte data in the file
                (void)fputc(counter, compressed_file_pointer);                          // Write counter data in the file
                counter = 1;
                previous_byte = new_byte;                                               // update previous_byte for next loop checks
            }
        }
        (void)fputc(previous_byte, compressed_file_pointer);    // Write last byte of the file 
        (void)fputc(counter, compressed_file_pointer);          // Write last byte of the file 
        (void)fclose(original_file_pointer);                    // Close original file 
        (void)fclose(compressed_file_pointer);                  // Close compressed file
        puts("Compression succeed!");                      // Success message
    }
    else // error on file open
    {
        std::cerr << "Could not read the file: " << file_name << "\n";
    }
}

void Compression::decompress(const char* file_name)
{
    // Declare variables
    FILE* original_file_pointer;
    FILE* decompressed_file_pointer;
    char decompressed_file_name[256];
    makeDecompressedFileName(file_name, decompressed_file_name, sizeof(decompressed_file_name));
    
    original_file_pointer = nullptr;

    // Open file
    if ((fopen_s(&original_file_pointer, file_name, "rb")) == 0)    // Success
    {
        int decompressed_byte = 0, counter_byte = 0, counter = 0, new_byte;                                 // Declare local var
        bool isCounterByte = false;
        if ((fopen_s(&decompressed_file_pointer, decompressed_file_name, "wb")) != 0)        // Check if decompressed file can be opened
        {
            std::cerr << "Could not open decompressed file for writing" << "\n";
        }
        while ((new_byte = fgetc(original_file_pointer)) != EOF)
        {
            switch (isCounterByte)
            {
            case false:     // First byte and any other decompressed byte
                decompressed_byte = new_byte;
                isCounterByte = true;
                break;
            case true:      // Second byte and any other decompressed byte counter
                counter_byte = new_byte;
                for (int i = 0; i < counter_byte; i++)
                {
                    (void)fputc(decompressed_byte, decompressed_file_pointer);
                }
                isCounterByte = false;
                break;
            }
        }
        (void)fclose(decompressed_file_pointer);
        (void)fclose(original_file_pointer);
        puts("Decompression succeed!");
    }
}

void Compression::makeCompressedFileName(const char* original, char* output, size_t output_size)
{
    // Check for file extension
    const char* dot = strrchr(original, '.');   // Should return pointer to ".wav" if <original> = "sound.wav"

    // If there is file extension
    if (dot && (dot != original))
    {
        size_t base_len = dot - original;   // Get length of base name before .extension
        if (base_len + strlen(".ken_compressed") + 1 > output_size)
        {
            std::cerr << "File name is too long: " << original << "\n";
            output[0] = '\0';
            return;
        }

        strncpy_s(output, output_size, original, base_len);     // Copy <base_len> number of characters from <original> to <output>
        output[base_len] = '\0';                                        // Manually add "\0" cause it was lost in strncpy_s
        strcat_s(output, output_size, ".ken_compressed");         // Append extension
    }
    // If there is no file extension
    else
    {
        if (strlen(original) + strlen("_compressed") + 1 > output_size)
        {
            std::cerr << "File name is too long: " << original << "\n";
            output[0] = '\0';
            return;
        }

        strcpy_s(output, output_size, original);
        strcat_s(output, output_size, ".ken_compressed");
    }
}

void Compression::makeDecompressedFileName(const char* original, char* output, size_t output_size)
{
    const char* dot = strrchr(original, '.');

    // If there was extension
    if (dot && (dot != original))
    {
        size_t base_len = dot - original;
        if (base_len + strlen("_ken_decompressed") + strlen(dot) + 1 > output_size)
        {
            std::cerr << "File name is too long: " << original << "\n";
        }
        strncpy_s(output, output_size, original, base_len);
        output[base_len] = '\0';
        strcat_s(output, output_size, "_ken_decompressed");
        strcat_s(output, output_size, ".wav");
    }
    else
    {
        //TO DO:
    }
}
