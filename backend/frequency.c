#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "frequency.h"
void countFrequency(FILE *fp , int freq[]){
    for(int i=0;i<256;i++){
        freq[i]=0;
    }
    int ch;
    while ((ch = fgetc(fp)) != EOF) {
        freq[(unsigned char)ch]++;
    }
}