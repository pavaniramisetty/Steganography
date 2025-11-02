#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "encode.h"   // For encoding-related functions and structures
#include "decode.h"   // For decoding-related functions and structures
#include "types.h"    // For Status and OperationType definitions
#include "common.h"   // For shared/common usage functions


Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    printf("\n>>>>>>>>>>>>>>>Read & Validate<<<<<<<<<<<<<<<\n");
    // Check if the provided stego image file has a valid ".bmp" extension
    if (strlen(argv[2]) > 4 && strcmp(argv[2] + strlen(argv[2]) - 4, ".bmp") == 0)
    {
        printf("\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
        printf("%s is present.\n", argv[2]);  // Print confirmation if file is valid
        decInfo->stego_image_fname = argv[2]; // Store stego image file name in structure
    }
    else
    {
        printf("\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
        printf("Error: Invalid file format.The stego image must have a filename.bmp extension.\n"); // Error for invalid format
        printf("Please check the file name and extension!\n"); // Suggest checking the file name
        return e_failure; // Return failure status
    }

    // Optional: output file (check if provided)
    if (argv[3] != NULL)
    {
        int len = strlen(argv[3]); // Get length of the output file name

        // Check if file name ends with ".txt" and has characters before the dot
        if (len > 4 && strcmp(argv[3] + len - 4, ".txt") == 0 && argv[3][0] != '.')
        {
            // Copy only the name part (excluding ".txt")
            strncpy(decInfo->output_fname, argv[3], len - 4);
            decInfo->output_fname[len - 4] = '\0';  // Null-terminate the string

            printf("The file %s is valid.\n", argv[3]); // Print confirmation message
            // printf("Output file name: %s\n", decInfo->output_fname);
        }
        else
        {
            printf("Error: Invalid output file name.\n"); // Error for invalid name format
            printf("The file must have a name before '.txt' and end exactly with '.txt'.\n"); // Show correct naming rule
            return e_failure; // Return failure status
        }
    }
    else
    {
        // If no output file is specified, use default name "output"
        strcpy(decInfo->output_fname, "output"); // Set default name
        // printf("No output file specified. Using default file name: %s\n", decInfo->output_fname);
    }

    return e_success; // Return success status after all validations
}

Status do_decoding(DecodeInfo *decInfo)
{
    // Attempt to open all required files for decoding
    if(open_decode_files(decInfo)==e_success)
    {
        printf("All required files have been opened successfully.\n"); // Confirmation message for file opening
        printf("\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
        // Decode the magic string from the stego image
        printf("\n>>>>>>>>>>>>>>DECODING<<<<<<<<<<<<<<<\n");
        if(decode_magic_string(decInfo)==e_success)
        {
            printf("Successfully decoded the magic string.\n"); // Magic string decoded successfully
            
            // Decode the secret file extension from the stego image
            if(decode_secret_file_extn(decInfo)==e_success)
            {
                printf("Successfully decoded the secret file extension.\n"); // Secret file extension decoded successfully
                
                // Decode the size of the secret file
                if(decode_secret_file_size(decInfo)==e_success)
                {
                    printf("Successfully decoded the secret file size.\n"); // Secret file size decoded successfully
                    
                    // Decode the actual secret file data
                    if(decode_secret_file_data(decInfo)==e_success)
                    {
                        printf("Successfully decoded the secret file data.\n"); // Secret file data decoded successfully
                        printf("\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
                    }
                    else
                    {
                        printf("Decoding of secret file data was unsuccessful.\n"); // Error message for data decoding failure
                        return e_failure; // Return failure status
                    }
                }
                else
                {
                    printf("Decoding of secret file size was unsuccessful.\n"); // Error message for size decoding failure
                    return e_failure; // Return failure status
                }
            }
            else
            {
                printf("Decoding of secret file extension was unsuccessful.\n"); // Error message for extension decoding failure
                return e_failure; // Return failure status
            }
        }
        else
        {
            printf("Decoding of magic string was unsuccessful.\n"); // Error message for magic string decoding failure
            printf("\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
            return e_failure; // Return failure status
        }
    }
    else
    {
        printf("Failed to open the files.\n"); // Error message for file opening failure
        return e_failure; // Return failure status
    }
    return e_success; // Return success status if all decoding steps succeed
}


Status open_decode_files(DecodeInfo *decInfo)
{
    // Open the stego image file in read mode
    decInfo -> fptr_stego_image = fopen(decInfo -> stego_image_fname,"r" );

    // Check if the file was opened successfully
    printf("\n>>>>>>>>>>>>>>>Open files<<<<<<<<<<<<<<<\n");
    if( decInfo -> fptr_stego_image == NULL)
    {
        printf("Stego file is not available.\n"); // Print error if file opening failed
        return e_failure; // Return failure status
    }
    else
    {
        printf("\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
        printf("Stego file was opened without errors.\n"); // Print success message if file opened correctly
    }
    return e_success; // Return success status
}

Status decode_magic_string_size(DecodeInfo *decInfo)    // Function to decode the size of the magic string from the stego image
{
   char data_buffer[32];    // Buffer to store 32 bytes of data read from the stego image
   fseek(decInfo->fptr_stego_image, 54, SEEK_SET);    // Move the file pointer to byte 54 (after BMP header)
   fread(data_buffer,1,32,decInfo->fptr_stego_image);    // Read 32 bytes of data from the stego image into data_buffer
   decInfo->magic_string_size=decode_size_to_lsb(data_buffer);    // Decode the size of the magic string from the least significant bits of data_buffer
   return e_success;    // Return success status
}

Status decode_magic_string(DecodeInfo *decInfo)    // Function to decode and verify the magic string from the stego image
{
    if (decode_magic_string_size(decInfo) != e_success)    // Check if decoding the magic string size was successful
    {
        printf("Error: Decoding of magic string size failed.\n");    // Print error message if decoding fails
        return e_failure;    // Return failure status
    }
    printf("\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
    printf("Decoding of magic string size was successful.\n");    // Print success message for magic string size decoding
    decode_image_to_data(decInfo->magic_string_size,decInfo->fptr_stego_image,decInfo->magic_string);    // Decode the actual magic string from the stego image
    //printf("Magic string entered by user: %s\n", original_magic_string);
    //printf("Magic string after decoding: %s\n", decInfo->magic_string);

    if(strcmp(decInfo->magic_string,original_magic_string) == 0)    // Compare decoded magic string with original magic string
    {
        printf("Decoded magic string matches the user-entered magic string.\n");    // Print message if both strings match
        return e_success;    // Return success status
    }
    else
    {
        printf("Decoded magic string do not matched the user-entered magic string.\n");    // Print message if strings do not match
        return e_failure;    // Return failure status
    }
}


Status decode_image_to_data(int size, FILE *fptr_stego_image, char arr[])    // Function to decode hidden data (characters) from the stego image
{
    char data_buffer[8];    // Buffer to store 8 bytes of data (used to extract 1 character)
    for(int i = 0; i < size ; i++)    // Loop through each character to be decoded
    {
        fread(data_buffer, 1, 8, fptr_stego_image);    // Read 8 bytes from the stego image file
        arr[i] = decode_byte_to_lsb(data_buffer);    // Decode one character from the least significant bits of data_buffer
    }
    arr[size] = '\0';    // Add null terminator to mark the end of the decoded string
    return e_success;    // Return success status
}


char decode_byte_to_lsb(char *data_buffer)    // Function to decode one byte of data from the least significant bits of 8 bytes
{
    unsigned char decoded = 0;    // Variable to store the reconstructed decoded character
    for (int i = 0; i < 8; i++)    // Loop through each of the 8 bits
    {
        int bit = data_buffer[i] & 1;    // Extract the least significant bit (LSB) from each byte
        decoded |= (bit << (7 - i));    // Shift the extracted bit to its correct position and combine it into 'decoded'
    }
    return decoded;    // Return the final decoded character
}


Status decode_secret_file_extn(DecodeInfo *decInfo)    // Function to decode the secret file extension from the stego image
{
    char data_buffer[32];    // Buffer to store 32 bytes of data read from the stego image
    fread(data_buffer,1,32,decInfo->fptr_stego_image);    // Read 32 bytes from the stego image file
    decInfo->file_extn_size=decode_size_to_lsb(data_buffer);    // Decode the size of the file extension from the LSBs of the buffer
    //printf("Decoded file extension size: %d\n", decInfo->file_extn_size);
    decode_image_to_data(decInfo->file_extn_size, decInfo->fptr_stego_image,decInfo->file_extn);    // Decode the actual file extension from the stego image
    //printf("Decoded file extension: %s\n", decInfo->file_extn);
    strcat(decInfo->output_fname,decInfo->file_extn);    // Append the decoded file extension to the output file name
    decInfo -> fptr_output = fopen(decInfo -> output_fname,"w" );    // Open the output file in write mode
    printf("Successfully opened the output file.\n");    // Print success message after opening the output file
    return e_success;    // Return success status
}

int decode_size_to_lsb(char *data_buffer)    // Function to decode a 32-bit integer size value from the least significant bits of 32 bytes
{
    int decoded = 0;    // Variable to store the reconstructed decoded size value
    for (int i = 0; i < 32; i++)    // Loop through each of the 32 bits
    {
        int bit = data_buffer[i] & 1;    // Extract the least significant bit (LSB) from each byte
        decoded |= (bit << (31 - i));    // Shift the bit to its correct position and combine it into 'decoded'
    }
    return decoded;    // Return the final decoded integer value
}


Status decode_secret_file_size(DecodeInfo *decInfo)    // Function to decode the size of the secret file from the stego image
{
    char data_buffer[32];    // Buffer to hold 32 bytes of data read from the stego image
    fread(data_buffer,1,32,decInfo->fptr_stego_image);    // Read 32 bytes from the stego image file
    decInfo->secret_file_size=decode_size_to_lsb(data_buffer);    // Decode the secret file size from the least significant bits of the buffer
    return e_success;    // Return success status
}

Status decode_secret_file_data(DecodeInfo *decInfo)    // Function to decode the secret file data hidden inside the stego image
{
    char data_buffer[8];    // Buffer to store 8 bytes of data (used to extract one character)
    for (int i = 0; i < decInfo->secret_file_size; i++)    // Loop through each byte of the secret file
    {
        fread(data_buffer, 1, 8, decInfo->fptr_stego_image);    // Read 8 bytes from the stego image file
        char decoded_char = decode_byte_to_lsb(data_buffer);    // Decode one character from the least significant bits
        fwrite(&decoded_char, 1, 1, decInfo->fptr_output);    // Write the decoded character to the output file
    }
    return e_success;    // Return success status
}










