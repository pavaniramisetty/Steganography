#ifndef DECODE_H
#define DECODE_H

#include "types.h"  // For Status and OperationType definitions

/* Structure to hold all information required for decoding */
typedef struct _DecodeInfo
{
    char output_fname[100];       // Name of the output file to store decoded data
    FILE *fptr_output;            // File pointer for the output file

    int magic_string_size;        // Size of the magic string encoded in the stego image
    char magic_string[50];        // Magic string extracted from the stego image

    int file_extn_size;           // Size of the secret file extension
    char file_extn[100];          // Secret file extension (e.g., .txt, .c)

    int secret_file_size;         // Size of the secret file/data

    /* Stego Image Info */
    char *stego_image_fname;      // Name of the stego image file
    FILE *fptr_stego_image;       // File pointer for stego image
} DecodeInfo;

/* Function prototypes */

/* Reads and validates the command-line arguments for decoding */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Performs the entire decoding process */
Status do_decoding(DecodeInfo *decInfo);

/* Opens the required files for decoding */
Status open_decode_files(DecodeInfo *decInfo);

/* Decodes the size of the magic string from the stego image */
Status decode_magic_string_size(DecodeInfo *decInfo);

/* Decodes the magic string from the stego image and compares with user input */
Status decode_magic_string(DecodeInfo *decInfo);

/* Decodes the secret file extension from the stego image */
Status decode_secret_file_extn(DecodeInfo *decInfo);

/* Decodes the size of the secret file from the stego image */
Status decode_secret_file_size(DecodeInfo *decInfo);

/* Reads 'size' bytes from the stego image and decodes it into an array */
Status decode_image_to_data(int size, FILE *fptr_stego_image, char arr[]);

/* Decodes a single byte from 8 LSBs of image data */
char decode_byte_to_lsb(char *data_buffer);

/* Decodes a 32-bit integer stored in LSBs of the image */
int decode_size_to_lsb(char *data_buffer);

/* Decodes the actual secret file data from the stego image and writes to output */
Status decode_secret_file_data(DecodeInfo *decInfo);

#endif
