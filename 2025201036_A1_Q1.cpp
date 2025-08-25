#include <unistd.h>      // For close(), read(), write(), lseek()
#include <fcntl.h>       // For open() and file flags
#include <iostream>      // For cout, cout
#include <string>        // For string
#include <algorithm>     // For min(), reverse()
#include <sys/stat.h>    // For mkdir()- making directory
#include <cstdlib>       // For atol()

using namespace std;

//buffer size of 4k
const long long bufSize = 4096; 
//creating buffer for storing small stream of data
char buf[bufSize];


int main(int argc, char *argv[])
{
  //Creating Directory
  const char *directoryName = "Assignment1";

  //mkdir(const char *pathname, mode_t mode); ->  mkdir() attempts to create a directory named pathname. it takes two parameter as input
  //first is the pathname the name whose directory has to be created if not exist and second is the mode bit
  //mode bit describe the Directory permissions 7 represent R/W/X permission for user.
  //mkdir returns 0 for succes and -1 for failure
  //errno is set to indicate the error.
  if (mkdir(directoryName, 0700) == -1 && errno != EEXIST) {
    //perror -> print a system error message.
    perror("Error creating directory");
    //return 1 For failure.
    return 1;
  }

  //argc is count of command line arguments have been passed to the main function when program is executed.
  if (argc < 3) {
      cout << "Enter correct argument";
      return 1;
  }
  
  //ipFile is the input file on which the operation has to be performed.
  string ipFile = argv[1];
  //atoi -> used for converting string into its integer value.
  int flag = atoi(argv[2]);

  //We are checking flag and command line argument condition.
  //flag 0 -> 4 arguments : /a.out <input file> 0 <block size>
  //flag 1 -> 3 arguments : /a.out <input file> 1
  //flag 2 -> 5 arguments : ./a.out <input file> 2 <start index> <end index>
  if ((flag == 0 && argc != 4) || (flag == 1 && argc != 3) || (flag == 2 && argc != 5)) {
    cout << "Invalid number of arguments." << endl;
    return 1;
  }

  // --- File Opening ---
  //open() -> system call opens the file specified by pathname.  open() function will return a file descriptor 
  //O_RDONLY ->Open for reading only.
  int inFileDis = open(ipFile.c_str(), O_RDONLY);
  //inFileDis contains the file discripor value for inpurt file.
  cout << ipFile <<endl;

  if (inFileDis == -1) {
    perror("Error"); 
    return 1;
  }

  //opFile is the file in which we are performing different reversal flag and and storing it.
  string opFile = "Assignment1/" + to_string(flag) + "_" + ipFile;
  //O_WRONLY -> open for writing only
  //O_CREAT -> If file not exist it will create a new file.
  int outFileDis = open(opFile.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0600);
  //outFileDis contains the file discriptor value for output file.

  cout << opFile <<endl;
  if (outFileDis == -1) {
    perror(("Error creating output file"));
    return 1;
  }

  // fstat is used to get the stats about file. it returns the info about the file.
  struct stat fInfo;
    if (fstat(inFileDis, &fInfo) == -1) {
        perror("Could not get file stats");
        return 1;
    }
    
  // Get file size
  long long size = fInfo.st_size;

  //Flag - 0 -> Block wise reversal 
  if(flag == 0){
      //block size is given through command line argument
      long long block = atoi(argv[3]);
      if (block <= 0) {
        //if block size is negative or zero its an error.
        cout << "Error: Block size must + integer." << endl;
        return 1;
      }
        //bRead will store the value of how much data has been read.
        long long bRead = 0;
        while (bRead < size) {
            // Reading data 
            // read(int fd, void buf, size_t count) ->read from file discriptor, it attempts to read upto count bytes 
            // from file discriptor fd into the buffer.
            long long r = read(inFileDis, buf, bufSize);
            //r will contains the byte read into the buffer buf
            if (r <= 0) {
                break; 
            }
            // Reverse each block starting from index 0 to the byte readed from the file discriptor.
            for (long long  i = 0; i < r; i += block) {
                //starting index
                char* start = buf + i;
                //ending index
                char* end = buf + min((i + block), r);
                //reverse is inbuilt function to reverse the content.
                reverse(start, end);
            }
            //writing the chunk of data which we have reversed to the output file using outFileDis.
            //
            write(outFileDis, buf, r);
            bRead += r;

            // Update progress bar
            long long percentage = (bRead / size) * 100;
            // '\r' represent carriage return its task is to move the cursor back to the beginning of the
            // current line without advancing to the next line.
            cout << "\rProgress: " << percentage << "%" << flush;
        }
      return 0;
    }
    
    //flag1 -Full file reversal
    else if(flag == 1){
        long long rem = size;
        //this will keep the count of how much byte has been readed.
        long long bRead = 0;
        while (rem > 0) {
            long long chunkSize = bufSize > rem ? rem : bufSize ;
            // Seek to the correct position from the start of the file to read the next chunk from the end
            lseek(inFileDis, rem - chunkSize, SEEK_SET);
            //read() from input file and storing into buffer buf of size chunkSize
            long long r = read(inFileDis, buf, chunkSize);
            if (r <= 0) {
                break;
            }
            // Reverse the chunk that was just read
            reverse(buf, buf + r);      
            // Write the reversed chunk to the output file
            write(outFileDis, buf, r);
            rem -= r;
            bRead += r;

            // Calculate and display percentage, overwriting the line each time
            long long percentage = (bRead / size) * 100;
            cout << "\rProgress: " << percentage << "%" << flush;
        }
        return 0;
    }

    //Flag - 2 -> Partial File Reversal 
    else if(flag ==2){
        //reverse the file from start to startInd
        long long startInd = atol(argv[3]);
        //reverse the file from endInd to end
        long long endInd = atol(argv[4]);
        if (startInd < 0 || endInd < startInd || endInd >= size) {
            cout << "Error" << endl;
            return 1;
        }
        //bRead will keep the track of how much byte has been read so far.
        long long bRead = 0;
        //reversing from start of the file to startInd
        long long rem = startInd;
        while(rem > 0) {
            //reversing the fil chunk by chunk
            long long chunkSize = bufSize > rem ? rem : bufSize;
            //reposition read/write file offset
            lseek(inFileDis, rem - chunkSize, SEEK_SET);
            long long r = read(inFileDis, buf, chunkSize);
            if (r <= 0)
            { 
                break; 
            }
            //reverse function 
            reverse(buf, buf + r);
            //writing the reversed chunk into output file using out file discriptor
            write(outFileDis, buf, r);
            rem -= r;
            bRead += r;
            long long  percentage = ( bRead / size) * 100;
            cout << "\rProgress: " << percentage << "%" << flush;
        }
        
        //keeping this part as it is  
        //reposition read/write file offset
        lseek(inFileDis, startInd, SEEK_SET);
        //this much part we have to perform operation
        rem = endInd - startInd + 1;
        while(rem > 0) {
            //chunkSize data byte has to be read.
            long long chunkSize = bufSize > rem ? rem : bufSize;
            //reading from input file into bufer
            long long r = read(inFileDis, buf, chunkSize);
            if (r <= 0)
             { 
                break; 
            }
            //writing into output file using buffer
            write(outFileDis, buf, r);
            rem -= r;
            bRead += r;
            long long  percentage = (((double)bRead / size) * 100);
            //displaying progress
            cout << "\rProgress: " << percentage << "%" << flush;
        }
        //part 3 reverse this part
        rem = size - (endInd + 1);
        while(rem > 0) {
          //chunkSize data byte has to be read.
            long long chunkSize = bufSize > rem ? rem : bufSize;
            //reposition read/write file offset
            lseek(inFileDis, (endInd + 1) + rem - chunkSize, SEEK_SET);
            //r will store how much byte has been readed from input file
            long long r = read(inFileDis, buf, chunkSize);
            if (r <= 0) 
            { 
              perror("Read error"); 
              break; 
            }
            //reversing the buffer
            reverse(buf, buf + r);
            //writing into output file.
            write(outFileDis, buf, r);
            rem -= r;
            bRead += r;
            long long percentage = (bRead / size) * 100;
            cout << "\rProgress: " << percentage << "%" << flush;
        }
      return 0;
    }
    else{
        cout << "Enter Correct Flag";
    }

    //closing file input and output file discriptor.
    close(inFileDis);
    close(outFileDis);
    return 0;
}



