CS3.304 – Advanced Operating Systems
Assignment 1
Name - Raj k jain   
Roll No. - 2025201036

1. This assignment is divided into 3 parts, Q1.cpp , Q2.cpp, and README.md
2. This assignment is built in c++ and using system calls for file manipulation.
3. Q1.cpp -> The main objective of this cpp file is to perform different reversal operation based on flag provided in command line. First objective was to create a directory named Assignment1. to create a directory we have a mkdir() system call it takes two arguments first is the pathname and second is the mode bit.After creating directory we have to check the no. of arguments provided in command line and flag associated with it. After this we have to open the file from which we have to read using open() sys call 
it returns the file discriptor which we will use to perform different action on this input file.similarly we are opening output file using open() and getting its file discriptor as well. Calculate the file size using fstat.
For reversing large file using char array which act as a buffer of size 4K to perform operation on chunk of data.
    Flag-0 Logic ->
    For reversing created a variable bRead that will keep the count of byte which has been read and we read it till the size of the file. Inside that loop read the data in buffer array. read() sys call returns the no. of byte that has been read.inside the while loop we are running for loop which perfom block by block reversal. after that we are calling write() sys call to write the reversed buffer aray to the output file. We are also displaying the amount of byte to the size of file that has been readed and stored in output file.'\r' represent carriage return its task is to move the cursor back to the beginning of the current line without advancing to the next line.

    Flag-1 Logic -> 
    Full file reversal is straight forward running a loop till file size inside loop we are reading the file from the end using lseek() which is used to manipulate file discriptor and reversing that and storing that back to the output file.

    Flag-2 Logic -> 
    Partial File reversal in this we are performing the task in 3 steps in 1 and 3 we are reversing and in 2nd part we have to store as it is.

4. Q2.cpp -> Q2 is about checking the permissions of two files and directory and checking if Q1 is implemented successfully or not.
    checking the directory info using stat() & S_ISDIR() 
    checking the files info and compairing thier sizes fstat() and .st_size
    checking for each individual Flags
    flag - 0 ->
    created two char array buffer to store the data from both files and compare the content 
    flag - 1 ->
    similar to flag 0 created two char array buffer but in this first byte of one file will be last file of other file so we have to set the file discriptor accordingly and then compare the buffer data.
    flag - 2 -> 
    in flag2 we have to check and compare in three parts 1st and last part is reversed and middle one is as it is.


    //permissions->
    permiisions for files and directory are checked using stat() and compairing their mode bits 
    using different macro constant like S_IRUSR,S_IWUSR, etc.


