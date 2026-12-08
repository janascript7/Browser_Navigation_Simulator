
#include <iostream>
#include <string>
using namespace std;

const int n = 100;

struct node {
    int id;
    string title;
    string currentPage;
    string backStack[n];
    string forwardStack[n];
    int backTop;
    int forwardTop;
    struct node* next;
};

struct node* head = NULL;
struct node* current = NULL;

int nextID = 1;

struct bookmark {
    int id;
    string title;
    string url;
    struct bookmark* left, * right;
};

struct bookmark* root = NULL;

struct download {
    int id;
    string fileName;
    string sourceURL;
    int tabID;
};

struct download queueArr[n];

int front = -1, rear = -1;
int nextDownloadID = 1;


bool isEmpty(int top) {
    return top == -1;
}


bool isFull(int top) {
    return top == n - 1;
}


int size(int top) {
    return top + 1;
}


void push(string stack[], int& top, string url) {
    if (isFull(top)) {
        cout << "Stack Overflow! Cannot push element.\n";
    }
    else {
        top++;
        stack[top] = url;
    }
}


string pop(string stack[], int& top) {
    if (isEmpty(top)) {
        cout << "Stack Underflow! Cannot pop element.\n";
        return "";
    }
    else {
        string url = stack[top];
        top--;
        return url;
    }
}


void Top(string stack[], int top) {
    if (isEmpty(top)) {
        cout << "Stack is empty.\n";
    }
    else {
        cout << "Top website: " << stack[top] << "\n";
    }
}


void display(string stack[], int top) {
    if (isEmpty(top)) {
        cout << "Stack is empty.\n";
    }
    else {
        cout << "Stack elements (top to bottom):\n";

        for (int i = top; i >= 0; i--) {
            cout << stack[i] << "\n";
        }
    }
}

void printList() {
    struct node* p = head;

    if (head == NULL) {
        cout << "No open tabs.\n";
    }
    else {
        while (p != NULL) {
            cout << "Tab ID: " << p->id;
            cout << " - Title: " << p->title;
            cout << " - Website: " << p->currentPage;

            if (p == current) {
                cout << " Active";
            }

            cout << "\n";
            p = p->next;
        }
    }
}


void insertatend(string title) {
    struct node* lk = new node;

    lk->id = nextID;
    lk->title = title;
    lk->currentPage = "about:blank";
    lk->backTop = -1;
    lk->forwardTop = -1;
    lk->next = NULL;

    nextID++;

    if (head == NULL) {
        head = lk;
    }
    else {
        struct node* linkedlist = head;

        while (linkedlist->next != NULL) {
            linkedlist = linkedlist->next;
        }

        linkedlist->next = lk;
    }

    current = lk;

    cout << "Tab opened successfully.\n";
    cout << "Tab ID: " << lk->id << "\n";
}


void deletenode(int key) {
    struct node* temp = head;
    struct node* prev = NULL;

    while (temp != NULL && temp->id != key) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        cout << "Tab not found.\n";
        return;
    }

    if (temp == head) {
        head = temp->next;
    }
    else {
        prev->next = temp->next;
    }

    if (current == temp) {
        current = head;
    }

    delete temp;

    cout << "Tab closed successfully.\n";
}


int searchlist(int key) {
    struct node* temp = head;

    while (temp != NULL) {
        if (temp->id == key) {
            return 1;
        }

        temp = temp->next;
    }

    return 0;
}


void traverseList() {
    struct node* temp = head;

    if (head == NULL) {
        cout << "No open tabs.\n";
    }
    else {
        cout << "HEAD -> ";

        while (temp != NULL) {
            cout << temp->title << " -> ";
            temp = temp->next;
        }

        cout << "NULL\n";
    }
}


void switchTab(int key) {
    struct node* temp = head;

    while (temp != NULL) {
        if (temp->id == key) {
            current = temp;

            cout << "Active tab: "
                << current->title << "\n";

            cout << "Current website: "
                << current->currentPage << "\n";

            return;
        }

        temp = temp->next;
    }

    cout << "Tab not found.\n";
}


void renameTab(int key, string title) {
    struct node* temp = head;

    while (temp != NULL) {
        if (temp->id == key) {
            temp->title = title;

            cout << "Tab renamed successfully.\n";
            return;
        }

        temp = temp->next;
    }

    cout << "Tab not found.\n";
}


void showCurrentTab() {
    if (current == NULL) {
        cout << "No active tab.\n";
    }
    else {
        cout << "Current tab: "
            << current->title << "\n";
    }
}

void visitWebsite(string url) {
    if (current == NULL) {
        cout << "No active tab. Open a tab first.\n";
    }
    else if (isFull(current->backTop)) {
        cout << "Back Stack is full.\n";
    }
    else {
        push(current->backStack,
            current->backTop,
            current->currentPage);

        current->currentPage = url;
        current->forwardTop = -1;

        cout << "Current website: "
            << current->currentPage << "\n";
    }
}


void goBack() {
    if (current == NULL) {
        cout << "No active tab.\n";
    }
    else if (isEmpty(current->backTop)) {
        cout << "No previous website.\n";
    }
    else if (isFull(current->forwardTop)) {
        cout << "Forward Stack is full.\n";
    }
    else {
        push(current->forwardStack,
            current->forwardTop,
            current->currentPage);

        current->currentPage =
            pop(current->backStack,
                current->backTop);

        cout << "Current website: "
            << current->currentPage << "\n";
    }
}


void goForward() {
    if (current == NULL) {
        cout << "No active tab.\n";
    }
    else if (isEmpty(current->forwardTop)) {
        cout << "No forward website.\n";
    }
    else if (isFull(current->backTop)) {
        cout << "Back Stack is full.\n";
    }
    else {
        push(current->backStack,
            current->backTop,
            current->currentPage);

        current->currentPage =
            pop(current->forwardStack,
                current->forwardTop);

        cout << "Current website: "
            << current->currentPage << "\n";
    }
}


void showCurrentPage() {
    if (current == NULL) {
        cout << "No active tab.\n";
    }
    else {
        cout << "Current website: "
            << current->currentPage << "\n";
    }
}


void displayHistory() {
    if (current == NULL) {
        cout << "No active tab.\n";
    }
    else {
        cout << "\nTab: " << current->title << "\n";

        cout << "\nBack Stack:\n";

        display(current->backStack,
            current->backTop);

        cout << "\nCurrent Page: "
            << current->currentPage << "\n";

        cout << "\nForward Stack:\n";

        display(current->forwardStack,
            current->forwardTop);
    }
}


void showStackSize() {
    if (current == NULL) {
        cout << "No active tab.\n";
    }
    else {
        cout << "Back Stack size: "
            << size(current->backTop) << "\n";

        cout << "Forward Stack size: "
            << size(current->forwardTop) << "\n";
    }
}


void showTopWebsites() {
    if (current == NULL) {
        cout << "No active tab.\n";
    }
    else {
        cout << "\nBack Stack:\n";

        Top(current->backStack,
            current->backTop);

        cout << "\nForward Stack:\n";

        Top(current->forwardStack,
            current->forwardTop);
    }
}

bookmark* getNode(int id, string title, string url) {
    bookmark* newNode = new bookmark;

    newNode->id = id;
    newNode->title = title;
    newNode->url = url;
    newNode->left = newNode->right = NULL;

    return newNode;
}


bookmark* insert(bookmark* root, int id,
    string title, string url) {

    if (root == NULL) {
        cout << "Bookmark added successfully.\n";
        return getNode(id, title, url);
    }

    if (id < root->id)
        root->left = insert(root->left, id, title, url);

    else if (id > root->id)
        root->right = insert(root->right, id, title, url);

    else
        cout << "Bookmark ID already exists.\n";

    return root;
}


bookmark* search(bookmark* root, int key) {
    if (root == NULL)
        return NULL;

    if (root->id == key)
        return root;

    if (key > root->id)
        return search(root->right, key);

    else
        return search(root->left, key);
}


void inorderTraversal(bookmark* root) {
    if (root == NULL)
        return;

    inorderTraversal(root->left);

    cout << "ID: " << root->id;
    cout << " - Title: " << root->title;
    cout << " - URL: " << root->url << "\n";

    inorderTraversal(root->right);
}


void preorderTraversal(bookmark* root) {
    if (root == NULL)
        return;

    cout << "ID: " << root->id;
    cout << " - Title: " << root->title;
    cout << " - URL: " << root->url << "\n";

    preorderTraversal(root->left);
    preorderTraversal(root->right);
}


void postorderTraversal(bookmark* root) {
    if (root == NULL)
        return;

    postorderTraversal(root->left);
    postorderTraversal(root->right);

    cout << "ID: " << root->id;
    cout << " - Title: " << root->title;
    cout << " - URL: " << root->url << "\n";
}


bookmark* getSuccessor(bookmark* curr) {
    curr = curr->right;

    while (curr != NULL && curr->left != NULL) {
        curr = curr->left;
    }

    return curr;
}


bookmark* delNode(bookmark* root, int key) {
    if (root == NULL)
        return root;

    if (root->id > key) {
        root->left = delNode(root->left, key);
    }

    else if (root->id < key) {
        root->right = delNode(root->right, key);
    }

    else {
        if (root->left == NULL) {
            bookmark* temp = root->right;
            delete root;
            return temp;
        }

        if (root->right == NULL) {
            bookmark* temp = root->left;
            delete root;
            return temp;
        }

        bookmark* succ = getSuccessor(root);

        root->id = succ->id;
        root->title = succ->title;
        root->url = succ->url;

        root->right = delNode(root->right, succ->id);
    }

    return root;
}


void updateBookmark(int key, string title, string url) {
    bookmark* temp = search(root, key);

    if (temp == NULL) {
        cout << "Bookmark not found.\n";
    }
    else {
        temp->title = title;
        temp->url = url;

        cout << "Bookmark updated successfully.\n";
    }
}


int countBookmarks(bookmark* root) {
    if (root == NULL)
        return 0;

    return 1 + countBookmarks(root->left)
        + countBookmarks(root->right);
}


void clearBookmarks(bookmark* root) {
    if (root == NULL)
        return;

    clearBookmarks(root->left);
    clearBookmarks(root->right);

    delete root;
}


void bookmarkCurrentWebsite(int key, string title) {
    if (current == NULL) {
        cout << "No active tab.\n";
    }
    else if (current->currentPage == "about:blank") {
        cout << "No website to bookmark.\n";
    }
    else if (key <= 0) {
        cout << "Invalid bookmark ID.\n";
    }
    else {
        root = insert(root, key, title,
            current->currentPage);
    }
}


void openBookmark(int key) {
    if (current == NULL) {
        cout << "No active tab. Open a tab first.\n";
        return;
    }

    bookmark* temp = search(root, key);

    if (temp == NULL) {
        cout << "Bookmark not found.\n";
    }
    else {
        visitWebsite(temp->url);
    }
}

bool isQueueEmpty() {
    return front == -1;
}


bool isQueueFull() {
    return (rear + 1) % n == front;
}


int queueSize() {
    if (isQueueEmpty())
        return 0;

    if (rear >= front)
        return rear - front + 1;
    else
        return n - front + rear + 1;
}


void enqueue(string fileName) {
    if (current == NULL) {
        cout << "No active tab. Open a tab first.\n";
        return;
    }

    if (current->currentPage == "about:blank") {
        cout << "Visit a website first.\n";
        return;
    }

    if (isQueueFull()) {
        cout << "Queue is Full (Overflow)\n";
        return;
    }

    if (front == -1) {
        front = rear = 0;
    }
    else {
        rear = (rear + 1) % n;
    }

    queueArr[rear].id = nextDownloadID;
    queueArr[rear].fileName = fileName;
    queueArr[rear].sourceURL = current->currentPage;
    queueArr[rear].tabID = current->id;

    nextDownloadID++;

    cout << "Download added successfully.\n";
    cout << "Download ID: " << queueArr[rear].id << "\n";
}


void dequeue() {
    if (isQueueEmpty()) {
        cout << "Queue is Empty (Underflow)\n";
        return;
    }

    cout << "Download completed: "
        << queueArr[front].fileName << "\n";

    cout << "Source website: "
        << queueArr[front].sourceURL << "\n";

    if (front == rear) {
        front = rear = -1;
    }
    else {
        front = (front + 1) % n;
    }
}


void frontDownload() {
    if (isQueueEmpty()) {
        cout << "Queue is Empty.\n";
        return;
    }

    cout << "Next download: "
        << queueArr[front].fileName << "\n";

    cout << "Source website: "
        << queueArr[front].sourceURL << "\n";
}


void getRear() {
    if (isQueueEmpty()) {
        cout << "Queue is Empty.\n";
        return;
    }

    cout << "Last added download: "
        << queueArr[rear].fileName << "\n";

    cout << "Source website: "
        << queueArr[rear].sourceURL << "\n";
}


void displayQueue() {
    if (isQueueEmpty()) {
        cout << "Queue is Empty.\n";
        return;
    }

    cout << "Pending Downloads:\n";

    int i = front;

    while (true) {
        cout << "Download ID: " << queueArr[i].id;
        cout << " - File: " << queueArr[i].fileName;
        cout << " - Website: " << queueArr[i].sourceURL;
        cout << " - Tab ID: " << queueArr[i].tabID << "\n";

        if (i == rear)
            break;

        i = (i + 1) % n;
    }
}


void bubbleSort() {
    if (head == NULL) {
        cout << "No open tabs.\n";
        return;
    }

    int count = 0;

    struct node* temp = head;

    while (temp != NULL) {
        count++;
        temp = temp->next;
    }

    struct node** arr = new node * [count];

    temp = head;

    for (int i = 0; i < count; i++) {
        arr[i] = temp;
        temp = temp->next;
    }

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (arr[j]->title > arr[j + 1]->title) {
                struct node* p = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = p;
            }
        }
    }

    cout << "\nSorted Tabs:\n";

    for (int i = 0; i < count; i++) {
        cout << "Tab ID: " << arr[i]->id;
        cout << " - Title: " << arr[i]->title;
        cout << " - Website: " << arr[i]->currentPage;

        if (arr[i] == current) {
            cout << " Active";
        }

        cout << "\n";
    }

    delete[] arr;
}

int readNumber() {
    string input;
    int number = 0;

    if (!(cin >> input))
        return 0;

    if (input.length() > 9)
        return -1;

    int length = input.length();

    for (int i = 0; i < length; i++) {
        if (input[i] < '0' || input[i] > '9') {
            return -1;
        }

        number = number * 10 + (input[i] - '0');
    }

    return number;
}


void tabMenu() {
    int choice = 0;
    int key;
    string title;

    do {
        cout << "\n Tab Menu \n";
        cout << "1. Open new tab\n";
        cout << "2. Close tab\n";
        cout << "3. Display all tabs\n";
        cout << "4. Traverse tabs\n";
        cout << "5. Search tab\n";
        cout << "6. Switch tab\n";
        cout << "7. Rename tab\n";
        cout << "8. Show current tab\n";
        cout << "0. Return to Main Menu\n";
        cout << "Enter your choice: ";
        choice = readNumber();

        switch (choice) {
        case 1:
            cout << "Enter tab title: ";

            if (!(cin >> title))
                return;

            insertatend(title);
            break;

        case 2:
            cout << "Enter tab ID: ";
            key = readNumber();

            if (key <= 0) {
                cout << "Invalid tab ID.\n";
                break;
            }

            deletenode(key);
            break;

        case 3:
            printList();
            break;

        case 4:
            traverseList();
            break;

        case 5:
            cout << "Enter tab ID: ";
            key = readNumber();

            if (key <= 0) {
                cout << "Invalid tab ID.\n";
                break;
            }

            if (searchlist(key) == 1)
                cout << "Tab found.\n";
            else
                cout << "Tab not found.\n";

            break;

        case 6:
            cout << "Enter tab ID: ";
            key = readNumber();

            if (key <= 0) {
                cout << "Invalid tab ID.\n";
                break;
            }

            switchTab(key);
            break;

        case 7:
            cout << "Enter tab ID: ";
            key = readNumber();

            if (key <= 0) {
                cout << "Invalid tab ID.\n";
                break;
            }

            cout << "Enter new title: ";

            if (!(cin >> title))
                return;

            renameTab(key, title);
            break;

        case 8:
            showCurrentTab();
            break;

        case 0:
            break;

        default:
            cout << "Invalid Choice! Please try again.\n";
        }

    } while (choice != 0);
}


void navigationMenu() {
    int choice = 0;
    string url;

    do {
        cout << "\n Navigation Menu \n";
        cout << "1. Visit website\n";
        cout << "2. Go Back\n";
        cout << "3. Go Forward\n";
        cout << "4. Show current website\n";
        cout << "5. Display navigation history\n";
        cout << "6. Show stack sizes\n";
        cout << "7. Show top websites\n";
        cout << "0. Return to Main Menu\n";
        cout << "Enter your choice: ";
        choice = readNumber();

        switch (choice) {
        case 1:
            cout << "Enter website URL: ";

            if (!(cin >> url))
                return;

            visitWebsite(url);
            break;

        case 2:
            goBack();
            break;

        case 3:
            goForward();
            break;

        case 4:
            showCurrentPage();
            break;

        case 5:
            displayHistory();
            break;

        case 6:
            showStackSize();
            break;

        case 7:
            showTopWebsites();
            break;

        case 0:
            break;

        default:
            cout << "Invalid Choice! Please try again.\n";
        }

    } while (choice != 0);
}

void bookmarkMenu() {
    int choice = 0;
    int key;
    string title;
    string url;

    bookmark* temp;

    do {
        cout << "\n Bookmark Menu \n";
        cout << "1. Add bookmark\n";
        cout << "2. Delete bookmark\n";
        cout << "3. Search bookmark\n";
        cout << "4. Inorder traversal\n";
        cout << "5. Preorder traversal\n";
        cout << "6. Postorder traversal\n";
        cout << "7. Update bookmark\n";
        cout << "8. Show number of bookmarks\n";
        cout << "9. Bookmark current website\n";
        cout << "10. Open saved bookmark\n";
        cout << "0. Return to Main Menu\n";
        cout << "Enter your choice: ";
        choice = readNumber();

        switch (choice) {
        case 1:
            cout << "Enter bookmark ID: ";
            key = readNumber();

            if (key <= 0) {
                cout << "Invalid bookmark ID.\n";
                break;
            }

            cout << "Enter bookmark title: ";

            if (!(cin >> title))
                return;

            cout << "Enter website URL: ";

            if (!(cin >> url))
                return;

            root = insert(root, key, title, url);
            break;

        case 2:
            cout << "Enter bookmark ID: ";
            key = readNumber();

            if (key <= 0) {
                cout << "Invalid bookmark ID.\n";
                break;
            }

            if (search(root, key) == NULL) {
                cout << "Bookmark not found.\n";
            }
            else {
                root = delNode(root, key);
                cout << "Bookmark deleted successfully.\n";
            }

            break;

        case 3:
            cout << "Enter bookmark ID: ";
            key = readNumber();

            if (key <= 0) {
                cout << "Invalid bookmark ID.\n";
                break;
            }

            temp = search(root, key);

            if (temp == NULL) {
                cout << "Bookmark not found.\n";
            }
            else {
                cout << "Bookmark found.\n";
                cout << "ID: " << temp->id << "\n";
                cout << "Title: " << temp->title << "\n";
                cout << "URL: " << temp->url << "\n";
            }

            break;

        case 4:
            if (root == NULL)
                cout << "No bookmarks.\n";
            else
                inorderTraversal(root);

            break;

        case 5:
            if (root == NULL)
                cout << "No bookmarks.\n";
            else
                preorderTraversal(root);

            break;

        case 6:
            if (root == NULL)
                cout << "No bookmarks.\n";
            else
                postorderTraversal(root);

            break;

        case 7:
            cout << "Enter bookmark ID: ";
            key = readNumber();

            if (key <= 0) {
                cout << "Invalid bookmark ID.\n";
                break;
            }

            cout << "Enter new title: ";

            if (!(cin >> title))
                return;

            cout << "Enter new URL: ";

            if (!(cin >> url))
                return;

            updateBookmark(key, title, url);
            break;

        case 8:
            cout << "Number of bookmarks: "
                << countBookmarks(root) << "\n";
            break;

        case 9:
            cout << "Enter bookmark ID: ";
            key = readNumber();

            if (key <= 0) {
                cout << "Invalid bookmark ID.\n";
                break;
            }

            cout << "Enter bookmark title: ";

            if (!(cin >> title))
                return;

            bookmarkCurrentWebsite(key, title);
            break;

        case 10:
            cout << "Enter bookmark ID: ";
            key = readNumber();

            if (key <= 0) {
                cout << "Invalid bookmark ID.\n";
                break;
            }

            openBookmark(key);
            break;

        case 0:
            break;

        default:
            cout << "Invalid Choice! Please try again.\n";
        }

    } while (choice != 0);
}


void downloadMenu() {
    int choice = 0;
    string fileName;

    do {
        cout << "\n Download Menu \n";
        cout << "1. Add download\n";
        cout << "2. Process next download\n";
        cout << "3. Display download queue\n";
        cout << "4. Show next download\n";
        cout << "5. Show queue size\n";
        cout << "6. Check if queue is empty\n";
        cout << "7. Check if queue is full\n";
        cout << "8. Show last added download\n";
        cout << "0. Return to Main Menu\n";
        cout << "Enter your choice: ";
        choice = readNumber();

        switch (choice) {
        case 1:
            cout << "Enter file name: ";

            if (!(cin >> fileName))
                return;

            enqueue(fileName);
            break;

        case 2:
            dequeue();
            break;

        case 3:
            displayQueue();
            break;

        case 4:
            frontDownload();
            break;

        case 5:
            cout << "Queue size: "
                << queueSize() << "\n";
            break;

        case 6:
            if (isQueueEmpty())
                cout << "Queue is Empty.\n";
            else
                cout << "Queue is NOT Empty.\n";

            break;

        case 7:
            if (isQueueFull())
                cout << "Queue is Full.\n";
            else
                cout << "Queue is NOT Full.\n";

            break;

        case 8:
            getRear();
            break;

        case 0:
            break;

        default:
            cout << "Invalid Choice! Please try again.\n";
        }

    } while (choice != 0);
}


void sortingMenu() {
    int choice = 0;

    do {
        cout << "\n Sorting Menu \n";
        cout << "1. Sort tabs alphabetically\n";
        cout << "0. Return to Main Menu\n";
        cout << "Enter your choice: ";
        choice = readNumber();

        switch (choice) {
        case 1:
            bubbleSort();
            break;

        case 0:
            break;

        default:
            cout << "Invalid Choice! Please try again.\n";
        }

    } while (choice != 0);
}


int main() {
    int choice = 0;

    do {
        cout << "\nBROWSER NAVIGATION SIMULATOR\n";

        if (current != NULL) {
            cout << "Active Tab: "
                << current->title << "\n";

            cout << "Current Website: "
                << current->currentPage << "\n";
        }
        else {
            cout << "No active tab.\n";
        }

        cout << "\nMain Menu\n";
        cout << "1. Tab Management\n";
        cout << "2. Browser Navigation\n";
        cout << "3. Bookmark Management\n";
        cout << "4. Download Manager\n";
        cout << "5. Sorting Algorithms\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        choice = readNumber();

        switch (choice) {
        case 1:
            tabMenu();
            break;

        case 2:
            navigationMenu();
            break;

        case 3:
            bookmarkMenu();
            break;

        case 4:
            downloadMenu();
            break;

        case 5:
            sortingMenu();
            break;

        case 0:
            cout << "Exiting program.\n";
            break;

        default:
            cout << "Invalid Choice! Please try again.\n";
        }

    } while (choice != 0);

    while (head != NULL) {
        struct node* temp = head;
        head = head->next;
        delete temp;
    }

    current = NULL;

    clearBookmarks(root);
    root = NULL;

    return 0;
}
