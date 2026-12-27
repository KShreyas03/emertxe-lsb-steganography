#include<stdio.h>
#include "decode.h"
#include<string.h>

// Validate the BMP input and choose the requested or default output name.
Status read_and_validate_decode_args(int argc, char *argv[], DecodeInfo *decInfo)
{
    if(argc < 3 || argc > 4)
    {
        printf("\033[91mArguments are too less\033[0m\n");
        return e_failure;
    }
    else if(strstr(argv[2],".bmp") != NULL)
    {
        decInfo -> stego_image_fname = argv[2];
        if(argv[3] == NULL)
        {
            strcpy(decInfo->output_fname, "decode.txt");
        }
        else if(strlen(argv[3]) < sizeof(decInfo->output_fname))
        {
            strcpy(decInfo->output_fname, argv[3]);
        }
        else
        {
            return e_failure;
        }
        
    }
    else
    {
        return e_failure;
    }
    return e_success;
}

// Open the encoded BMP so its hidden data can be read.
Status open_decoding_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");
    if (decInfo->fptr_stego_image == NULL)
    {
        printf("\033[91mCannot open encoded image\033[0m\n");
        return e_failure;
    }

    return e_success;
}

// Decode the hidden fields and write the recovered secret data.
Status do_decoding(DecodeInfo *decInfo)
{


    //decode magic string first by fetching 8 bytes at once from stego.bmp after 54 bytes
    // Verify the magic string before decoding the remaining fields.
    if (decode_magic_string(decInfo) == e_success)
    {
        printf("\033[92mMagic string decoded successfully\033[0m\n");

        // Decode the extension length after the magic string.
        if(decode_extension_size(decInfo) == e_success)
        {
            printf("\033[92mExtension Size decoding Successful\033[0m\n");

            // Decode the extension and prepare the output file.
            if( decode_extension(decInfo) == e_success)
            {
                printf("\033[92mExtension decoding Successful\033[0m\n");
                // Decode the secret data length before reading its bytes.
                if (decode_secret_file_size(decInfo) == e_success)
                {
                    printf("\033[92mSecret file size decoded successfully\033[0m\n");
                    // Decode and write the secret data one byte at a time.
                    if (decode_secret_file_data(decInfo) == e_success)
                    {
                        printf("\033[92mSecret file data decoded successfully\033[0m\n");
                        return e_success;
                    }
                    else
                    {
                        printf("\033[91mSecret file data decoding failed\033[0m\n");
                        return e_failure;
                    }
                }
                else
                {
                    printf("\033[91mSecret file size decoding failed\033[0m\n");
                    return e_failure;
                }
            }
            else
            {
                printf("\033[91mExtension decoding Failure\033[0m\n");
                return e_failure;
            }
        }
        else
        {
            printf("\033[91mEntension Size Decoding Failure\033[0m\n");
            return e_failure;
        }
        
    }
    else
    {
        printf("\033[91mMagic string decoding failed\033[0m\n");
        return e_failure;
    }

  
}


// Read and compare the magic string in the encoded BMP.
Status decode_magic_string(DecodeInfo *decInfo)
{
    char image_buffer[8];

    // Skip the 54-byte BMP header to reach the encoded data.
    if (fseek(decInfo->fptr_stego_image, 54, SEEK_SET) != 0)
        return e_failure;

    for (int i = 0; i < 2; i++)
    {
        if (fread(image_buffer, 1, 8, decInfo->fptr_stego_image) != 8)
            return e_failure;

        decInfo->magic_string[i] = decode_byte_to_lsb(image_buffer);
    }

    decInfo->magic_string[2] = '\0';

    if (strcmp(decInfo->magic_string, MAGIC_STRING) == 0)
        return e_success;

    return e_failure;
}

// Rebuild an integer from the least significant bits of 32 image bytes.
int decode_int_to_lsb(char image_buffer[32])
{
    if ((image_buffer[31] & 1) != 0)
        return -1;

    int value = 0;
    for (int i = 0; i < 31; i++)
    {
        if ((image_buffer[i] & 1) != 0)
        {
            value |= (1 << i);
        }
    }

    return value;
}

// Rebuild one character from the least significant bits of eight image bytes.
char decode_byte_to_lsb(char image_buffer[8])
{
    unsigned char data = 0;
    for (int i = 0; i < 8; i++)
    {
        data |= (unsigned char)((image_buffer[i] & 1) << i);
    }

    return (char)data;
}

// Read and store the decoded secret file extension length.
Status decode_extension_size(DecodeInfo *decInfo)
{
    char buffer[32];

    if(fread(buffer,1,32,decInfo -> fptr_stego_image) != 32)
    {
        printf("\033[91m32 bytes not read properly\033[0m\n");
        return e_failure;
    }
    int dec =  decode_int_to_lsb(buffer);

    if(dec != 4)
    {
        printf("\033[91mDecode Extension Size not proper\033[0m\n");
        return e_failure;
    }
    decInfo -> extn_size = dec;
    return e_success;
}

// Read and store the decoded secret file size.
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char buffer[32];
    if (fread(buffer, 1, 32, decInfo->fptr_stego_image) != 32)
        return e_failure;

    int size = decode_int_to_lsb(buffer);
    if (size < 0)
        return e_failure;

    decInfo->size_secret_file = size;
    return e_success;
}

// Decode the secret bytes and write them to the output file.
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char buffer[8];

    for (long i = 0; i < decInfo->size_secret_file; i++)
    {
        if (fread(buffer, 1, 8, decInfo->fptr_stego_image) != 8)
            return e_failure;

        decInfo->secret_data[0] = decode_byte_to_lsb(buffer);
        if (fwrite(decInfo->secret_data, 1, 1, decInfo->fptr_output) != 1)
            return e_failure;
    }

    return e_success;
}

// Decode the extension and use it to choose the output filename suffix.
Status decode_extension(DecodeInfo *decInfo)
{
    char buffer[8];

    for(int i=0; i<decInfo->extn_size; i++)
    {
        if(fread(buffer,1 ,8, decInfo -> fptr_stego_image) != 8)
        {
            printf("\033[91m8 bytes for extension not read properly\033[0m\n");
            return e_failure;
        }
        decInfo-> extn_secret_file[i] = decode_byte_to_lsb(buffer); 
    }
    // Terminate the decoded extension so it can be compared as a string.
    decInfo -> extn_secret_file[ decInfo-> extn_size] ='\0';
    
    // Replace a mismatched output suffix with the decoded extension.
    char *dot = strrchr(decInfo->output_fname, '.');
    if (dot == NULL || strcmp(dot, decInfo->extn_secret_file) != 0)
    {
        if (dot != NULL)
            *dot = '\0';

        if (strlen(decInfo->output_fname) + strlen(decInfo->extn_secret_file) >= sizeof(decInfo->output_fname))
            return e_failure;

        strcat(decInfo->output_fname, decInfo->extn_secret_file);
    }

    // Create the output file using its final name.
    decInfo->fptr_output = fopen(decInfo->output_fname, "wb");
    if (decInfo->fptr_output == NULL)
    {
        printf("\033[91mCannot create decoded output file %s\033[0m\n", decInfo->output_fname);
        return e_failure;
    }
    
    return e_success;
    
}

