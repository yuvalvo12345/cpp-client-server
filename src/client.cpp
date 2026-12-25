
 #include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <iostream>
#include <thread>
#include <string>
#include <cstring>
#include<algorithm> //wiil be used for replacement
 bool recv_line(int fd, std::string& out){
    out.clear();
    char c;
    while (true) {
        ssize_t n=recv(fd,&c,1,0);
        if (n<=0){ return false;}
        if (c=='\n') break; 
        out.push_back(c);
    }
    std::replace(out.begin(),out.end(),'*','\n');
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

int validateInputClient(int argc,char* argv[],std::string& ip){
      if (argc!=3) //in case of getting more then 2 arguments
        throw std::invalid_argument("must recive only 3 arguments:runner command and port number");
      std::string port_units=argv[2]; //turning argv[1](the port value) to itaratble veriable(string) 
      if (port_units[0]=='0'){
        throw std::invalid_argument("Error:0-port must contain only positive digits" );
      }
      for (char c:port_units){
        if (!std::isdigit(c))
            throw std::invalid_argument("port must contain exactly  digits");
        }
      if (std::strcmp(argv[1],"127.0.0.1"))
          throw std::invalid_argument("IP must be 127.0.0.1");
      ip="127.0.0.1";
      return  std::stoi(port_units);

}int main(int argc,char *argv[]){
    int port=0;
    std::string ip="";
    try{
         port=validateInputClient(argc,argv,ip);
    }
    catch (std::invalid_argument e){
        std::cout<<e.what()<<std::endl;
        return 1;
    }
    //at this poimt we can be sure that ip and port are legal for use
    int fd=socket(AF_INET,SOCK_STREAM,0);
    sockaddr_in srv{}; //making socket for server
    srv.sin_family=AF_INET;
    srv.sin_port=htons(port); //making the port for the socket
    const char *ip_addres=ip.data();//inet_pton gets only const char* while ip is string type
    inet_pton(AF_INET,ip_addres,&srv.sin_addr);
    connect(fd,(sockaddr*)&srv,sizeof(srv));
    std::cout<<"Hello user :) ";
    std::string userInputLine;
    std::string answer="";//the msg from the server
    while(answer!="OK BYE"){
        std::cout<<"Your options: (1)HELLO <username>;(2)LIST;(3)BORROW <itemId>;(4)RETURN <itemId>; (5))WAIT <itemId>;(6)QUIT"<<std::endl;//getting the command and id/username/nothing from user
        std::getline(std::cin,userInputLine);
        send_all(fd,userInputLine+'\n');
        if (!recv_line(fd,answer)){
             std::cout<<"Disconnected from server";
             close(fd);
             return 1;
        }
        std::cout<<"the reply from server\n"<<answer<<std::endl;
    }
    return 0;



}