#include<iostream>
#include<string>
#include<algorithm>
#include<fstream>
#include"rehanDB.h"
#include<IOMANIP>
#include<cmath>
int main()
{   
    rehanDBA mydatabse;
   int check= mydatabse.fileloadintoram();
   int check3=mydatabse.kvpairload();
   int loadbit=1;
   if(check==1||check3==1)
   {
    cerr<<"some error occured...";
    return 1;
   } 
    cout<<"enter the command :";
    string command;
    while(cin>>command)
    {
        if(command=="add")
        {
            string name,stream,course;
            int salary,roll_no;
            long long phoneNO;
            cin>>name>>roll_no>>stream>>course>>salary>>phoneNO;
            mydatabse.addkardo(name,roll_no,stream,course,salary,phoneNO);
        }
        else if(command=="display")
        {
           int roll_no;
           cin>>roll_no;
           mydatabse.dikhado(roll_no);

        }
        else if(command=="delete")
        {
            int roll_no;
            cin>>roll_no;  
            int temp=loadbit;   
            loadbit= mydatabse.htado(roll_no);
            if(temp==0) //means if already changes has happen to preserve that change and reload that innto the anoter file to make them persistent
            {
                loadbit=0;
            }
        }
        else if(command=="exit")
        {
            int abc=0;
            cout<<"exiting the program"<<endl;
            if(loadbit==0)
            {
                 abc=mydatabse.exit();
            }
            if(abc==1)
            {
                cout<<"you are exiting with unsuccessfull loading";
            }
            else 
            {
                cout<<"you are exiting with successful loading ";
            }
            break;
        }
        else if(command=="badlo")
        {  
            int roll_no;
          cin>>roll_no;
          cout<<"kya badalna hai ";
          string cmnd; 
          cin>>cmnd;
          int temp=loadbit;
        loadbit=mydatabse.badlo(roll_no,cmnd);
        if(temp==0) //means if already changes has happen to preserve that change and reload that innto the anoter file to make them persistent
        {
            loadbit=0;
        }
        }
        else if(command=="set")
        {
          string key;
          string value;
          cin>>key>>value;
          mydatabse.setkro(key,value);
        }
        else if(command=="get")
        {
            string key;
            cin>>key;
            mydatabse.getkro(key);
        }
        else if(command=="deletekey")
        {
            string key;
            cin>>key;
            int temp=loadbit;
           loadbit= mydatabse.deletekro(key);
           if(temp==0)
           {
            loadbit=0;
           }
        }
        else if(command=="exist")
        {
        string key;
        cin>>key;
        mydatabse.livehai(key);
        } 
        else if(command=="help")
        {
            cout<<"add: to add a record"<<endl;
            cout<<"display: to display a record"<<endl;
            cout<<"delete: to delete a record"<<endl;
            cout<<"badlo: to update a record"<<endl;
            cout<<"set: to set a key value pair"<<endl;
            cout<<"get: to get a key value pair"<<endl;
            cout<<"delete: to delete a key value pair"<<endl;
            cout<<"exist: to check presence of a key"<<endl;
            cout<<"help: ask for help"<<endl;
            cout<<"rename: rename your key"<<endl;
            cout<<"exit: to exit the program"<<endl;
        }
        else if(command=="rename")
        {
          string key;
          string newkey;
          cin>>key>>newkey;
          int temp=loadbit;
          loadbit=mydatabse.renamekro(key,newkey);
          if(temp==0)
          {
            loadbit=0;
          }
        }
        else if(command=="updatevalue")
        {  
            string key;
            string newvalue;
            cin>>key>>newvalue;
            int temp=loadbit;
          loadbit= mydatabse.updatevalue(key,newvalue);
          if(temp==0)
          {
            loadbit=0;
          }
        }
        else {
            cout<<"invalid command"<<endl;
        }
    }
}        


