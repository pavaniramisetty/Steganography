/*
NAME : Pavani Ramisetty
DATE : Oct 27 2025
DESCRIPTION :
The application accepts an image file say .bmp along with a text file that contains the message to be steged
Analyze the size of the message file to check whether the message could fit in the provided .bmp image
Provide an option to steg a magic string which could be useful to identify whether the image is steged or not
The application should provide an option to decrypt the file
This has to be a command-line application and all the options have to be passed as a command-line argument
PROJECT NAME : STEGANOGRAPHY
*/

//Header files
#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "decode.h"
#include "common.h"

// Global variable for magic string used in both encoding and decoding
char original_magic_string[100];

int main(int argc, char *argv[])
{
    // Check if the number of arguments provided is valid
    if (check_arguments_count(argc) == e_failure)
    {
       printf("Invalid input! Number of arguments doesn't match the required format.\n");
       printf("To encode: use -->\n");
       printf("    ./a.out -e  source_image.bmp secret_file.txt [stego_image.bmp] (optional)\n");
       printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
       printf("To decode: use -->\n");
       printf("    ./a.out -d  stego_image.bmp  [output_text.txt] (optional)\n");
       printf("\n");
    }
    else
    {
        // Ask user to enter the magic string before encoding/decoding
        printf("Enter the magic_string: ");
        scanf("%s", original_magic_string);

        // Check if user wants to encode
        if (check_operation_type(argv) == e_encode)
        {
            printf("<><><><><><><><>You selected the encoding operation<><><><><><><><>\n");
            // Initialize the structure for encoding
            EncodeInfo encInfo;

            // Read and validate the input arguments for encoding
            if (read_and_validate_encode_args(argv, &encInfo) == e_success)
            {
                printf("Read and validate is successful.\n");
                printf("\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");

                // Perform the encoding operation
                if (do_encoding(&encInfo) == e_success)
                {
                    printf("Data encoding completed successfully.\n");
                    printf("\n----------------- * * * * * -----------------\n");
                    printf("\n");
                }
                else
                {
                    printf("Error: Data encoding was not successful.\nPlease check again.\n");
                    return e_failure;
                }
            }
            else
            {
                printf("Read and validate unsuccessful.\n");
                printf("\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
                return e_failure;
            }
        }
        // Check if user wants to decode
        else if (check_operation_type(argv) == e_decode)
        {
            printf("<><><><><><><><>You selected the decoding operation<><><><><><><><>\n");
            // Initialize the structure for decoding
            DecodeInfo decInfo;
            // Read and validate the input arguments for decoding
            if (read_and_validate_decode_args(argv, &decInfo) == e_success)
            {
                printf("Read and validate decode is successful.\n");
                printf("\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");

                // Perform the decoding operation
                if (do_decoding(&decInfo) == e_success)
                {
                    printf("Data decoding completed successfully.\n");
                    printf("\n----------------- * * * * * -----------------\n");
                    printf("\n");
                }
                else
                {
                    printf("Error: Data decoding was not successful.\nPlease check again.\n");
                    return e_failure;
                }
            }
            else
            {
                printf("Read and validate decode unsuccessful.\n");
                printf("\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
                return e_failure;
            }
        }
        else
        {
            // Unsupported operation type
            printf("Error: Unsupported operation type.\n");

            return e_failure;
        }
    }

    return e_success;
}

// Function to check the number of arguments
Status check_arguments_count(int argc)
{ 
    if(argc>=3)
    {
        return e_success;
    }
    return e_failure;
    
}
// Function to determine the operation type based on argv[1]
OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1],"-e")==0)
    {
        return e_encode;
    }
    else if(strcmp(argv[1],"-d")==0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }

}
