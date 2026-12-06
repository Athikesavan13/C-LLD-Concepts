# Generated Using AI

# Liskov Substitution Principle (LSP)

## 1. What is LSP?

The Liskov Substitution Principle is the third principle of SOLID.

**Definition:**

Objects of a parent class should be replaceable with objects of its child classes without changing the correctness or expected behavior of the program.

In simple terms, if a system is designed to work with a parent class, replacing that parent with any of its child classes should not break the system.

LSP focuses on **behavioral compatibility**, not merely inheritance or method overriding.

---

## 2. Four Behavioral Rules of LSP

### Rule 1: Preconditions Must Not Be Strengthened

**What is a precondition?**

A precondition is a condition that must be satisfied before an operation can execute.

**LSP requirement:**

A child class must not introduce additional restrictions beyond what the parent class requires.

**What it should follow:**
- Accept all valid inputs that the parent accepts.
- Do not introduce additional mandatory conditions.
- Do not reject operations that were valid under the parent's contract.

**What it should NOT break:**
- Existing callers should not have to change their input validation.
- Replacing the parent with the child should not cause previously valid operations to fail.

**Example: Vehicle Rental System**

- Parent: A vehicle can be rented by any customer with a valid driving licence.
- Child: An electric vehicle inherits the rental functionality.
- Violation: The electric vehicle additionally requires a special certification, even though the parent contract does not require it.

The child has strengthened the precondition.

The caller was previously allowed to rent the vehicle but now encounters an unexpected rejection.

---

### Rule 2: Postconditions Must Not Be Weakened

**What is a postcondition?**

A postcondition is a guarantee that an operation provides after successful execution.

**LSP requirement:**

A child class must preserve all guarantees provided by the parent. It may provide stronger guarantees but must not provide weaker ones.

**What it should follow:**
- Preserve the expected result of an operation.
- Maintain the guarantees made by the parent.
- Do not return weaker results or leave the system in an unexpected state.

**What it should NOT break:**
- Existing code should not receive results that violate the parent's promises.
- Callers should not need additional checks because a child implementation provides weaker guarantees.

**Example: Logistics Tracking System**

- Parent: Once a shipment is marked as successfully delivered, the delivery confirmation must be recorded.
- Child: An international shipment class overrides the delivery operation.
- Violation: The child reports successful delivery but does not record the delivery confirmation.

The child has weakened the postcondition.

The caller expects a confirmed delivery, but the child implementation does not provide that guarantee.

---

### Rule 3: Invariants Must Be Preserved

**What is an invariant?**

An invariant is a condition that must always remain true for an object to be considered valid.

It represents the fundamental correctness conditions of an object.

**LSP requirement:**

A child class must not violate the invariants established by its parent class.

**What it should follow:**
- Preserve the parent's valid-state conditions.
- Ensure operations do not leave the object in an invalid state.
- Maintain consistency of the object's data throughout its lifetime.

**What it should NOT break:**
- A child must not introduce states that contradict the parent's fundamental assumptions.
- Other components should not encounter invalid object states when interacting with the child.

**Example: Banking System**

- Parent: A bank account must always maintain a non-negative balance.
- Child: A savings account inherits the bank account functionality.
- Violation: The savings account allows an operation that makes its balance negative, even though the parent contract guarantees that the balance cannot be negative.

The child has violated the parent's invariant.

The object is now in a state that the parent contract promises should never exist.

---

### Rule 4: History Constraints Must Be Preserved

**What is a history constraint?**

History constraints restrict how an object's state can change over time.

A child class must not allow state transitions that violate the behavioral expectations established by the parent.

**LSP requirement:**

A child class must preserve the parent's allowed state transitions and must not introduce incompatible state changes.

**What it should follow:**
- Preserve the meaning of operations over time.
- Respect the allowed state transitions of the parent.
- Maintain the behavioral guarantees established by the parent.

**What it should NOT break:**
- The child should not change the meaning of inherited operations.
- Existing workflows should not become invalid because the child permits unexpected state transitions.
- The child should not allow state transitions that contradict the parent's contract.

**Example: Order Management System**

- Parent: Once an order is shipped, it cannot return to the pending state.
- Child: An express-order class inherits the order management functionality.
- Violation: The express-order class allows an already shipped order to transition back to pending.

The child has violated the history constraint.

The parent establishes a valid lifecycle, but the child permits an illegal state transition.

---

## 3. Difference Between All Four Rules

| Rule | What does it protect? | What should the child avoid? |
|---|---|---|
| Preconditions | Input requirements | Adding more restrictions |
| Postconditions | Operation guarantees | Providing weaker results |
| Invariants | Object validity | Creating invalid states |
| History constraints | State transitions over time | Allowing illegal transitions |

---
### Fundamental Principle

A child class can extend the parent's functionality, but it must not violate the behavioral contract that existing code depends on.

**LSP is not simply about whether a child class can inherit from a parent class. It is about whether the child class can safely replace that parent class without breaking the system.**