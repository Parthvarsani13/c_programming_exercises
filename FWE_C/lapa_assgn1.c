/*******************************************************************************
 * Copyright (C) 2024 by Parth Varsani
 *
 * Redistribution, modification or use of this software in source or binary
 * forms is permitted as long as the files maintain this copyright. Users are
 * permitted to modify this and use it to learn about the field of embedded
 * software. Parth Varsani and the University of Colorado are not liable for
 * any misuse of this material.
 * ****************************************************************************/

/**
 * @file    assignment1_f24.c
 * @brief   This assignment demonstrates various bit manipulation functions.
 *          The following functions are included:
 *          - rotate_right
 *          - binstr_to_uint
 *          - int_to_binstr
 *          - hexstr_to_uint
 *          - twiggle_except_bit
 *          - grab_four_bits
 *          - hexdump
 *
 * @author  Parth Varsani
 * @date    September 1st, 2024
 *
 */
#include "assignment1_f24.h"

#define ERROR 0xFFFFFFFFU // for any errors

/**
 * @brief      Rotates the bits of an 8-bit number to the right by a specified number of places.
 *
 * @param[in]  num      The 8-bit number to be rotated.
 * @param[in]  nbits    The number of bit positions to rotate.
 *
 * @return     The resulting 8-bit value after rotation.
 */
uint8_t rotate_right(uint8_t num, uint8_t nbits)
{
    // If nbits is greater than 8, reduce it to a valid range (0-7) by using a bitwise AND with 7
    if (nbits > 8 && nbits < 256)
    {
        nbits &= 7; // This will ensure if nbits remains within the range of 0 to 7
    }

    // Separate the number into two portions: left and right based on the number of bits to rotate
    uint8_t left_portion = num >> nbits;        // Shift the number right by nbits to get the left portion
    uint8_t right_portion = num << (8 - nbits); // Shift the number left by (8 - nbits) to get the right portion

    // Combine the left and right portions using bitwise OR to complete the rotation
    uint8_t result = left_portion | right_portion;

    // Return the rotated result
    return result;
}

/**
 * @brief      Converts a binary string to an unsigned 32-bit integer.
 *
 * @param[in/out]  str  The binary string with "0b" prefix (e.g., "0b00101011").
 *
 * @return     The converted unsigned 32-bit integer, or ERROR if the string is invalid.
 */
uint32_t binstr_to_uint(const char *str)
{
    uint32_t number = 0; // Variable to store the final output

    // Check if the input string is NULL
    if (str == NULL)
    {
        return ERROR; // Return error code for NULL input
    }

    // Check if the string starts with the "0b" prefix
    else if (str[0] != '0' || str[1] != 'b')
    {
        return ERROR; // Return error code if prefix is missing or incorrect
    }

    // Create a pointer to iterate over the string while preserving the original pointer
    const char *str_len = str;

    uint8_t len = 0; // Variable to count the length of the string

    // Loop to calculate the length of the input string
    while (*str_len != '\0')
    {
        len++;
        str_len++;
    }

    // Check if the length of the string is within the valid range (minimum 3 characters: "0b1")
    if (len < 3 || len > 34)
    {
        return ERROR; // Return error code if length is invalid
    }

    /* This loop processes the binary string and converts it to an unsigned integer */
    for (int i = len - 1, j = 0; i > 1; i--, j++)
    {
        // Check if the current character is either '0' or '1'
        if (str[i] == '1' || str[i] == '0')
        {
            // Convert the character to a bit and update the number using bitwise OR and bit shifting
            number |= (str[i] - '0') << j;
        }
        else
        {
            return ERROR; // Return error code if an invalid character is found
        }
    }

    return number; // Return the final converted number
}

/**
 * @brief      Converts a signed integer to a binary string with a '0b' prefix.
 *
 * @param[in/out]  str    The buffer to hold the resulting binary string.
 * @param[in]      size   The size of the buffer.
 * @param[in]      num    The signed integer to convert.
 * @param[in]      nbits  The number of bits to consider in the conversion.
 *
 * @return     The length of the resulting binary string, or ERROR for invalid inputs.
 */
int32_t int_to_binstr(char *str, size_t size, int32_t num, uint8_t nbits)
{
    // Convert num to unsigned representation for easier handling
    uint32_t unsigned_num = 0;

    if (str == NULL) // Check for NULL input string
    {
        return ERROR; // Return error code for NULL input
    }

    // Ensure the number of bits is within a valid range (0-255)
    else if (nbits > 255 || size < nbits + 3)
    {
        str[0] = '\0'; // Set the string as empty if nbits is invalid
        return ERROR;  // Return an error code
    }
    else if (num > (1 << (nbits - 1)) - 1 || num < -(1 << (nbits - 1)))
    {
        str[0] = '\0';      // Check the number lies within the range between min & max value
        return 0xFFFFFFFF;  
    }
    // Convert negative numbers to their 2's complement representation
    else if (num < 0)
    {
        unsigned_num = (1 << nbits) + num;
    }
    // No conversion needed for positive numbers
    else
    {
        unsigned_num = (uint32_t)num;
    }

    // Set the null terminator at the end of the string
    str[size + 2] = '\0';

    // Set the first two characters to '0b' to indicate a binary string
    str[0] = '0';
    str[1] = 'b';

    // Start filling the string from the end, excluding the '0b' prefix
    int i = nbits + 1;

    // Fill the string with the binary representation of the number
    while (i >= 2)
    {
        // Set the current bit (either '1' or '0') based on the least significant bit of num
        str[i--] = (unsigned_num & 1) ? '1' : '0';

        // Shift the number to the right by 1 bit for the next iteration
        unsigned_num = unsigned_num >> 1;
    }

    // Return the length of the binary string (including '0b' prefix)
    return nbits + 2;
}

/**
 * @brief       Converts a hexadecimal string to an unsigned 32-bit integer.
 *
 * @param[in]  str  The hexadecimal string with "0x" prefix (e.g., "0x7ACF").
 *
 * @return      The converted unsigned 32-bit integer, or ERROR if the string is invalid.
 */
uint32_t hexstr_to_uint(const char *str)
{
    uint32_t num = 0;

    if (str == NULL) // Check for NULL input string
    {
        return ERROR; // Return error code for NULL input
    }

    // Check if the string starts with "0x" or "0X" (indicating it's a hex string)
    if (str[0] != '0' || (str[1] != 'x' && str[1] != 'X'))
    {
        // Return a special error code (0xFFFFFFFF) if the format is incorrect
        return ERROR;
    }

    str += 2; // Move the pointer past the "0x" prefix

    size_t hex_digits = 0;

    // Loop through the remaining characters in the string
    while (*str)
    {
        char temp = *str;
        uint32_t summation = 0;

        // Convert the current character to its numeric value
        if (temp >= '0' && temp <= '9')
        {
            summation = temp - '0'; // '0' to '9' maps to 0-9
        }
        else if (temp >= 'A' && temp <= 'F')
        {
            summation = temp - 'A' + 10; // 'A' to 'F' maps to 10-15
        }
        else if (temp >= 'a' && temp <= 'f')
        {
            summation = temp - 'a' + 10; // 'a' to 'f' maps to 10-15
        }
        else
        {
            // Invalid character found in the string
            return ERROR;
        }

        // Update the number by shifting left by 4 bits (one hex digit) and adding the new digit
        num = (num << 4) | summation;

        str++;        // Move to the next character in the string
        hex_digits++; // Increment the count of processed hex digits
    }

    // Ensure the number of hex digits is between 1 and 8
    if (hex_digits < 1 || hex_digits > 8)
    {
        return ERROR;
    }

    return num; // Return the successfully converted number
}

/**
 * @brief      Toggles, sets, or clears all bits except a specified bit in a 32-bit integer.
 *
 * @param[in]  input      The 32-bit integer to modify.
 * @param[in]  bit        The bit position to exclude from the operation.
 * @param[in]  operation  The operation to perform (SET, CLEAR, TOGGLE).
 *
 *
 * @return     The modified 32-bit integer after applying the specified operation.
 */
uint32_t twiggle_except_bit(uint32_t input, int bit, operation_t operation)
{
    if (operation == SET)
    {
        /*
         * SET Operation:
         * 1) Create a mask by shifting 1 left by 'bit' positions.
         * 2) Invert the mask to flip all bits except the 'bit'th bit.
         * 3) OR the inverted mask with the input to set all bits except the 'bit'th bit.
         */
        return (input | ~(1 << bit));
    }

    else if (operation == CLEAR)
    {
        /*
         * CLEAR Operation:
         * 1) Create a mask by shifting 1 left by 'bit' positions.
         * 2) AND the mask with the input to keep only the 'bit'th bit and clear all others.
         */
        return (input & (1 << bit));
    }

    else
    {
        /*
         * TOGGLE Operation:
         * 1) Create a mask by shifting 1 left by 'bit' positions.
         * 2) XOR the mask with the input to toggle the 'bit'th bit.
         * 3) Invert the result to toggle all bits except the 'bit'th bit.
         */
        return ~(input ^ (1 << bit));
    }

    return 0;
}

/**
 * @brief      Extracts four consecutive bits from a 32-bit integer starting from a specified bit position.
 *
 * @param[in]  input       The 32-bit integer to extract bits from.
 * @param[in]  start_bit   The starting bit position for extraction.
 *
 * @return     The extracted 4-bit value, or ERROR if the starting bit is invalid.
 */
uint32_t grab_four_bits(uint32_t input, int start_bit)
{
    // Validate the start_bit to ensure it's within the range of valid bit positions
    if (start_bit < 0 || start_bit > 28)
    {
        return ERROR; // Return error code if start_bit is out of range
    }

    uint32_t output = 0; // Initialize the output to 0

    // Loop to extract 4 bits starting from start_bit
    for (int i = 0; i < 4; i++)
    {
        // Shift the input right by (start_bit + i) positions
        int shifted_input = input >> (start_bit + i);

        // Extract the least significant bit (the bit at position (start_bit + i))
        int extracted_bit = shifted_input & 1;

        // Set the extracted bit in the output at the correct position (i)
        output |= extracted_bit << i;
    }

    return output; // Return 0 to indicate successful execution
}

/**
 * @brief Converts a memory region to a hexadecimal dump string.
 *
 * This function takes a memory region and generates a hexadecimal dump string,
 * including the offset, hex values, and ASCII representation.
 *
 * @param str   The output buffer to store the hexadecimal dump.
 * @param size  The size of the output buffer.
 * @param loc   The memory location to be dumped.
 * @param nbytes The number of bytes to dump.
 *
 * @return A pointer to the output buffer containing the hexadecimal dump.
 * @ref Took reference from the Web about logic development for this problem.
 */
char *hexdump(char *str, size_t size, const void *loc, size_t nbytes)
{
    const unsigned char *ptr = (const unsigned char *)loc; // Pointer to the memory region
    //size_t offset = 0;                                     // Offset in the memory dump
    int line_checker = 0;                                  // Line counter for formatting

    if (nbytes > 65535)
    {
        // Handle error: nbytes exceeds 2 bytes
        return NULL;
    }

    // Ensure buffer size is sufficient
    // Calculate the number of characters needed per line
    // (8 offset digits + "  " + 3 * 8 bytes + newline)
    // Calculate the number of lines needed for the dump (each line represents 8 bytes)
    if (size < ((nbytes / 8) + 1) * 41 + 1)
    {
        str[0] = '\0'; // If not, set the first character to null terminator
        return str;    // Return the empty string
    }

    // Clear the output buffer
    for (int i = 0; i < size; i++)
    {
        str[i] = 0;
    }

    // Iterate over each byte in the memory region
    for (int i = 0; i < nbytes; i++)
    {
        if (((i & 7) == 0) || line_checker == 16)
        { // Check if i is a multiple of 8
            //offset = i;
            line_checker++;
        }
        else
        {
            str[i] = ptr[i];
            line_checker = 0;
        }
    }

    // Append a null terminator at the end of the output buffer
    *str = '\0';

    return str;
}