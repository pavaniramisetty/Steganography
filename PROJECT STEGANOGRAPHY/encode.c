#include<stdio.h>
#include<string.h>
#include"types.h"
#include"encode.h"
#include"common.h"


Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    printf("\n>>>>>>>>>>>>>>> Read & Validate <<<<<<<<<<<<<<<\n");
    // Check if the 2nd argument (source image file) has .bmp extension
    if (strlen(argv[2]) > 4 && strcmp(argv[2] + strlen(argv[2]) - 4, ".bmp") == 0)
{
    printf("\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
    printf("The file %s exists.\n", argv[2]);
    encInfo->src_image_fname = argv[2]; // Store source image file name
}
else
{
    printf("\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
    printf("The file %s does not exist.\nNOTE: Please check the file name and extension!\n", argv[2]);
    return e_failure; // Return failure if invalid source image
}

    // Check if the 3rd argument (secret file) has .txt extension
    if (strlen(argv[3]) > 4 && strcmp(argv[3] + strlen(argv[3]) - 4, ".txt") == 0)
{
    printf("The file %s exists.\n", argv[3]);
    encInfo->secret_fname = argv[3]; // Store secret file name
}
else
{
    printf("The file %s does not exist.\nNOTE: Please check the file name and extension!\n", argv[3]);
    return e_failure; // Return failure if invalid secret file
}

    // Check if the 4th argument (stego image file) is provided
    if (argv[4] != NULL)
{
    // Check if it contains ".bmp" and is not just ".bmp"
    if (strstr(argv[4], ".bmp") != NULL && strcmp(argv[4], ".bmp") != 0)
    {
        printf("The file %s exists.\n", argv[4]);
        encInfo->stego_image_fname = argv[4]; // Store stego image file name
    }
    else
    {
        printf("Invalid or missing file name before .bmp extension.\n");
        printf("NOTE: Please check the file name and extension!\n");
        return e_failure; // Return failure if invalid stego image
    }
}
else
{
    encInfo->stego_image_fname = "stego.bmp"; // Use default output file name
}

return e_success; // Return success if all validations passed

}


Status do_encoding(EncodeInfo *encInfo)
{
    // Try to open all necessary files
    if(open_files(encInfo) == e_success)
    {
        printf("Successfully opened all required files.\n");
        printf("\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
        // Check if source image has enough capacity to hold secret data
        printf("\n>>>>>>>>>>>>>>>ENCODING<<<<<<<<<<<<<<<\n");
        if (check_capacity(encInfo) == e_success)
        {
            printf("\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
            printf("Image verified — enough space available for data.\n");
            // Copy the BMP header from source to stego image
            if(copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image) ==e_success)
            { 
                printf("BMP header copied successfully.\n");
                // Encode the size of the magic string
                if(encode_magic_string_size(encInfo)==e_success)
                {
                    printf("Successfully encoded the size of Magic string.\n");
                    // Encode the actual magic string
                    if(encode_magic_string(original_magic_string,encInfo)==e_success)
                    { 
                        printf("Successfully encoded the Magic string.\n");
                        // Get and encode the file extension of the secret file
                        char *file_extn = strstr(encInfo->secret_fname, ".txt");
                        if(encode_secret_file_extn(file_extn,encInfo)==e_success)
                        {
                            printf("Successfully encoded the secret file extension.\n");
                            // Encode the size of the secret file
                            if(encode_secret_file_size(encInfo->size_secret_file,encInfo)==e_success)
                            {
                                printf("Successfully encoded the secret file size.\n");
                                // Encode the actual secret data
                                if(encode_secret_file_data(encInfo)==e_success)
                                {
                                    printf("Successfully encoded the secret data.\n");
                                    // Copy remaining data from source image to stego image
                                    if(copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_success)
                                    {
                                        printf("Successfully copied all remaining data.\n");
                                        printf("\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
                                    }
                                    else
                                    {
                                        printf("Error: Could not encode the remaining portion of the data.\n");
                                        return e_failure; // Failure while copying remaining data
                                    }
                                }
                                else
                                {
                                    printf("Error: Could not encode the secret data.\n");
                                    return e_failure; // Failure while encoding secret data
                                }
                            }
                            else
                            {
                                printf("Error: Could not encode the size of the secret file.\n");
                                return e_failure; // Failure while encoding secret file size
                            }
                        }
                        else
                        {
                            printf("Error: Could not encode the secret file extension.\n");
                            return e_failure; // Failure while encoding file extension
                        }
                    }
                    else
                    {
                        printf("Error: Could not encode the magic string.\n");
                        return e_failure; // Failure while encoding magic string
                    }
                }
                else
                {
                    printf("Error: Could not encode the magic string size.\n");
                    return e_failure; // Failure while encoding magic string size
                }
            }
            else
            {
                printf("Error: Unable to copy the BMP header.\n");
                return e_failure; // Failure while copying BMP header
            }
        }
        else
        {
            printf("Error: The image doesnot have enough space to hold the secret data.\n");
            return e_failure; // Failure due to insufficient image capacity
        }
    }
    else
    {
        printf("Error: Unable to open one or more required files.\n");
        return e_failure; // Failure due to file opening error
    }

    return e_success; // Return success if encoding completed successfully
}

Status open_files(EncodeInfo *encInfo)
{
    // Open the source image file in read mode
    encInfo -> fptr_src_image = fopen(encInfo -> src_image_fname,"r" );
printf("\n>>>>>>>>>>>>>>>Open Files<<<<<<<<<<<<<<<\n");
    if( encInfo -> fptr_src_image == NULL)
    {
        printf("File error: Source file missing or unavailable.\n");
        return e_failure; // Return failure if source file not found
    }
    else
    {
        printf("\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");
        printf("Successfully opened the source file for processing.\n");
    }
    
    // Open the secret file in read mode
    encInfo -> fptr_secret = fopen(encInfo -> secret_fname,"r" );

    if( encInfo -> fptr_secret == NULL)
    {
        printf("File error: Secret file missing or unavailable.\n");
        return e_failure; // Return failure if secret file not found
    }
    else
    {
        printf("Successfully opened the secret file for processing.\n");
    }

    // Open the stego image file in write mode
    encInfo -> fptr_stego_image = fopen(encInfo -> stego_image_fname,"w" );

    if( encInfo -> fptr_stego_image == NULL)
    {
        printf("File error: Stego file missing or unavailable.\n");
        return e_failure; // Return failure if stego file could not be created
    }
    else
    {
        printf("Successfully opened the stego file for processing.\n");
    }
    
    return e_success; // Return success if all files opened successfully
}


Status check_capacity(EncodeInfo *encInfo)
{
    // Get the total size (capacity) of the BMP image
    encInfo -> image_capacity=get_image_size_for_bmp(encInfo ->fptr_src_image);
    //printf("Image Capacity:%u\n",encInfo -> image_capacity);

    // Get the size of the secret file to be encoded
    encInfo -> size_secret_file=get_file_size(encInfo -> fptr_secret);
    // printf("Size of secret file:%ld\n",encInfo -> size_secret_file);

    // Get the length of the magic string used for encoding
    int len=strlen(original_magic_string);

    // Calculate the required size to hold all data
    long size=(54+(len*4*4*4*(encInfo -> size_secret_file))*8);

    // Check if image capacity is sufficient for encoding
    if(encInfo -> image_capacity > size)
    {
        return e_success; // Enough capacity available
    }
    return e_failure; // Not enough capacity
}

uint get_image_size_for_bmp(FILE *fptr_src_image)
{
    uint width, height;
    // Seek to 18th byte position in BMP header (where width info starts)
    fseek(fptr_src_image, 18, SEEK_SET);

    // Read the width of the image (4 bytes)
    fread(&width, sizeof(int), 1, fptr_src_image);
    //printf("Image width  : %u \n", width);

    // Read the height of the image (next 4 bytes)
    fread(&height, sizeof(int), 1, fptr_src_image);
    // printf("Image height : %u \n", height);

    // Return total image size in bytes (width * height * 3 for RGB)
    return width * height * 3;
}


uint get_file_size(FILE *fptr_secret)
{
    // Move file pointer to the end of the file
    fseek(fptr_secret,0, SEEK_END);

    // Get the current position (total size of file in bytes)
    uint size=ftell(fptr_secret);

    // Return the file size
    return size;
}


Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    rewind(fptr_src_image);  // Move file pointer to the beginning of the source BMP file

    unsigned char arr[54];  // Array to store BMP header (54 bytes)

    // Read the 54-byte BMP header from source image
    if (fread(arr,1,54,fptr_src_image) != 54)
    {
        printf("Error: Could not read the BMP header.\n");
        return e_failure; // Return failure if reading fails
    }

    // Write the BMP header into destination (stego) image
    if (fwrite(arr,1,54,fptr_dest_image)!= 54)
    {
        printf("Error: Could not write the BMP header.\n");
        return e_failure; // Return failure if writing fails
    }

    return e_success; // Return success if header copied successfully
}

Status encode_magic_string_size(EncodeInfo *encInfo)
{
   // Get the length of the magic string
   int size=strlen(original_magic_string);

   // Buffer to hold image data bytes
   char image_buffer[32];

   // Move file pointer to byte 54 (after BMP header)
   fseek(encInfo->fptr_src_image, 54, SEEK_SET);

   // Read 32 bytes from source image
   fread(image_buffer,1,32,encInfo->fptr_src_image);

   // Encode the size of the magic string into LSBs of image data
   encode_size_to_lsb(size,image_buffer);

   // Write the modified bytes into the stego image
   fwrite(image_buffer,1,32,encInfo->fptr_stego_image);

   // Return success status
   return e_success;
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    // Encode the magic string data into the source image and write to stego image
    return encode_data_to_image(original_magic_string, strlen(original_magic_string), encInfo->fptr_src_image, encInfo->fptr_stego_image);
}

Status encode_data_to_image(const char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    // Buffer to hold 8 bytes of image data
    char image_buffer[8];

    // Loop through each byte of data to be encoded
    for(int i = 0; i < size ; i++)
    {
        // Read 8 bytes from source image
        fread(image_buffer,1,8,fptr_src_image);

        // Encode one byte of data into the LSBs of 8 image bytes
        encode_byte_to_lsb(data[i],image_buffer);

        // Write the modified bytes into the stego image
        fwrite(image_buffer,1,8,fptr_stego_image);
    }

    // Return success status after encoding all bytes
    return e_success;
}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
    // Loop through each bit of the data byte (8 bits total)
    for (int i = 0; i < 8; i++)
    {
        // Clear the LSB of image byte and set it to the corresponding bit of data
        image_buffer[i] = (image_buffer[i] & ~1) | ((data >> (7 - i)) & 1);
    }

    // Return success after encoding one byte
    return e_success;
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    // Get the length of the secret file extension
    int size=strlen(file_extn);

    // Buffer to hold 32 bytes of image data
    char image_buffer[32];

    // Read 32 bytes from the source image
    fread(image_buffer,1,32,encInfo->fptr_src_image);

    // Encode the size of the file extension into LSBs of image data
    encode_size_to_lsb(size,image_buffer);

    // Write the modified bytes to the stego image
    fwrite(image_buffer,1,32,encInfo->fptr_stego_image);

    // Encode the actual file extension characters into the image
    encode_data_to_image(file_extn,size, encInfo->fptr_src_image, encInfo->fptr_stego_image);

    // Return success status
    return e_success;
}

Status encode_size_to_lsb(int size, char *image_buffer)
{
    // Loop through 32 bits of the integer size
    for (int i = 0; i < 32; i++)
    {
        // Clear the LSB of each image byte and set it to the corresponding bit of size
        image_buffer[i] = (image_buffer[i] & ~1) | ((size >> (31 - i)) & 1);
    }

    // Return success after encoding all 32 bits
    return e_success;  
}


Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    // Buffer to hold 32 bytes of image data
    char image_buffer[32];

    // Read 32 bytes from the source image
    fread(image_buffer,1,32,encInfo->fptr_src_image);

    // Encode the size of the secret file into the LSBs of image data
    encode_size_to_lsb(encInfo->size_secret_file,image_buffer);

    // Write the modified bytes to the stego image
    fwrite(image_buffer,1,32,encInfo->fptr_stego_image);

    // Return success status
    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    int ch;  // Variable to store each character from the secret file
    char image_buffer[8];  // Buffer to hold 8 bytes of image data

    // Make sure we start from the beginning of the secret file
    rewind(encInfo->fptr_secret);

    // Read each character from the secret file until end of file
    while ((ch = fgetc(encInfo->fptr_secret)) != EOF)
    {
        // Read 8 bytes from the source image
        fread(image_buffer, 1, 8, encInfo->fptr_src_image);

        // Encode each bit of the secret character into LSBs of image bytes
        for (int i = 0; i < 8; i++)
        {
            image_buffer[i] = (image_buffer[i] & ~1) | ((ch >> (7 - i)) & 1);
        }

        // Write the modified bytes to the stego image
        fwrite(image_buffer, 1, 8, encInfo->fptr_stego_image);
    }

    // Return success after encoding the entire secret file
    return e_success;
}


Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char buffer[8];      // Buffer to hold 8 bytes of image data at a time

    while ((fread(buffer, 1, 8, fptr_src)) > 0)   // Read 8 bytes from source image until EOF
    {
        fwrite(buffer, 1, 8, fptr_dest);  // Write the 8 bytes to destination image
    }

    return e_success;   // Return success status after copying remaining data
}
