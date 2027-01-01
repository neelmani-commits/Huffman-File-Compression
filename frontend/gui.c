/* Mac window for the Huffman compressor. Dialogs are shown through osascript. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include "frequency.h"
#include "huffman.h"
#include "compression.h"
#include "decompress.h"

#define LEN 4096

/* Runs a one-line AppleScript. Returns 0 if the user cancelled. */
static int dialog(const char *script, const char *arg, char *reply){
    int fd[2];
    if(pipe(fd)!=0) return 0;
    pid_t pid=fork();
    if(pid<0) return 0;
    if(pid==0){
        dup2(fd[1],STDOUT_FILENO);
        close(fd[0]); close(fd[1]);
        execlp("osascript","osascript","-e","on run argv","-e","activate","-e",script,
               "-e","end run",arg,(char*)NULL);
        _exit(127);
    }
    close(fd[1]);
    FILE *p=fdopen(fd[0],"r");
    size_t n=fread(reply,1,LEN-1,p);
    reply[n]='\0';
    if(n>0 && reply[n-1]=='\n') reply[n-1]='\0';
    fclose(p);
    int status;
    waitpid(pid,&status,0);
    return WIFEXITED(status) && WEXITSTATUS(status)==0;
}

static void message(const char *text){
    char reply[LEN];
    dialog("display dialog (item 1 of argv) with title \"File Compressor\" "
           "buttons {\"OK\"} default button \"OK\"",text,reply);
}

static long fileSize(const char *path){
    struct stat s;
    return stat(path,&s)==0 ? (long)s.st_size : -1;
}

static int sameFile(const char *a,const char *b){
    struct stat x,y;
    return stat(a,&x)==0 && stat(b,&y)==0 && x.st_dev==y.st_dev && x.st_ino==y.st_ino;
}

static int compressPath(const char *in,const char *out){
    long size=fileSize(in);
    if(size<=0 || size>2147483647L) return 0;
    FILE *fp=fopen(in,"rb");
    if(fp==NULL) return 0;
    int freq[256], length[256];
    char codes[256][256];
    struct node *nodes[256];
    countFrequency(fp,freq);
    int count=createInitialNodes(freq,nodes);
    struct node *root=count>0 ? buildHuffmanTree(nodes,count) : NULL;
    FILE *out_fp=root ? fopen(out,"wb") : NULL;
    int ok=0;
    if(out_fp!=NULL){
        generatecode(root,codes,length);
        ok=compressFile(fp,out_fp,codes,length,freq);
        if(fclose(out_fp)!=0) ok=0;
    }
    fclose(fp);
    return ok;
}

/* Checks the frequency table, so a wrong file is rejected. */
static int isCompressed(const char *path){
    FILE *fp=fopen(path,"rb");
    if(fp==NULL) return 0;
    int freq[256], used=0;
    long long total=0;
    int ok=fread(freq,sizeof(int),256,fp)==256;
    fclose(fp);
    if(!ok) return 0;
    for(int i=0;i<256;i++){
        if(freq[i]<0) return 0;
        if(freq[i]>0) used++;
        total+=freq[i];
    }
    long long bits=(long long)(fileSize(path)-(long)sizeof(freq))*8;
    return used>0 && total<=2147483647LL && (used==1 || total<=bits);
}

static int decompressPath(const char *in,const char *out){
    if(!isCompressed(in)) return 0;
    FILE *fp=fopen(in,"rb");
    if(fp==NULL) return 0;
    FILE *out_fp=fopen(out,"wb");
    int ok=0;
    if(out_fp!=NULL){
        ok=decompressFile(fp,out_fp);
        if(fclose(out_fp)!=0) ok=0;
    }
    fclose(fp);
    return ok;
}

int main(void){
    char choice[LEN], in[LEN], out[LEN], name[LEN], text[LEN*2];
    while(dialog("button returned of (display dialog \"What would you like to do?\" "
                 "with title \"File Compressor\" "
                 "buttons {\"Quit\", \"Decompress\", \"Compress\"} default button \"Compress\")",
                 "",choice) && strcmp(choice,"Quit")!=0){
        int compressing=strcmp(choice,"Compress")==0;
        if(!dialog("POSIX path of (choose file with prompt \"Select a file\")","",in))
            continue;
        const char *slash=strrchr(in,'/');
        const char *base=slash ? slash+1 : in;
        size_t len=strlen(base);
        if(compressing)
            snprintf(name,LEN,"%s.bin",base);
        else if(len>4 && strcmp(base+len-4,".bin")==0)
            snprintf(name,LEN,"%.*s",(int)(len-4),base);
        else
            snprintf(name,LEN,"restored_%s",base);
        if(!dialog("POSIX path of (choose file name with prompt \"Save as\" "
                   "default name (item 1 of argv))",name,out))
            continue;
        if(sameFile(in,out)){
            message("Choose a different name from the original file.");
            continue;
        }
        int ok=compressing ? compressPath(in,out) : decompressPath(in,out);
        if(!ok)
            message(compressing ? "Compression failed. Empty files can't be compressed."
                                : "Decompression failed. Is this a compressed file?");
        else{
            snprintf(text,sizeof(text),"Done!\nInput: %ld bytes\nOutput: %ld bytes",
                     fileSize(in),fileSize(out));
            message(text);
        }
    }
    return 0;
}
