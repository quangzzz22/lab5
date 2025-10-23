#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Ð?nh nghia c?u trúc sinh viên
typedef struct SinhVien {
    char maSV[20];
    char ten[50];
    char khoa[50];
    struct SinhVien* next;
} SinhVien;

// T?o node sinh viên m?i
SinhVien* taoSinhVien(char* maSV, char* ten, char* khoa) {
    SinhVien* sv = (SinhVien*)malloc(sizeof(SinhVien));
    strcpy(sv->maSV, maSV);
    strcpy(sv->ten, ten);
    strcpy(sv->khoa, khoa);
    sv->next = NULL;
    return sv;
}

// Thêm sinh viên vào cu?i danh sách
void themSinhVien(SinhVien** head, char* maSV, char* ten, char* khoa) {
    SinhVien* sv = taoSinhVien(maSV, ten, khoa);
    
    if (*head == NULL) {
        *head = sv;
        printf("  -> Ðã thêm sinh viên %s vào danh sách\n", maSV);
        return;
    }
    
    SinhVien* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = sv;
    printf("  -> Ðã thêm sinh viên %s vào danh sách\n", maSV);
}

// Hi?n th? danh sách sinh viên
void hienThiDanhSach(SinhVien* head) {
    if (head == NULL) {
        printf("  Danh sách r?ng!\n");
        return;
    }
    
    printf("\n  +--------------------------------------------------------+\n");
    printf("  ¦   Mã SV    ¦        Tên          ¦        Khoa         ¦\n");
    printf("  +------------+---------------------+---------------------¦\n");
    
    SinhVien* temp = head;
    while (temp != NULL) {
        printf("  ¦ %-10s ¦ %-19s ¦ %-19s ¦\n", temp->maSV, temp->ten, temp->khoa);
        temp = temp->next;
    }
    
    printf("  +--------------------------------------------------------+\n");
}

// Xóa sinh viên d?u danh sách
int xoaDau(SinhVien** head) {
    if (*head == NULL) {
        printf("  [!] Danh sách r?ng, không th? xóa!\n");
        return 0;
    }
    
    SinhVien* temp = *head;
    printf("  -> Ðã xóa sinh viên d?u: %s - %s\n", temp->maSV, temp->ten);
    *head = (*head)->next;
    free(temp);
    
    return 1;
}

// Xóa sinh viên cu?i danh sách
int xoaCuoi(SinhVien** head) {
    if (*head == NULL) {
        printf("  [!] Danh sách r?ng, không th? xóa!\n");
        return 0;
    }
    
    // N?u ch? có 1 sinh viên
    if ((*head)->next == NULL) {
        printf("  -> Ðã xóa sinh viên cu?i: %s - %s\n", (*head)->maSV, (*head)->ten);
        free(*head);
        *head = NULL;
        return 1;
    }
    
    // Tìm sinh viên áp cu?i
    SinhVien* temp = *head;
    while (temp->next->next != NULL) {
        temp = temp->next;
    }
    
    printf("  -> Ðã xóa sinh viên cu?i: %s - %s\n", temp->next->maSV, temp->next->ten);
    free(temp->next);
    temp->next = NULL;
    
    return 1;
}

// Xóa sinh viên theo mã SV
int xoaSinhVien(SinhVien** head, char* maSV) {
    if (*head == NULL) {
        printf("  [!] Danh sách r?ng, không th? xóa!\n");
        return 0;
    }
    
    // N?u sinh viên c?n xóa ? d?u
    if (strcmp((*head)->maSV, maSV) == 0) {
        SinhVien* temp = *head;
        printf("  -> Ðã xóa sinh viên: %s - %s\n", temp->maSV, temp->ten);
        *head = (*head)->next;
        free(temp);
        return 1;
    }
    
    // Tìm sinh viên c?n xóa
    SinhVien* temp = *head;
    while (temp->next != NULL && strcmp(temp->next->maSV, maSV) != 0) {
        temp = temp->next;
    }
    
    // Không tìm th?y
    if (temp->next == NULL) {
        printf("  [!] Không tìm th?y sinh viên có mã: %s\n", maSV);
        return 0;
    }
    
    // Xóa sinh viên
    SinhVien* svXoa = temp->next;
    printf("  -> Ðã xóa sinh viên: %s - %s\n", svXoa->maSV, svXoa->ten);
    temp->next = svXoa->next;
    free(svXoa);
    
    return 1;
}

// Tìm sinh viên theo mã SV
void timSinhVien(SinhVien* head, char* maSV) {
    if (head == NULL) {
        printf("  [!] Danh sách r?ng!\n");
        return;
    }
    
    SinhVien* temp = head;
    int viTri = 0;
    
    printf("  Tìm sinh viên có mã %s: ", maSV);
    while (temp != NULL) {
        if (strcmp(temp->maSV, maSV) == 0) {
            printf("Tìm th?y!\n");
            printf("    + V? trí: %d\n", viTri);
            printf("    + Tên: %s\n", temp->ten);
            printf("    + Khoa: %s\n", temp->khoa);
            return;
        }
        temp = temp->next;
        viTri++;
    }
    
    printf("Không tìm th?y\n");
}

// Gi?i phóng b? nh?
void giaiPhongDanhSach(SinhVien** head) {
    while (*head != NULL) {
        SinhVien* temp = *head;
        *head = (*head)->next;
        free(temp);
    }
}

// Ð?m s? sinh viên
int demSinhVien(SinhVien* head) {
    int count = 0;
    SinhVien* temp = head;
    while (temp != NULL) {
        count++;
        temp = temp->next;
    }
    return count;
}

int main() {
    SinhVien* head = NULL;
    int n;
    char maSV[20], ten[50], khoa[50];
    
    printf("+------------------------------------------------------------+\n");
    printf("¦   BÀI T?P 2: XÓA SINH VIÊN TRONG DANH SÁCH LIÊN K?T ÐON   ¦\n");
    printf("+------------------------------------------------------------+\n\n");
    
    // Bu?c 1: Nh?p danh sách sinh viên
    printf("+- BU?C 1: NH?P DANH SÁCH SINH VIÊN ------------------------+\n");
    printf("Nh?p s? lu?ng sinh viên: ");
    scanf("%d", &n);
    getchar(); // Ð?c ký t? newline
    
    if (n <= 0) {
        printf("[!] S? lu?ng sinh viên ph?i l?n hon 0!\n");
        return 1;
    }
    
    printf("\n");
    for (int i = 0; i < n; i++) {
        printf("Sinh viên %d:\n", i + 1);
        printf("  Mã SV: ");
        fgets(maSV, sizeof(maSV), stdin);
        maSV[strcspn(maSV, "\n")] = 0; // Xóa newline
        
        printf("  Tên: ");
        fgets(ten, sizeof(ten), stdin);
        ten[strcspn(ten, "\n")] = 0;
        
        printf("  Khoa: ");
        fgets(khoa, sizeof(khoa), stdin);
        khoa[strcspn(khoa, "\n")] = 0;
        
        themSinhVien(&head, maSV, ten, khoa);
        printf("\n");
    }
    
    hienThiDanhSach(head);
    printf("  T?ng s? sinh viên: %d\n", demSinhVien(head));
    printf("+-----------------------------------------------------------+\n\n");
    
    // Bu?c 2: Tìm sinh viên
    printf("+- BU?C 2: TÌM SINH VIÊN -----------------------------------+\n");
    printf("Nh?p mã sinh viên c?n tìm: ");
    fgets(maSV, sizeof(maSV), stdin);
    maSV[strcspn(maSV, "\n")] = 0;
    timSinhVien(head, maSV);
    printf("+-----------------------------------------------------------+\n\n");
    
    // Bu?c 3: Xóa sinh viên d?u
    printf("+- BU?C 3: XÓA SINH VIÊN Ð?U -------------------------------+\n");
    if (xoaDau(&head)) {
        hienThiDanhSach(head);
        printf("  T?ng s? sinh viên: %d\n", demSinhVien(head));
    }
    printf("+-----------------------------------------------------------+\n\n");
    
    // Bu?c 4: Xóa sinh viên cu?i
    printf("+- BU?C 4: XÓA SINH VIÊN CU?I ------------------------------+\n");
    if (xoaCuoi(&head)) {
        hienThiDanhSach(head);
        printf("  T?ng s? sinh viên: %d\n", demSinhVien(head));
    }
    printf("+-----------------------------------------------------------+\n\n");
    
    // Bu?c 5: Xóa sinh viên theo mã
    printf("+- BU?C 5: XÓA SINH VIÊN THEO MÃ --------------------------+\n");
    printf("Nh?p mã sinh viên c?n xóa: ");
    fgets(maSV, sizeof(maSV), stdin);
    maSV[strcspn(maSV, "\n")] = 0;
    if (xoaSinhVien(&head, maSV)) {
        hienThiDanhSach(head);
        printf("  T?ng s? sinh viên: %d\n", demSinhVien(head));
    }
    printf("+-----------------------------------------------------------+\n\n");
    
    // Hi?n th? k?t qu? cu?i cùng
    printf("+- K?T QU? CU?I CÙNG ---------------------------------------+\n");
    hienThiDanhSach(head);
    printf("  T?ng s? sinh viên còn l?i: %d\n", demSinhVien(head));
    printf("+-----------------------------------------------------------+\n");
    
    // Gi?i phóng b? nh?
    giaiPhongDanhSach(&head);
    
    return 0;
}
