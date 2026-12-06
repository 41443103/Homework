#include <iostream>
#include <string>
using namespace std;
struct Term {
    int coef;
    int exp;
    Term(int c = 0, int e = 0) : coef(c), exp(e) {}
};

template <class T>
class Chain;

template <class T>
class ChainIterator;

template <class T>
class ChainNode {
    friend class Chain<T>;
    friend class ChainIterator<T>;
public:
    T data;
    ChainNode<T>* link;

    ChainNode(const T& d = T(), ChainNode<T>* l = nullptr) : data(d), link(l) {}
};

// 簡化版可用空間串列 (Available-Space List)
template <class T>
class AvailableList {
private:
    static ChainNode<T>* avail;

public:
    static ChainNode<T>* GetNode(const T& d = T(), ChainNode<T>* l = nullptr) {
        if (avail != nullptr) {
            ChainNode<T>* node = avail;
            avail = avail->link;
            node->data = d;
            node->link = l;
            return node;
        }
        return new ChainNode<T>(d, l);
    }

    static void ReturnNode(ChainNode<T>* node) {
        if (node == nullptr) return;
        node->link = avail;
        avail = node;
    }

    static void ClearPool() {
        while (avail != nullptr) {
            ChainNode<T>* next = avail->link;
            delete avail;
            avail = next;
        }
    }
};

template <class T>
ChainNode<T>* AvailableList<T>::avail = nullptr;

template <class T>
class ChainIterator {
private:
    ChainNode<T>* current;
    ChainNode<T>* header;

public:
    ChainIterator(ChainNode<T>* curr = nullptr, ChainNode<T>* hdr = nullptr)
        : current(curr), header(hdr) {}

    T& operator*() const {
        return current->data;
    }

    T* operator->() const {
        return &(current->data);
    }

    ChainIterator& operator++() {
        if (current != nullptr) {
            current = current->link;
        }
        return *this;
    }

    ChainIterator operator++(int) {
        ChainIterator temp = *this;
        ++(*this);
        return temp;
    }

    bool operator==(const ChainIterator& rhs) const {
        return current == rhs.current;
    }

    bool operator!=(const ChainIterator& rhs) const {
        return current != rhs.current;
    }
};

template <class T>
class Chain {
public:
    typedef ChainIterator<T> iterator;

protected:
    ChainNode<T>* header;
public:
    Chain() {
        header = AvailableList<T>::GetNode(T(), nullptr);
        header->link = header;
    }

    Chain(const Chain<T>& other) {
        header = AvailableList<T>::GetNode(T(), nullptr);
        header->link = header;
        ChainNode<T>* tail = header;
        for (ChainNode<T>* curr = other.header->link; curr != other.header; curr = curr->link) {
            ChainNode<T>* newNode = AvailableList<T>::GetNode(curr->data, header);
            tail->link = newNode;
            tail = newNode;
        }
    }

    virtual ~Chain() {
        Clear();
        AvailableList<T>::ReturnNode(header);
        header = nullptr;
    }

    Chain<T>& operator=(const Chain<T>& other) {
        if (this != &other) {
            Clear();
            ChainNode<T>* tail = header;
            for (ChainNode<T>* curr = other.header->link; curr != other.header; curr = curr->link) {
                ChainNode<T>* newNode = AvailableList<T>::GetNode(curr->data, header);
                tail->link = newNode;
                tail = newNode;
            }
        }
        return *this;
    }

    iterator Begin() const {
        return iterator(header->link, header);
    }

    iterator End() const {
        return iterator(header, header);
    }

    bool IsEmpty() const {
        return header->link == header;
    }

    void Clear() {
        if (header == nullptr) return;
        ChainNode<T>* curr = header->link;
        while (curr != header) {
            ChainNode<T>* next = curr->link;
            AvailableList<T>::ReturnNode(curr);
            curr = next;
        }
        header->link = header;
    }

    void PushBack(const T& val) {
        ChainNode<T>* tail = header;
        while (tail->link != header) {
            tail = tail->link;
        }
        tail->link = AvailableList<T>::GetNode(val, header);
    }

    void InsertTermSorted(int coef, int exp) {
        if (coef == 0) return;

        ChainNode<T>* prev = header;
        ChainNode<T>* curr = header->link;

        while (curr != header && curr->data.exp > exp) {
            prev = curr;
            curr = curr->link;
        }

        if (curr != header && curr->data.exp == exp) {
            curr->data.coef += coef;
            if (curr->data.coef == 0) {
                prev->link = curr->link;
                AvailableList<T>::ReturnNode(curr);
            }
        }
        else {
            prev->link = AvailableList<T>::GetNode(Term(coef, exp), curr);
        }
    }
};

class Polynomial {
    friend istream& operator>>(istream& is, Polynomial& x);
    friend ostream& operator<<(ostream& os, const Polynomial& x);

public:
    typedef Chain<Term>::iterator iterator;

private:
    Chain<Term> poly;

public:
    Polynomial() {}

    Polynomial(const Polynomial& a) : poly(a.poly) {}

    const Polynomial& operator=(const Polynomial& a) const {
        if (this != &a) {
            const_cast<Polynomial*>(this)->poly = a.poly;
        }
        return *this;
    }

    ~Polynomial() {
        poly.Clear();
    }

    iterator Begin() const {
        return poly.Begin();
    }

    iterator End() const {
        return poly.End();
    }

    Polynomial operator+(const Polynomial& b) const {
        Polynomial result;
        iterator itA = poly.Begin();
        iterator endA = poly.End();
        iterator itB = b.Begin();
        iterator endB = b.End();

        while (itA != endA && itB != endB) {
            if (itA->exp > itB->exp) {
                result.poly.PushBack(*itA);
                ++itA;
            }
            else if (itA->exp < itB->exp) {
                result.poly.PushBack(*itB);
                ++itB;
            }
            else {
                int sumCoef = itA->coef + itB->coef;
                if (sumCoef != 0) {
                    result.poly.PushBack(Term(sumCoef, itA->exp));
                }
                ++itA;
                ++itB;
            }
        }
        while (itA != endA) {
            result.poly.PushBack(*itA);
            ++itA;
        }

        while (itB != endB) {
            result.poly.PushBack(*itB);
            ++itB;
        }
        return result;
    }
    Polynomial operator-(const Polynomial& b) const {
        Polynomial result;
        iterator itA = poly.Begin();
        iterator endA = poly.End();
        iterator itB = b.Begin();
        iterator endB = b.End();

        while (itA != endA && itB != endB) {
            if (itA->exp > itB->exp) {
                result.poly.PushBack(*itA);
                ++itA;
            }
            else if (itA->exp < itB->exp) {
                result.poly.PushBack(Term(-itB->coef, itB->exp));
                ++itB;
            }
            else {
                int diffCoef = itA->coef - itB->coef;
                if (diffCoef != 0) {
                    result.poly.PushBack(Term(diffCoef, itA->exp));
                }
                ++itA;
                ++itB;
            }
        }
        while (itA != endA) {
            result.poly.PushBack(*itA);
            ++itA;
        }
        while (itB != endB) {
            result.poly.PushBack(Term(-itB->coef, itB->exp));
            ++itB;
        }
        return result;
    }
    Polynomial operator*(const Polynomial& b) const {
        Polynomial result;
        for (iterator itA = poly.Begin(); itA != poly.End(); ++itA) {
            for (iterator itB = b.Begin(); itB != b.End(); ++itB) {
                int prodCoef = itA->coef * itB->coef;
                int sumExp = itA->exp + itB->exp;
                if (prodCoef != 0) {
                    result.poly.InsertTermSorted(prodCoef, sumExp);
                }
            }
        }
        return result;
    }

    float Evaluate(float x) const {
        float result = 0.0f;
        for (iterator it = poly.Begin(); it != poly.End(); ++it) {
            int absExp = it->exp >= 0 ? it->exp : -it->exp;
            float powVal = 1.0f;
            for (int j = 0; j < absExp; ++j) {
                powVal *= x;
            }
            if (it->exp < 0 && powVal != 0.0f) {
                powVal = 1.0f / powVal;
            }
            result += static_cast<float>(it->coef) * powVal;
        }
        return result;
    }
};
istream& operator>>(istream& is, Polynomial& x) {
    x.poly.Clear();
    int n = 0;
    if (!(is >> n)) {
        return is;
    }
    for (int i = 0; i < n; ++i) {
        int c = 0, e = 0;
        if (!(is >> c >> e)) {
            break;
        }
        if (c != 0) {
            x.poly.InsertTermSorted(c, e);
        }
    }
    return is;
}
ostream& operator<<(ostream& os, const Polynomial& x) {
    bool hasTerm = false;
    bool first = true;
    for (Polynomial::iterator it = x.Begin(); it != x.End(); ++it) {
        if (it->coef != 0) {
            if (!first) {
                os << " + ";
            }
            os << it->coef << "x^" << it->exp;
            first = false;
            hasTerm = true;
        }
    }
    if (!hasTerm) {
        os << "0";
    }
    return os;
}
int main() {
    Polynomial p1, p2;
    cout << "輸入第一個多項式數量n後依序輸入cx^e: ";
    cin >> p1;
    cout << "p1: " << p1 << endl;

    cout << "輸入第二個多項式數量n後依序輸入cx^e:";
    cin >> p2;
    cout << "p2: " << p2 << endl;

    cout << "相加p1+p2: " << (p1 + p2) << endl;
    cout << "相減p1-p2: " << (p1 - p2) << endl;
    cout << "相乘p1*p2: " << (p1 * p2) << endl;
    float val;
    cout << "輸入X值: ";
    cin >> val;
    cout << "p1=" << p1.Evaluate(val) << endl;
    cout << "p2=" << p2.Evaluate(val) << endl;
    AvailableList<Term>::ClearPool();
    return 0;
}
