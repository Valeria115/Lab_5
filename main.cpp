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
    BlockMemory mem(5 * 1024, 128);
    std::pmr::polymorphic_allocator<int> intAlloc(&mem);

    std::cout << " Stack<int>: \n";
    Stack<int> intStack(&mem);

    intStack.push(1);
    intStack.push(2);
    intStack.push(3);

    std::cout << "Iterating through int stack:\n";
    for (auto it = intStack.begin(); it != intStack.end(); ++it) {
        std::cout << "value = " << *it << "\n";
    }

    std::cout << "Top element = " << intStack.top() << "\n";

    std::cout << "Poping top \n";
    intStack.pop();

    std::cout << "New top = " << intStack.top() << "\n";



    std::cout << " Stack<Person>: \n";
    // std::pmr::monotonic_buffer_resource mem_res(5 * 1024);
    Stack<Person> pepStack(&mem);

    pepStack.push(Person("Dima", 29, &mem));
    pepStack.push(Person("Andrei", 24, &mem));
    pepStack.push(Person("Ars", 42, &mem));

    std::cout << "Iterating through Person stack:\n";
    for (auto it = pepStack.begin(); it != pepStack.end(); ++it) {
        const Person& p = *it;
        std::cout << "Person{name = " << p.name << ", age = " << p.age << "}\n";
    }

    std::cout << "\nTop: " << pepStack.top().name << ", age = " << pepStack.top().age << "\n";

    std::cout << "Popint top \n";
    pepStack.pop();

    std::cout << "New top: " << pepStack.top().name << ", age = " << pepStack.top().age << "\n";

    std::cout << " Memory reuse: \n";
    std::cout << "Pushing new int after previous pops \n";
    intStack.push(19);

    std::cout << "Top: " << intStack.top() << "\n";
    
    return 0;
}
