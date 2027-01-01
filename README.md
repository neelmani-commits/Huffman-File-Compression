# Huffman File Compressor

This is a file compression project I built using C and the Huffman Coding algorithm.

I wanted to understand how compression actually works, so I decided to build one from scratch instead of using an existing library.

The program can compress a file and decompress it whenever needed. I also made a graphical interface so that you don't have to work with everything through the terminal.

## What can it do?

- Compress files using Huffman Coding.
- Decompress compressed files.
- Handle different types of files, including text, images and other binary files.
- Recreate the original file without losing data.
- Provide a graphical interface to make things easier.

## How does it work?

First, the program reads the file and counts how frequently each byte appears.

It then builds a Huffman tree using those frequencies. Based on the tree, each byte gets its own binary code. Bytes that appear more often get shorter codes, which helps reduce the file size.

The program saves the encoded data in a compressed file. When decompressing, it rebuilds the same tree and uses it to recover the original file.

## Built With

- C
- File Handling
- Binary Trees
- Huffman Coding
- Git and GitHub

## Folder Structure

- `backend/` – All the compression and decompression logic.
- `frontend/` – The graphical interface and build script.

## Running the Project

The project includes a build script for macOS.

```bash
cd frontend
chmod +x make_app.sh
./make_app.sh
```

## About

This was a personal project I built to improve my understanding of C, file handling, binary operations and data structures.

**Made by Neelmani Pandey.**