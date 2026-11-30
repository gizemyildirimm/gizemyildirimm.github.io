#include <iostream>
#include <string>
#include <cassert>
#include <stdexcept>
using namespace std;

// PART 1 - ARRAY-BASED LINKED LIST

template <class Type>
struct cellType {
    Type info;
    int next;
};

template <class Type>
class arrayLinkedList {
public:
    arrayLinkedList(int capacity = 100);
    ~arrayLinkedList();

    arrayLinkedList(const arrayLinkedList&) = delete;
    arrayLinkedList& operator=(const arrayLinkedList&) = delete;

    bool isEmptyList() const;
    bool isFullList() const;
    int length() const;
    void print() const;
    void printCells() const;
    void reversePrint() const;

    int search(const Type& item) const;
    void insertFirst(const Type& newItem);
    void insertLast(const Type& newItem);
    void deleteNode(const Type& item);

protected:
    int getNode();
    void freeNode(int index);
    void reversePrintFrom(int index) const;

    cellType<Type>* cells;
    int capacity;
    int head;
    int freeHead;
    int count;
};

// CONSTRUCTOR
template <class Type>
arrayLinkedList<Type>::arrayLinkedList(int cap) {
    capacity = (cap > 0) ? cap : 100;
    cells = new cellType<Type>[capacity]();

    for (int i = 0; i < capacity - 1; i++) {
        cells[i].next = i + 1;
    }

    cells[capacity - 1].next = -1;
    freeHead = 0;
    head = -1;
    count = 0;
}

// DESTRUCTOR
template <class Type>
arrayLinkedList<Type>::~arrayLinkedList() {
    delete[] cells;
}

template <class Type>
bool arrayLinkedList<Type>::isEmptyList() const {
    return head == -1;
}

template <class Type>
bool arrayLinkedList<Type>::isFullList() const {
    return freeHead == -1;
}

template <class Type>
int arrayLinkedList<Type>::length() const {
    return count;
}

template <class Type>
void arrayLinkedList<Type>::print() const {
    for (int i = head; i != -1; i = cells[i].next) {
        cout << cells[i].info << " ";
    }
}

template <class Type>
void arrayLinkedList<Type>::printCells() const {
    cout << "   head = " << head
         << ", freeHead = " << freeHead
         << ", count = " << count << endl;

    for (int i = 0; i < capacity; i++) {
        cout << "   [" << i << "]  info = "
             << cells[i].info
             << "\tnext = " << cells[i].next << endl;
    }
}

template <class Type>
int arrayLinkedList<Type>::getNode() {
    if (freeHead == -1) {
        return -1;
    }

    int index = freeHead;
    freeHead = cells[index].next;
    cells[index].next = -1;

    return index;
}

template <class Type>
void arrayLinkedList<Type>::freeNode(int index) {
    cells[index].next = freeHead;
    freeHead = index;
}

template <class Type>
void arrayLinkedList<Type>::reversePrint() const {
    reversePrintFrom(head);
}

// Q1 - SEARCH (15 PTS)
template <class Type>
int arrayLinkedList<Type>::search(const Type& item) const {
    int i = head;

    while (i != -1) {
        if (cells[i].info == item) {
            return i;
        }

        i = cells[i].next;
    }

    return -1;
}

// Q2 - INSERT FIRST (15 PTS)
template <class Type>
void arrayLinkedList<Type>::insertFirst(const Type& newItem) {
    int i = getNode();

    if (i == -1) {
        cerr << "List is full!" << endl;
        return;
    }

    cells[i].info = newItem;
    cells[i].next = head;
    head = i;

    count++;
}

// Q3 - INSERT LAST (15 PTS)
template <class Type>
void arrayLinkedList<Type>::insertLast(const Type& newItem) {
    int i = getNode();

    if (i == -1) {
        cerr << "List is full!" << endl;
        return;
    }

    cells[i].info = newItem;
    cells[i].next = -1;

    if (head == -1) {
        head = i;
    }
    else {
        int current = head;

        while (cells[current].next != -1) {
            current = cells[current].next;
        }

        cells[current].next = i;
    }

    count++;
}

// Q4 - DELETE NODE (15 PTS)
template <class Type>
void arrayLinkedList<Type>::deleteNode(const Type& item) {
    if (head == -1) {
        cerr << "List is empty!" << endl;
        return;
    }

    int current = head;
    int prev = -1;

    while (current != -1 && cells[current].info != item) {
        prev = current;
        current = cells[current].next;
    }

    if (current == -1) {
        cerr << "Item not found!" << endl;
        return;
    }

    if (prev == -1) {
        head = cells[current].next;
    }
    else {
        cells[prev].next = cells[current].next;
    }

    freeNode(current);
    count--;
}

// PART 2 - RECURSION

// R1 - PALINDROME (20 PTS)
bool isPalindrome(const string& s, int left, int right) {
    if (left >= right) {
        return true;
    }

    if (s[left] != s[right]) {
        return false;
    }

    return isPalindrome(s, left + 1, right - 1);
}

bool isPalindrome(const string& s) {
    return isPalindrome(s, 0, (int)s.length() - 1);
}

// R2 - REVERSE PRINT (20 PTS)
template <class Type>
void arrayLinkedList<Type>::reversePrintFrom(int index) const {
    if (index == -1) {
        return;
    }

    reversePrintFrom(cells[index].next);

    cout << cells[index].info << " ";
}

// MAIN PROGRAM
#ifndef AUTOGRADING
int main() {
    cout << "=== Part 1: array-based linked list (capacity 5) ===" << endl;

    arrayLinkedList<int> list(5);

    cout << "empty list, every cell is free:" << endl;
    list.printCells();

    try {
        list.insertFirst(20);
        list.insertFirst(10);

        cout << "\nQ2 insertFirst 20, 10 : ";
        list.print();
        cout << endl;
    }
    catch (const exception& e) {
        cout << "\n" << e.what() << endl;
    }

    try {
        list.insertLast(30);
        list.insertLast(40);

        cout << "Q3 insertLast 30, 40  : ";
        list.print();
        cout << endl;
    }
    catch (const exception& e) {
        cout << e.what() << endl;
    }

    try {
        int found = list.search(30);
        int missing = list.search(99);

        cout << "Q1 search(30) = cell " << found
             << ",  search(99) = " << missing
             << "  (-1 = not found)" << endl;
    }
    catch (const exception& e) {
        cout << e.what() << endl;
    }

    try {
        list.deleteNode(20);

        cout << "Q4 deleteNode(20)     : ";
        list.print();
        cout << endl;

        list.insertFirst(5);

        cout << "insertFirst(5)        : ";
        list.print();

        cout << "  <- look: 5 is stored in the cell that 20 used"
             << endl;
    }
    catch (const exception& e) {
        cout << e.what() << endl;
    }

    cout << "the array now:" << endl;
    list.printCells();

    cout << "\n=== Part 2: recursion ===" << endl;

    try {
        for (string w : {"racecar", "abba", "a", "", "abca", "recursion"}) {
            bool result = isPalindrome(w);

            cout << "R1 isPalindrome(\"" << w << "\") = "
                 << (result ? "true" : "false") << endl;
        }
    }
    catch (const exception& e) {
        cout << e.what() << endl;
    }

    try {
        cout << "R2 print()        : ";
        list.print();

        cout << "\nR2 reversePrint() : ";
        list.reversePrint();
        cout << endl;
    }
    catch (const exception& e) {
        cout << e.what() << endl;
    }

    cout << "\n=== DONE ===  (push to GitHub to get your score)"
         << endl;

    return 0;
}
#endif
