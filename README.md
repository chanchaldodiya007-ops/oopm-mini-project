# Library Management System (OOPM Mini Project)

A menu-driven C++17 program to add, list, search, issue and return library items.

## Run
    g++ -std=c++17 main.cpp -o library
    ./library          (Windows: library.exe)

## Concepts and where they appear in main.cpp
| Concept | Example |
|---|---|
| Class, object | `Item`, `catalog` |
| Encapsulation, data hiding | private members of `Item` |
| Abstraction, abstract class | pure virtual `type()`, `details()` |
| Constructors (default, parameterized, copy) | `Person`, `Item` |
| Destructor (virtual) | `~Item` |
| Static members | `count`, `getCount()` |
| Inline and const functions, default arguments, `this` | `getId()`, `Magazine`, `StudentAssistant` |
| Single, hierarchical, multilevel inheritance | `Book`, `Magazine`, `ReferenceBook` |
| Multiple, hybrid inheritance, virtual base class | `StudentAssistant` |
| Function overloading | `Catalog::find` |
| Operator overloading | `<`, `==`, `<<`, `+`, `++` |
| Friend function | `operator<<` |
| Overriding, runtime polymorphism | `fine()`, `type()` |
| Function and class templates | `maximum`, `Catalog<T>` |
| Exception handling, custom exception | `LibraryError` |
| File handling (writing) | `Catalog::save` |
| Dynamic memory (smart pointers), STL | `unique_ptr`, `vector`, `sort` |
| Type conversion | `Money` |
| Namespace | `lib` |
