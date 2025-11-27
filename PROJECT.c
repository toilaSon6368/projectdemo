#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <windows.h>

// --- DINH NGHIA & MAU SAC ---
#define MAU_CHINH 11
#define MAU_LOI 12
#define MAU_THANHCONG 10
#define MAU_CANHBAO 14
#define MAU_TRANG 15

// --- CAU TRUC DU LIEU ---
struct Employee {
    char id[10];
    char name[50];
    char position[30];
    long baseSalary;
    int workDays;
};

struct TimeSheet {
    char empId[10];
    char date[11];
};

struct Employee employees[100];
struct TimeSheet timeSheets[1000];
int empCount = 0;
int timeSheetCount = 0;

// --- NGUYEN MAU HAM ---
void TextColor(int colorCode);
void removeNewline(char* str);
void formatNumber(long n, char *outStr);
int findEmployeeIndex(char* id);
void screenLoading();
int isValidDate(char* date);
int isDateExist(char* empId, char* date);

// Ham nhap lieu an toan
void nhapChuoi(char* prompt, char* outStr, int size);
void nhapMaNV(char* prompt, char* outStr, int size);
void nhapTenNhanVien(char* prompt, char* outStr, int size);
void nhapChucVu(char* prompt, char* outStr, int size);
long nhapSoLong(char* prompt);

// Chuc nang
void AddEmployee();
void UpdateEmployee();
void DeleteEmployee();
void DisplayList();
void SearchEmployee();
void SortEmployees();
void TimeKeeping();
void ViewWorkReport();

// -----------------------------------------------------------------------
int main() {
    screenLoading();

    int choice;
    char buffer[100];
    
    time_t t;
    struct tm *tm;
    char timeStr[100];

    while (1) {
        t = time(NULL);
        tm = localtime(&t);
        sprintf(timeStr, ">> Time: %02d:%02d:%02d | Date: %02d/%02d/%04d", 
                tm->tm_hour, tm->tm_min, tm->tm_sec, 
                tm->tm_mday, tm->tm_mon + 1, tm->tm_year + 1900);

        system("cls");

        TextColor(MAU_TRANG);
        printf("\n\t +------------------------------------------------------+\n");
        printf("\t | "); TextColor(MAU_CHINH);
        printf("%-52s", "      QUAN LY NHAN SU (RIKKEI EDUCATION)"); 
        TextColor(MAU_TRANG); printf(" |\n");
        printf("\t | %-52s |\n", timeStr);
        printf("\t +------------------------------------------------------+\n");
        printf("\t | %-52s |\n", "1. Them nhan vien moi");
        printf("\t | %-52s |\n", "2. Cap nhat ho so");
        printf("\t | %-52s |\n", "3. Sa thai nhan vien");
        printf("\t | %-52s |\n", "4. Hien thi danh sach");
        printf("\t | %-52s |\n", "5. Tim kiem theo ten");
        printf("\t | %-52s |\n", "6. Sap xep theo luong");
        printf("\t | %-52s |\n", "7. Cham cong ngay");
        printf("\t | %-52s |\n", "8. Xem bang cong ca nhan");
        printf("\t | "); TextColor(MAU_LOI);
        printf("%-52s", "0. Thoat");
        TextColor(MAU_TRANG); printf(" |\n");
        printf("\t +------------------------------------------------------+\n");

        TextColor(MAU_CANHBAO);
        printf("\t Nhap lua chon: ");
        TextColor(MAU_TRANG);
        
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            continue;
        }
        removeNewline(buffer);
        
        if(strlen(buffer) == 0) {
            choice = -1; 
        } else {
            choice = atoi(buffer);
            if (choice == 0 && strcmp(buffer, "0") != 0) {
                choice = -1;
            }
        }

        switch (choice) {
            case 1: AddEmployee(); break;
            case 2: UpdateEmployee(); break;
            case 3: DeleteEmployee(); break;
            case 4: DisplayList(); break;
            case 5: SearchEmployee(); break;
            case 6: SortEmployees(); break;
            case 7: TimeKeeping(); break;
            case 8: ViewWorkReport(); break;
            case 0:
                TextColor(MAU_THANHCONG); 
                printf("\n\t >> Ket thuc chuong trinh!\n"); 
                TextColor(MAU_TRANG);
                exit(0);
            default:
                TextColor(MAU_LOI); 
                printf("\t >> Loi: Lua chon khong hop le!\n"); 
                TextColor(MAU_TRANG);
                Sleep(800);
        }
    }
    return 0;
}

// --- CAC HAM TIEN ICH ---

void TextColor(int colorCode) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, colorCode);
}

void removeNewline(char* str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

void nhapChuoi(char* prompt, char* outStr, int size) {
    while(1) {
        printf("%s", prompt);
        if (fgets(outStr, size, stdin) == NULL) {
            continue;
        }
        removeNewline(outStr);
        if(strlen(outStr) > 0) break;
        TextColor(MAU_LOI); 
        printf("\t >> Loi: Khong duoc de trong!\n"); 
        TextColor(MAU_TRANG);
    }
}

void nhapMaNV(char* prompt, char* outStr, int size) {
    while(1) {
        nhapChuoi(prompt, outStr, size);
        
        int isValid = 1;
        for(int i = 0; i < strlen(outStr); i++) {
            if(!isalnum(outStr[i]) && outStr[i] != '-' && outStr[i] != '_') {
                isValid = 0;
                break;
            }
        }

        if (!isValid) {
            TextColor(MAU_LOI); 
            printf("\t >> Loi: Ma NV chi duoc chua chu cai, so, -, _\n"); 
            TextColor(MAU_TRANG);
            continue;
        }
        break;
    }
}

void nhapTenNhanVien(char* prompt, char* outStr, int size) {
    while(1) {
        nhapChuoi(prompt, outStr, size);
        
        int isValid = 1;
        int hasValidChar = 0;

        for(int i = 0; i < strlen(outStr); i++) {
            char c = outStr[i];
            if(isalpha(c) || c == ' ' || c == '.' || c == ',' || c == '-') {
                 hasValidChar = 1;
            }
            else if (isdigit(c)) {
                isValid = 0;
                break;
            }
        }

        if(!isValid) {
            TextColor(MAU_LOI); 
            printf("\t >> Loi: Ten nhan vien khong duoc chua so!\n"); 
            TextColor(MAU_TRANG);
            continue;
        }

        if(!hasValidChar) {
            TextColor(MAU_LOI); 
            printf("\t >> Loi: Ten nhan vien phai chua it nhat mot ky tu hop le!\n"); 
            TextColor(MAU_TRANG);
            continue;
        }
        break;
    }
}

void nhapChucVu(char* prompt, char* outStr, int size) {
    while(1) {
        nhapChuoi(prompt, outStr, size);
        
        int isValid = 1;
        for(int i = 0; i < strlen(outStr); i++) {
            char c = outStr[i];
            if(!isalnum(c) && c != ' ' && c != '.' && c != ',' && c != '-' &&
               c != '(' && c != ')' && c != '/' && c != '&' && c != '+' && c != '#' && c != '@')
            {
                isValid = 0;
                break;
            }
        }

        if(!isValid) {
            TextColor(MAU_LOI); 
            printf("\t >> Loi: Chuc vu chua ky tu khong hop le!\n"); 
            TextColor(MAU_TRANG);
            continue;
        }
        break;
    }
}

long nhapSoLong(char* prompt) {
    char buffer[50];
    long number;
    while(1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            continue;
        }
        removeNewline(buffer);
        
        if (strlen(buffer) == 0) {
            TextColor(MAU_LOI); 
            printf("\t >> Loi: Khong duoc de trong!\n"); 
            TextColor(MAU_TRANG);
            continue;
        }

        int isDigit = 1;
        for(int i=0; i<strlen(buffer); i++) {
            if(!isdigit(buffer[i])) { 
                isDigit = 0; 
                break; 
            }
        }

        if(isDigit) {
            number = atol(buffer);
            if(number > 0) return number;
            TextColor(MAU_LOI); 
            printf("\t >> Loi: Gia tri phai > 0!\n"); 
            TextColor(MAU_TRANG);
        } else {
            TextColor(MAU_LOI); 
            printf("\t >> Loi: Vui long nhap so duong!\n"); 
            TextColor(MAU_TRANG);
        }
    }
}

int findEmployeeIndex(char* id) {
    for (int i = 0; i < empCount; i++) {
        if (strcmp(employees[i].id, id) == 0) return i;
    }
    return -1;
}

void formatNumber(long n, char *outStr) {
    if (n == 0) { 
        strcpy(outStr, "0"); 
        return; 
    }
    char temp[50];
    int len = 0, count = 0;
    long num = n;
    while (num > 0) {
        if (count > 0 && count % 3 == 0) temp[len++] = '.';
        temp[len++] = (num % 10) + '0';
        num /= 10;
        count++;
    }
    for (int i = 0; i < len; i++) outStr[i] = temp[len - 1 - i];
    outStr[len] = '\0';
}

void screenLoading() {
    system("cls");
    printf("\n\n\n\n\n");
    TextColor(MAU_CANHBAO);
    printf("\t\t    DANG KHOI DONG HE THONG...\n");
    printf("\t\t    [");
    TextColor(MAU_THANHCONG);
    
    for(int i = 0; i <= 40; i++) {
        printf("#");
        Sleep(15);
    }
    
    printf("] 100%%\n");
    TextColor(MAU_TRANG);
    Sleep(300);
    system("cls");
}

// --- HAM HO TRO CHAM CONG ---

int isValidDate(char* date) {
    if (strlen(date) != 10) return 0;
    if (date[2] != '/' || date[5] != '/') return 0;

    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (!isdigit(date[i])) return 0;
    }

    int day = atoi(date);
    int month = atoi(date + 3);
    int year = atoi(date + 6);

    if (day < 1 || day > 31) return 0;
    if (month < 1 || month > 12) return 0;
    if (year < 1900 || year > 2100) return 0;

    if (day == 31 && (month == 4 || month == 6 || month == 9 || month == 11)) return 0;
    if (month == 2) {
        int isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        if (day > 29) return 0;
        if (day == 29 && !isLeap) return 0;
    }

    return 1;
}

int isDateExist(char* empId, char* date) {
    for (int i = 0; i < timeSheetCount; i++) {
        if (strcmp(timeSheets[i].empId, empId) == 0 &&
            strcmp(timeSheets[i].date, date) == 0) {
            return 1;
        }
    }
    return 0;
}

// --- CHUC NANG CHINH (DA SUA LOI NGAY CONG) ---

void AddEmployee() {
    struct Employee nv;
    system("cls");
    TextColor(MAU_CANHBAO); 
    printf("\n\t === THEM NHAN VIEN MOI ===\n"); 
    TextColor(MAU_TRANG);

    // Nhap Ma NV va kiem tra trung lap
    while (1) {
        nhapMaNV("\t Nhap Ma NV: ", nv.id, sizeof(nv.id));
        if (findEmployeeIndex(nv.id) != -1) {
            TextColor(MAU_LOI); 
            printf("\t >> Loi: Ma NV '%s' da ton tai!\n", nv.id); 
            TextColor(MAU_TRANG);
        } else {
            break;
        }
    }

    // Nhap Ten NV
    nhapTenNhanVien("\t Nhap Ten NV: ", nv.name, sizeof(nv.name));
    
    // Nhap Chuc vu
    nhapChucVu("\t Nhap Chuc vu: ", nv.position, sizeof(nv.position));
    
    // Nhap Luong co ban
    nv.baseSalary = nhapSoLong("\t Nhap Luong co ban (VND): ");
    
    // FIX: KHONG cho nhap so ngay cong ban dau - mac dinh la 0
    nv.workDays = 0;
    printf("\t So ngay cong ban dau: 0 (se duoc tang khi cham cong)\n");
    
    employees[empCount] = nv;
    empCount++;

    TextColor(MAU_THANHCONG); 
    printf("\t >> Them nhan vien thanh cong!\n"); 
    TextColor(MAU_TRANG);
    Sleep(1000);
}

void UpdateEmployee() {
    char id[10];
    char moneyStr[30];
    system("cls");
    TextColor(MAU_CANHBAO); 
    printf("\n\t === CAP NHAT HO SO NHAN VIEN ===\n"); 
    TextColor(MAU_TRANG);

    nhapChuoi("\t Nhap Ma NV can sua: ", id, sizeof(id));

    int index = findEmployeeIndex(id);
    if (index == -1) {
        TextColor(MAU_LOI); 
        printf("\t >> Loi: Khong tim thay nhan vien co ma '%s'!\n", id); 
        TextColor(MAU_TRANG);
        Sleep(1500); 
        return;
    }

    formatNumber(employees[index].baseSalary, moneyStr);
    printf("\t Tim thay: %s | Chuc vu cu: %s | Luong cu: %s | Ngay cong: %d\n",
           employees[index].name, employees[index].position, moneyStr, employees[index].workDays);

    // FIX: Chi cho cap nhat chuc vu va luong, KHONG cho cap nhat ngay cong
    nhapChucVu("\t Nhap Chuc vu MOI: ", employees[index].position, sizeof(employees[index].position));
    employees[index].baseSalary = nhapSoLong("\t Nhap Luong MOI (VND): ");

    TextColor(MAU_THANHCONG); 
    printf("\t >> Cap nhat ho so nhan vien thanh cong.\n"); 
    TextColor(MAU_TRANG);
    Sleep(1000);
}

void DeleteEmployee() {
    char id[10];
    system("cls");
    TextColor(MAU_CANHBAO); 
    printf("\n\t === SA THAI/NGHI VIEC (XOA NHAN VIEN) ===\n"); 
    TextColor(MAU_TRANG);

    nhapChuoi("\t Nhap Ma NV can xoa: ", id, sizeof(id));

    int index = findEmployeeIndex(id);
    if (index == -1) {
        TextColor(MAU_LOI); 
        printf("\t >> Loi: Khong tim thay nhan vien co ma '%s'!\n", id); 
        TextColor(MAU_TRANG);
        Sleep(1500);
        return;
    }

    printf("\n\t Thong tin nhan vien can xoa:\n");
    printf("\t Ma NV: %s\n", employees[index].id);
    printf("\t Ten NV: %s\n", employees[index].name);
    printf("\t Chuc vu: %s\n", employees[index].position);
    printf("\t So ngay cong: %d\n", employees[index].workDays);

    char confirm[10];
    nhapChuoi("\t Ban co CHAC CHAN muon xoa? (nhap 'YES' de xac nhan): ", confirm, sizeof(confirm));

    if (strcmp(confirm, "YES") == 0) {
        for (int i = index; i < empCount - 1; i++) {
            employees[i] = employees[i + 1];
        }
        empCount--;

        // Xoa cac ban ghi cham cong lien quan
        int newTimeSheetCount = 0;
        for (int i = 0; i < timeSheetCount; i++) {
            if (strcmp(timeSheets[i].empId, id) != 0) {
                timeSheets[newTimeSheetCount] = timeSheets[i];
                newTimeSheetCount++;
            }
        }
        timeSheetCount = newTimeSheetCount;

        TextColor(MAU_THANHCONG); 
        printf("\t >> Xoa nhan vien %s thanh cong!\n", id); 
        TextColor(MAU_TRANG);
    } else {
        TextColor(MAU_CANHBAO); 
        printf("\t >> Huy thao tac xoa.\n"); 
        TextColor(MAU_TRANG);
    }
    Sleep(1500);
}

void DisplayList() {
    char moneyStr[30];
    int pageSize = 5;
    int totalPages = (empCount + pageSize - 1) / pageSize;
    char input[10];
    
    if (empCount == 0) {
        TextColor(MAU_LOI); 
        printf("\n\t >> Danh sach nhan vien hien dang trong.\n"); 
        TextColor(MAU_TRANG);
        printf("\n\t Nhan Enter de quay lai menu...");
        getchar();
        return;
    }

    int currentPage = 1;

    do {
        system("cls");
        TextColor(MAU_CANHBAO);
        printf("\n\t === DANH SACH NHAN VIEN (Trang %d/%d) ===\n", currentPage, totalPages);
        TextColor(MAU_TRANG);
        
        TextColor(MAU_CHINH);
        printf("\t +------------+----------------------+-----------------+-----------------+------------+\n");
        printf("\t | %-10s | %-20s | %-15s | %-15s | %-10s |\n",
            "Ma NV", "Ho Ten", "Chuc Vu", "Luong CB", "Ngay Cong");
        printf("\t +------------+----------------------+-----------------+-----------------+------------+\n");
        TextColor(MAU_TRANG);
        
        int start = (currentPage - 1) * pageSize;
        int end = (start + pageSize < empCount) ? start + pageSize : empCount;
        
        for (int i = start; i < end; i++) {
            formatNumber(employees[i].baseSalary, moneyStr);
            printf("\t | %-10s | %-20s | %-15s | %-15s | %-10d |\n",
                employees[i].id, employees[i].name, employees[i].position, moneyStr, employees[i].workDays);
            printf("\t +------------+----------------------+-----------------+-----------------+------------+\n");
        }
        
        printf("\n\t Tong so: %d nhan vien\n", empCount);
        
        TextColor(MAU_CANHBAO);
        printf("\n\t === LUA CHON ===\n");
        printf("\t [N] Trang tiep theo");
        if (currentPage > 1) printf(" | [P] Trang truoc");
        printf(" | [D] Trang dau");
        printf(" | [C] Trang cuoi");
        printf("\n\t [T] Nhap so trang cu the | [Q] Thoat\n");
        
        printf("\t Nhap lua chon: ");
        TextColor(MAU_TRANG);
        
        if (fgets(input, sizeof(input), stdin) == NULL) {
            continue;
        }
        removeNewline(input);
        
        for(int i = 0; input[i]; i++) input[i] = tolower(input[i]);

        if (strcmp(input, "q") == 0) break;
        else if (strcmp(input, "n") == 0) {
            if (currentPage < totalPages) currentPage++;
            else {
                TextColor(MAU_LOI); 
                printf("\t >> Loi: Ban dang o trang cuoi!\n"); 
                TextColor(MAU_TRANG);
                Sleep(800);
            }
        }
        else if (strcmp(input, "p") == 0) {
            if (currentPage > 1) currentPage--;
            else {
                TextColor(MAU_LOI); 
                printf("\t >> Loi: Ban dang o trang dau!\n"); 
                TextColor(MAU_TRANG);
                Sleep(800);
            }
        }
        else if (strcmp(input, "d") == 0) {
            currentPage = 1;
        }
        else if (strcmp(input, "c") == 0) {
            currentPage = totalPages;
        }
        else if (strcmp(input, "t") == 0) {
            char pageInput[10];
            int newPage;
            while(1) {
                printf("\t Nhap so trang (1-%d): ", totalPages);
                if (fgets(pageInput, sizeof(pageInput), stdin) == NULL) {
                    continue;
                }
                removeNewline(pageInput);
                
                if (strlen(pageInput) == 0) {
                    TextColor(MAU_LOI); 
                    printf("\t >> Loi: Vui long nhap so trang!\n"); 
                    TextColor(MAU_TRANG);
                    continue;
                }
                
                int isValid = 1;
                for(int i = 0; i < strlen(pageInput); i++) {
                    if(!isdigit(pageInput[i])) { 
                        isValid = 0; 
                        break; 
                    }
                }
                
                if(!isValid) {
                    TextColor(MAU_LOI); 
                    printf("\t >> Loi: Vui long nhap so nguyen!\n"); 
                    TextColor(MAU_TRANG);
                    continue;
                }
                
                newPage = atoi(pageInput);
                if (newPage >= 1 && newPage <= totalPages) {
                    currentPage = newPage;
                    break;
                } else {
                    TextColor(MAU_LOI); 
                    printf("\t >> Loi: So trang khong hop le! Vui long nhap tu 1 den %d\n", totalPages); 
                    TextColor(MAU_TRANG);
                }
            }
        }
        else {
            TextColor(MAU_LOI); 
            printf("\t >> Loi: Lua chon khong hop le!\n"); 
            TextColor(MAU_TRANG);
            Sleep(800);
        }
    } while (1);
}

void SearchEmployee() {
    char searchName[50];
    char tempName[50];
    char tempSearch[50];
    int found = 0;
    char moneyStr[30];

    system("cls");
    TextColor(MAU_CANHBAO); 
    printf("\n\t === TIM KIEM NHAN VIEN THEO TEN ===\n"); 
    TextColor(MAU_TRANG);

    nhapChuoi("\t Nhap ten nhan vien can tim: ", searchName, sizeof(searchName));

    TextColor(MAU_CHINH);
    printf("\n\t %-10s %-20s %-15s %-15s %-10s\n", "Ma NV", "Ho Ten", "Chuc Vu", "Luong CO BAN", "Ngay Cong");
    printf("\t --------------------------------------------------------------------------------\n");
    TextColor(MAU_TRANG);
    
    strcpy(tempSearch, searchName);
    for(int i = 0; tempSearch[i]; i++) {
        tempSearch[i] = tolower(tempSearch[i]);
    }
    
    for (int i = 0; i < empCount; i++) {
        strcpy(tempName, employees[i].name);
        for(int j = 0; tempName[j]; j++) {
            tempName[j] = tolower(tempName[j]);
        }

        if (strstr(tempName, tempSearch) != NULL) {
            formatNumber(employees[i].baseSalary, moneyStr);
            printf("\t %-10s %-20s %-15s %-15s %-10d\n",
                employees[i].id, employees[i].name, employees[i].position, moneyStr, employees[i].workDays);
            found = 1;
        }
    }
    
    if (!found) {
        TextColor(MAU_LOI);
        printf("\t >> Khong tim thay nhan vien nao co ten chua '%s'\n", searchName);
        TextColor(MAU_TRANG);
    } else {
        TextColor(MAU_THANHCONG);
        printf("\n\t >> Tim thay nhan vien co ten chua: '%s'\n", searchName);
        TextColor(MAU_TRANG);
    }
    
    printf("\n\t Nhan Enter de quay lai menu...");
    getchar();
}

void SortEmployees() {
    int choice;
    char buffer[10];

    system("cls");
    TextColor(MAU_CANHBAO); 
    printf("\n\t === SAP XEP DANH SACH THEO LUONG CO BAN ===\n"); 
    TextColor(MAU_TRANG);

    if (empCount == 0) {
        TextColor(MAU_LOI); 
        printf("\n\t >> Danh sach nhan vien hien dang trong. Khong the sap xep.\n"); 
        TextColor(MAU_TRANG);
        Sleep(1500);
        return;
    }

    printf("\t 1. Tang dan\n");
    printf("\t 2. Giam dan\n");
    printf("\t 0. Quay lai\n");

    while(1) {
        TextColor(MAU_CANHBAO);
        printf("\t Nhap lua chon (1, 2, 0): ");
        TextColor(MAU_TRANG);

        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            continue;
        }
        removeNewline(buffer);
        
        if (strlen(buffer) == 0) {
            TextColor(MAU_LOI); 
            printf("\t >> Loi: Vui long nhap lua chon!\n"); 
            TextColor(MAU_TRANG);
            continue;
        }
        
        choice = atoi(buffer);
        
        if (choice == 0 && strcmp(buffer, "0") == 0) break;
        if (choice == 1 || choice == 2) break;
        
        TextColor(MAU_LOI); 
        printf("\t >> Loi: Lua chon khong hop le! Vui long nhap 0, 1 hoac 2\n"); 
        TextColor(MAU_TRANG);
    }

    if (choice == 0) return;

    for (int i = 0; i < empCount - 1; i++) {
        for (int j = 0; j < empCount - i - 1; j++) {
            int shouldSwap = 0;
            if (choice == 1) {
                shouldSwap = employees[j].baseSalary > employees[j + 1].baseSalary;
            } else if (choice == 2) {
                shouldSwap = employees[j].baseSalary < employees[j + 1].baseSalary;
            }

            if (shouldSwap) {
                struct Employee temp = employees[j];
                employees[j] = employees[j + 1];
                employees[j + 1] = temp;
            }
        }
    }

    TextColor(MAU_THANHCONG);
    if (choice == 1) printf("\t >> Da sap xep luong tang dan!\n");
    else if (choice == 2) printf("\t >> Da sap xep luong giam dan!\n");
    TextColor(MAU_TRANG);

    Sleep(1000);
    DisplayList();
}

void TimeKeeping() {
    char empId[10];
    char date[11];

    system("cls");
    TextColor(MAU_CANHBAO); 
    printf("\n\t === CHAM CONG NGAY ===\n"); 
    TextColor(MAU_TRANG);

    nhapChuoi("\t Nhap Ma NV: ", empId, sizeof(empId));

    int index = findEmployeeIndex(empId);
    if (index == -1) {
        TextColor(MAU_LOI); 
        printf("\t >> Loi: Khong tim thay nhan vien co ma '%s'!\n", empId); 
        TextColor(MAU_TRANG);
        Sleep(1500);
        return;
    }

    while(1) {
        nhapChuoi("\t Nhap ngay cham cong (dd/mm/yyyy): ", date, sizeof(date));
        if(isValidDate(date)) break;
        TextColor(MAU_LOI); 
        printf("\t >> Loi: Dinh dang ngay khong hop le! Su dung dd/mm/yyyy\n"); 
        TextColor(MAU_TRANG);
    }

    if (isDateExist(empId, date)) {
        TextColor(MAU_LOI); 
        printf("\t >> Loi: Nhan vien %s da duoc cham cong vao ngay %s!\n", empId, date); 
        TextColor(MAU_TRANG);
        Sleep(1500);
        return;
    }
    
    if (timeSheetCount >= 1000) {
        TextColor(MAU_LOI); 
        printf("\t >> Loi: Bo nho luu tru lich su cham cong da day! (Max 1000)\n"); 
        TextColor(MAU_TRANG);
        Sleep(1500);
        return;
    }

    employees[index].workDays++;
    
    strcpy(timeSheets[timeSheetCount].empId, empId);
    strcpy(timeSheets[timeSheetCount].date, date);
    timeSheetCount++;

    TextColor(MAU_THANHCONG);
    printf("\t >> Cham cong ngay %s cho nhan vien %s thanh cong!\n", date, empId);
    printf("\t >> So ngay cong hien tai: %d\n", employees[index].workDays);
    TextColor(MAU_TRANG);

    Sleep(1500);
}

void ViewWorkReport() {
    char id[10];
    char moneyStr[30];
    long totalSalary = 0;

    system("cls");
    TextColor(MAU_CANHBAO); 
    printf("\n\t === XEM BANG CONG VA LUONG CA NHAN ===\n"); 
    TextColor(MAU_TRANG);

    nhapChuoi("\t Nhap Ma NV: ", id, sizeof(id));

    int index = findEmployeeIndex(id);
    if (index == -1) {
        TextColor(MAU_LOI); 
        printf("\t >> Loi: Khong tim thay nhan vien co ma '%s'!\n", id); 
        TextColor(MAU_TRANG);
        Sleep(1500); 
        return;
    }

    printf("\n\t Lich su cham cong:\n");
    int count = 0;
    
    totalSalary = employees[index].baseSalary * employees[index].workDays;

    for (int i = 0; i < timeSheetCount; i++) {
        if (strcmp(timeSheets[i].empId, id) == 0) {
            if (count == 0) {
                TextColor(MAU_CHINH);
                printf("\t +-------+---------------+\n");
                printf("\t | %-5s | %-13s |\n", "STT", "Ngay Cham Cong");
                printf("\t +-------+---------------+\n");
                TextColor(MAU_TRANG);
            }
            printf("\t | %-5d | %-13s |\n", count + 1, timeSheets[i].date);
            printf("\t +-------+---------------+\n");
            count++;
        }
    }

    if (count == 0) {
        TextColor(MAU_LOI);
        printf("\t >> Chua co lich su cham cong.\n");
        TextColor(MAU_TRANG);
    }
    
    formatNumber(employees[index].baseSalary, moneyStr);
    char totalSalaryStr[30];
    formatNumber(totalSalary, totalSalaryStr);

    printf("\n");
    TextColor(MAU_CHINH);
    printf("\t +---------------------------------------------------+\n");
    printf("\t |             THONG TIN BANG CONG TONG QUAN         |\n");
    printf("\t +---------------------------------------------------+\n");
    TextColor(MAU_TRANG);
    printf("\t | %-20s: %-25s |\n", "Ma NV", employees[index].id);
    printf("\t | %-20s: %-25s |\n", "Ho Ten", employees[index].name);
    printf("\t | %-20s: %-25s |\n", "Chuc vu", employees[index].position);
    printf("\t | %-20s: %-25s |\n", "Luong Co Ban", moneyStr);
    printf("\t | %-20s: %-25d |\n", "Tong Ngay Cong", employees[index].workDays);
    TextColor(MAU_THANHCONG);
    printf("\t | %-20s: %-25s |\n", "Tong Luong Tam Tinh", totalSalaryStr);
    TextColor(MAU_TRANG);
    printf("\t +---------------------------------------------------+\n");

    printf("\n\t Nhan Enter de quay lai menu...");
    getchar();
}
