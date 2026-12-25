#include <iostream>
#include <exception>
#include <string>
#pragma once
using namespace std;
class Item
{
    private:
    int id; //unique id for each item
    string name; //name of item
    bool isBorrowed;//the status of item
    string borrowedBy;//name of client
    public:
    Item(int id,const string& name):id(id),name(name),isBorrowed(false),borrowedBy(""){};//defaults vslues for isBorrowed and borrowedBy
    int getId()const{return id;} //inline -returning the value of the unique object id
    string getName() const {return name;}
    bool isAvailable(){return !isBorrowed;} //if its borrowed its not available
    string getBorrower()const {return borrowedBy;}//returning the name by value of field
    void borrow(const string& username);// setter for borrowedby name
    void returnBack(const string& username);
    string toString() const {return (this->isBorrowed ?  to_string(getId())+" "+getName()+" BORROWED by="+getBorrower():to_string(getId())+" "+getName()+" FREE");}

};
bool legalName (const string& name);//additional support function to detact if string name is legal


