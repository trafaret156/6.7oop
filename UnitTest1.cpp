#include "pch.h"
#include "CppUnitTest.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

template <class T>
class Predicate {
public:
    virtual bool operator () (T x) = 0;
    virtual ~Predicate() {}
};

template <class T>
class Positive : public Predicate<T> {
public:
    virtual bool operator () (T x) override { return x > 0; }
};

class Array {
public:
    typedef double* iterator;
    Array(size_t n) : Size(n), Count(n) {
        elems = new double[Size];
        for (size_t i = 0; i < Size; i++) elems[i] = 0;
    }
    ~Array() { delete[] elems; }
    double& operator[](size_t index) { return elems[index]; }
    iterator begin() { return elems; }
    iterator end() { return elems + Count; }
private:
    size_t Size, Count;
    double* elems;
};

template <class Iterator, class T>
bool equal_if(Iterator start1, Iterator end1, Iterator start2, Predicate<T>& p) {
    for (; start1 != end1; ++start1, ++start2) {
        if (p(*start1)) {
            if (*start1 != *start2) return false;
        }
    }
    return true;
}

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:
        TEST_METHOD(TestEqualIfPositive)
        {
            Array a1(2);
            Array a2(2);
            a1[0] = 5.0;  a1[1] = -10.0; 
            a2[0] = 5.0;  a2[1] = -20.0;

            Positive<double> isPositive;

            bool result = equal_if(a1.begin(), a1.end(), a2.begin(), isPositive);

            Assert::IsTrue(result);
        }

        TEST_METHOD(TestEqualIfFail)
        {
            Array a1(1);
            Array a2(1);
            a1[0] = 10.0;
            a2[0] = 99.0; 

            Positive<double> isPositive;
            bool result = equal_if(a1.begin(), a1.end(), a2.begin(), isPositive);

            Assert::IsFalse(result); 
        }
    };
}