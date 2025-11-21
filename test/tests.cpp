#include <gtest/gtest.h>
#include <memory_resource>

#include "../include/BlockMemory.hpp"
#include "../include/Stack.hpp"
#include "../include/StackIterator.hpp"

// ----------------------------
// Обычный Person
// ----------------------------
struct Person {
    std::string name;
    int age;

    Person(const std::string& n, int a) : name(n), age(a) {}
};

// ----------------------------
// PMR-aware Person
// ----------------------------
struct PersonPMR {
    std::pmr::string name;
    int age;

    PersonPMR(const std::string& n, int a, std::pmr::memory_resource* r)
        : name(n, r), age(a) {}
};

// ============================================================================
//                               BlockMemory tests
// ============================================================================

TEST(BlockMemoryTest, AllocateAndReuse) {
    BlockMemory mem(1024, 32);

    void* p1 = mem.allocate(32);
    mem.deallocate(p1, 32);

    void* p2 = mem.allocate(32);
    EXPECT_EQ(p1, p2);  // должен переиспользовать
}

TEST(BlockMemoryTest, MultipleAllocations) {
    BlockMemory mem(256, 32);

    void* a = mem.allocate(32);
    void* b = mem.allocate(32);

    EXPECT_NE(a, b);
}

// ============================================================================
//                               Stack<int> tests
// ============================================================================

TEST(StackIntTest, PushPopTop) {
    BlockMemory mem(2048, 32);
    Stack<int> st(&mem);

    st.push(10);
    st.push(20);
    st.push(30);

    EXPECT_EQ(st.top(), 30);
    st.pop();
    EXPECT_EQ(st.top(), 20);
}

TEST(StackIntTest, LIFOOrder) {
    BlockMemory mem(2048, 32);
    Stack<int> st(&mem);

    for (int i = 1; i <= 5; ++i)
        st.push(i);

    for (int i = 5; i >= 1; --i) {
        EXPECT_EQ(st.top(), i);
        st.pop();
    }
}

TEST(StackIntTest, EmptyAndSize) {
    BlockMemory mem(2048, 32);
    Stack<int> st(&mem);

    EXPECT_TRUE(st.empty());
    EXPECT_EQ(st.size(), 0);

    st.push(7);

    EXPECT_FALSE(st.empty());
    EXPECT_EQ(st.size(), 1);
}

TEST(StackIntTest, PopFromEmptyThrows) {
    BlockMemory mem(2048, 32);
    Stack<int> st(&mem);

    EXPECT_THROW(st.pop(), std::underflow_error);
}

TEST(StackIntTest, TopFromEmptyThrows) {
    BlockMemory mem(2048, 32);
    Stack<int> st(&mem);

    EXPECT_THROW(st.top(), std::underflow_error);
}

// ============================================================================
//                           Stack<Person> tests
// ============================================================================

TEST(StackStructTest, PushAndTopComplexType) {
    BlockMemory mem(2048, 32);
    Stack<Person> st(&mem);

    st.push(Person("Alice", 20));
    st.push(Person("Bob", 33));

    EXPECT_EQ(st.top().name, "Bob");
    EXPECT_EQ(st.top().age, 33);
}

TEST(StackStructTest, PopWorksCorrectly) {
    BlockMemory mem(2048, 32);
    Stack<Person> st(&mem);

    st.push(Person("Alice", 20));
    st.push(Person("Bob", 33));
    st.pop();

    EXPECT_EQ(st.top().name, "Alice");
}

// ============================================================================
//                               Iterator tests
// ============================================================================

TEST(StackIteratorTest, IteratesThroughValues) {
    BlockMemory mem(2048, 32);
    Stack<int> st(&mem);

    st.push(1);
    st.push(2);
    st.push(3);

    int sum = 0;
    for (auto it = st.begin(); it != st.end(); ++it)
        sum += *it;

    EXPECT_EQ(sum, 1 + 2 + 3);
}

TEST(StackIteratorTest, PrefixIncrement) {
    BlockMemory mem(2048, 32);
    Stack<int> st(&mem);

    st.push(10);
    st.push(20);

    auto it = st.begin();
    EXPECT_EQ(*it, 20);

    ++it;
    EXPECT_EQ(*it, 10);
}

TEST(StackIteratorTest, PostfixIncrement) {
    BlockMemory mem(2048, 32);
    Stack<int> st(&mem);

    st.push(10);
    st.push(20);

    auto it = st.begin();
    auto old = it++;

    EXPECT_EQ(*old, 20);
    EXPECT_EQ(*it, 10);
}

TEST(StackIteratorTest, IteratorComparison) {
    BlockMemory mem(2048, 32);
    Stack<int> st(&mem);

    st.push(5);

    auto it1 = st.begin();
    auto it2 = st.begin();

    EXPECT_TRUE(it1 == it2);

    ++it2;
    EXPECT_TRUE(it1 != it2);
}

TEST(StackIteratorTest, ConstIteratorWorks) {
    BlockMemory mem(2048, 32);
    Stack<int> st(&mem);

    st.push(1);
    st.push(2);

    const Stack<int>& cst = st;

    int sum = 0;
    for (auto it = cst.begin(); it != cst.end(); ++it)
        sum += *it;

    EXPECT_EQ(sum, 3);
}

// ============================================================================
//                      Memory reuse with Stack tests
// ============================================================================

TEST(StackMemoryReuseTest, ReusesNodes) {
    BlockMemory mem(4096, 32);
    Stack<int> st(&mem);

    st.push(1);
    st.push(2);

    st.pop();
    st.pop();

    EXPECT_TRUE(st.empty());

    st.push(42);
    EXPECT_EQ(st.top(), 42);
}

// ============================================================================
//                   PMR-aware Person (std::pmr::string) tests
// ============================================================================

TEST(StackPMRTest, PushTopPmrString) {
    BlockMemory mem(4096, 64);
    Stack<PersonPMR> st(&mem);

    st.push(PersonPMR("Alpha", 10, &mem));
    st.push(PersonPMR("Beta", 20, &mem));
    st.push(PersonPMR("Gamma", 30, &mem));

    EXPECT_EQ(st.top().name, "Gamma");
    EXPECT_EQ(st.top().age, 30);
}

TEST(StackPMRTest, IteratorWorksWithPMRString) {
    BlockMemory mem(4096, 64);
    Stack<PersonPMR> st(&mem);

    st.push(PersonPMR("A", 1, &mem));
    st.push(PersonPMR("B", 2, &mem));
    st.push(PersonPMR("C", 3, &mem));

    std::string collected;
    for (auto& p : st)
        collected += p.name;

    EXPECT_EQ(collected, "CBA");
}

TEST(StackPMRTest, PopDoesNotCorruptPMRString) {
    BlockMemory mem(4096, 64);
    Stack<PersonPMR> st(&mem);

    st.push(PersonPMR("First", 1, &mem));
    st.push(PersonPMR("Second", 2, &mem));
    st.pop();

    EXPECT_EQ(st.top().name, "First");
    EXPECT_EQ(st.top().age, 1);
}

TEST(StackPMRTest, MemoryIsReusedForPMRStringNodes) {
    BlockMemory mem(4096, 64);
    Stack<PersonPMR> st(&mem);

    st.push(PersonPMR("X", 1, &mem));
    st.push(PersonPMR("Y", 2, &mem));

    st.pop();
    st.pop();

    EXPECT_TRUE(st.empty());

    st.push(PersonPMR("Reused", 99, &mem));

    EXPECT_EQ(st.top().name, "Reused");
    EXPECT_EQ(st.top().age, 99);
}

TEST(StackPMRTest, ManyAllocationsPMRString) {
    BlockMemory mem(16 * 1024, 64);
    Stack<PersonPMR> st(&mem);

    for (int i = 0; i < 100; ++i)
        st.push(PersonPMR("Name_" + std::to_string(i), i, &mem));

    int count = 0;
    for (auto& p : st) {
        (void)p; // избежать предупреждения о неиспользуемой переменной
        count++;
    }

    EXPECT_EQ(count, 100);
}
