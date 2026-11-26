#include <iostream>

using namespace std;

class Parent{
public:
    virtual void print(string msg){
        cout << "Parent : " << msg <<endl; 
    }
};


class Child : public Parent{
public:
    void print(string msg) override{
        cout << "Child : " << msg << endl;
    }
};



// Method Argument Rule 
// Keep Signature same for both classes i.e method name and argumanets passed

class Client{
private:
    Parent* p;

public:
    Client(Parent* par) : p(par) {}

    void printMsg(){
        p->print("Hi I am Passing a test message to parent pointer in clinet class");
    }
};


int main(){
    Parent* parent_1 = new Parent();
    Parent* child_1 = new Child();

    Client* client_1 = new Client(child_1);
    client_1->printMsg();
    
    Client* client_2 = new Client(parent_1);
    client_2->printMsg();

    return 0;
}



//  & '.\Method Argument Rule.exe'
// Child : Hi I am Passing a test message to parent pointer in clinet class
// Parent : Hi I am Passing a test message to parent pointer in clinet class