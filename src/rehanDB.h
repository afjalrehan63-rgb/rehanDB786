#pragma once
#include <iostream>
#include <string>
#include <unordered_map>
 using namespace std; 
class surindersirDB{ 
public:
   int roll_no;
   int salary;                
   long long int phoneNO; 
   string name;
   string stream;
   string course;
   surindersirDB()=default;
   surindersirDB(string naam,int roll_no,string strm, string crse, int slry,long long phNO);
};
class rehanDBA{ 
    private:
     unordered_map<int,surindersirDB> database; //considering roll_no as primary key  
     unordered_map<string,string>kvpair; //basic key value pair 
public:
    rehanDBA()=default;
    int addkardo(string naam,int roll_no,string strm, string crse, int slry,long long phNO);
    void dikhado(int roll_no);
    int htado(int roll_no);
    int badlo(int roll_no,string cmnd);
    int setkro(string key,string value);
    void getkro(string key);
    int deletekro(string key);
    void livehai(string key);
    int renamekro(string oldkey,string newkey); 
    int updatevalue(string key,string value);
    int fileloadintoram();
    int kvpairload();
    int strloadintofile(int roll_no,int salary,long long phno,string name ,string stream,string course,ofstream &filewriting);
    int kvloadintofile(string key,string value, ofstream &filewriting);
    int exit();
}; 
