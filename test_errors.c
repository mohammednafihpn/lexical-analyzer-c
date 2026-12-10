#include <stdio.h>

// 1. Variable should not start with a number
int age;
int 2age;

// 2. Binary number validation
int bin_valid = 0b1010;
int bin_invalid = 0b102;

// 3. Octal number validation
int oct_valid = 0755;
int oct_invalid = 089;

// 4. Hexadecimal number validation
int hex_valid = 0x1A3F;
int hex_invalid = 0x1G;

// 5. Decimal number should not contain alphabets
int dec_valid = 12345;
int dec_invalid = 123abc;

// 8. Square brackets must be on the same line
int arr_valid[10];
int arr_invalid[
20];

// 7. Parentheses properly closed
int check_paren() {
    if (age > 10 {
        return 1;
    }
}

// 6. Curly braces properly closed
int check_curly() {
    int x = 5;