/* Name - K Shreyas
   Date - 03 - 12 - 2026
   project - LSB Stegnography */
#include <stdio.h>
#include "encode.h"
#include "types.h"
#include<string.h>
#include "decode.h"

// Start the program and select encoding or decoding.
int main(int argc, char *argv[])
{
    EncodeInfo encode;
    uint img_size;

    // Fill with sample filenames
    encode.src_image_fname = "beautiful.bmp";
    encode.secret_fname = "secret.txt";
    encode.stego_image_fname = "stego_img.bmp";

    // Check which operation was requested on the command line.
    int res = check_operation_type(argv);
    if(res == e_encode)
    {
        //selected encoding
        printf("Entered Encoding\n");

        //read and validate function call to validate arguments
        if(read_and_validate_encode_args(argc, argv, &encode) == e_success)
        {
            printf("\033[92mRead and validate Success\033[0m\n");

            // Test open_files only after the encoding arguments are valid.
            if (open_files(&encode) == e_success)
            {
                printf("\033[92mSUCCESS: %s function completed\033[0m\n", "open_files");

                // Test get_image_size_for_bmp
                img_size = get_image_size_for_bmp(encode.fptr_src_image);
                printf("INFO: Image size = %u\n", img_size);

                //call do encoding function to start doing encoding
                if(do_encoding(&encode) == e_success)
                {
                    //after the do encoding is successful close all the files
                    printf("\033[32mEncoding Success\033[0m\n");
                    fclose(encode.fptr_src_image);
                    fclose(encode.fptr_secret);
                    fclose(encode.fptr_stego_image);
                    return e_success;
                }
                else
                {
                    //this says do encoding is failure and closes all the files
                    printf("\033[31mDo encoding Failure\033[0m\n");
                    fclose(encode.fptr_src_image);
                    fclose(encode.fptr_secret);
                    fclose(encode.fptr_stego_image);
                    return e_failure;
                }
            }
            else
            {
                //files could not be opened properly
                printf("\033[91mERROR: %s function failed\033[0m\n", "open_files");
                return e_failure;
            }
        }
        else
        {
            //failure in read and validate command line arguments 
            printf("\033[91mRead and Validate failure\033[0m\n");
            return e_failure;
        }
    }
    else if(res == e_decode)
    {
        //decoding selected
        printf("Entered Decoding\n");
        DecodeInfo decInfo;

        //call read and validate function for decode command
        if (read_and_validate_decode_args(argc, argv, &decInfo) == e_success)
        {
            printf("\033[92mDecode arguments validated Success\033[0m\n");

            //after successfully validating arguments open files required for decoding
            if (open_decoding_files(&decInfo) == e_success)
            {
                printf("\033[92mDecoding files opened\033[0m\n");

                //after opening file call do_decoding function to do decoding
                if (do_decoding(&decInfo) == e_success)
                {
                    printf("\033[32mDecoding completed successfully\033[0m\n");
                    return e_success;
                }
                else
                {
                    //says decoding could not be completed
                    printf("\033[31mDecoding failed\033[0m\n");
                    return e_failure;
                }
            }
            else
            {
                //says opening files failed
                printf("\033[91mDecoding files opening Failure\033[0m\n");
                return e_failure;
            }
        }
        else
        {
            //arguments improper, So arguments validation failed
            printf("\033[91mDecode arguments validated Failure\033[0m\n");
            return e_failure;
        }
        
    }
    else
    {
        //invalid arguments
        printf("\033[91mEnter the valid arguments\033[0m");
    }

}


