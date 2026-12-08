# Strategy Design Pattern --- Animal Example

## 1. What is the Strategy Design Pattern?

The **Strategy Design Pattern** is a behavioral design pattern that
defines a family of algorithms or behaviors, places each one in a
separate component, and makes them interchangeable.

Instead of implementing every possible behavior inside a parent class or
its subclasses, the design extracts behaviors into independent strategy
objects. The main object delegates the behavior it needs to the selected
strategy.

This makes it possible to change an object's behavior without changing
its class.

## 2. The Problem

Consider an application that models different animals.

An `Animal` parent class may define common characteristics and
operations shared by all animals. Concrete animal types, such as `Dog`,
`Bird`, and `Fish`, inherit from it.

However, animals do not all move or make sounds in the same way:

-   A dog walks or runs and barks.
-   A bird flies and chirps.
-   A fish swims and may not make an audible sound.

A straightforward inheritance-based design may put movement and sound
behavior directly into the animal hierarchy. As the number of animal
types and behaviors grows, this can create problems:

-   Similar behavior may be duplicated across multiple subclasses.
-   The parent class may accumulate behavior that does not apply to
    every animal.
-   Adding a new behavior can require changes across several classes.
-   Changing behavior at runtime becomes difficult when behavior is
    fixed by the subclass.

The Strategy pattern addresses this by separating variable behaviors
from the animal classes.

## 3. Applying Strategy to the Animal Hierarchy

The design separates animal identity from the way an animal performs a
particular behavior.

### Main participants

**Animal --- Parent class**

-   Represents the common abstraction for all animals.
-   Holds references to the behavior strategies it uses.
-   Delegates operations such as movement and sound production to those
    strategies.
-   Provides the shared structure for concrete animal types.

**Concrete animals --- Dog, Bird, Fish**

-   Inherit from the `Animal` parent class.
-   Represent specific animal types.
-   Receive or select suitable behavior strategies.
-   Can use different strategies without requiring each behavior to be
    implemented inside the animal subclass.

**Strategy interfaces --- MovementStrategy and SoundStrategy**

-   Define the contract for a family of interchangeable behaviors.
-   Allow the animal to use a behavior without depending on its concrete
    implementation.

**Concrete strategies**

-   `WalkStrategy`, `FlyStrategy`, and `SwimStrategy` represent
    different movement algorithms.
-   `BarkStrategy`, `ChirpStrategy`, and `SilentStrategy` represent
    different sound behaviors.
-   Each concrete strategy encapsulates one specific behavior.

## 4. UML Class Diagram

``` mermaid
classDiagram
    class Animal {
        <<abstract>>
        -MovementStrategy movementStrategy
        -SoundStrategy soundStrategy
        +performMovement()
        +performSound()
        +setMovementStrategy()
        +setSoundStrategy()
    }

    class Dog
    class Bird
    class Fish

    class MovementStrategy {
        <<interface>>
        +move()
    }

    class WalkStrategy {
        +move()
    }

    class FlyStrategy {
        +move()
    }

    class SwimStrategy {
        +move()
    }

    class SoundStrategy {
        <<interface>>
        +makeSound()
    }

    class BarkStrategy {
        +makeSound()
    }

    class ChirpStrategy {
        +makeSound()
    }

    class SilentStrategy {
        +makeSound()
    }

    Animal <|-- Dog
    Animal <|-- Bird
    Animal <|-- Fish

    Animal o--> MovementStrategy : delegates movement to
    Animal o--> SoundStrategy : delegates sound to

    MovementStrategy <|.. WalkStrategy
    MovementStrategy <|.. FlyStrategy
    MovementStrategy <|.. SwimStrategy

    SoundStrategy <|.. BarkStrategy
    SoundStrategy <|.. ChirpStrategy
    SoundStrategy <|.. SilentStrategy
```

## 5. Example Strategy Assignments

  Animal   Movement strategy   Sound strategy
  -------- ------------------- ----------------
  Dog      WalkStrategy        BarkStrategy
  Bird     FlyStrategy         ChirpStrategy
  Fish     SwimStrategy        SilentStrategy

These are initial assignments, not permanent restrictions. The design
can allow an animal's strategy to be replaced when the application needs
to change its behavior.

For example, a bird with an injured wing could be assigned a different
movement strategy. The `Bird` class itself does not need to be rewritten
to support that change.

## 6. How the Pattern Works

1.  A concrete animal is created, such as a `Dog`.
2.  The animal is associated with appropriate movement and sound
    strategies.
3.  When movement is requested, the animal delegates the operation to
    its movement strategy.
4.  When sound is requested, the animal delegates the operation to its
    sound strategy.
5.  If the behavior needs to change, a different strategy can be
    assigned. The animal continues to use the same delegation mechanism.

The animal knows **which behavior component to ask**, but it does not
need to know the internal details of how that behavior is performed.

## 7. Why Use Strategy Instead of Only Inheritance?

Inheritance is useful for representing stable relationships and shared
characteristics. For example, `Dog`, `Bird`, and `Fish` are all types of
`Animal`.

However, behavior does not always fit neatly into a fixed inheritance
hierarchy. Different animals may share a behavior, and one animal's
behavior may change depending on its state or environment.

The Strategy pattern favors **composition for variable behavior**:

-   Inheritance represents the animal's type.
-   Composition associates the animal with behavior strategies.
-   Delegation lets the animal use those strategies.
-   Strategy replacement allows behavior to vary independently of the
    animal's class.

## 8. Advantages

-   **Open for extension:** New movement or sound strategies can be
    introduced without modifying the existing animal hierarchy.
-   **Reduced duplication:** Multiple animals can reuse the same
    strategy.
-   **Runtime flexibility:** Strategies can be replaced while the
    application is running.
-   **Separation of concerns:** Each strategy focuses on one behavior.
-   **Simpler testing:** Strategies can be tested independently of the
    animal classes.

## 9. Trade-offs

-   The design introduces additional strategy interfaces and concrete
    classes.
-   The application must decide which strategy is appropriate for an
    animal.
-   For a very small and stable set of behaviors, the extra abstraction
    may be unnecessary.

## 10. Key Takeaway

The Strategy pattern separates **what an object is** from **how it
performs a behavior**.

In this example, inheritance models the animal hierarchy, while
composition and delegation handle movement and sound. This prevents the
`Animal` parent class from becoming responsible for every possible
behavior and makes those behaviors independently reusable and
replaceable.
