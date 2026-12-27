#include <stdio.h>
#include "encode.h"
#include "types.h"
#include "common.h"
#include <string.h>

/* Function Definitions */


uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}


Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "\033[91mERROR: Unable to open file %s\033[0m\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "\033[91mERROR: Unable to open file %s\033[0m\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("\nfopen");
    	fprintf(stderr, "\033[91mERROR: Unable to open file %s\033[0m\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}

//read and validate function defination 
Status read_and_validate_encode_args(int argc, char *argv[], EncodeInfo *encInfo)
{
    //return failure if number of arguments are less than 4 and greater than 5
    if(argc < 4 || argc > 5)
    {
        printf("\033[91mInvalid number of commands\033[0m\n");
        return e_failure;
    }
    if (strstr(argv[2],".bmp") != NULL)
    {
        //store the name of the file to the char pointer decleared in structure
        encInfo->src_image_fname = argv[2];
        {
            //similarly check for secreat file extension
            if(strstr(argv[3],".txt") != NULL)
            {
                //store the secreat file name
                encInfo->secret_fname= argv[3];

                //optional file check if not there create
                if(argv[4] == NULL)
                {
                    encInfo->stego_image_fname = "default.bmp";
                }

                else if(strstr(argv[4],".bmp") != NULL)
                {
                    encInfo-> stego_image_fname = argv[4];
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
        }
    }
    else
    {
        return e_failure;
    }
    return e_success;
}

Status do_encoding(EncodeInfo *encInfo)
{
    //entire encoding
    // The files are opened by the caller after argument validation.
    if(encInfo->fptr_src_image != NULL &&
       encInfo->fptr_secret != NULL &&
       encInfo->fptr_stego_image != NULL)
    {
        printf("\033[92mOpened files Success\033[0m\n");
        //check capacity
        if(check_capacity(encInfo) == e_success)
        {
            printf("\033[92mCheck Capacity Success\033[0m\n");

            //call copy header of bmp file function to copy header
            if(copy_bmp_header(encInfo->fptr_src_image,encInfo -> fptr_stego_image) == e_success)
            {
                printf("\033[92mCopied bmp header success\033[0m\n");

                //encode magic string
                if(encode_magic_string(MAGIC_STRING,encInfo) == e_success)
                {
                    printf("\033[92mMagic string encode success\033[0m\n");

                    //fetch the extension and store it using structure member
                    const char *extension = strstr(encInfo->secret_fname, ".txt");

                    if (extension == NULL || extension[4] != '\0')
                    {
                        printf("\033[91mERROR: Secret file must have a .txt extension\033[0m\n");
                        return e_failure;
                    }

                    memcpy(encInfo->extn_secret_file, extension, 4);
                    if (encode_secret_file_extn_size(encInfo) == e_success)
                    {
                        printf("\033[92mSecret file extension size encoded successfully\033[0m\n");

                        //encode secret file extension
                        if(encode_secret_file_extn(encInfo) == e_success)
                        {
                            printf("\033[92mSecret file Extension encoding Success\033[0m\n");

                            //Encode secret file size
                            if(encode_secret_file_size(encInfo ->size_secret_file,encInfo) == e_success)
                            {
                                printf("\033[92mSecret file size encoded Successful\033[0m\n");

                                //encode the secret file data
                                if(encode_secret_file_data(encInfo) == e_success)
                                {
                                    printf("\033[92mSecret file data encoding Success\033[0m\n");

                                    //copy the rest of the image
                                    if(copy_remaining_img_data(encInfo ->fptr_src_image,encInfo -> fptr_stego_image) == e_success)
                                    {
                                        printf("\033[92mRemaining image copied Successfully\033[0m\n");
                                        return e_success;
                                    }
                                    else
                                    {
                                        printf("\033[91mRemaining image copy Failure\033[0m\n");
                                        return e_failure;
                                    }
                                }
                                else
                                {
                                    printf("\033[91mSecret file data encoding Failure\033[0m\n");
                                    return e_failure;
                                }
                            }

                            else
                            {
                                printf("\033[91mSecret file size encoding Failure\033[0m\n");
                                return e_failure;
                            }
                            
                        }

                        else
                        {
                            printf("\033[91mSecret file Extension Encoding Failure\033[0m\n");
                            return e_failure;
                        }

                    }
                    else
                    {
                        printf("\033[91mSecret file extension size encoding failed\033[0m\n");
                        return e_failure;
                    }
                }
                else
                {
                    printf("\033[91m\t\t\tMagic string encoding Failure\033[0m\n");
                    return e_failure;
                }
            }
            else
            {
                printf("\033[91mCopy bmp header failed!\033[0m");
                return e_failure;
            }
        }
        else
        {
            return e_failure;
        }
    }
    else
    {
        printf("\033[91mOpen file Failure\033[0m\n");
        return e_failure;
    }
   
}
Status check_capacity(EncodeInfo *encInfo)
{
    //size of buitiful.bmp >  16 + 32 + 32 + 32 + x(size of secret file * 8)
    encInfo -> image_capacity = get_image_size_for_bmp(encInfo ->fptr_src_image);
    encInfo->size_secret_file = get_file_size(encInfo -> fptr_secret);
    // Find the extension from the secret filename (for example, ".txt").
    const char *extension = strstr(encInfo->secret_fname, ".txt");
    if (extension == NULL || extension[4] != '\0')
    {
        printf("\033[91mERROR: Secret file must have a .txt extension\033[0m\n");
        return e_failure;
    }

    encInfo->extn_size = 4;

    if(encInfo -> image_capacity > (16 + 32 + (encInfo -> extn_size * 8) + 32 + (encInfo -> size_secret_file * 8)))
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}
// Count the bytes in the secret file.
uint get_file_size(FILE *fptr)
{
    rewind(fptr);
    uint size  = 0;
    int ch;
    while((ch = fgetc(fptr)) != EOF)
    {
        size++;
    }
    rewind(fptr);
    return size;
}

// Copy the BMP header from the source image to the output image.
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char arr[54];
    rewind(fptr_src_image);
    fread(arr, 54 , 1 , fptr_src_image);
    fwrite(arr, 54, 1, fptr_dest_image);
    return e_success;
}

// Store one data byte in the least significant bits of eight image bytes.
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for(int i=0; i<8; i++)
    {
        if((data >> i) & 1)
        {
            image_buffer[i] = ((image_buffer[i] & ~1) | 1);
        }
        else
        {
            image_buffer[i] = ((image_buffer[i] & ~1) | 0);
        }
    }
    return e_success;
}

// Store one integer in the least significant bits of 32 image bytes.
Status encode_int_to_lsb(uint data, char *image_buffer)
{
    for (int i = 0; i < 32; i++)
    {
        unsigned char image_byte = (unsigned char)image_buffer[i];
        unsigned char data_bit = (unsigned char)((data >> i) & 1u);
        image_buffer[i] = (char)((image_byte & 0xFEu) | data_bit);
    }
    return e_success;
}

// Encode the magic string after the BMP header.
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    if(encode_data_to_image(magic_string, (strlen(magic_string)),encInfo ->fptr_src_image, encInfo -> fptr_stego_image ) == e_success)
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

// Encode each data byte using eight bytes from the source image.
Status encode_data_to_image(const char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char buffer[8]; // we have to read 8 bytes from the source file to encode 1 byte from the secret text

    for(int i=0; i<size; i++)
    {
        fread(buffer, 8, 1, fptr_src_image);
        if((encode_byte_to_lsb(data[i],buffer)) != e_success)
        {
            return e_failure;
        }
        fwrite(buffer,8 ,1 ,fptr_stego_image);
    }
    return e_success;
}

//encode secret file extension size
Status encode_secret_file_extn_size(EncodeInfo *encInfo)
{
    // extn_size is set during the capacity check.
    char buffer[32];

    if (fread(buffer, 1, sizeof(buffer), encInfo->fptr_src_image) != sizeof(buffer))
    {
        return e_failure;
    }
    if (encode_int_to_lsb(encInfo->extn_size, buffer) != e_success)
    {
        return e_failure;
    }

    if (fwrite(buffer, 1, sizeof(buffer), encInfo->fptr_stego_image) != sizeof(buffer))
    {
        return e_failure;
    }

    return e_success;

}

//encode secret file extension
Status encode_secret_file_extn(EncodeInfo *encInfo)
{
    if(encode_data_to_image(encInfo -> extn_secret_file, encInfo->extn_size,encInfo ->fptr_src_image, encInfo -> fptr_stego_image ) == e_success)
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

//encode secret file size
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char buffer[32];

    if (fread(buffer, 1, sizeof(buffer), encInfo->fptr_src_image) != sizeof(buffer))
    {
        return e_failure;
    }

    if (encode_int_to_lsb((uint)file_size, buffer) != e_success)
    {
        return e_failure;
    }

    if (fwrite(buffer, 1, sizeof(buffer), encInfo->fptr_stego_image) != sizeof(buffer))
    {
        return e_failure;
    }
    return e_success;
}
//encode secret file data
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    // store a byte of data from secret file to secret_data and call encode_data_to_image function till EOF
    for (long i = 0; i < encInfo->size_secret_file; i++)
    {
        if (fread(encInfo->secret_data, 1, 1, encInfo->fptr_secret) != 1)
            return e_failure;
        if(encode_data_to_image(encInfo ->secret_data, 1 , encInfo ->fptr_src_image, encInfo ->fptr_stego_image) != e_success)
        {
            return e_failure;
        }
        
    }
    return e_success;
}
// copy the rest of the image
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;
    while (1)
    {
        if (fread(&ch, 1, 1, fptr_src) != 1)
        {
            break;  // End of source file
        }
        if (fwrite(&ch, 1, 1, fptr_dest) != 1)
        {
            return e_failure;  // Could not write the byte
        }
    }
    return e_success;
}

//checks operation whether it is encoding or decoding
OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1] ,"-e") == 0)
    {
        return e_encode;
    }
    else if(strcmp(argv[1], "-d") == 0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}
