#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ---------- โครงสร้างสินค้า ----------
typedef struct Node {
    int productID;
    char name[50];
    int quantity;
    int price;
    int height;
    struct Node* left;
    struct Node* right;
} Node;

// ---------- Utility ----------
int max(int a, int b) { return (a > b) ? a : b; }
int height(Node* n) { return n ? n->height : 0; }

// ---------- สร้าง Node ใหม่ ----------
Node* newNode(int productID, const char* name, int quantity, int price) {
    Node* n = (Node*)malloc(sizeof(Node));
    n->productID = productID;
    strcpy(n->name, name);
    n->quantity = quantity;
    n->price = price;
    n->height = 1;
    n->left = n->right = NULL;
    return n;
}

// ---------- AVL Rotations ----------
Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;
    return x;
}

Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;
    return y;
}

int getBalance(Node* n) { return n ? height(n->left) - height(n->right) : 0; }

// ---------- Insert (เรียงตาม productID) ----------
Node* insert(Node* node, int productID, const char* name, int quantity, int price) {
    // 1. การเพิ่ม BST แบบปกติ
    if (!node) return newNode(productID, name, quantity, price);

    if (productID < node->productID)
        node->left = insert(node->left, productID, name, quantity, price);
    else if (productID > node->productID)
        node->right = insert(node->right, productID, name, quantity, price);
    else {
        node->quantity += quantity; // อัปเดตจำนวนถ้ารหัสซ้ำ
        return node;
    }

    // 2. อัปเดต Height
    node->height = 1 + max(height(node->left), height(node->right));

    // 3. ตรวจสอบ Balance Factor
    int balance = getBalance(node);

    // 4. ปรับสมดุล (4 กรณี)
    // Left Left Case
    if (balance > 1 && productID < node->left->productID) 
        return rightRotate(node);

    // Right Right Case
    if (balance < -1 && productID > node->right->productID) 
        return leftRotate(node);

    // Left Right Case
    if (balance > 1 && productID > node->left->productID) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Right Left Case
    if (balance < -1 && productID < node->right->productID) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

// ---------- Search ----------
Node* search(Node* root, int id) {
    if (!root) return NULL;
    if (id == root->productID) return root;
    if (id < root->productID) return search(root->left, id);
    return search(root->right, id);
}

// ---------- Minimum (หาตัวแทน) ----------
Node* minValueNode(Node* node) {
    Node* current = node;
    while (current->left != NULL) current = current->left;
    return current;
}

// ---------- Delete ----------
Node* deleteNode(Node* root, int id) {
    // 1. การลบ BST แบบปกติ
    if (!root) return root;

    if (id < root->productID)
        root->left = deleteNode(root->left, id);
    else if (id > root->productID)
        root->right = deleteNode(root->right, id);
    else {
        // [แก้ไข 3] ปรับโลจิกการลบ (กรณี 0 หรือ 1 ลูก) ให้ชัดเจนขึ้น
        // กรณี 0 หรือ 1 ลูก (แบบที่ 1: ไม่มีลูกซ้าย)
        if (!root->left) {
            Node* temp = root->right;
            free(root);
            return temp; // คืนลูกขวา (อาจจะเป็น NULL) ให้ parent
        } 
        // กรณี 0 หรือ 1 ลูก (แบบที่ 2: ไม่มีลูกขวา)
        else if (!root->right) {
            Node* temp = root->left;
            free(root);
            return temp; // คืนลูกซ้าย ให้ parent
        }

        // กรณี 2 ลูก
        Node* temp = minValueNode(root->right);
        root->productID = temp->productID;
        strcpy(root->name, temp->name);
        root->quantity = temp->quantity;
        root->price = temp->price;
        root->right = deleteNode(root->right, temp->productID);
    }

    // --- ส่วนนี้คือโค้ดจากในรูปที่แก้ Typo แล้ว ---
    // (ถ้า Tree เหลือโหนดเดียวแล้วถูกลบ root จะเป็น NULL)
    if (!root) return root; 

    // 2. อัปเดต Height (แก้ Typo จาก node-> เป็น root->)
    root->height = 1 + max(height(root->left), height(root->right));

    // 3. ตรวจสอบ Balance Factor
    int balance = getBalance(root);

    // 4. ปรับสมดุล (4 กรณี)
    // Left Left Case
    if (balance > 1 && getBalance(root->left) >= 0) 
        return rightRotate(root);

    // Left Right Case
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // Right Right Case
    if (balance < -1 && getBalance(root->right) <= 0) 
        return leftRotate(root);

    // Right Left Case
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// ---------- In-Order Traversal ----------
void inOrder(Node* node) {
    if (node) {
        inOrder(node->left);
        printf("รหัส:%-5d | %-12s | จำนวน:%-4d | ราคา:%d\n",
               node->productID, node->name, node->quantity, node->price);
        inOrder(node->right);
    }
}

// [แก้ไข 2 (ส่วนที่ 1)] เพิ่มฟังก์ชันนับจำนวนโหนดทั้งหมด
int countNodes(Node* root) {
    if (!root) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}


// ---------- Save / Load ----------
void saveToFile(Node* root, FILE* fp) {
    if (!root) return;
    saveToFile(root->left, fp);
    // ใช้ %s ในการบันทึกชื่อ (ไม่ควรมีเว้นวรรค)
    fprintf(fp, "%d,%s,%d,%d\n", root->productID, root->name, root->quantity, root->price);
    saveToFile(root->right, fp);
}

void saveAll(Node* root) {
    FILE* fp = fopen("inventory.csv", "w");
    if (!fp) {
        perror("Cannot open file for writing");
        return;
    }
    saveToFile(root, fp);
    fclose(fp);
    printf("บันทึกข้อมูลลงไฟล์เรียบร้อยแล้ว\n");
}

Node* loadFromFile(Node* root) {
    FILE* fp = fopen("inventory.csv", "r");
    if (!fp) {
        printf("ไม่พบไฟล์ inventory.csv (เริ่มใหม่)\n");
        return NULL;
    }
    int id, qty, price;
    char name[50];
    // ใช้ %49[^,] เพื่อความปลอดภัยในการอ่านชื่อ (ป้องกัน Buffer Overflow)
    while (fscanf(fp, "%d,%49[^,],%d,%d\n", &id, name, &qty, &price) == 4) {
        root = insert(root, id, name, qty, price);
    }
    fclose(fp);
    printf("โหลดข้อมูลจากไฟล์เรียบร้อยแล้ว\n");
    return root;
}

// ---------- แสดงสินค้า (เรียงตามจำนวน) ----------
typedef struct {
    int productID;
    char name[50];
    int quantity;
    int price;
} Item;

// ฟังก์ชันเก็บข้อมูลจาก Tree ลง Array
void collectItems(Node* root, Item* arr, int* idx) {
    if (!root) return;
    collectItems(root->left, arr, idx);
    arr[*idx].productID = root->productID;
    strcpy(arr[*idx].name, root->name);
    arr[*idx].quantity = root->quantity;
    arr[*idx].price = root->price;
    (*idx)++;
    collectItems(root->right, arr, idx);
}

// ฟังก์ชันเปรียบเทียบสำหรับ qsort
int cmpQuantityAsc(const void* a, const void* b) {
    Item* ia = (Item*)a;
    Item* ib = (Item*)b;
    return ia->quantity - ib->quantity; // น้อย→มาก
}

// ฟังก์ชันแสดงผลหลัก
void showAll(Node* root, int sortByQuantity) {
    if (!root) {
        printf("ไม่มีข้อมูลสินค้าในระบบ\n");
        return;
    }

    // แบบที่ 1: เรียงตาม ID (ใช้ In-Order)
    if (!sortByQuantity) {
        printf("\nรายการสินค้าทั้งหมด (เรียงตามรหัสสินค้า น้อย→มาก)\n");
        printf("------------------------------------------------\n");
        inOrder(root);
        printf("------------------------------------------------\n");
    } 
    // แบบที่ 2: เรียงตามจำนวน
    else {
        // [แก้ไข 2 (ส่วนที่ 2)] เปลี่ยนจาก Fixed Array [1000] เป็น Dynamic
        int count = countNodes(root);
        if (count == 0) {
             printf("ไม่มีข้อมูลสินค้าในระบบ\n");
             return;
        }

        Item* arr = (Item*)malloc(count * sizeof(Item));
        if (!arr) {
            perror("Memory allocation failed");
            return;
        }

        int idx = 0;
        collectItems(root, arr, &idx);
        qsort(arr, idx, sizeof(Item), cmpQuantityAsc);

        printf("\nรายการสินค้าทั้งหมด (เรียงตามจำนวน น้อย→มาก)\n");
        printf("------------------------------------------------\n");
        for (int i = 0; i < idx; i++) {
            printf("รหัส:%-5d | %-12s | จำนวน:%-4d | ราคา:%d\n",
                   arr[i].productID, arr[i].name, arr[i].quantity, arr[i].price);
        }
        printf("------------------------------------------------\n");
        
        // [แก้ไข 2 (ส่วนที่ 3)] คืนหน่วยความจำ
        free(arr);
    }
}

// ---------- Main ----------
int main() {
    Node* root = NULL;
    int choice, id, qty, price;
    char name[50];

    root = loadFromFile(root); // โหลดข้อมูลเก่า (ถ้ามี)

    do {
        printf("\n========== ระบบจัดการคลังสินค้า ==========\n");
        printf("1. เพิ่มสินค้าใหม่\n");
        printf("2. ลบสินค้า\n");
        printf("3. ค้นหาสินค้า\n");
        printf("4. ดูข้อมูลสินค้าทั้งหมด\n");
        printf("5. บันทึกลงไฟล์\n");
        printf("0. ออกจากโปรแกรม\n");
        printf("==========================================\n");
        printf("เลือกเมนู: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("\n--- เพิ่มสินค้าใหม่ ---\n");
                printf("รหัสสินค้า : "); scanf("%d", &id);
                
                // [แก้ไข 1] ป้องกัน Buffer Overflow
                printf("ชื่อสินค้า : "); 
                scanf("%49s", name); // รับสูงสุด 49 ตัวอักษร
                
                printf("จำนวน : "); scanf("%d", &qty);
                printf("ราคา : "); scanf("%d", &price);
                root = insert(root, id, name, qty, price);
                printf("เพิ่มสินค้าเรียบร้อย!\n");
                break;

            case 2:
                printf("\n--- ลบสินค้า ---\n");
                printf("รหัสสินค้าที่ต้องการลบ : "); scanf("%d", &id);
                root = deleteNode(root, id);
                printf("ลบสินค้าเรียบร้อย\n");
                break;

            case 3: {
                printf("\n--- ค้นหาสินค้า ---\n");
                printf("รหัสสินค้าที่ต้องการค้นหา : "); scanf("%d", &id);
                Node* found = search(root, id);
                if (found)
                    printf("พบ: %s | จำนวน: %d | ราคา: %d\n",
                           found->name, found->quantity, found->price);
                else
                    printf("ไม่พบสินค้าในระบบ\n");
                break;
            }

            case 4: {
                printf("\n--- ดูข้อมูลสินค้าทั้งหมด ---\n");
                printf("1. เรียงตามจำนวน (น้อย→มาก)\n");
                printf("2. เรียงตามรหัสสินค้า (น้อย→มาก)\n");
                printf("เลือกวิธีเรียง: ");
                int sortOption;
                scanf("%d", &sortOption);

                if (sortOption == 1)
                    showAll(root, 1); // เรียงตามจำนวน
                else
                    showAll(root, 0); // เรียงตาม productID
                break;
            }

            case 5:
                saveAll(root);
                break;

            case 0:
                printf("\nกำลังบันทึกและออก...\n");
                saveAll(root); // บันทึกก่อนออก
                break;

            default:
                printf("เมนูไม่ถูกต้อง กรุณาเลือกใหม่\n");
        }
    } while (choice != 0);

    return 0;
}