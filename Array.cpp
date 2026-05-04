#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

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

template <class T>
class Negative : public Predicate<T> {
public:
    virtual bool operator () (T x) override { return x < 0; }
};

class Array {
public:
    typedef double value_type;
    typedef double* iterator;
    typedef std::size_t size_type;

private:
    size_type Size;
    size_type Count;
    value_type* elems;

public:
    Array(size_type n = 10) : Size(n), Count(n) {
        elems = new value_type[Size];
        for (size_type i = 0; i < Size; i++) elems[i] = 0;
    }

    Array(const Array& t) : Size(t.Size), Count(t.Count), elems(new value_type[Size]) {
        for (size_type i = 0; i < Size; ++i) elems[i] = t.elems[i];
    }

    ~Array() { delete[] elems; }

    iterator begin() { return elems; }
    iterator end() { return elems + Count; }
    size_type size() const { return Count; }

    double& operator[](size_type index) {
        if (index < Size) return elems[index];
        throw out_of_range("Index out of range!");
    }

    friend ostream& operator <<(ostream& out, const Array& a) {
        for (size_t j = 0; j < a.Count; j++) out << a.elems[j] << "  ";
        return out;
    }
};

template <class Iterator>
bool equal(Iterator start1, Iterator end1, Iterator start2) {
    for (; start1 != end1; ++start1, ++start2) {
        if (*start1 != *start2) return false;
    }
    return true;
}

template <class Iterator, class T>
bool equal_if(Iterator start1, Iterator end1, Iterator start2, Predicate<T>& p) {
    for (; start1 != end1; ++start1, ++start2) {
        if (p(*start1)) { 
            if (*start1 != *start2) return false;
        }
    }
    return true;
}

void fillArray(Array& arr, int n, const string& name) {
    cout << "Enter " << n << " elements for " << name << ":" << endl;
    for (int i = 0; i < n; i++) {
        cout << name << "[" << i << "] = ";
        cin >> arr[i];
    }
}

int main() {
    int n;
    cout << "Enter array size n: ";
    cin >> n;

    if (n <= 0) {
        cout << "Size must be greater than 0." << endl;
        return 1;
    }

    Array arr1(n);
    Array arr2(n);

    fillArray(arr1, n, "Array_1");
    cout << endl;
    fillArray(arr2, n, "Array_2");

    cout << "\n--- Results ---" << endl;
    cout << "Array 1: " << arr1 << endl;
    cout << "Array 2: " << arr2 << endl;

    if (equal(arr1.begin(), arr1.end(), arr2.begin()))
        cout << "\n[equal]: Arrays are identical." << endl;
    else
        cout << "\n[equal]: Arrays are different." << endl;

    Positive<double> isPositive;
    if (equal_if(arr1.begin(), arr1.end(), arr2.begin(), isPositive))
        cout << "[equal_if]: All positive elements match at their respective positions." << endl;
    else
        cout << "[equal_if]: Positive elements at identical positions do not match." << endl;

    Negative<double> isNegative;
    if (equal_if(arr1.begin(), arr1.end(), arr2.begin(), isNegative))
        cout << "[equal_if]: All negative elements match at their respective positions." << endl;
    else
        cout << "[equal_if]: Negative elements at identical positions do not match." << endl;

    return 0;
}