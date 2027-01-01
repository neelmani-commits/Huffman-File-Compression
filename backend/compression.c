#include <stdio.h>
#include <stdlib.h>
#include "compression.h"
#include <string.h>
int compressFile(FILE *fp, FILE *out_fp, char codes[256][256], int length[256], int freq[256]){
    rewind(fp);
    if(fwrite(freq, sizeof(int), 256, out_fp) != 256){
    return 0;
    }
    int ch;
    unsigned char currentByte = 0;
    int bitCount = 0;
    int lastBitCount;
    while((ch = fgetc(fp)) != EOF){
        char *code = codes[(unsigned char)ch];
        for(int i = 0; i < length[(unsigned char)ch]; i++){
            int bit = code[i] - '0';
            currentByte = (currentByte << 1) | bit;
            bitCount++;
            if(bitCount == 8){
            if(fwrite(&currentByte, sizeof(unsigned char), 1, out_fp) != 1){
            return 0;
            }
            currentByte = 0;
            bitCount = 0;
            }
        }
    }
    lastBitCount = bitCount;
    if(bitCount > 0){
    currentByte <<= (8 - bitCount);
    if(fwrite(&currentByte, sizeof(unsigned char), 1, out_fp) != 1){
    return 0;
    }
    }
    return 1;
}
