#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "frequency.h"
#include "huffman.h"
#include "compression.h"
#include "decompress.h"

int compress(){
    char f_name[100];
    printf("Enter file name: ");
    fgets(f_name,sizeof(f_name),stdin);
    f_name[strcspn(f_name,"\n")]='\0';
    FILE *fp=fopen(f_name,"rb");
    if(fp==NULL){
        printf("File not found\n");
        return 0;
    }
    int freq[256];
    countFrequency(fp,freq);
    struct node *nodes[256];
    int count=createInitialNodes(freq,nodes);
    if(count<=0){
        printf("File is empty\n");
        fclose(fp);
        return 0;
    }
    struct node *root=buildHuffmanTree(nodes,count);
    if(root==NULL){
        fclose(fp);
        return 0;
    }
    char codes[256][256];
    int length[256];
    generatecode(root,codes,length);
    char out_name[200];
    char *dot=strrchr(f_name,'.');
    int name_length;
    if(dot!=NULL){
        name_length=dot-f_name;
    }
    else{
        name_length=strlen(f_name);
    }
    strncpy(out_name,f_name,name_length);
    out_name[name_length]='\0';
    strcat(out_name,"_compressed.bin");
    FILE *out_fp=fopen(out_name,"wb");
    if(out_fp==NULL){
        printf("Cannot create output file\n");
        fclose(fp);
        return 0;
    }
    int status=compressFile(fp,out_fp,codes,length,freq);
    fclose(fp);
    fclose(out_fp);
    if(status==0){
        printf("Compression failed\n");
        return 0;
    }
    printf("Compression successful\n");
    printf("Output file: %s\n",out_name);
    return 1;
}



int decompress(){
    char f_name[100];
    char out_name[200];
    printf("Enter compressed file name: ");
    fgets(f_name,sizeof(f_name),stdin);
    f_name[strcspn(f_name,"\n")]='\0';
    FILE *compressed_fp=fopen(f_name,"rb");
    if(compressed_fp==NULL){
        printf("File not found\n");
        return 0;
    }
    printf("Enter output file name: ");
    fgets(out_name,sizeof(out_name),stdin);
    out_name[strcspn(out_name,"\n")]='\0';
    FILE *output_fp=fopen(out_name,"wb");
    if(output_fp==NULL){
        printf("Cannot create output file\n");
        fclose(compressed_fp);
        return 0;
    }
    int status=decompressFile(compressed_fp,output_fp);
    fclose(compressed_fp);
    fclose(output_fp);
    if(status==0){
        printf("Decompression failed\n");
        return 0;
    }
    printf("Decompression successful\n");
    printf("Output file: %s\n",out_name);
    return 1;
}



int main(){
    int choice;
    while(1){
        printf("\n1. Compress a file\n");
        printf("2. Decompress a file\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d",&choice);
        getchar();
        if(choice==1){
            compress();
        }
        else if(choice==2){
            decompress();
        }
        else if(choice==3){
            printf("Exiting!\n");
            break;
        }
        else{
            printf("Invalid choice\n");
        }
    }
    return 0;
}
