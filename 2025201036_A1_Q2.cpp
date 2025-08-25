
#include <iostream>      // For cout
#include <unistd.h>      // For close(), read(), write(), lseek()
#include <fcntl.h>       // For open() and file flags
#include <iostream>      // For cout, cout
#include <algorithm>     // For min(), reverse()
#include <sys/stat.h>    // For mkdir(), stat , fstat
#include <cstdlib>       // For atol()

using namespace std;

const long long BufferSize = 8192; //8K buffer size

//reverse array function
void revBuffer(char buf[], int size){
    int left = 0;
    int right = size - 1;
    while(left < right){
        char temp = buf[left];
        buf[left] = buf[right];
        buf[right] = temp;
        left++;
        right--;
    }
}

//Flag_0
int flag_0_check(int oldFileDis ,int newFileDis , long long size ,long long block){
    
    //created two char array act as an buffer to store the data from input(old) and output file(new).
    char oldbuf[block];
    char newbuf[block];
    long long rem = size;

    while(rem){
        long long bRead = size > block ? block : size ;
        //a1 contains the byte read from old file
        long long a1 =  read(oldFileDis,oldbuf,bRead);  //returns no. of bytes successfully read
        //a2 contains the byte read from new file
        long long a2 =  read(newFileDis,newbuf,bRead);
        //comparing both bytes read     
        if(a1 != a2){
            perror("Whether file contents are correctly processed: No");
            return 1;
        }
        //reversing the new buffer and compare it with old buffer
        revBuffer(newbuf,a1);
        for(long long i=0; i<bRead; i++){
            if(oldbuf[i] != newbuf[i]){
                //return 1 for error
                return 1;
            }
        }
        rem -= bRead;
    }
    //return 0 for sucess
    return 0;
    
}

//Flag_1
int flag_1_check(int oldFileDis ,int newFileDis , long long size){
    
    //starting pos
    long long pos = 0;
    //ending pos
    long long lpos = size;
    //created two char array as an buffer to store the data from input(old) and output file(new).
    char oldbuf[BufferSize];
    char newbuf[BufferSize];
    while(pos < size){
        long long bRead = (size - pos) > BufferSize ? BufferSize : (size - pos);
        //checking and setting lseek(reposition read/write file offset)
        if (lseek(oldFileDis, pos, SEEK_SET) < 0){ 
            return 1;
        }
        //checking and setting lseek(reposition read/write file offset)
        if (lseek(newFileDis, lpos - bRead, SEEK_SET) < 0) { 
            return 1; 
        }
        //a1 contains the byte read from old file
        long long a1 =  read(oldFileDis, oldbuf ,bRead);  //returns no. of bytes successfully read
        //a2 contains the byte read from new file
        long long a2 =  read(newFileDis,newbuf,bRead);
        if (a1 != bRead || a2 != bRead) return 1;

        //reversing the new buffer and compare it with old buffer
        revBuffer(newbuf,a1);
        for(int i=0; i< bRead; i++){
            if(oldbuf[i] != newbuf[i]){
                return 1;
            }            
        }
        pos += bRead;
        lpos -= bRead;
    }
    return 0;
}

//flag 2 check
int flag_2_check(int oldFileDis ,int newFileDis , long long size , long long startInd, long long endInd){
    if (startInd < 0 || startInd >= endInd|| endInd > size) return 1;

    //created two char array as an buffer to store the data from input(old) and output file(new).
    char oldbuf[BufferSize];
    char newbuf[BufferSize];
    //starting position
    long long pos = 0;
    //ending position for first part
    long long lpos = startInd + 1;
    while(pos <= startInd){
        long long bRead = BufferSize > (startInd - pos + 1) ? (startInd - pos + 1) : BufferSize;
        if(bRead < 0)break;
        
        if (lseek(oldFileDis, pos, SEEK_SET) < 0){ 
            return 1;
        }
        if (lseek(newFileDis, lpos - bRead, SEEK_SET) < 0) { 
            return 1; 
        }
         //a1 contains the byte read from old file
        long long a1= read(oldFileDis,oldbuf,bRead);
         //a2 contains the byte read from new file
        long long a2= read(newFileDis,newbuf, bRead);
        if (a1 != bRead || a2 != bRead) return 1;
        revBuffer(newbuf,a1);
        for(long long i=0 ; i<bRead; i++){
            if(oldbuf[i] != newbuf[i]){
                return 1;
            } 
        }
        pos += bRead;
        lpos -= bRead;
    }

    //2nd part
    pos = startInd + 1;
    while(pos < endInd){
        long long bRead = BufferSize > (endInd - pos) ? (endInd - pos) : BufferSize;
        if(bRead < 0)break;
        if (lseek(oldFileDis, pos, SEEK_SET) < 0){ 
            return 1;
        }
        if (lseek(newFileDis,pos, SEEK_SET) < 0) { 
            return 1; 
        }
         //a1 contains the byte read from old file
        long long a1= read(oldFileDis,oldbuf,bRead);
         //a2 contains the byte read from new file
        long long a2= read(newFileDis,newbuf, bRead);
        
        if(a1 != a2){
            perror("Whether file contents are correctly processed: No");
            return 1;
        }
        for(int i=0 ; i<bRead; i++){
            if(oldbuf[i] != newbuf[i]){
                return 1;
            } 
        }
        pos += bRead;
    }

    //3rd part
    pos = endInd + 1;
    lpos = size;
    while(pos < size){
        long long bRead = BufferSize > (size - pos ) ? (startInd - pos ) : BufferSize;
        if(bRead < 0)break;
        if (lseek(oldFileDis, pos, SEEK_SET) < 0){ 
            return 1;
        }
        if (lseek(newFileDis,size - lpos, SEEK_SET) < 0) { 
            return 1; 
        }
         //a1 contains the byte read from old file
        long long a1= read(oldFileDis,oldbuf,bRead);
         //a2 contains the byte read from new file
        long long a2= read(newFileDis,newbuf, bRead);
        if(a1 != a2){
            perror("Whether file contents are correctly processed: No");
            return 1;
        }
        revBuffer(newbuf,a1);
        for(long long i=0 ; i<bRead; i++){
            if(oldbuf[i] != newbuf[i]){
                return 1;
            } 
        }
        pos += bRead;
        lpos -= bRead;  
    }

    return 0;
}

//permission function will take the pathname as input and display the permissions for different files and directory.
void permissions( char * name){
    struct stat fileStat;
    //stat retrieve information about the file pointedto by pathname
    stat(name , &fileStat);

    cout << "User has read permission: " ;
    if(fileStat.st_mode & S_IRUSR){
        cout<<"Yes" <<endl;
    }else{
        cout<<"No" <<endl;  
    }
    cout << "User has write permission: " ;
    if(fileStat.st_mode & S_IWUSR){
        cout<<"Yes" <<endl;
    }else{
        cout<<"No" <<endl;
    }
    cout << "User has execute permission: " ;
    if(fileStat.st_mode & S_IXUSR){
        cout<<"Yes" <<endl;
    }else{
        cout<<"No" <<endl;
    }

    cout << "Group has read permission: " ;
    if(fileStat.st_mode & S_IRGRP){
        cout<<"Yes" <<endl;
    }else{
        cout<<"No" <<endl;
    }
    cout << "Group has write permission: " ;
    if(fileStat.st_mode & S_IWGRP){
        cout<<"Yes" <<endl;
    }else{
        cout<<"No" <<endl;
    }
    cout << "Group has execute permission: " ;
    if(fileStat.st_mode & S_IXGRP){
        cout<<"Yes" <<endl;
    }else{
        cout<<"No" <<endl;
    }

    cout << "Others has read permission: " ;
    if(fileStat.st_mode & S_IROTH){
        cout<<"Yes" <<endl;
    }else{
        cout<<"No" <<endl;
    }
    cout << "Others has write permission: " ;
    if(fileStat.st_mode & S_IWOTH){
        cout<<"Yes" <<endl;
    }else{
        cout<<"No" <<endl;
    }
    cout << "Others has execute permission: " ;
    if(fileStat.st_mode & S_IXOTH){
        cout<<"Yes" <<endl;
    }else{
        cout<<"No" <<endl;
    }
}

int main(int argc, char *argv[])
{
    // 1. Check the permissions for the two files and the directory.

    // 2. Check whether the content in the new file follows the expected reversal pattern
    //     based on the flag used in Q1.

    //checking if the argument count from command line is correc or not
    if(argc < 5){
        perror("Invalid Arguments");
        return 1;
    }

    //taking old and new file name as input from command line
    char *newf = argv[1];
    char *oldf = argv[2];
    char *directoryName = argv[3];
    long long flag = atoi(argv[4]);

    // Get file size
    // stat is used to get the stats about file.
    // Directory is created: ?
    struct stat dirInfo;
        if (stat(directoryName, &dirInfo) == 0 && S_ISDIR(dirInfo.st_mode)) {
            cout<<"Directory is created:  Yes" <<endl;
        }else{
            cout<<"Directory is created:  No" <<endl;
        }
      
    //File Discriptor for new file
    int newFileDis = open(newf, O_RDONLY);
    if(newFileDis == -1){
        perror("Error");
    }
    //File Discriptor for old file
    int oldFileDis = open(oldf, O_RDONLY);
    if(oldFileDis == -1){
        perror("Error");
    }
    
    //fstat for file information
    struct stat oldStat, newStat;
    fstat(oldFileDis, &oldStat);
    fstat(newFileDis, &newStat);
    
    // Compairing Both Files Sizes are Same or not: ?
    if(oldStat.st_size == newStat.st_size){
        cout<<"Both Files Sizes are Same: Yes" <<endl;
    }else{
        cout<<"Both Files Sizes are Same: No" <<endl;
    }
    
    //checking for different flags 
    if(flag == 0 && argc == 6){
        long long block = atoi(argv[5]);
        if(flag_0_check(oldFileDis,newFileDis,oldStat.st_size,block) == 0){
            cout<< "Whether file contents are correctly processed: Yes" <<endl;
        }else{
            cout << "Whether file contents are correctly processed: No" <<endl;
        }
        
    }else if(flag == 1 && argc == 5){
        if(flag_1_check(oldFileDis,newFileDis,oldStat.st_size) == 0){
            cout<< "Whether file contents are correctly processed: Yes" <<endl;
        }else{
            cout << "Whether file contents are correctly processed: No" <<endl;
        }

    }else if(flag == 2 && argc == 7){
        long long startInd = atoi(argv[5]);
        long long endInd =  atoi(argv[6]);
        if(flag_2_check(oldFileDis,newFileDis,oldStat.st_size,startInd, endInd) == 0){
            cout<< "Whether file contents are correctly processed: Yes" <<endl;
        }else{
            cout << "Whether file contents are correctly processed: No" <<endl;
        }
    }else{
        cout <<"Enter correct Flag/Arguments" << endl;
    }

    //checking permission.
    cout << "Checking permissions for new file" << endl;
    permissions(newf);
    cout << "Checking permissions for old file" << endl;
    permissions(oldf);
    cout << "Checking permissions for Directory" << endl;
    permissions(directoryName);

    close(newFileDis);
    close(oldFileDis);
    return 0;
}



