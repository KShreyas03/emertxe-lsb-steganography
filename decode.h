#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h"
#include "common.h"

#define DECODE_IMAGE_BUF_SIZE 32
#define DECODE_SECRET_BUF_SIZE 1
#define DECODE_FILE_SUFFIX_SIZE 4
#define DECODE_FILE_NAME_SIZE 256

typedef struct Decodeinfo
{
    /* Encoded image input */
    char *stego_image_fname;
    FILE *fptr_stego_image;

    /* Decoded text output */
    char output_fname[DECODE_FILE_NAME_SIZE];
    FILE *fptr_output;

    /* Data recovered from the image */
    char magic_string[sizeof(MAGIC_STRING)];
    int extn_size;
    char extn_secret_file[DECODE_FILE_SUFFIX_SIZE + 1];
    long size_secret_file;
    char image_data[DECODE_IMAGE_BUF_SIZE];
    char secret_data[DECODE_SECRET_BUF_SIZE];

}DecodeInfo;

/* Decode argument validation and workflow */
Status read_and_validate_decode_args(int argc, char *argv[], DecodeInfo *decInfo);
Status open_decoding_files(DecodeInfo *decInfo);
Status do_decoding(DecodeInfo *decInfo);
Status decode_magic_string(DecodeInfo *decInfo);
Status decode_extension(DecodeInfo *decInfo);
Status decode_secret_file_size(DecodeInfo *decInfo);
Status decode_secret_file_data(DecodeInfo *decInfo);
char decode_byte_to_lsb(char image_buffer[8]);
int decode_int_to_lsb(char image_buffer[32]);
Status decode_extension_size(DecodeInfo *decInfo);

#endif  
