#learning during making redis project 
1) if i make a class in header file and define its function in other files then i can use the header file in any other file and can
make object of a class in multi files and in there is methods or function inside the class then define these class in 
another .cpp file 
2) and i shall use the attribute and the function ofo that class only if these are defined in public specifier not in private

always make databse or persistentinside the main file from which the actual executio starts 
3) default constructor is neccessary ... so make default constructor 
4)always make return keyword in function which is call fronm the main function or in main file.... from where the execution of the
code starts 
5) IOMANIP is a header which is included into the .cpp file by #include<iomanip> ...which is used to check the behaviour inn .cpp file
like file bits behaviour... 
6) if i want to update data then i shall not have to open the file to write into the IOS::APP mode because it is the mode that force thepointer to be only at the end 
of the file even we shall reposition the pointer at desired position using function like seekg or seekp like then still these will be unable to send the cursor or the writting 
pointer at thedesired position 
7) we can use the pointer conceptt of c++ to search into the file and getting the first file pointer from the
 beginning 
 8) else if (ifstream fileread("storing.bin", ios::binary | ios::in); fileread) the first part initializing 
 and the second part checking .... its mean the first part is opening an file and second part is checking whethe the
 file is opened or not this featured is installed into the c++17 version 
 9) after reading and writting into the every file i shall keep the file pointer to the start using seekg and seekp 
 and we shall clear all the eof logs like bad bit fail bit good bit etc ...
 10)A std::string internally manages dynamically allocated memory. Writing the object's raw bytes writes its internal representation, not the actual string contents in a portable, recoverable format.
 11)so we shall have to validate the things and also validate the string before reading and writting into the file
 12)we should always insert datainto the unordered map after the checking that file isopened or not ... to write the data ... brother this is the 
 good thing that has i learn today 
13) if we declare using namespace std into header file and we include into the source file then we need to redeclare the 
using namespace std into the source file again... causing redundancy ... but not the error ... remember 
14)  filesystem header files are included to use function like filesystem::rename used to rename the files name
and filesystem::remove is used to remove the files or delete the files ...  
15) there is another cocept we are going to use is that std::err_code ...
16) ios::trunc mode open file empty whenever we shall use trunc mode to open file then it always open file with empty data..
ios::app mode open file and it cause the write operation start front he end oof file ... it is not afffected by the teelg seekg 
tellp and seekp function
17)Actually, there is one small correction: the error_code overload of filesystem::rename() returns void, not bool.
18)if filesystem::copy_file will give a success message then it does not means that the file has been copied successfully we shall have to check its
return value too ... like error_code ec is there and we take bool check=filesystem::copy_file("main file name","file name in which we want to copy",ec(errorcode));
now here the ec and check will both be check ...  ensure ... whether file has been successfully copied or not...
Architecture B development branch. 
