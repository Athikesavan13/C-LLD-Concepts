
#include <iostream>
#include <memory>
using namespace std;

// Movement Strategy Interface
class MovementStrategy {
public:
    virtual void move() = 0;
    virtual ~MovementStrategy() = default;
};

// Concrete Movement Strategies
class WalkStrategy : public MovementStrategy {
public:
    void move() override {
        cout << "Walking on the ground\n";
    }
};

class FlyStrategy : public MovementStrategy {
public:
    void move() override {
        cout << "Flying in the sky\n";
    }
};

class SwimStrategy : public MovementStrategy {
public:
    void move() override {
        cout << "Swimming in water\n";
    }
};

// Sound Strategy Interface
class SoundStrategy {
public:
    virtual void makeSound() = 0;
    virtual ~SoundStrategy() = default;
};

// Concrete Sound Strategies
class BarkStrategy : public SoundStrategy {
public:
    void makeSound() override {
        cout << "Barking: Woof Woof!\n";
    }
};

class ChirpStrategy : public SoundStrategy {
public:
    void makeSound() override {
        cout << "Chirping: Tweet Tweet!\n";
    }
};

class SilentStrategy : public SoundStrategy {
public:
    void makeSound() override {
        cout << "This animal makes no audible sound\n";
    }
};

// Abstract Animal Parent Class
class Animal {
protected:
    unique_ptr<MovementStrategy> movementStrategy;
    unique_ptr<SoundStrategy> soundStrategy;

public:
    Animal(
        unique_ptr<MovementStrategy> movement,
        unique_ptr<SoundStrategy> sound
    ) : movementStrategy(move(movement)),
        soundStrategy(move(sound)) {}

    virtual void display() = 0;

    void performMovement() {
        movementStrategy->move();
    }

    void performSound() {
        soundStrategy->makeSound();
    }

    void setMovementStrategy(
        unique_ptr<MovementStrategy> strategy
    ) {
        movementStrategy = move(strategy);
    }

    void setSoundStrategy(
        unique_ptr<SoundStrategy> strategy
    ) {
        soundStrategy = move(strategy);
    }

    virtual ~Animal() = default;
};

// Concrete Animal Classes
class Dog : public Animal {
public:
    Dog() : Animal(
        make_unique<WalkStrategy>(),
        make_unique<BarkStrategy>()
    ) {}

    void display() override {
        cout << "\nAnimal: Dog\n";
    }
};

class Bird : public Animal {
public:
    Bird() : Animal(
        make_unique<FlyStrategy>(),
        make_unique<ChirpStrategy>()
    ) {}

    void display() override {
        cout << "\nAnimal: Bird\n";
    }
};

class Fish : public Animal {
public:
    Fish() : Animal(
        make_unique<SwimStrategy>(),
        make_unique<SilentStrategy>()
    ) {}

    void display() override {
        cout << "\nAnimal: Fish\n";
    }
};

// Client Code
int main() {
    unique_ptr<Animal> dog = make_unique<Dog>();
    unique_ptr<Animal> bird = make_unique<Bird>();
    unique_ptr<Animal> fish = make_unique<Fish>();

    dog->display();
    dog->performMovement();
    dog->performSound();

    bird->display();
    bird->performMovement();
    bird->performSound();

    fish->display();
    fish->performMovement();
    fish->performSound();

    // Change behavior dynamically
    cout << "\nChanging Bird's movement strategy:\n";

    bird->setMovementStrategy(
        make_unique<WalkStrategy>()
    );

    bird->performMovement();

    return 0;
}
