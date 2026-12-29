#include"rehanDB.h"
#include<iostream>
#include<fstream>
#include<stdint.h>
#include<istream>
#include<string>
#include<filesystem>
surindersirDB::surindersirDB(string naam,int roll_no,string strm, string crse, int slry,long long phNO)
    {
        this->name=naam;
        this->roll_no=roll_no; 
        this->stream=strm;
        this->course=crse;
        this->salary=slry;
        this->phoneNO=phNO;
    }
    int rehanDBA::fileloadintoram(){ // loading structured record inside ram ....
        constexpr  uint32_t max_string_size=1024*1024;
        ifstream fileread("storing.bin",ios::binary);
            if(!fileread)
            {
                cerr<<"booting failed cause of file not opened"<<endl;
                cout<<"may be that file does not exist...."<<endl;
                cout<<"lets open the file..."<<endl;
                ofstream fileopen("storing.bin",ios::binary);
                if(!fileopen)
                {
                    cerr<<"neither the file is found nor the file is being created"<<endl;
                    return 1;
                }
                else {
                    cout<<"file has been newly created ..."<<endl;
                    cout<<"insert data"<<endl;
                    fileopen.close();
                    return 0; //because no loadin will occur because file is newly created 
                }
            }
         while(true)
         { 
           /*  if (fileread.eof()) 
            {
                cout << "End of file reached";
            }  */ //bahar isilie nahhi hoga qki eof bit true tabhi set hoti hai jab file last me oahunch gta ho aur read ki kosgisg kre sirf last me oahunchne se nahi balku read ki koshish kreha last me pahunch ke tab se hoga
            int roll_no; //loading roll number into the ram unordered map
            fileread.read(reinterpret_cast<char*>(&roll_no), sizeof(roll_no));
           streamsize padh = fileread.gcount();
           if (padh == 0&& fileread.eof()) 
            { 
                cout << "All records loaded successfully";
                return 0;
            }               
            else if(padh==0) 
            {
                cerr<<"file readinng error";
                return 1;
            } 
            else if (padh < sizeof(roll_no))
              { 
                  cerr << "Corrupted file: incomplete roll number";
                  return 1;
              }
            int slry;  //loading slry into the ram unordered map
            if(!(fileread.read(reinterpret_cast<char*>(&slry),sizeof(slry))))
            {
                cerr<<"again bootinng failed with reading issue";
                return 1;
            }
            long long phno; //loading phone number into the ram unordered map
            
            if(!(fileread.read(reinterpret_cast<char*>(&phno),sizeof(phno)))) 
            {
                cerr<<"again the boot failed cause of issue into the file reading";
                return 1;
            }
            string naam;
            uint32_t length=0; //loading name into the ram unordered map
            fileread.read(reinterpret_cast<char *>(&length),sizeof(length));
            streamsize byteread=fileread.gcount();
            if(byteread==0)
            {
                cout<<"rercord is nor commplete";
                return 1;
            }
            else if(byteread<sizeof(length))
            {
                cout<<"unble to read whole data";
                return 1;
            }
            else if(length<=max_string_size)

            {
                naam.resize(length);
               if( !(fileread.read(naam.data(),length))) //name loading
               {
                cerr<<"soe error has occure during reading of file";
                return 1;
               }
            }
             else if(length>max_string_size)
        {
          cout<<"your file readig has read the out of bound max string size";
          return 1;
        }     
            uint32_t length1=0; //loading stream into the ram unordered map
            string strm;
           fileread.read(reinterpret_cast<char*>(&length1),sizeof(length1));
           byteread=fileread.gcount();
           if(byteread==0)
           {
            cout<<"record not found";
            return 1;
           }
           else if(byteread<sizeof(length1))
           {
            cerr<<"unable to read the  4 byte identifier";
            return 1;
           } 
           else if(length1<=max_string_size)
           {
            strm.resize(length1);
            if(!(fileread.read(strm.data(),length1))) //stream loading
            {
                cerr<<"there is an error in reading";
                return 1;
            }
           }
            else if(length1>max_string_size)
        {
          cout<<"your file readig has read the out of bound max string size";
          return 1;
        }     
           string crse; //loading course into the ram unordered map
           uint32_t length3;
           fileread.read(reinterpret_cast<char*>(&length3),sizeof(length3));
           byteread=fileread.gcount();
           if(byteread==0)
           {
            cerr<<"some error has occured";
            return 1;
           }
           else if(byteread<sizeof(length3))
           {
            cerr<<"some error occured inn redinng the legth3";
            return 1;
           }
           else if(length3<=max_string_size)
           {
            crse.resize(length3);
            if(!(fileread.read(crse.data(),length3))) // course loading   
            {
                cerr<<"some error occurse in reading course";
                return 1;
            }
           }
           else if(length3>max_string_size)
        {
          cout<<"your file readig has read the out of bound max string size";
          return 1;
        }     
           surindersirDB obj(naam,roll_no,strm,crse,slry,phno); 
           /*  this->database.insert({roll_no,obj}); */ 
            auto result = database.insert({roll_no, obj});
              if (!result.second) {
                 cerr << "Duplicate roll number found in file";
                return 1;
            }
         }     
         fileread.close(); //file closing after fetching allstructured data into RAM ...
         return 0;
    }
    int rehanDBA::kvpairload() //key value pair loadinng into ram
    {
        ifstream filepair("kvpair.bin",ios::binary);
        if(!filepair)
        {
            cout<<"file does not found or file is unable to open"<<endl;
            cout<<"lets try to open file"<<endl;
            ofstream filekv("kvpair.bin",ios::binary);
            if(!filekv)
            {
                cerr<<"file is unable to open"<<endl;
                return 1;
            }
             else {
            cout<<"file is opened"<<endl;
            cout<<"able to insert"<<endl;
            filekv.close();
            return 0;
        }     
        }
        while(true)
        { 
            uint32_t keylength;       
            filepair.read(reinterpret_cast<char *>(&keylength),sizeof(keylength));
            streamsize bytepadh=filepair.gcount();
            string key;    
            constexpr uint32_t maxstringsize=1024*1024;
            if(bytepadh==0&&filepair.eof())
            {
              cout<<"file kvpair loaded successfully"<<endl;
              return 0;
            }
            else if(bytepadh<sizeof(keylength))
            {
                cerr<<"partial reading of key or value"<<endl;
                return 1;
            }
            else if(keylength<=maxstringsize)
            { 
                key.resize(keylength);
                if(!filepair.read(key.data(),keylength))
                {
                    cerr<<"reading failed";
                    return 1;
                }
            }
            else if(keylength>maxstringsize)
            {
                cerr<<"length is maximum then the maxstring size";
                return 1;
            }
             uint32_t valuelength;
             filepair.read(reinterpret_cast<char *>(&valuelength),sizeof(valuelength));
              string value;
             bytepadh=filepair.gcount();
             if(bytepadh==0)
             {
                cerr<<"value not found";
                return 1;
             }
             else if(bytepadh<sizeof(valuelength))
             {
                cerr<<"aadha adhura padhayi bhayil";
                return 1;
             }
             else if(valuelength<=maxstringsize)
             {
                value.resize(valuelength);
                if(!filepair.read(value.data(),valuelength))
                {
                    cerr<<"value reading failed";
                    return 1;
                }
             }
             else if(valuelength>maxstringsize)
             {
                cerr<<"out of bound value strig has been read";
                return 1;
             }
         auto result =kvpair.insert({key,value});
         if(!result.second)
         {
            cerr<<"key is duplicated";
            return 1;
         }

        }
        filepair.close(); //file closing after fetching all key value paired data into RAM ...
        return 0; 
    }
  int rehanDBA::addkardo(string naam,int roll_no,string strm, string crse, int slry,long long phNO)
   {
        surindersirDB obj(naam,roll_no,strm,crse,slry,phNO);          
         if (database.find(roll_no)!=database.end()) {
              cerr << "Duplicate roll number found in file";
                return 1;
             }                    /*  this->database.insert({roll_no,obj});  */    
        constexpr uint32_t MAX_STRING_SIZE = 1024 * 1024;  
        if(naam.size()>MAX_STRING_SIZE)
        {
            cout<<"string length is too long";
            return 1;
        }
         uint32_t length=static_cast<uint32_t>(naam.size());
        if(strm.size()>MAX_STRING_SIZE)
        {
            cout<<"string length is too long";
            return 1;
        }
        uint32_t length1=static_cast<uint32_t>(strm.size());
        if(crse.size()>MAX_STRING_SIZE)
        {
            cout<<"string length is too long";
            return 1;
        } 
        uint32_t length2=static_cast<uint32_t>(crse.size());
        ofstream filewrite("storing.bin",ios::binary|ios::out|ios::app);
        if(!filewrite)
        {
            cerr<<"failed to open file"<<endl;  
            return 1;
        }    
         if(!(filewrite.write(reinterpret_cast<const char*>(&roll_no), sizeof(roll_no))&&
        filewrite.write(reinterpret_cast<char*>(&slry), sizeof(slry))&&
        filewrite.write(reinterpret_cast<char*>(&phNO), sizeof(phNO))&& filewrite.write(reinterpret_cast<char*>(&length),sizeof(length))
    &&filewrite.write(naam.data(),length)&&filewrite.write(reinterpret_cast<char*>(&length1),sizeof(length1))&&filewrite.write(strm.data(),length1)
&& filewrite.write(reinterpret_cast<char*>(&length2),sizeof(length2))&& filewrite.write(crse.data(),length2)))
        {
           cout<<"writing failed";
           return 1;
        }    
         filewrite.close();      
    if (!filewrite) {
        cerr << "File closing failed";
        return 1;
       }
 auto result = database.insert({roll_no, obj});
          if (!result.second) {
         cerr << "RAM insertion failed";
         return 1;
          }
          cout<<"record added successfully"<<endl;
          return 0;
   }
   int rehanDBA::strloadintofile(int roll_no,int slry,long long phNO,string naam,string strm,string crse,ofstream &filewrite)
   {
      constexpr uint32_t MAX_STRING_SIZE = 1024 * 1024;  
        if(naam.size()>MAX_STRING_SIZE)
        {
            cout<<"string length is too long";
            return 1;
        }
         uint32_t length=static_cast<uint32_t>(naam.size());
        if(strm.size()>MAX_STRING_SIZE)
        {
            cout<<"string length is too long";
            return 1;
        }
        uint32_t length1=static_cast<uint32_t>(strm.size());
        if(crse.size()>MAX_STRING_SIZE)
        {
            cout<<"string length is too long";
            return 1;
        } 
        uint32_t length2=static_cast<uint32_t>(crse.size());
         if(!(filewrite.write(reinterpret_cast<const char*>(&roll_no), sizeof(roll_no))&&
        filewrite.write(reinterpret_cast<char*>(&slry), sizeof(slry))&&
        filewrite.write(reinterpret_cast<char*>(&phNO), sizeof(phNO))&& filewrite.write(reinterpret_cast<char*>(&length),sizeof(length))
    &&filewrite.write(naam.data(),length)&&filewrite.write(reinterpret_cast<char*>(&length1),sizeof(length1))&&filewrite.write(strm.data(),length1)
&& filewrite.write(reinterpret_cast<char*>(&length2),sizeof(length2))&& filewrite.write(crse.data(),length2)))
        {
           cout<<"writing failed";
           return 1;
        }        
       return 0;
   }
 void rehanDBA::dikhado(int roll_no)
{ 
    auto it = database.find(roll_no);       
if(it != database.end()) 
    {
        surindersirDB obj = it->second;
// showing the customer the detail about their beloved data that they want to see or watch
        cout << "Name: " << obj.name << endl;
        cout<< "roll_no:"<<obj.roll_no<<endl;
        cout << "Stream: " << obj.stream << endl;
        cout << "Course: " << obj.course << endl;
        cout << "Salary: " << obj.salary << endl;
        cout << "Phone Number: " << obj.phoneNO << endl; 
    }
    else 
    {
        cout<<"record no found";
    }
}
int rehanDBA::htado(int roll_no)
{
    auto it = database.find(roll_no);

    if(it != database.end())
    {
        database.erase(it);
        cout << "Record deleted successfully" << endl;
       
    }
    else
    {
        cout << "Record not found" << endl;
        return 1;
    }
    return 0;
}
int rehanDBA::badlo(int roll_no,string cmnd)
{    auto it = database.find(roll_no);
    if(it == database.end())
    {
        cout << "Record not found" << endl;
        return 1;
    }
    constexpr uint32_t maxstringsize = 1024*1024;
  if(cmnd=="roll_no")
          {
              cout<<"you cannot change roll_no because it is your main ID";
              return 1;
          }
          else if(cmnd=="name")
          {
            string newname;
            cin>>newname;
            uint32_t length=newname.size();
            if(length>maxstringsize)
            {
              cerr<<"your name size is maximum please try again with less name size"<<endl;
              return 1;
            }
            this->database[roll_no].name=newname;
            return 0;
          }
          else if(cmnd=="stream")
          {
              string newstream;
              cin>>newstream;
               uint32_t length=newstream.size();
               if(length>maxstringsize)
               {
                cerr<<"you nre stream is of out of maximum size please try again with the shorter newstream"<<endl;
                return 1;
               }
              this->database[roll_no].stream=newstream;
               return 0;
          }
          else if(cmnd=="course")
          {
              string newcourse;
              cin>>newcourse;
               uint32_t length=newcourse.size();
               if(length>maxstringsize)
               {
                cerr<<"your newcourse is oversized please try again with shorter size of newcourse"<<endl;
                return 1;
               }
              this->database[roll_no].course=newcourse;
               return 0;
          }
          else if(cmnd=="salary")
          {
              int newsalary;
              cin>>newsalary;
             this->database[roll_no].salary=newsalary;
              return 0;
          }
          else if(cmnd=="phoneNO")
          {
              long long int newphoneNO;
              cin>>newphoneNO;
             this->database[roll_no].phoneNO=newphoneNO;
              return 0;
          }
          else{
            cout<<"invalid attribute";
             return 1;
          }
}
int rehanDBA::setkro(string key,string value)
{  
    if(kvpair.find(key)!=kvpair.end())
    {
        cerr<<"data is already present";
        return 1;
    }
   /*  ofstream filewrite("kvpair.bin",ios::binary|ios::app); */
    constexpr uint32_t maxstringsize=1024*1024;
    uint32_t keylength=key.size();
    uint32_t valuelength=value.size();
    if(keylength>maxstringsize||valuelength>maxstringsize)
    {
        cerr<<"cannot insert over size key or value";
        return 1;
    }
     ofstream filewrite("kvpair.bin",ios::binary|ios::app);
    if(!(filewrite.write(reinterpret_cast<char*>(&keylength),sizeof(keylength))&&
    filewrite.write(key.data(),keylength)&&filewrite.write(reinterpret_cast<char*>(&valuelength),sizeof(valuelength))
    &&filewrite.write(value.data(),valuelength)
    ))
    {     
        cerr<<"key value in file writting fail "<<endl;
        return 1;
    }
   /*  this->kvpair[key]=value; */
filewrite.close();
if(!filewrite)
{
    cerr<<"file closing failed so data is not inserted into the file ...";
    return 1;
} 
   auto result =kvpair.insert({key,value});
         if(!result.second)
         {
            cerr<<"key is duplicated";
            return 1;
         }
         return 0;
}
int rehanDBA::kvloadintofile(string key,string value,ofstream &filewrite)
{
       constexpr uint32_t maxstringsize=1024*1024;
    uint32_t keylength=key.size();
    uint32_t valuelength=value.size();
    if(keylength>maxstringsize||valuelength>maxstringsize)
    {
        cerr<<"cannot insert over size key or value";
        return 1;
    }
    //temp3 for handling the key value pair type datas
    if(!(filewrite.write(reinterpret_cast<char*>(&keylength),sizeof(keylength))&&
    filewrite.write(key.data(),keylength)&&filewrite.write(reinterpret_cast<char*>(&valuelength),sizeof(valuelength))
    &&filewrite.write(value.data(),valuelength)
    ))
    {     
        cerr<<"key value in file writting fail "<<endl;
        return 1;
    }
   /*  this->kvpair[key]=value; */

return 0;
}
void rehanDBA::getkro(string key)
{   
    auto it=kvpair.find(key);
    if(it==kvpair.end())
    {
        cout<<"key not found"<<endl;
        return;
    }
    cout<<"key value pair="<<key<<":"<<this->kvpair[key]<<endl;

}
int rehanDBA::deletekro(string key)
{
    auto it=kvpair.find(key);
    if(it==kvpair.end())
    {
        cout<<"key not found"<<endl;
        return 1;
    }
    kvpair.erase(it);
    cout<<"key value pair deleted successfully"<<endl;
    return 0;
}
void rehanDBA::livehai(string key)
{
    auto it=kvpair.find(key);
    if(it==kvpair.end())
    {
        cout<<"key nahi hai";
    }
    else {
        cout<<"key  hai";
    }
}
int rehanDBA::renamekro(string key,string newkey)
{ 
    constexpr uint32_t maxstringsize=1024*1024;
    if(kvpair.find(key)==kvpair.end())
    {
        cout<<"key not exist";
         return 1;
    }
    else if(kvpair.find(newkey)!=kvpair.end())
    {
     cerr<<"the new key alredy exists"<<endl;
     return 1;
    }
    else
    { 
        uint32_t length=newkey.size();
        if(length>maxstringsize)
        {
            cerr<<"your newkey isoversize please try again with the new shorter key "<<endl;
            return 1;
        }
        this->kvpair[newkey]=this->kvpair[key];
        this->kvpair.erase(kvpair.find(key)); 
    } 
    return 0;
}  
 int rehanDBA::updatevalue(string key,string newvalue)
 {
    if(kvpair.find(key)==kvpair.end())
    {
        cerr<<"key not exist"<<endl;
        return 1;
    } 
    constexpr uint32_t maxstringsize=1024*1024;
    uint32_t length=newvalue.size();
    if(length>maxstringsize)
    {
        cerr<<"your newvalue is oversized... please try again with new less size newvalue"<<endl;
        return 1;
    }
    kvpair[key]=newvalue;
    return 0;
 }
 int rehanDBA::exit()
 { 
    int tload=0;
    int tload3=0;
    int strsuccessbit=0;
    ofstream filewrite3("temp.bin",ios::binary|ios::trunc); //temp is for handling the structured data... 
 if(filewrite3) //loading of structured data 
 {
    for(auto it:database)
      { 
           tload=strloadintofile(it.second.roll_no,it.second.salary,it.second.phoneNO,it.second.name,it.second.stream,it.second.course,filewrite3);
          if(tload==1)
          {
            cerr<<"loading failed for some structured data";
            strsuccessbit=1;
            break;
          }
      }
      // we shall do backup here we shall store storing.bin into an temprory backup file.... named backup.bin 
     
       filewrite3.close();      
    if (!filewrite3) {  
        cerr << "File closing failed"; 
        strsuccessbit=1;
       }
 else if(filewrite3&&tload==0){  // means that we shall load our data when the whole backup has been successfull and it has been 
         error_code backupec;
      bool checkbackup=filesystem::copy_file("storing.bin","backupstr.bin",backupec);
        error_code ec;    
        if(checkbackup&&backupec.value()==0)
        {
        filesystem::remove("storing.bin",ec); //replcaing the temp.bin into storing.bin
        if(ec)
        {
            cerr<<"removal failed:"<<ec.message();
            strsuccessbit=1;
        }
        else 
        {
            filesystem::rename("temp.bin","storing.bin",ec); 
            //renaming into the storing.bin
            if(ec)
            {
                error_code ercd;
                cerr<<"rename failed for structured data:"<<ec.message();
                filesystem::rename("backupstr.bin","storing.bin",ercd); // now copying the backup file into the ... storing.bin
                if(ercd) //if renaming failed then we shall rename the backupstr.bin into the storing.bin
                {
                    error_code cpec;
                 bool janch= filesystem::copy_file("backupstr.bin","storing.bin",cpec);
                 if(janch&&cpec.value()==0)
                 {
                   filesystem::remove("backupstr.bin");
                 }
                 else
                 {
                    cerr<<"copy failed "<<cpec.message();
                 }
                }
                strsuccessbit=1;
            } 
            else 
            {
              // renaming has been succeed... so we can delete our backup file here ...
              filesystem::remove("backupstr.bin",ec)  ;
              if(ec)
              {
                cerr<<"backupstr.bin file has not been deleted :"<<ec.message();
                strsuccessbit=1;
              }
            }
        }
        }
        else 
        {
            cerr<<"backupingh failed:"<<backupec.message();
            strsuccessbit=1;
        }      
       }
       else {
        cerr<<"file is not completely loaded"<<endl;
        strsuccessbit=1;

       }
        }
        else {
            cerr<<"file for structured temp opening failed"<<endl;
            strsuccessbit=1;
        }    
      ofstream filewrite("temp3.bin",ios::binary|ios::trunc); //loading of key value pair
     if(filewrite)
    { 
        for(auto ite:kvpair)
     {
      tload3= kvloadintofile(ite.first,ite.second,filewrite); 
       if(tload3==1)
       { 
        cerr<<"loading failed for some ket value data"; 
        return 1; 
       }
     }
     filewrite.close();
 if(!filewrite)
{
    cerr<<"file closing failed so data is not inserted into the file ...";
    return 1;
}
else 
{
    error_code backupec;
    error_code ec;
    bool checkbackup=filesystem::copy_file("kvpair.bin","backupkv.bin",backupec);
    if(checkbackup&&backupec.value()==0)
    {
   filesystem::remove("kvpair.bin",ec); //replcaing the temp3.bin into kvpair.bin
   if(ec)
   {
    cerr<<"deletion failed:"<<ec.message();
    return 1;
   }
   else 
   {
    filesystem::rename("temp3.bin","kvpair.bin",ec);
    if(ec)
    {
        cerr<<"renaming failed for kvpair file:"<<ec.message();
        error_code ercd;
        filesystem::rename("backupkv.bin","kvpair.bin",ercd);
        if(ercd)
        {
           error_code cpec;
           bool janch= filesystem::copy_file("backupkv.bin","kvpair.bin",cpec);
           if(janch&&cpec.value()==0)
           {
            filesystem::remove("backupkv.bin");
           }
           else 
           {
            cerr<<"copy file is also failed"<<cpec.message();
           }
        }
        return 1;
        
    } //renaming into the kvpair.bin
    else 
    {
        // renaming has been successfully now here we shall delete backupkv.bin 
        filesystem::remove("backupkv.bin",ec);
         if(ec)
         {   
            
            cerr<<"removal of backupkv.bin has been failed :"<<ec.message();
            return 1;
         }
    }
   }
    }
    else {
        cerr<<"backuping failed for kv pair:"<<backupec.message();
        return 1;
    }
}  //accessing all data from the unordered map and insert it into the file
 }
 else 
 {
    cerr<<"file temp3 opening for key value pair is failed.... "<<endl;
    return 1;
 } 
 if(strsuccessbit==1)
 {
    return 1;
 }
 return 0;
}



