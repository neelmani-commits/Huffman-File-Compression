#ifndef HUFFMAN_H
#define HUFFMAN_H
struct node {
    unsigned char ch;
    int fr;
    struct node *left;
    struct node *right;
};
struct node *createnode(unsigned char ch , int fr);
int createInitialNodes(int freq[], struct node *nodes[]);
struct node *buildHuffmanTree(struct node *nodes[],int count);
void sortnode(struct node *nodes[],int count);
void generatecode(struct node *root , char code[256][256],int length[256]);
#endif