#include "Item.h"
void Item:: borrow(const string& username){
    if (!this->isAvailable())
        throw runtime_error("ERR UNAVAILABLE BORROWED BY "+this->getBorrower());
    if (username.empty()||!legalName(username)) //already checked by the server
        throw invalid_argument("Error-illegel input-empty string");
    this->borrowedBy=username;//putting username value into borrowedBy field
    this->isBorrowed=true; //updating isBorrowed to be borrowed
    }
void Item::returnBack(const string& username){
    if (this->borrowedBy!=username||!this->isBorrowed){
        throw logic_error("ERR PERMISSION not_owner");//throwing exception in case the username dosent match the borrowedBy string field
    }
    this->borrowedBy="";
    this->isBorrowed=false;//making item to be available to borrow again

}

bool legalName (const string& name){ //going throght all chars and checks if it's a letter 
    if (!name.size())
        return false;
    for (char c:name)
        if (!((c>='a'&&c<='z')||(c>='A'&&c<='Z')))
            return false;
    return true; //returning true if everything allright
}
