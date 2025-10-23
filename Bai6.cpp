#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// ===============================================
//          1. Ð?NH NGHIA C?U TRÚC
// ===============================================

typedef struct {
    char id[16];
    char name[64];
    float gpa;
} Student;

// C?u trúc Nút cho danh sách sinh viên
typedef struct SNode {
    Student data;
    struct SNode* prev;
    struct SNode* next;
} SNode;

// C?u trúc Danh sách Sinh viên
typedef struct SList {
    SNode* head;
    SNode* tail;
    int count;
    float total_gpa;
} SList;

// ===============================================
//          2. HÀM H? TR? CHUNG
// ===============================================

SNode* create_snode(const char* id, const char* name, float gpa) {
    SNode* newNode = (SNode*)malloc(sizeof(SNode));
    if (newNode == NULL) {
        perror("L?i c?p phát SNode");
        exit(EXIT_FAILURE);
    }
    strncpy(newNode->data.id, id, 15);
    newNode->data.id[15] = '\0';
    strncpy(newNode->data.name, name, 63);
    newNode->data.name[63] = '\0';
    newNode->data.gpa = gpa;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

// Kh?i t?o danh sách
SList* create_slist() {
    SList* L = (SList*)malloc(sizeof(SList));
    if (L == NULL) {
        perror("L?i c?p phát SList");
        exit(EXIT_FAILURE);
    }
    L->head = NULL;
    L->tail = NULL;
    L->count = 0;
    L->total_gpa = 0.0f;
    return L;
}

// In thông tin m?t sinh viên
void print_student(SNode* node) {
    if (node == NULL) {
        printf("  SV không tìm th?y.\n");
        return;
    }
    printf("  ID: %s | Tên: %-20s | GPA: %.2f\n", 
           node->data.id, node->data.name, node->data.gpa);
}

// Li?t kê toàn b? danh sách sinh viên
void list_all_students(SList* L) {
    SNode* current = L->head;
    printf("\n--- DANH SÁCH SINH VIÊN (%d SV) ---\n", L->count);
    if (current == NULL) {
        printf("Danh sách r?ng.\n");
        return;
    }
    while (current != NULL) {
        print_student(current);
        current = current->next;
    }
    printf("--------------------------------------\n");
}

// Tìm ki?m SV theo ID
SNode* find_student_by_id(SList* L, const char* id) {
    SNode* current = L->head;
    while (current != NULL) {
        if (strcmp(current->data.id, id) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

// Gi?i phóng b? nh?
void free_slist(SList* L) {
    SNode* current = L->head;
    SNode* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    free(L);
}

// ===============================================
//          3. CRUD (CREATE, UPDATE, DELETE)
// ===============================================

/**
 * Thêm SV vào cu?i DLL. ID không trùng.
 */
bool insert_student(SList* L, const char* id, const char* name, float gpa) {
    if (find_student_by_id(L, id) != NULL) {
        printf("L?I: ID '%s' dã t?n t?i. B? qua thêm.\n", id);
        return false;
    }

    SNode* newNode = create_snode(id, name, gpa);

    // Chèn vào cu?i
    if (L->head == NULL) { 
        L->head = newNode;
        L->tail = newNode;
    } else {
        L->tail->next = newNode;
        newNode->prev = L->tail;
        L->tail = newNode;
    }
    
    // C?p nh?t th?ng kê
    L->count++;
    L->total_gpa += gpa;
    return true;
}

/**
 * Xóa SV theo ID.
 */
bool delete_student_by_id(SList* L, const char* id) {
    SNode* node_to_delete = find_student_by_id(L, id);
    if (node_to_delete == NULL) {
        return false;
    }

    // C?p nh?t liên k?t
    if (node_to_delete->prev != NULL) {
        node_to_delete->prev->next = node_to_delete->next;
    } else {
        L->head = node_to_delete->next;
    }

    if (node_to_delete->next != NULL) {
        node_to_delete->next->prev = node_to_delete->prev;
    } else {
        L->tail = node_to_delete->prev;
    }

    // C?p nh?t th?ng kê
    L->count--;
    L->total_gpa -= node_to_delete->data.gpa;
    
    free(node_to_delete);
    return true;
}

/**
 * C?p nh?t tên và/ho?c GPA cho SV có ID tuong ?ng.
 */
bool update_student(SList* L, const char* id, const char* new_name, float new_gpa) {
    SNode* node = find_student_by_id(L, id);
    if (node == NULL) {
        return false; 
    }

    // C?p nh?t th?ng kê tru?c và sau khi thay d?i GPA
    L->total_gpa -= node->data.gpa;
    
    // C?p nh?t d? li?u
    strncpy(node->data.name, new_name, 63);
    node->data.name[63] = '\0';
    node->data.gpa = new_gpa;

    L->total_gpa += new_gpa;

    return true;
}

// ===============================================
//          4. TÌM KI?M
// ===============================================

/**
 * Tìm ki?m SV theo kho?ng GPA [min_gpa, max_gpa].
 * Li?t kê SV có gpa >= 3.2 là tru?ng h?p d?c bi?t (min_gpa=3.2, max_gpa=4.0)
 */
void find_students_by_gpa_range(SList* L, float min_gpa, float max_gpa) {
    SNode* current = L->head;
    int found_count = 0;
    while (current != NULL) {
        if (current->data.gpa >= min_gpa && current->data.gpa <= max_gpa) {
            print_student(current);
            found_count++;
        }
        current = current->next;
    }
    if (found_count == 0) {
        printf("  Không tìm th?y SV nào trong kho?ng GPA này.\n");
    }
}

// ===============================================
//          5. BÁO CÁO
// ===============================================

void report_students(SList* L) {
    printf("\n--- BÁO CÁO TH?NG KÊ ---\n");
    printf("T?ng s? sinh viên: %d\n", L->count);

    if (L->count == 0) {
        printf("GPA Trung bình: 0.00\n");
        return;
    }

    // GPA trung bình
    printf("GPA Trung bình: %.2f\n", L->total_gpa / L->count);

    // Tìm SV cao nh?t/th?p nh?t
    SNode *current = L->head;
    SNode *max_gpa_node = NULL;
    SNode *min_gpa_node = NULL;
    float max_gpa = -1.0f;
    float min_gpa = 5.0f;

    while (current != NULL) {
        if (current->data.gpa > max_gpa) {
            max_gpa = current->data.gpa;
            max_gpa_node = current;
        }
        if (current->data.gpa < min_gpa) {
            min_gpa = current->data.gpa;
            min_gpa_node = current;
        }
        current = current->next;
    }

    printf("\nSV có GPA cao nh?t (%.2f):\n", max_gpa);
    if (max_gpa_node) print_student(max_gpa_node);
    
    printf("SV có GPA th?p nh?t (%.2f):\n", min_gpa);
    if (min_gpa_node) print_student(min_gpa_node);
    printf("--------------------------------------\n");
}

// ===============================================
//          6. HÀM MAIN KI?M TH?
// ===============================================

int main() {
    printf("================================================\n");
    printf("        KI?M TH? BÀI T?P 6 (QL SINH VIÊN)\n");
    printf("================================================\n");

    SList *SL = create_slist();

    // 1. Thêm Sinh viên
    printf("\n--- 1. THÊM SV (Gi? th? t? thêm) ---\n");
    insert_student(SL, "SV003", "Tran Thi C", 3.8);
    insert_student(SL, "SV001", "Nguyen Van A", 3.5);
    insert_student(SL, "SV005", "Hoang Van E", 3.2);
    insert_student(SL, "SV002", "Le Van B", 2.9);
    insert_student(SL, "SV004", "Pham Thi D", 4.0);
    insert_student(SL, "SV001", "Trung", 3.0); // Thêm trùng ID -> L?i

    list_all_students(SL);

    // 2. C?p nh?t
    printf("\n--- 2. C?P NH?T (UPDATE) ---\n");
    printf("C?p nh?t SV002 GPA: %s\n", update_student(SL, "SV002", "Le Van B (New)", 3.9) ? "Thành công" : "Th?t b?i");
    printf("SV002 sau c?p nh?t:\n");
    print_student(find_student_by_id(SL, "SV002"));

    // 3. Xóa theo ID
    printf("\n--- 3. XÓA (DELETE) ---\n");
    printf("Xóa SV001 (head): %s\n", delete_student_by_id(SL, "SV001") ? "Thành công" : "Th?t b?i"); 
    printf("Xóa SV004 (tail): %s\n", delete_student_by_id(SL, "SV004") ? "Thành công" : "Th?t b?i"); 
    list_all_students(SL);

    // 4. Tìm ki?m
    printf("\n--- 4. TÌM KI?M ---\n");
    
    printf("\nLi?t kê SV có GPA >= 3.2 (Xu?t s?c):\n");
    find_students_by_gpa_range(SL, 3.2, 4.0);

    printf("\nTìm SV không t?n t?i (SV999):\n");
    print_student(find_student_by_id(SL, "SV999"));
    
    // 5. Báo cáo
    report_students(SL);

    free_slist(SL);
    return 0;
}
