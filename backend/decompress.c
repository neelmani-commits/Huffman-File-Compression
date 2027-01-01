
#include <stdio.h>
#include <stdlib.h>
#include "decompress.h"
#include "huffman.h"

int decompressFile(FILE *compressed_fp, FILE *output_fp) {
    int freq[256];
    if (fread(freq, sizeof(int), 256, compressed_fp) != 256) {
        return 0;
    }
    struct node *nodes[256];
    int count = createInitialNodes(freq, nodes);
    if (count <= 0) {
        return 0;
    }
    struct node *root = buildHuffmanTree(nodes, count);
    if (root == NULL) {
        return 0;
    }
    int total = 0;
    for (int i = 0; i < 256; i++) {
        total += freq[i];
    }
    if (root->left == NULL && root->right == NULL) {
        for (int i = 0; i < total; i++) {
            if (fputc(root->ch, output_fp) == EOF) {
                return 0;
            }
        }
        return 1;
    }
    struct node *current = root;
    int ch;
    int decoded = 0;
    while (decoded < total && (ch = fgetc(compressed_fp)) != EOF) {
        unsigned char byte = (unsigned char)ch;
        for (int i = 7; i >= 0 && decoded < total; i--) {
            int bit = (byte >> i) & 1;
            if (bit == 0) {
                current = current->left;
            }
            else {
                current = current->right;
            }
            if (current == NULL) {
                return 0;
            }
            if (current->left == NULL && current->right == NULL) {
                if (fputc(current->ch, output_fp) == EOF) {
                    return 0;
                }
                decoded++;
                current = root;
            }
        }
    }
    return decoded == total;
}
