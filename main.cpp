#include <iostream>
#include <string>
using namespace std;


struct Student {
    string name;  
    string id;    
    int birthYear; 
    double gpa;    
};


struct Node {
    Student info;  
    Node* next;    
};

struct List {
    Node* head;  
};

void initList(List* lst) {
    lst->head = NULL;
}


Node* createNode(const Student& sv) {
    Node* node = new Node;
    node->info = sv;
    node->next = NULL;
    return node;
}

void addLast(List* lst, const Student& sv) {
    Node* node = createNode(sv);

    if (lst->head == NULL) {
        lst->head = node;
        return;
    }

    Node* temp = lst->head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = node;
}


void printList(const List& lst) {
    Node* cur = lst.head;
    while (cur != NULL) {
        cout << cur->info.name
             << " | MSSV: " << cur->info.id
             << " | Nam sinh: " << cur->info.birthYear
             << " | GPA: " << cur->info.gpa;
        cout << endl;
        cur = cur->next;
    }
}


int listLength(const List& lst) {
    int count = 0;
    Node* cur = lst.head;
    while (cur != NULL) {
        count++;
        cur = cur->next;
    }
    return count;
}


int countHighGPA(const List& lst) {
    int count = 0;
    Node* cur = lst.head;
    while (cur != NULL) {
        if (cur->info.gpa > 3.2)
            count++;
        cur = cur->next;
    }
    return count;
}


void sortByGPA(List* lst) {
    for (Node* i = lst->head; i != NULL; i = i->next) {
        for (Node* j = i->next; j != NULL; j = j->next) {
            if (i->info.gpa > j->info.gpa) {
                swap(i->info, j->info);
            }
        }
    }
}


void insertSorted(List* lst, const Student& sv) {
    Node* node = createNode(sv);


    if (lst->head == NULL || sv.gpa < lst->head->info.gpa) {
        node->next = lst->head;
        lst->head = node;
        return;
    }

    Node* cur = lst->head;
    while (cur->next != NULL && cur->next->info.gpa < sv.gpa) {
        cur = cur->next;
    }

    node->next = cur->next;
    cur->next = node;
}


int main() {
    List studentList;
    initList(&studentList);

    
    addLast(&studentList, {"Nguyen Van A", "SV001", 2003, 3.5});
    addLast(&studentList, {"Tran Thi B", "SV002", 2004, 2.8});
    addLast(&studentList, {"Le Van C", "SV003", 2003, 3.0});
    addLast(&studentList, {"Pham Thi D", "SV004", 2002, 3.9});

    cout << "=== Danh sach sinh vien ===\n";
    printList(studentList);

    cout << "\nSo luong sinh vien: " << listLength(studentList) << endl;

    cout << "So sinh vien co GPA > 3.2: " << countHighGPA(studentList) << endl;

    sortByGPA(&studentList);
    cout << "\n=== Sau khi sap xep GPA tang dan ===\n";
    printList(studentList);


    Student newStu = {"New Student", "SV999", 2005, 2.4};
    insertSorted(&studentList, newStu);

    cout << "\n=== Sau khi chen sinh vien GPA = 2.4 ===\n";
    printList(studentList);

    return 0;
}

