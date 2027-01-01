#include <stdio.h>
#include <stdlib.h>
#include "huffman.h"
#include <string.h>
struct node *createnode(unsigned char ch , int fr){
    struct node *new=(struct node*)malloc(sizeof(struct node));
    if(new==NULL){
        return NULL;
    }
    new->ch=ch;
    new->fr=fr;
    new->left=NULL; new->right=NULL;
    return new;
}
int createInitialNodes(int freq[], struct node *nodes[]){
    int count=0;
    for(int i =0;i<256;i++){
        if(freq[i]>0){
            nodes[count] = createnode((unsigned char)i, freq[i]);
            if(nodes[count]==NULL){
                
                return -1;
            }
            count++;
        }
        
    }
    return count;
    
}

void sortnode(struct node *nodes[],int count){
    for(int i=0;i<count-1;i++){
        for(int j=0;j<count-1-i;j++){
            if(nodes[j]->fr > nodes[j+1]->fr){
                struct node *temp=nodes[j];
                nodes[j]=nodes[j+1];
                nodes[j+1]=temp;
            }
        }
    }
}





struct node *buildHuffmanTree(struct node *nodes[], int count){
    if(count==0){
        return NULL;
    }
    if(count==1){
        return nodes[0];
    }
    while(count>1){
        sortnode(nodes,count);
        struct node *left=nodes[0];
        struct node *right=nodes[1];
        int sum=left->fr + right->fr;
        struct node *parent = createnode(0,sum);
        if(parent==NULL){
            return NULL;
        }
        parent->right=right;
        parent->left=left;
        for(int i = 2; i < count; i++){
            nodes[i-2] = nodes[i];
            }   
        nodes[count-2]=parent;
        count--;
    }
    return nodes[0];
}

void generateCodesRecursive(struct node *root, char codes[256][256], int length[256], char path[256], int depth){
    if(root == NULL){
        return;
    }
    if(root->left == NULL && root->right == NULL){
        if(depth == 0){
            codes[root->ch][0] = '0';
            codes[root->ch][1] = '\0';
            length[root->ch] = 1;
        }
        else{
            path[depth] = '\0';
            strcpy(codes[root->ch], path);
            length[root->ch] = depth;
        }
    }
    else{
        path[depth] = '0';
        generateCodesRecursive(root->left, codes, length, path, depth+1);

        path[depth] = '1';
        generateCodesRecursive(root->right, codes, length, path, depth+1);
    }
}


void generatecode(struct node *root , char codes[256][256],int length[256] ){
    char path[256];
    generateCodesRecursive(root,codes,length,path,0);
}