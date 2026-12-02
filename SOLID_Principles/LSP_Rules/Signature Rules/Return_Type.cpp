#include <iostream>
#include <bits/stdc++.h>

using namespace std;

// Return type of Child class should be narrow then the parent class

class Animal{
    // random animal methods like sound legs gait
};

class Dog : public Animal{
    // Methods Specific to dogs cuteness, breed, and so on
};


class Parent{
public:
    virtual Animal* getAnimal(){
        cout << "Parent Class Fucntion that can be overriden if needed and return Animal pointer" << endl;
        return new Animal();
    }
};


class Child : public Parent{
public:
    Dog* getAnimal() override{
        cout << "Child class overrrided the parent class and return Dog pointer" << endl;
        return new Dog();
    } 
};


class Client{
    private:
        Parent* p;
    public:
        Client(Parent* par) : p(par) {}

        void takeAnimal(){
            p->getAnimal();
        }
};


int main() {
    Parent* parent = new Parent();
    Child* child = new Child();

    Client* client = new Client(child);
    //Client * client = new Client(parent);
    client->takeAnimal();

    return 0;
}