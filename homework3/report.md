# 41443103
### 作業三
## 解題說明

本題要求使用者輸入兩多項式計算相加、相乘，排序後輸出，輸入X值計算多項式值，使用多載<<與>>。

要求使用者使用標頭節點（Header Node）的環狀鏈結串列（Circular Linked List），並實作可用空間串列（Available-Space List）回收與重複利用節點記憶體。

使用者可選擇輸入幾項後，先係數後指數( 2 3 -> $2x^3$ )，每單位依次輸入。

### 解題策略

1. ​使用物件導向將各功能分開實現
   Term和Polynomial類別
   加法 Add
   乘法 Mult
   求值 Eval(x)
2. ​陣列空間不足自動倍增
3. 多載輸入、出運算子，使多項式排序與合併

## 程式實作

以下為主要程式碼：

```cpp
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
    terator Begin() const {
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
//相加  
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
//相減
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
//相乘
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
```

## 效能分析

#### 空間複雜度：
- newTerm: $O(1)$ 當須擴充陣列時會配置一個新陣列，此時短暫同時存在新舊陣列
- Add: $O(n+m)$ 建立一個新多項式來儲存結果，其非零項最多為 $n+m$ 個
- Mult: $O(n*m^2)$ 相乘後最多會含有nm個不同項
- Eval: $O(n)$ 僅使用常數額外的變數儲存累加結果

#### 時間複雜度：
- newTerm: $O(1)$
- Add: $O(n+m)$ 
- Mult: $O(n*m^2)$
- Eval: $O(n)$

## 測試與驗證

### 測試案例

| 測試案例 | 輸入多項式一 | 輸入多項式二 |x值| 預期輸出 | 實際輸出|
|---------|-------------|-------------|--|----------|----------|
| 測試一   | $x^3+2x^2+3x$ | $3x^2-1x$ |1|相加: $1x^3+5x^2+2x^1$ ,相乘: $3x^5 + 5x^4 + 7x^3 + -3x^2$ ,p1=6,p2=2 |相加: $1x^3 + 5x^2 + 2x^1$ ,相乘: $3x^5 + 5x^4 + 7x^3 + -3x^2$ ,p1=6,p2=2|
| 測試二   | $x^2+4x^5-3x^3$  | $2x+5x^4$ |1| 相加: $4x^5 + 5x^4 + -3x^3 + 1x^2 + 2x^1$ , 相乘: $20x^9 + -15x^7 + 13x^6 + -6x^4 + 2x^3$ ,p1=2,p2=7       |相加: $4x^5 + 5x^4 + -3x^3 + 1x^2 + 2x^1$ , 相乘: $20x^9 + -15x^7 + 13x^6 + -6x^4 + 2x^3$ ,p1=2,p2=7|
| 測試三   | $x^4-2X+0$      | $3X^4-3X^3$|1|相加: $4x^4 + -3x^3 + -2x^1$ ,相乘: $3x^8 + -3x^7 + -6x^5 + 6x^4$ ,p1=-1,p2=0|相加: $4x^4 + -3x^3 + -2x^1$ ,相乘: $3x^8 + -3x^7 + -6x^5 + 6x^4$ ,p1=-1,p2=0|
| 測試四   | $3x^2+2x^3$ | $-3x^2-2x^3$ |1|相加: $0$ ,相乘: $-4x^6 + -12x^5 + -9x^4$ ,p1=5,p2=-5 |相加: $0$ ,相乘: $-4x^6 + -12x^5 + -9x^4$ ,p1=5,p2=-5|


### 編譯與執行指令

```shell
g++ main.cpp --std=c++17 -o main.exe

echo "=== 測試一 ==="
./main.exe << 'EOF'
3
1 3
2 2
3 1
2
3 2
-1 1
1
EOF

echo -e "\n=== 測試二 ==="
./main.exe << 'EOF'
3
1 2
4 5
-3 3
2
2 1
5 4
1
EOF

echo -e "\n=== 測試三 ==="
./main.exe << 'EOF'
2
1 4
-2 1
2
3 4
-3 3
1
EOF

echo -e "\n=== 測試四 ==="
./main.exe << 'EOF'
2
3 2
2 3
2
-3 2
-2 3
1
EOF
```

### 結論

1. 透過物件導向與動態記憶體配置，實作具備容量自動倍增機制的Polynomial類別，確保在運作時的穩定。
2. 實作相加 (Add) 與相乘 (Mult) ，並結合雙指標線性掃描與暫時物件累加，確保運算結果能自動完成排序與同類項合併。
3. 透過多載運算子 << 與 >>，直覺的格式化輸出，以及具備排序的互動式輸入機制。
 
## 申論及開發報告

### 動態陣列的選擇

1. 結構設計與記憶體彈性：
多項式的非零項數量在編譯期往往無法預測。採用動態配置，能夠在執行期依實際非零項動態增長，避免了固定大小陣列容易浪費空間或空間不足的缺點。

2. 自動擴容機制與均攤成本：
當非零項超過目前容量時，程式會自動觸發倍增擴容，配置新記憶體、複製並釋放舊記憶體，讓動態新增項目的均攤時間複雜度維持在常數級別。

3. 物件導向與記憶體安全：
手動管理動態記憶體時，若缺乏妥善的記憶體管理，容易造成記憶體洩漏。透過實作解構子、建構子與多載，確保物件能安全釋放資源。

