#include <iostream>
#include <memory_resource>
#include <string>

#include "include/blockMemory.hpp"
#include "include/stack.hpp"
#include "include/stackIterator.hpp"

struct Person {
    std::pmr::string name;
    int age;

    Person(const std::string& n, int a, std::pmr::memory_resource* res) 
    : name(n, res), age(a) {}
};

int main() {
    BlockMemory memInt(5 * 1024, 128);
    std::pmr::polymorphic_allocator<int> intAlloc(&memInt);

    std::cout << "      Stack<int>: \n";
    Stack<int> intStack(&memInt);

    intStack.push(1);
    intStack.push(2);
    intStack.push(3);

    std::cout << "Iterating through int stack:\n";
    for (auto it = intStack.begin(); it != intStack.end(); ++it) {
        std::cout << "value = " << *it << "\n";
    }

    std::cout << "\nTop element = " << intStack.top() << "\n";

    std::cout << "Poping top \n";
    intStack.pop();

    std::cout << "New top = " << intStack.top() << "\n\n\n";
    


    std::cout << "      Stack<Person>: \n";
    BlockMemory memPers(5 * 1024, 128);
    Stack<Person> pepStack(&memPers);

    pepStack.push(Person("Dima", 29, &memPers));
    pepStack.push(Person("Andrei", 24, &memPers));
    pepStack.push(Person("Ars", 42, &memPers));

    std::cout << "Iterating through Person stack:\n";
    for (auto it = pepStack.begin(); it != pepStack.end(); ++it) {
        const Person& p = *it;
        std::cout << "Person{name = " << p.name << ", age = " << p.age << "}\n";
    }

    std::cout << "\nTop: " << pepStack.top().name << ", age = " << pepStack.top().age << "\n";

    std::cout << "Popint top \n";
    pepStack.pop();

    std::cout << "New top: " << pepStack.top().name << ", age = " << pepStack.top().age << "\n";
   
    return 0;
}
