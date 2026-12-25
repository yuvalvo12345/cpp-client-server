#include "InventoryManager.h"
//decumentaion in header
InventoryManeger::InventoryManeger():mtx(),items(),cv(){
    items.emplace_back(1,"table");
    items.emplace_back(2,"chair");
    items.emplace_back(3,"sofa");
    items.emplace_back(4,"bed");
    items.emplace_back(5,"closet");
    items.emplace_back(6,"desk");
    items.emplace_back(7,"book shelf");
    items.emplace_back(8,"oven");
    items.emplace_back(9,"tv");
    items.emplace_back(10,"ninja");
    items.emplace_back(11,"Camera");
    items.emplace_back(12,"Router");
    items.emplace_back(13,"Pistol");
    items.emplace_back(14,"Guitar");
    items.emplace_back(15,"Piano");
}
    Item& InventoryManeger::findItemById(int itemid){//returning the the exist(if) Item according to the id 
        //we dont need to lock because we already doing that from the calling function
        for (Item& item:this->items)
            if (item.getId()==itemid)
                return item;
        throw runtime_error("ERR NOT_FOUND item"); //item dosent exist 
 }

   std::string InventoryManeger::listItems () {
        std::unique_lock<std::mutex> lock(mtx);//frating smart lock,we would like unlock only after the value is returned
        std::string msg="";//preventing other treads to change the current state while printing the details of each item 
        for (Item& m:items)
            msg+=m.toString()+"*";//will be raplaced in client recive line function in to \n
        return msg;
   }
void InventoryManeger::borrowItem(int itemid,const std::string& username){
    //the function making the borrowing accordind to the status of items in items field
     std::unique_lock<std::mutex> lock(mtx);
        Item& i= findItemById(itemid);
        i.borrow(username); //Item will throw an exception if the Item already has been borrowed
        }
 void InventoryManeger::returnItem(int itemid,const std::string& username){
    //making the returning by finding item with id and calling for "returnback " fuction from Item class
        std::unique_lock<std::mutex> lock(mtx);
        Item& i= findItemById(itemid);
        i.returnBack(username);
        cv.notify_all();//waking up waiting positions 

 }
 void InventoryManeger::waitUntillAvailable(int itemid,const std::string& username){
    //locking mtx until the status of the specific item will be changed from
    std::unique_lock<std::mutex> lock(mtx);
    Item& i= findItemById(itemid);
    if (i.getBorrower()==username)
        throw std::runtime_error("ERR DEADLOCK item");
    while(!i.isAvailable())
        cv.wait(lock);
 }
int InventoryManeger::getNumberOfItems(){
      std::unique_lock<std::mutex> lock(mtx);
      return items.size();
}


            
        
    

