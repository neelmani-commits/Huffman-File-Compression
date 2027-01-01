#ifndef COMPRESSION_H
#define COMPRESSION_H
#include <stdio.h>

int compressFile(FILE *fp, FILE *out_fp, char codes[256][256], int length[256], int freq[256]);

#endif

