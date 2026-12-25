#include <sys/socket.h>
#include <netinet/in.h>
#include<unistd.h>
#include <iostream>
#include <thread>
#include <string>
#include <cctype>
#include <exception>
#include "InventoryManager.h"

bool recv_line(int fd, std::string& out){
    out.clear();
    char c;
    while (true) {
        ssize_t n=recv(fd,&c,1,0);
        if (n<=0)return false;
        if (c=='\n') break; 
        out.push_back(c);
    }
    return true;
}
void send_all(int fd,const std::string& msg){
    size_t sent=0;
    while (sent<msg.size()){
         ssize_t n=send(fd,msg.data()+sent,msg.size()-sent,0);
         if (n<=0) return;
         sent+=n;
    }
}
bool parse_request(std::string& line ,std::string& order,std::string& input,std::string& error){//oreder,input and error are all empty string (making sure to reset the values in handle client)

try{
    std::vector<std::string> legal_oerders={"HELLO","LIST","BORROW","RETURN","WAIT","QUIT"};
    line+='\n';
    std::size_t index=line.find_first_of(" \t\n\r");//index of the end of the first word in line string(order excpected)
    order=line.substr(0,index);
    bool flag=false;//this flag 
    for (std::string command:legal_oerders){
        if (order==command){
            flag=true;//cheking if the order is legal from the order option
            break;
        }
    }
    if (!flag){
        error="ERR PROTOCOL invalid_command\n";
        return false;
    }
    //in case of legal order:
    if (!(line.at(index)=='\n')){
        input=line.substr(index+1);//if its not the end the string we would like to put the id/username value
        input.pop_back();//removing tha \n that was added
        //checking the line stirng according to specific order
    }

    if (order=="HELLO") //one parameter stirng username
    {
        if (input==""){
                error="ERR PROTOCOL missing_username\n";
                return false;
        }
        if (!legalName(input)){ //using function from Item class
                error="ERR PROTOCOL invalid_username\n";
                return false;
            } 
        
        return true;//the hello command is legal badsed on the current state
    }

    if (order=="LIST"||order=="QUIT"){ //no parameters(only order)
          if (input!=""){
                error="ERR PROTOCOL invalid_command\n";
                return false;
        }
        return true;
    }

    
    if (order=="BORROW"||order=="RETURN"||order=="WAIT") //2 parametrs username and Id
    {
        if (input==""){
                error="ERR PROTOCOL missing_ItemID\n";
                return false;
        }
        if (input[0]=='0'){ //using function from Item class
                error="ERR PROTOCOL invalid_id\n";
                return false;
            }
        for (char c:input) {
            
            if (!std::isdigit(c)){
                error="ERR PROTOCOL invalid_id\n";
                return false;
            }
        }
        //if we get to this point we can be sure that input contains only numbers
        return true;
        }
     
        return false;//the hello command is legal badsed on the current state
    }

catch(...){
    return false;
          }
return false;//never soppoust to get here
}

void handle_client(int client,InventoryManeger& inventory){
    std::string line;
    std::string username="";
    while(true){
        
        if (!recv_line(client,line)){
            close(client);
            return;
        }
        //making sure to rerst the stings 
        std::string order="";
        std::string input=""; //username or itemId
        std::string error="";//parsing error
        if (!parse_request(line,order,input,error)){
            send_all(client,error);//we added \n 
            continue;
        }
        //the parsing is legal
        ///////////////////////////HELLO ORDER
        if (order=="HELLO"){
             if (username!=""){
                  std::string s="ERR STATE already_authenticated"; //in case of pressing hello twice
                   s+='\n';
                   send_all(client,s);
                   continue;
            }
                username=input;
                std::string s="OK HELLO";
                s+='\n';
                send_all(client,s);
                continue;
        }
        //here we quit,we dont care if authenticated
        if (order=="QUIT"){
            std::string s="OK BYE";
            s+='\n';
            send_all(client,s);
            close(client); //closing the socket
            break; //getting out of the while loop  
            }
        //at this point we would like check that HELLO happened
        
        if (username==""){
            std::string s="ERR STATE not_authenticated";
            s+='\n';
            send_all(client,s);
            continue;
        }
        //////////////////////////////////////
        if (order=="LIST"){
            std::string s="OK LIST "+std::to_string(inventory.getNumberOfItems())+'*';
            s+=inventory.listItems();
            s+='\n';
            send_all(client,s);
            continue;
        }
        std::cout<<order;
        if (order=="BORROW"||order=="RETURN"||order=="WAIT"){
            std::string s;
            try{
                if (order=="BORROW"){
                        inventory.borrowItem(std::stoi(input),username);//converting input into unit digits
                        s="OK BORROWED "+input;
                        s+='\n';
                        send_all(client,s);
                        continue;
                   }
                if (order=="RETURN")
                {
                   inventory.returnItem(std::stoi(input),username);
                    s="OK RETURNED "+input;
                    s+='\n';
                    send_all(client,s);
                    continue;
                }
                //at this point we can know that order is WAIT
                 inventory.waitUntillAvailable(std::stoi(input),username);
                    s="OK AVAILABLE "+input;
                    s+='\n';
                    send_all(client,s);
                    continue;

        }
            catch (const std::exception& e){
                s=e.what();
                s+='\n';
                send_all(client,s);
                continue;
            }
            
        }
    }
}

    //return the port number 
int validateInput(int argc,char* argv[]){
      if (argc!=2) //in case of getting more then 2 arguments
        throw std::invalid_argument("must recive only 2 arguments:runner command and port number");
      std::string port_units=argv[1]; //turning argv[1](the port value) to itaratble veriable(string) 
      if (port_units[0]=='0'){
        throw std::invalid_argument("Error:0-port must contain only positive digits" );
      }
      for (char c:port_units){
            if (!std::isdigit(c))
                throw std::invalid_argument("port must contain exactly  digits");
        }
           return  std::stoi(port_units);

}
//gets port number value and making the base for the socket
int main(int argc,char* argv[]){
    int port=0;
    try{
         port=validateInput(argc,argv);
    }
    catch (std::invalid_argument e){
        std::cout<<e.what()<<std::endl;
        return 1;
    }
    InventoryManeger inventory;//default constructor(Inventorty dosent get attributes as parameter)
    
    int server_fd=socket(AF_INET,SOCK_STREAM,0); //making the pointer for server socket with relevant protocls
    sockaddr_in addr={}; //data base that will  contain ht edetails of the server
    addr.sin_family=AF_INET;
    addr.sin_addr.s_addr=INADDR_ANY;
    addr.sin_port=htons(port);
    bind(server_fd,(sockaddr*)&addr,sizeof(addr));
    listen(server_fd,10);
    std::cout<<"Server listening on port "<<port<<std::endl;
    // waiting for clienst conection(connect)
    while(true){
        int client_fd=accept(server_fd,nullptr,nullptr);
        std::thread(handle_client,client_fd,std::ref(inventory)).detach(); //making socket with tread using handle client function
    }
}


