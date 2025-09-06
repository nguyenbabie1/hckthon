 #include <stdio.h>
#include <string.h>
#include <ctype.h>
#define MAX_SIZE 100 // Kich thuoc toi da cua danh sach
#define MAX_CLASSES 10 // So lop toi da mot giao vien co the phu trach

// Cau truc cho sinh vien
struct Student {
    char id[10]; // Ma so sinh vien
    char name[50]; // Ho ten
    char email[50]; // Email
    char phone[12]; // So dien thoai: 10 chu so
    int noCourse; // So luong khoa hoc
};

// Cau truc cho giao vien
struct Teacher {
    char id[10]; // Ma giao vien
    char name[50]; // Ho ten
    char email[50]; // Email
    char phone[12]; // So dien thoai: 10 chu so
    char classes[MAX_CLASSES][10]; // Danh sach ma lop
    int classCount; // So lop hien tai
};

// Cau truc cho lop hoc
struct Class {
    char id[10]; // Ma lop
    char name[50]; // Ten lop
    char teacherId[10]; // Ma giao vien phu trach
};
// Cau truc tai khoan nguoi dung
struct User {
    char username[30];
    char password[30];
    char role[10]; // "admin", "student", "teacher"
};

// Prototype cho admin + login
void displayAdminMenu();
void adminManagement(struct Student students[], int* studentSize,
                     struct Teacher teachers[], struct Class classes[],
                     int* teacherSize, int* classSize, int maxSize);
int login(struct User users[], int userCount, char* roleOut);

// Ham nguyen mau cho menu dang nhap
void displayLoginMenu();
void studentManagement(struct Student students[], int* studentSize, int maxSize);
void teacherManagement(struct Teacher teachers[], struct Class classes[], int* teacherSize, int* classSize, int maxSize);

// Ham nguyen mau cho sinh vien
void displayStudentMenu();
void displayStudents(struct Student students[], int size);
int isStudentIdExist(struct Student students[], int size, char* id);
int isStudentEmailExist(struct Student students[], int size, char* email);
int isStudentPhoneExist(struct Student students[], int size, char* phone);
int isValidEmail(char* email);
int isValidPhone(char* phone);
int isValidId(char* id);
int isValidName(char* name);
int addStudent(struct Student students[], int* size, int maxSize);
int editStudent(struct Student students[], int* size);
int deleteStudent(struct Student students[], int* size);
void searchStudentByName(struct Student students[], int size);
void readStudentsFromFile(struct Student students[], int* size, int maxSize);
void writeStudentsToFile(struct Student students[], int size);

// Ham nguyen mau cho giao vien
void displayTeacherMenu();
void displayTeachers(struct Teacher teachers[], int size);
int isTeacherIdExist(struct Teacher teachers[], int size, char* id);
int isTeacherEmailExist(struct Teacher teachers[], int size, char* email);
int isTeacherPhoneExist(struct Teacher teachers[], int size, char* phone);
int addTeacher(struct Teacher teachers[], int* size, int maxSize);
int editTeacher(struct Teacher teachers[], int* size);
int deleteTeacher(struct Teacher teachers[], struct Class classes[], int* teacherSize, int* classSize);
void searchTeacherByName(struct Teacher teachers[], int size);
int addClassToTeacher(struct Teacher teachers[], struct Class classes[], int teacherSize, int* classSize);
void readTeachersFromFile(struct Teacher teachers[], int* size, int maxSize);
void writeTeachersToFile(struct Teacher teachers[], int size);
void readClassesFromFile(struct Class classes[], int* size, int maxSize);
void writeClassesToFile(struct Class classes[], int size);
int isClassExist(struct Class classes[], int size, char* id);
int isClassAssigned(struct Class classes[], int size, char* id);

// Ham kiem tra lua chon quay lai menu dang nhap
int promptReturnToLogin() {
    char confirm;
    do {
        printf("Ban co muon quay lai giao dien dang nhap? (y/n): ");
        confirm = getchar();
        while (getchar() != '\n');
        confirm = tolower(confirm);
        if (confirm != 'y' && confirm != 'n') {
            printf("Lua chon khong hop le! Vui long nhap 'y' hoac 'n'.\n");
        }
    } while (confirm != 'y' && confirm != 'n');
    return confirm == 'y';
}

void displayLoginMenu() {
    for (int i = 0; i < 3; i++) printf("\n");
    printf("*** He thong quan ly truong hoc bang C ***\n");
    printf("\n MENU DANG NHAP \n");
    printf("===============================\n");
    printf("[1] Admin\n");
    printf("[2] Sinh vien\n");
    printf("[3] Giao vien\n");
    printf("[4] Thoat\n");
    printf("===============================\n");
    printf("Nhap lua chon: ");
}
void displayAdminMenu() {
    printf("\n*** MENU ADMIN ***\n");
    printf("[1] Quan ly sinh vien\n");
    printf("[2] Quan ly giao vien\n");
    printf("[3] Dang xuat\n");
    printf("Nhap lua chon: ");
}

void adminManagement(struct Student students[], int* studentSize,
                     struct Teacher teachers[], struct Class classes[],
                     int* teacherSize, int* classSize, int maxSize) {
    int choice;
    while (1) {
        displayAdminMenu();
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');
        switch (choice) {
            case 1:
                studentManagement(students, studentSize, maxSize);
                break;
            case 2:
                teacherManagement(teachers, classes, teacherSize, classSize, maxSize);
                break;
            case 3:
                printf("Dang xuat Admin...\n");
                return;
            default:
                printf("Lua chon khong hop le!\n");
        }
    }
}

// Ham login
int login(struct User users[], int userCount, char* roleOut) {
    char username[30], password[30];
    printf("Ten dang nhap: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = 0;

    printf("Mat khau: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0;

    for (int i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0 &&
            strcmp(users[i].password, password) == 0) {
            strcpy(roleOut, users[i].role);
            return 1;
        }
    }
    return 0;
}


// Ham hien thi danh sach sinh vien
void displayStudents(struct Student students[], int size) {
    for (int i = 0; i < 2; i++) printf("\n");
    if (size == 0) {
        printf("Khong co sinh vien trong danh sach!\n");
        printf("Nhan Enter de tiep tuc...");
        getchar();
        return;
    }
    printf("*** All Students ***\n");
    printf("\t*=======|=====================|========================|============|============*\n");
    printf("\t| ID    | Name                | Email                  | Phone      | No. Course |\n");
    printf("\t|=======|=====================|========================|============|============|\n");
    for (int i = 0; i < size; i++) {
        printf("\t| %-5s | %-19s | %-22s | %-10s | %-10d |\n",
               students[i].id, students[i].name, students[i].email,
               students[i].phone, students[i].noCourse);
        if (i < size - 1) printf("\t|-------|---------------------|------------------------|------------|------------|\n");
    }
    printf("\nNhan Enter de tiep tuc...");
    getchar();
}

// Ham hien thi danh sach giao vien
void displayTeachers(struct Teacher teachers[], int size) {
    for (int i = 0; i < 2; i++) printf("\n");
    if (size == 0) {
        printf("Khong co giao vien trong danh sach!\n");
        printf("Nhan Enter de tiep tuc...");
        getchar();
        return;
    }
    printf("*** Danh sach giao vien ***\n");
    printf("\t*=======|=====================|========================|============|====================*\n");
    printf("\t| ID    | Name                | Email                  | Phone      | Classes            |\n");
    printf("\t|=======|=====================|========================|============|====================|\n");
    for (int i = 0; i < size; i++) {
        printf("\t| %-5s | %-19s | %-22s | %-10s |", teachers[i].id, teachers[i].name, teachers[i].email, teachers[i].phone);
        if (teachers[i].classCount == 0) {
            printf(" %-18s |\n", "None");
        } else {
            for (int j = 0; j < teachers[i].classCount; j++) {
                printf("%s", teachers[i].classes[j]);
                if (j < teachers[i].classCount - 1) printf("; ");
            }
            printf("%*s|\n", 18 - 2 * teachers[i].classCount, "");
        }
        if (i < size - 1) printf("\t|-------|---------------------|------------------------|------------|--------------------|\n");
    }
    printf("\nNhan Enter de tiep tuc...");
    getchar();
}

// Ham kiem tra ID ton tai
int isStudentIdExist(struct Student students[], int size, char* id) {
    for (int i = 0; i < size; i++) {
        if (strcmp(students[i].id, id) == 0) return i;
    }
    return -1;
}

int isTeacherIdExist(struct Teacher teachers[], int size, char* id) {
    for (int i = 0; i < size; i++) {
        if (strcmp(teachers[i].id, id) == 0) return i;
    }
    return -1;
}

// Ham kiem tra email ton tai
int isStudentEmailExist(struct Student students[], int size, char* email) {
    for (int i = 0; i < size; i++) {
        if (strcmp(students[i].email, email) == 0) return 1;
    }
    return 0;
}

int isTeacherEmailExist(struct Teacher teachers[], int size, char* email) {
    for (int i = 0; i < size; i++) {
        if (strcmp(teachers[i].email, email) == 0) return 1;
    }
    return 0;
}

// Ham kiem tra so dien thoai ton tai
int isStudentPhoneExist(struct Student students[], int size, char* phone) {
    for (int i = 0; i < size; i++) {
        if (strcmp(students[i].phone, phone) == 0) return 1;
    }
    return 0;
}

int isTeacherPhoneExist(struct Teacher teachers[], int size, char* phone) {
    for (int i = 0; i < size; i++) {
        if (strcmp(teachers[i].phone, phone) == 0) return 1;
    }
    return 0;
}

// Ham kiem tra email hop le
int isValidEmail(char* email) {
    if (strlen(email) < 5 || strlen(email) > 49) return 0;
    if (strchr(email, '@') == NULL || strchr(email, '.') == NULL) return 0;
    for (int i = 0; email[i] != '\0'; i++) {
        if (isspace(email[i])) return 0;
    }
    int atCount = 0, dotPos = -1, atPos = -1;
    for (int i = 0; email[i] != '\0'; i++) {
        if (email[i] == '@') { atCount++; atPos = i; }
        if (email[i] == '.') dotPos = i;
    }
    if (atCount != 1 || dotPos <= atPos + 1 || atPos == 0) return 0;
    for (int i = 0; email[i] != '\0'; i++) {
        if (!(isalnum(email[i]) || email[i] == '@' || email[i] == '.' ||
              email[i] == '-' || email[i] == '_')) return 0;
    }
    return 1;
}

// Ham kiem tra so dien thoai hop le
int isValidPhone(char* phone) {
    if (strlen(phone) != 10) return 0;
    for (int i = 0; phone[i] != '\0'; i++) {
        if (!isdigit(phone[i])) return 0;
    }
    return 1;
}

// Ham kiem tra ID hop le
int isValidId(char* id) {
    if (strlen(id) > 9) return 0;
    for (int i = 0; id[i] != '\0'; i++) {
        if (!isalnum(id[i])) return 0;
    }
    return 1;
}

// Ham kiem tra ten hop le
int isValidName(char* name) {
    if (strlen(name) < 2 || strlen(name) > 49) return 0;
    for (int i = 0; name[i] != '\0'; i++) {
        if (!isalpha(name[i]) && !isspace(name[i])) return 0;
    }
    return 1;
}

// Ham them sinh vien
int addStudent(struct Student students[], int* size, int maxSize) {
    for (int i = 0; i < 2; i++) printf("\n");
    if (*size >= maxSize) {
        printf("Danh sach da day!\n");
        printf("Nhan Enter de tiep tuc...");
        getchar();
        return 0;
    }
    printf("=== Them sinh vien moi ===\n");
    char id[10], email[50], phone[12];

    do {
        printf("Nhap ID: ");
        fgets(id, sizeof(id), stdin);
        id[strcspn(id, "\n")] = 0;
        if (id[0] == '\0') {
            printf("Loi: ID khong duoc de trong!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        if (!isValidId(id)) {
            printf("Loi: ID khong hop le (toi da 9 ky tu, chi chu va so)!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        if (isStudentIdExist(students, *size, id) != -1) {
            printf("Loi: Ma so nay da ton tai!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        break;
    } while (1);

    do {
        printf("Nhap ho ten: ");
        fgets(students[*size].name, sizeof(students[*size].name), stdin);
        students[*size].name[strcspn(students[*size].name, "\n")] = 0;
        if (students[*size].name[0] == '\0') {
            printf("Loi: Ho ten khong duoc de trong!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        if (!isValidName(students[*size].name)) {
            printf("Loi: Ho ten khong hop le (2-49 ky tu, chi chu cai va khoang trang)!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        break;
    } while (1);

    do {
        printf("Nhap email: ");
        fgets(email, sizeof(email), stdin);
        email[strcspn(email, "\n")] = 0;
        if (email[0] == '\0') {
            printf("Loi: Email khong duoc de trong!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        if (!isValidEmail(email)) {
            printf("Loi: Dinh dang email khong hop le!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        if (isStudentEmailExist(students, *size, email)) {
            printf("Loi: Email nay da ton tai!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        break;
    } while (1);

    do {
        printf("Nhap so dien thoai: ");
        fgets(phone, sizeof(phone), stdin);
        phone[strcspn(phone, "\n")] = 0;
        if (phone[0] == '\0') {
            printf("Loi: So dien thoai khong duoc de trong!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        if (!isValidPhone(phone)) {
            printf("Loi: So dien thoai khong hop le!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        if (isStudentPhoneExist(students, *size, phone)) {
            printf("Loi: So dien thoai nay da ton tai!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        break;
    } while (1);

    do {
        printf("Nhap so luong khoa hoc: ");
        char courseStr[10];
        fgets(courseStr, sizeof(courseStr), stdin);
        courseStr[strcspn(courseStr, "\n")] = 0;
        if (courseStr[0] == '\0') {
            printf("Loi: So luong khoa hoc khong duoc de trong!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        int course;
        if (sscanf(courseStr, "%d", &course) != 1 || course < 0) {
            printf("Loi: So luong khoa hoc phai la so nguyen khong am!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        students[*size].noCourse = course;
        break;
    } while (1);

    strcpy(students[*size].id, id);
    strcpy(students[*size].email, email);
    strcpy(students[*size].phone, phone);
    (*size)++;
    printf("Them sinh vien thanh cong!\n");
    writeStudentsToFile(students, *size);
    printf("Da luu du lieu vao file.\n");
    return promptReturnToLogin();
}

// Ham sua thong tin sinh vien
int editStudent(struct Student students[], int* size) {
    for (int i = 0; i < 2; i++) printf("\n");
    printf("=== Sua thong tin sinh vien ===\n");
    char id[10];
    int index;
    do {
        printf("Nhap ID sinh vien muon sua: ");
        fgets(id, sizeof(id), stdin);
        id[strcspn(id, "\n")] = 0;
        if (id[0] == '\0') {
            printf("Loi: ID khong duoc de trong!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        index = isStudentIdExist(students, *size, id);
        if (index == -1) {
            printf("Khong tim thay sinh vien voi ID nay!\n");
            printf("Nhan Enter de tiep tuc...");
            getchar();
            return 0;
        }
        break;
    } while (1);

    struct Student* student = &students[index];
    char email[50], phone[12], name[50];

    do {
        printf("Nhap ho ten moi (2-49 ky tu, chi chu cai va khoang trang): ");
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = 0;
        if (name[0] == '\0') {
            printf("Loi: Ho ten khong duoc de trong!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        if (!isValidName(name)) {
            printf("Loi: Ho ten khong hop le (2-49 ky tu, chi chu cai va khoang trang)!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        break;
    } while (1);

    do {
        printf("Nhap email moi (5-49 ky tu): ");
        fgets(email, sizeof(email), stdin);
        email[strcspn(email, "\n")] = 0;
        if (email[0] == '\0') {
            printf("Loi: Email khong duoc de trong!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        if (!isValidEmail(email)) {
            printf("Loi: Dinh dang email khong hop le!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        if (isStudentEmailExist(students, *size, email) && strcmp(email, student->email) != 0) {
            printf("Loi: Email nay da ton tai!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        break;
    } while (1);

    do {
        printf("Nhap so dien thoai moi (10 chu so): ");
        fgets(phone, sizeof(phone), stdin);
        phone[strcspn(phone, "\n")] = 0;
        if (phone[0] == '\0') {
            printf("Loi: So dien thoai khong duoc de trong!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        if (!isValidPhone(phone)) {
            printf("Loi: So dien thoai khong hop le!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        if (isStudentPhoneExist(students, *size, phone) && strcmp(phone, student->phone) != 0) {
            printf("Loi: So dien thoai nay da ton tai!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        break;
    } while (1);

    do {
        printf("Nhap so luong khoa hoc moi: ");
        char courseStr[10];
        fgets(courseStr, sizeof(courseStr), stdin);
        courseStr[strcspn(courseStr, "\n")] = 0;
        if (courseStr[0] == '\0') {
            printf("Loi: So luong khoa hoc khong duoc de trong!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        int course;
        if (sscanf(courseStr, "%d", &course) != 1 || course < 0) {
            printf("Loi: So luong khoa hoc phai la so nguyen khong am!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        student->noCourse = course;
        break;
    } while (1);

    strcpy(student->name, name);
    strcpy(student->email, email);
    strcpy(student->phone, phone);
    printf("Sua thong tin sinh vien thanh cong!\n");
    writeStudentsToFile(students, *size);
    printf("Da luu du lieu vao file.\n");
    return promptReturnToLogin();
}

// Ham xoa sinh vien
int deleteStudent(struct Student students[], int* size) {
    for (int i = 0; i < 2; i++) printf("\n");
    printf("=== Xoa sinh vien ===\n");
    char id[10];
    int index;
    do {
        printf("Nhap ID sinh vien muon xoa: ");
        fgets(id, sizeof(id), stdin);
        id[strcspn(id, "\n")] = 0;
        if (id[0] == '\0') {
            printf("Loi: ID khong duoc de trong!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        index = isStudentIdExist(students, *size, id);
        if (index == -1) {
            printf("Khong tim thay sinh vien voi ID nay!\n");
            printf("Nhan Enter de tiep tuc...");
            getchar();
            return 0;
        }
        break;
    } while (1);

    printf("\nThong tin sinh vien:\n");
    printf("ID: %s\n", students[index].id);
    printf("Ho ten: %s\n", students[index].name);
    printf("Email: %s\n", students[index].email);
    printf("So dien thoai: %s\n", students[index].phone);
    printf("So luong khoa hoc: %d\n", students[index].noCourse);

    char confirm;
    do {
        printf("\nBan co chac muon xoa sinh vien nay? (y/n): ");
        confirm = getchar();
        while (getchar() != '\n');
        confirm = tolower(confirm);
        if (confirm != 'y' && confirm != 'n') {
            printf("Lua chon khong hop le! Vui long nhap 'y' hoac 'n'.\n");
        }
    } while (confirm != 'y' && confirm != 'n');

    if (confirm == 'y') {
        for (int i = index; i < *size - 1; i++) {
            students[i] = students[i + 1];
        }
        (*size)--;
        printf("Xoa sinh vien thanh cong!\n");
        writeStudentsToFile(students, *size);
        printf("Da luu du lieu vao file.\n");
    } else {
        printf("Huy thao tac xoa.\n");
    }
    return promptReturnToLogin();
}

// Ham tim kiem sinh vien theo ten
void searchStudentByName(struct Student students[], int size) {
    for (int i = 0; i < 2; i++) printf("\n");
    printf("=== Tim kiem sinh vien theo ten ===\n");
    char searchName[50];
    printf("Nhap ten sinh vien can tim: ");
    fgets(searchName, sizeof(searchName), stdin);
    searchName[strcspn(searchName, "\n")] = 0;
    if (searchName[0] == '\0') {
        printf("Loi: Ten khong duoc de trong!\n");
        printf("Nhan Enter de tiep tuc...");
        getchar();
        return;
    }

    int found = 0;
    struct Student foundStudents[MAX_SIZE];
    int foundCount = 0;
    for (int i = 0; i < size; i++) {
        if (strstr(students[i].name, searchName) != NULL) {
            foundStudents[foundCount] = students[i];
            foundCount++;
            found = 1;
        }
    }

    if (!found) {
        printf("Khong tim thay sinh vien nao voi ten '%s'!\n", searchName);
        printf("Nhan Enter de tiep tuc...");
        getchar();
        return;
    }

    printf("*** Ket qua tim kiem ***\n");
    printf("\t*=======|=====================|========================|============|============*\n");
    printf("\t| ID    | Name                | Email                  | Phone      | No. Course |\n");
    printf("\t|=======|=====================|========================|============|============|\n");
    for (int i = 0; i < foundCount; i++) {
        printf("\t| %-5s | %-19s | %-23s | %-10s | %-9d |\n",
               foundStudents[i].id, foundStudents[i].name, foundStudents[i].email,
               foundStudents[i].phone, foundStudents[i].noCourse);
        if (i < foundCount - 1) printf("\t|-------|---------------------|------------------------|------------|---------|\n");
    }
    printf("\nNhan Enter de tiep tuc...");
    getchar();
}

// Ham doc du lieu sinh vien tu file
void readStudentsFromFile(struct Student students[], int* size, int maxSize) {
    FILE* file = fopen("students.txt", "r");
    if (file == NULL) {
        printf("Khong the mo file students.txt! Tao file moi.\n");
        return;
    }
    char line[200];
    int lineNumber = 0;
    *size = 0;
    while (fgets(line, sizeof(line), file) && *size < maxSize) {
        lineNumber++;
        char id[10], name[50], email[50], phone[12];
        int noCourse;
        if (sscanf(line, "%9[^,],%49[^,],%49[^,],%11[^,],%d", id, name, email, phone, &noCourse) != 5) {
            printf("Loi: Du lieu dong %d khong hop le! Bo qua dong nay.\n", lineNumber);
            continue;
        }

        id[strcspn(id, "\n")] = 0;
        name[strcspn(name, "\n")] = 0;
        email[strcspn(email, "\n")] = 0;
        phone[strcspn(phone, "\n")] = 0;

        if (!isValidId(id) || isStudentIdExist(students, *size, id) != -1 ||
            !isValidName(name) || !isValidEmail(email) || isStudentEmailExist(students, *size, email) ||
            !isValidPhone(phone) || isStudentPhoneExist(students, *size, phone) || noCourse < 0) {
            printf("Loi: Du lieu dong %d khong hop le! Bo qua dong nay.\n", lineNumber);
            continue;
        }

        strcpy(students[*size].id, id);
        strcpy(students[*size].name, name);
        strcpy(students[*size].email, email);
        strcpy(students[*size].phone, phone);
        students[*size].noCourse = noCourse;
        (*size)++;
    }
    fclose(file);
    printf("Doc %d sinh vien tu file.\n", *size);
}

// Ham ghi du lieu sinh vien vao file
void writeStudentsToFile(struct Student students[], int size) {
    FILE* file = fopen("students.txt", "w");
    if (file == NULL) {
        printf("Khong the mo file students.txt de ghi!\n");
        return;
    }
    for (int i = 0; i < size; i++) {
        fprintf(file, "%s,%s,%s,%s,%d\n",
                students[i].id, students[i].name, students[i].email,
                students[i].phone, students[i].noCourse);
    }
    fclose(file);
}

// Ham them giao vien
int addTeacher(struct Teacher teachers[], int* size, int maxSize) {
    for (int i = 0; i < 2; i++) printf("\n");
    if (*size >= maxSize) {
        printf("Danh sach da day!\n");
        printf("Nhan Enter de tiep tuc...");
        getchar();
        return 0;
    }
    printf("=== Them giao vien moi ===\n");
    char id[10], email[50], phone[12];

    do {
        printf("Nhap ID: ");
        fgets(id, sizeof(id), stdin);
        id[strcspn(id, "\n")] = 0;
        if (id[0] == '\0') {
            printf("Loi: ID khong duoc de trong!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        if (!isValidId(id)) {
            printf("Loi: ID khong hop le (toi da 9 ky tu, chi chu va so)!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        if (isTeacherIdExist(teachers, *size, id) != -1) {
            printf("Loi: Ma so nay da ton tai!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        break;
    } while (1);

    do {
        printf("Nhap ho ten: ");
        fgets(teachers[*size].name, sizeof(teachers[*size].name), stdin);
        teachers[*size].name[strcspn(teachers[*size].name, "\n")] = 0;
        if (teachers[*size].name[0] == '\0') {
            printf("Loi: Ho ten khong duoc de trong!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        if (!isValidName(teachers[*size].name)) {
            printf("Loi: Ho ten khong hop le (2-49 ky tu, chi chu cai va khoang trang)!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        break;
    } while (1);

    do {
        printf("Nhap email: ");
        fgets(email, sizeof(email), stdin);
        email[strcspn(email, "\n")] = 0;
        if (email[0] == '\0') {
            printf("Loi: Email khong duoc de trong!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        if (!isValidEmail(email)) {
            printf("Loi: Dinh dang email khong hop le!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        if (isTeacherEmailExist(teachers, *size, email)) {
            printf("Loi: Email nay da ton tai!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        break;
    } while (1);

    do {
        printf("Nhap so dien thoai: ");
        fgets(phone, sizeof(phone), stdin);
        phone[strcspn(phone, "\n")] = 0;
        if (phone[0] == '\0') {
            printf("Loi: So dien thoai khong duoc de trong!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        if (!isValidPhone(phone)) {
            printf("Loi: So dien thoai khong hop le!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        if (isTeacherPhoneExist(teachers, *size, phone)) {
            printf("Loi: So dien thoai nay da ton tai!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        break;
    } while (1);

    strcpy(teachers[*size].id, id);
    strcpy(teachers[*size].email, email);
    strcpy(teachers[*size].phone, phone);
    teachers[*size].classCount = 0;
    (*size)++;
    printf("Them giao vien thanh cong!\n");
    writeTeachersToFile(teachers, *size);
    printf("Da luu du lieu vao file.\n");
    return promptReturnToLogin();
}

// Ham sua thong tin giao vien
int editTeacher(struct Teacher teachers[], int* size) {
    for (int i = 0; i < 2; i++) printf("\n");
    printf("=== Sua thong tin giao vien ===\n");
    char id[10];
    int index;
    do {
        printf("Nhap ID giao vien muon sua: ");
        fgets(id, sizeof(id), stdin);
        id[strcspn(id, "\n")] = 0;
        if (id[0] == '\0') {
            printf("Loi: ID khong duoc de trong!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        index = isTeacherIdExist(teachers, *size, id);
        if (index == -1) {
            printf("Khong tim thay giao vien voi ID nay!\n");
            printf("Nhan Enter de tiep tuc...");
            getchar();
            return 0;
        }
        break;
    } while (1);

    struct Teacher* teacher = &teachers[index];
    char email[50], phone[12], name[50];

    do {
        printf("Nhap ho ten moi (2-49 ky tu, chi chu cai va khoang trang): ");
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = 0;
        if (name[0] == '\0') {
            printf("Loi: Ho ten khong duoc de trong!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        if (!isValidName(name)) {
            printf("Loi: Ho ten khong hop le (2-49 ky tu, chi chu cai va khoang trang)!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        break;
    } while (1);

    do {
        printf("Nhap email moi (5-49 ky tu): ");
        fgets(email, sizeof(email), stdin);
        email[strcspn(email, "\n")] = 0;
        if (email[0] == '\0') {
            printf("Loi: Email khong duoc de trong!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        if (!isValidEmail(email)) {
            printf("Loi: Dinh dang email khong hop le!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        if (isTeacherEmailExist(teachers, *size, email) && strcmp(email, teacher->email) != 0) {
            printf("Loi: Email nay da ton tai!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        break;
    } while (1);

    do {
        printf("Nhap so dien thoai moi (10 chu so): ");
        fgets(phone, sizeof(phone), stdin);
        phone[strcspn(phone, "\n")] = 0;
        if (phone[0] == '\0') {
            printf("Loi: So dien thoai khong duoc de trong!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        if (!isValidPhone(phone)) {
            printf("Loi: So dien thoai khong hop le!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        if (isTeacherPhoneExist(teachers, *size, phone) && strcmp(phone, teacher->phone) != 0) {
            printf("Loi: So dien thoai nay da ton tai!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        break;
    } while (1);

    strcpy(teacher->name, name);
    strcpy(teacher->email, email);
    strcpy(teacher->phone, phone);
    printf("Sua thong tin giao vien thanh cong!\n");
    writeTeachersToFile(teachers, *size);
    printf("Da luu du lieu vao file.\n");
    return promptReturnToLogin();
}

// Ham xoa giao vien
int deleteTeacher(struct Teacher teachers[], struct Class classes[], int* teacherSize, int* classSize) {
    for (int i = 0; i < 2; i++) printf("\n");
    printf("=== Xoa giao vien ===\n");
    char id[10];
    int index;
    do {
        printf("Nhap ID giao vien muon xoa: ");
        fgets(id, sizeof(id), stdin);
        id[strcspn(id, "\n")] = 0;
        if (id[0] == '\0') {
            printf("Loi: ID khong duoc de trong!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        index = isTeacherIdExist(teachers, *teacherSize, id);
        if (index == -1) {
            printf("Khong tim thay giao vien voi ID nay!\n");
            printf("Nhan Enter de tiep tuc...");
            getchar();
            return 0;
        }
        break;
    } while (1);

    printf("\nThong tin giao vien:\n");
    printf("ID: %s\n", teachers[index].id);
    printf("Ho ten: %s\n", teachers[index].name);
    printf("Email: %s\n", teachers[index].email);
    printf("So dien thoai: %s\n", teachers[index].phone);
    printf("Lop phu trach: ");
    if (teachers[index].classCount == 0) {
        printf("Khong co\n");
    } else {
        for (int j = 0; j < teachers[index].classCount; j++) {
            printf("%s", teachers[index].classes[j]);
            if (j < teachers[index].classCount - 1) printf("; ");
        }
        printf("\n");
    }

    char confirm;
    do {
        printf("\nBan co chac muon xoa giao vien nay? (y/n): ");
        confirm = getchar();
        while (getchar() != '\n');
        confirm = tolower(confirm);
        if (confirm != 'y' && confirm != 'n') {
            printf("Lua chon khong hop le! Vui long nhap 'y' hoac 'n'.\n");
        }
    } while (confirm != 'y' && confirm != 'n');

    if (confirm == 'y') {
        for (int i = 0; i < *classSize; i++) {
            if (strcmp(classes[i].teacherId, teachers[index].id) == 0) {
                for (int j = i; j < *classSize - 1; j++) {
                    classes[j] = classes[j + 1];
                }
                (*classSize)--;
                i--;
            }
        }
        for (int i = index; i < *teacherSize - 1; i++) {
            teachers[i] = teachers[i + 1];
        }
        (*teacherSize)--;
        printf("Xoa giao vien thanh cong!\n");
        writeTeachersToFile(teachers, *teacherSize);
        writeClassesToFile(classes, *classSize);
        printf("Da luu du lieu vao file.\n");
    } else {
        printf("Huy thao tac xoa.\n");
    }
    return promptReturnToLogin();
}

// Ham tim kiem giao vien theo ten
void searchTeacherByName(struct Teacher teachers[], int size) {
    for (int i = 0; i < 2; i++) printf("\n");
    printf("=== Tim kiem giao vien theo ten ===\n");
    char searchName[50];
    printf("Nhap ten giao vien can tim: ");
    fgets(searchName, sizeof(searchName), stdin);
    searchName[strcspn(searchName, "\n")] = 0;
    if (searchName[0] == '\0') {
        printf("Loi: Ten khong duoc de trong!\n");
        printf("Nhan Enter de tiep tuc...");
        getchar();
        return;
    }

    int found = 0;
    struct Teacher foundTeachers[MAX_SIZE];
    int foundCount = 0;
    for (int i = 0; i < size; i++) {
        if (strstr(teachers[i].name, searchName) != NULL) {
            foundTeachers[foundCount] = teachers[i];
            foundCount++;
            found = 1;
        }
    }

    if (!found) {
        printf("Khong tim thay giao vien nao voi ten '%s'!\n", searchName);
        printf("Nhan Enter de tiep tuc...");
        getchar();
        return;
    }

    printf("*** Ket qua tim kiem ***\n");
    printf("\t*=======|=====================|========================|============|====================*\n");
    printf("\t| ID    | Name                | Email                  | Phone      | Classes            |\n");
    printf("\t|=======|=====================|========================|============|====================|\n");
    for (int i = 0; i < foundCount; i++) {
        printf("\t| %-5s | %-19s | %-22s | %-10s |", foundTeachers[i].id, foundTeachers[i].name, foundTeachers[i].email, foundTeachers[i].phone);
        if (foundTeachers[i].classCount == 0) {
            printf(" %-18s |\n", "None");
        } else {
            for (int j = 0; j < foundTeachers[i].classCount; j++) {
                printf("%s", foundTeachers[i].classes[j]);
                if (j < foundTeachers[i].classCount - 1) printf("; ");
            }
            printf("%*s|\n", 18 - 2 * foundTeachers[i].classCount, "");
        }
        if (i < foundCount - 1) printf("\t|-------|---------------------|------------------------|------------|--------------------|\n");
    }
    printf("\nNhan Enter de tiep tuc...");
    getchar();
}

// Ham them lop cho giao vien
int addClassToTeacher(struct Teacher teachers[], struct Class classes[], int teacherSize, int* classSize) {
    for (int i = 0; i < 2; i++) printf("\n");
    printf("=== Them lop cho giao vien ===\n");
    char teacherId[10];
    int teacherIndex;
    do {
        printf("Nhap ID giao vien: ");
        fgets(teacherId, sizeof(teacherId), stdin);
        teacherId[strcspn(teacherId, "\n")] = 0;
        if (teacherId[0] == '\0') {
            printf("Loi: ID khong duoc de trong!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        teacherIndex = isTeacherIdExist(teachers, teacherSize, teacherId);
        if (teacherIndex == -1) {
            printf("Khong tim thay giao vien voi ID nay!\n");
            printf("Nhan Enter de tiep tuc...");
            getchar();
            return 0;
        }
        break;
    } while (1);

    if (teachers[teacherIndex].classCount >= MAX_CLASSES) {
        printf("Giao vien da phu trach toi da %d lop!\n", MAX_CLASSES);
        printf("Nhan Enter de tiep tuc...");
        getchar();
        return 0;
    }

    char classId[10], className[50];
    do {
        printf("Nhap ma lop: ");
        fgets(classId, sizeof(classId), stdin);
        classId[strcspn(classId, "\n")] = 0;
        if (classId[0] == '\0') {
            printf("Loi: Ma lop khong duoc de trong!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        if (!isValidId(classId)) {
            printf("Loi: Ma lop khong hop le (toi da 9 ky tu, chi chu va so)!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        if (isClassExist(classes, *classSize, classId)) {
            printf("Loi: Ma lop nay da ton tai!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        break;
    } while (1);

    do {
        printf("Nhap ten lop: ");
        fgets(className, sizeof(className), stdin);
        className[strcspn(className, "\n")] = 0;
        if (className[0] == '\0') {
            printf("Loi: Ten lop khong duoc de trong!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        if (!isValidName(className)) {
            printf("Loi: Ten lop khong hop le (2-49 ky tu, chi chu cai va khoang trang)!\n");
            printf("Nhan Enter de thu lai...");
            getchar();
            continue;
        }
        break;
    } while (1);

    strcpy(teachers[teacherIndex].classes[teachers[teacherIndex].classCount], classId);
    teachers[teacherIndex].classCount++;
    strcpy(classes[*classSize].id, classId);
    strcpy(classes[*classSize].name, className);
    strcpy(classes[*classSize].teacherId, teacherId);
    (*classSize)++;
    printf("Them lop thanh cong!\n");
    writeTeachersToFile(teachers, teacherSize);
    writeClassesToFile(classes, *classSize);
    printf("Da luu du lieu vao file.\n");
    return promptReturnToLogin();
}

// Ham kiem tra lop ton tai
int isClassExist(struct Class classes[], int size, char* id) {
    for (int i = 0; i < size; i++) {
        if (strcmp(classes[i].id, id) == 0) return 1;
    }
    return 0;
}

// Ham kiem tra lop da duoc phan cho giao vien
int isClassAssigned(struct Class classes[], int size, char* id) {
    for (int i = 0; i < size; i++) {
        if (strcmp(classes[i].id, id) == 0) return 1;
    }
    return 0;
}

// Ham doc du lieu giao vien tu file
void readTeachersFromFile(struct Teacher teachers[], int* size, int maxSize) {
    FILE* file = fopen("teachers.txt", "r");
    if (file == NULL) {
        printf("Khong the mo file teachers.txt! Tao file moi.\n");
        return;
    }
    char line[200];
    int lineNumber = 0;
    *size = 0;
    while (fgets(line, sizeof(line), file) && *size < maxSize) {
        lineNumber++;
        char id[10], name[50], email[50], phone[12], classes[MAX_CLASSES * 10];
        int classCount = 0;
        char* token = strtok(line, ",");
        if (token == NULL) {
            printf("Loi: Du lieu dong %d khong hop le! Bo qua dong nay.\n", lineNumber);
            continue;
        }
        strncpy(id, token, sizeof(id) - 1);
        id[sizeof(id) - 1] = '\0';

        token = strtok(NULL, ",");
        if (token == NULL) {
            printf("Loi: Du lieu dong %d khong hop le! Bo qua dong nay.\n", lineNumber);
            continue;
        }
        strncpy(name, token, sizeof(name) - 1);
        name[sizeof(name) - 1] = '\0';

        token = strtok(NULL, ",");
        if (token == NULL) {
            printf("Loi: Du lieu dong %d khong hop le! Bo qua dong nay.\n", lineNumber);
            continue;
        }
        strncpy(email, token, sizeof(email) - 1);
        email[sizeof(email) - 1] = '\0';

        token = strtok(NULL, ",");
        if (token == NULL) {
            printf("Loi: Du lieu dong %d khong hop le! Bo qua dong nay.\n", lineNumber);
            continue;
        }
        strncpy(phone, token, sizeof(phone) - 1);
        phone[sizeof(phone) - 1] = '\0';

        token = strtok(NULL, ",");
        if (token == NULL) {
            printf("Loi: Du lieu dong %d khong hop le! Bo qua dong nay.\n", lineNumber);
            continue;
        }
        strncpy(classes, token, sizeof(classes) - 1);
        classes[sizeof(classes) - 1] = '\0';
        classes[strcspn(classes, "\n")] = 0;

        if (!isValidId(id) || isTeacherIdExist(teachers, *size, id) != -1 ||
            !isValidName(name) || !isValidEmail(email) || isTeacherEmailExist(teachers, *size, email) ||
            !isValidPhone(phone) || isTeacherPhoneExist(teachers, *size, phone)) {
            printf("Loi: Du lieu dong %d khong hop le! Bo qua dong nay.\n", lineNumber);
            continue;
        }

        strcpy(teachers[*size].id, id);
        strcpy(teachers[*size].name, name);
        strcpy(teachers[*size].email, email);
        strcpy(teachers[*size].phone, phone);
        teachers[*size].classCount = 0;

        char* classToken = strtok(classes, ";");
        while (classToken != NULL && teachers[*size].classCount < MAX_CLASSES) {
            strcpy(teachers[*size].classes[teachers[*size].classCount], classToken);
            teachers[*size].classCount++;
            classToken = strtok(NULL, ";");
        }
        (*size)++;
    }
    fclose(file);
    printf("Doc %d giao vien tu file.\n", *size);
}

// Ham ghi du lieu giao vien vao file
void writeTeachersToFile(struct Teacher teachers[], int size) {
    FILE* file = fopen("teachers.txt", "w");
    if (file == NULL) {
        printf("Khong the mo file teachers.txt de ghi!\n");
        return;
    }
    for (int i = 0; i < size; i++) {
        fprintf(file, "%s,%s,%s,%s,", teachers[i].id, teachers[i].name, teachers[i].email, teachers[i].phone);
        if (teachers[i].classCount == 0) {
            fprintf(file, "\n");
        } else {
            for (int j = 0; j < teachers[i].classCount; j++) {
                fprintf(file, "%s", teachers[i].classes[j]);
                if (j < teachers[i].classCount - 1) fprintf(file, ";");
            }
            fprintf(file, "\n");
        }
    }
    fclose(file);
}

// Ham doc du lieu lop hoc tu file
void readClassesFromFile(struct Class classes[], int* size, int maxSize) {
    FILE* file = fopen("classes.txt", "r");
    if (file == NULL) {
        printf("Khong the mo file classes.txt! Tao file moi.\n");
        return;
    }
    char line[200];
    int lineNumber = 0;
    *size = 0;
    while (fgets(line, sizeof(line), file) && *size < maxSize) {
        lineNumber++;
        char id[10], name[50], teacherId[10];
        if (sscanf(line, "%9[^,],%49[^,],%9[^,\n]", id, name, teacherId) != 3) {
            printf("Loi: Du lieu dong %d khong hop le! Bo qua dong nay.\n", lineNumber);
            continue;
        }

        id[strcspn(id, "\n")] = 0;
        name[strcspn(name, "\n")] = 0;
        teacherId[strcspn(teacherId, "\n")] = 0;

        if (!isValidId(id) || isClassExist(classes, *size, id) || !isValidName(name)) {
            printf("Loi: Du lieu dong %d khong hop le! Bo qua dong nay.\n", lineNumber);
            continue;
        }

        strcpy(classes[*size].id, id);
        strcpy(classes[*size].name, name);
        strcpy(classes[*size].teacherId, teacherId);
        (*size)++;
    }
    fclose(file);
    printf("Doc %d lop hoc tu file.\n", *size);
}

// Ham ghi du lieu lop hoc vao file
void writeClassesToFile(struct Class classes[], int size) {
    FILE* file = fopen("classes.txt", "w");
    if (file == NULL) {
        printf("Khong the mo file classes.txt de ghi!\n");
        return;
    }
    for (int i = 0; i < size; i++) {
        fprintf(file, "%s,%s,%s\n", classes[i].id, classes[i].name, classes[i].teacherId);
    }
    fclose(file);
}
// Ham hien thi menu sinh vien
void displayStudentMenu() {
    printf("\n*** MENU SINH VIEN ***\n");
    printf("[1] Hien thi tat ca sinh vien\n");
    printf("[2] Them sinh vien moi\n");
    printf("[3] Sua sinh vien\n");
    printf("[4] Xoa sinh vien\n");
    printf("[5] Tim kiem sinh vien theo ten\n");
    printf("[6] Quay lai\n");
    printf("Nhap lua chon: ");
}

// Ham quan ly sinh vien
void studentManagement(struct Student students[], int* studentSize, int maxSize) {
    int choice;
    while (1) {
        displayStudentMenu();
        if (scanf("%d", &choice) != 1) { while (getchar()!='\n'); continue; }
        while (getchar()!='\n');
        switch (choice) {
            case 1: displayStudents(students, *studentSize); break;
            case 2: if (addStudent(students, studentSize, maxSize)) return; break;
            case 3: if (editStudent(students, studentSize)) return; break;
            case 4: if (deleteStudent(students, studentSize)) return; break;
            case 5: searchStudentByName(students, *studentSize); break;
            case 6: return; // quay lai
            default: printf("Lua chon khong hop le!\n");
        }
    }
}

// Ham hien thi menu giao vien
void displayTeacherMenu() {
    printf("\n*** MENU GIAO VIEN ***\n");
    printf("[1] Hien thi tat ca giao vien\n");
    printf("[2] Them giao vien moi\n");
    printf("[3] Sua giao vien\n");
    printf("[4] Xoa giao vien\n");
    printf("[5] Tim kiem giao vien theo ten\n");
    printf("[6] Them lop cho giao vien\n");
    printf("[7] Quay lai\n");
    printf("Nhap lua chon: ");
}

// Ham quan ly giao vien
void teacherManagement(struct Teacher teachers[], struct Class classes[], int* teacherSize, int* classSize, int maxSize) {
    int choice;
    while (1) {
        displayTeacherMenu();
        if (scanf("%d", &choice) != 1) { while (getchar()!='\n'); continue; }
        while (getchar()!='\n');
        switch (choice) {
            case 1: displayTeachers(teachers, *teacherSize); break;
            case 2: if (addTeacher(teachers, teacherSize, maxSize)) return; break;
            case 3: if (editTeacher(teachers, teacherSize)) return; break;
            case 4: if (deleteTeacher(teachers, classes, teacherSize, classSize)) return; break;
            case 5: searchTeacherByName(teachers, *teacherSize); break;
            case 6: if (addClassToTeacher(teachers, classes, *teacherSize, classSize)) return; break;
            case 7: return; // quay lai
            default: printf("Lua chon khong hop le!\n");
        }
    }
}

int main() {
    struct Student students[MAX_SIZE];
    struct Teacher teachers[MAX_SIZE];
    struct Class classes[MAX_SIZE];
    int studentSize = 0, teacherSize = 0, classSize = 0;

    readStudentsFromFile(students, &studentSize, MAX_SIZE);
    readTeachersFromFile(teachers, &teacherSize, MAX_SIZE);
    readClassesFromFile(classes, &classSize, MAX_SIZE);

    int choice;
    while (1) {
        displayLoginMenu();
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n'); // clear buffer

        switch (choice) {
            case 1:
                printf("Chao mung ADMIN!\n");
                adminManagement(students, &studentSize, teachers, classes, &teacherSize, &classSize, MAX_SIZE);
                break;
            case 2:
                printf("Chao mung SINH VIEN!\n");
                studentManagement(students, &studentSize, MAX_SIZE);
                break;
            case 3:
                printf("Chao mung GIAO VIEN!\n");
                teacherManagement(teachers, classes, &teacherSize, &classSize, MAX_SIZE);
                break;
            case 4:
                printf("Thoat chuong trinh.\n");
                return 0;
            default:
                printf("Lua chon khong hop le!\n");
        }
    }
    return 0;
}

