#include<iostream>
#include<string>
#include<exception>
#include<thread>
#include<mutex>
#include <condition_variable>
#include <vector>
#include "Item.h"
#pragma once
class InventoryManeger{ 
    private:
        std::vector<Item> items; //contains items (Item oblect)
        std::mutex mtx; //we would like to lock critical parts in case of accses to mutual resource(treads)
        std::condition_variable cv;
    public:
        InventoryManeger();//default constructor-building 12 initial Items to our inventory
        std::string listItems() ; //printing items from vector
        void borrowItem(int itemid,const std::string& username);//borrowing item from the inventory items vector by unique id of item
        Item& findItemById(int itemid);
        void returnItem(int itemid,const std::string& username);
        void waitUntillAvailable(int itemid,const std::string& username);
        int getNumberOfItems();
        
};
