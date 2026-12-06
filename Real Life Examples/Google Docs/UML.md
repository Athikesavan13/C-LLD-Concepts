# AI genearated From Hand drawn UML BUt code is Human generated :)
# Document Editor – UML Class Diagram

## 1. Overview

This project demonstrates a document editor architecture using object-oriented design principles.

The architecture separates:
- **Document Elements:** Represent different content types such as text and images.
- **Document Model:** Maintains a collection of document elements.
- **Document Rendering:** Responsible for rendering the document.
- **Persistence:** Abstracts document storage mechanisms.
- **Document Editor:** Coordinates document modifications and persistence.

## 2. UML Class Diagram

```mermaid
classDiagram
    direction LR

    class DocumentElement {
        <<abstract>>
        +render() void
    }

    class TextElement {
        +render() void
    }

    class ImageElement {
        +render() void
    }

    class Document {
        <<model>>
        -vector~DocumentElement~ elements
        +addElement(DocumentElement el) void
        +getElements() vector~DocumentElement~
    }

    class Persistence {
        <<abstract>>
        +save(string data) void
    }

    class FileStorage {
        +save(string data) void
    }

    class DBStorage {
        +save(string data) void
    }

    class DocumentRenderer {
        -Document doc
        +render() void
    }

    class DocumentEditor {
        -Document doc
        -Persistence storage
        +addText(string text) void
        +addImage(string path) void
    }

    class Client

    %% Document Element Inheritance
    DocumentElement <|-- TextElement
    DocumentElement <|-- ImageElement

    %% Document Composition
    Document "1" *-- "1..*" DocumentElement : contains

    %% Persistence Inheritance
    Persistence <|-- FileStorage
    Persistence <|-- DBStorage

    %% Editor Dependencies
    DocumentEditor --> Document : modifies
    DocumentEditor --> Persistence : saves through

    %% Renderer Dependency
    DocumentRenderer --> Document : renders

    %% Client Interactions
    Client --> DocumentEditor : edits
    Client --> DocumentRenderer : requests rendering
```

## 3. Class Responsibilities

### DocumentElement (Abstract)

Defines the common interface for all elements that can exist inside a document.

- Declares `render()` as an abstract operation.
- Provides a common abstraction for different document element types.
- Allows the document to store heterogeneous elements through a common interface.

### TextElement

Represents textual content.

- Implements `render()`.
- Responsible for rendering text content.

### ImageElement

Represents image content.

- Implements `render()`.
- Responsible for rendering an image using its associated path or resource.

### Document (Model)

Maintains the actual contents of the document.

- Stores a collection of `DocumentElement` objects.
- `addElement()` inserts a new element.
- `getElements()` provides access to the document elements.

The document does not need to know the concrete type of every element. It works through the `DocumentElement` abstraction.

### Persistence (Abstract)

Defines the contract for saving document data.

- Declares `save(string data)`.
- Hides the underlying storage implementation.
- Allows different storage mechanisms to be substituted.

### FileStorage

Implements persistence using file-based storage.

### DBStorage

Implements persistence using database storage.

Both implementations follow the `Persistence` abstraction.

### DocumentEditor

Coordinates document editing and saving.

- Maintains a reference to the `Document`.
- Maintains a reference to the `Persistence` abstraction.
- `addText()` creates and adds textual content.
- `addImage()` creates and adds image content.

It does not need to know whether persistence is implemented using files or a database.

### DocumentRenderer

Responsible for rendering the document.

- Maintains a reference to the `Document`.
- `render()` iterates through the document elements and invokes their rendering operations.

### Client

Interacts with the editor and renderer to modify and display documents.

## 4. Architectural Relationships

| Relationship | Classes | Purpose |
|---|---|---|
| Inheritance | TextElement → DocumentElement | Specialized text implementation |
| Inheritance | ImageElement → DocumentElement | Specialized image implementation |
| Composition | Document → DocumentElement | Document contains its elements |
| Inheritance | FileStorage → Persistence | File-based storage implementation |
| Inheritance | DBStorage → Persistence | Database storage implementation |
| Dependency | DocumentEditor → Document | Modifies document contents |
| Dependency | DocumentEditor → Persistence | Saves document data |
| Dependency | DocumentRenderer → Document | Reads document for rendering |
| Dependency | Client → DocumentEditor | Requests editing operations |
| Dependency | Client → DocumentRenderer | Requests rendering |

## 5. Design Principles Demonstrated

- **Abstraction:** `DocumentElement` and `Persistence` define contracts without exposing implementation details.
- **Polymorphism:** Different document elements implement `render()`, and different storage implementations implement `save()`.
- **Dependency Inversion Principle (DIP):** `DocumentEditor` depends on the `Persistence` abstraction rather than directly depending on `FileStorage` or `DBStorage`.
- **Open/Closed Principle (OCP):** New document element types and storage implementations can be introduced without modifying the existing abstractions.
- **Separation of Concerns:** Editing, rendering, document representation, and persistence are handled by separate classes.

## 6. Example Workflow

1. The client requests the editor to add text or an image.
2. The editor creates the corresponding document element.
3. The editor adds that element to the document.
4. The client requests document rendering.
5. The renderer retrieves the document elements.
6. Each element renders itself through the common `render()` interface.
7. When saving is required, the editor invokes `save()` through the persistence abstraction.
8. The selected storage implementation performs the actual saving operation.

---

**Note:** The UML relationships above interpret the connections in the handwritten sketch. In particular, the exact ownership and lifetime semantics of `DocumentEditor`, `DocumentRenderer`, and `Document` should be defined in the implementation.