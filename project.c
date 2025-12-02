#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_PATIENTS 500
#define MAX_RECORDS 1000
#define PATIENTS_PER_PAGE 2

struct Patient {
    char cardId[10];
    char name[50];
    char phone[15];
    double debt;
    int visitDays;
};

struct Record {
    char recId[20];
    char cardId[10];
    char date[20];
    char status[20];
};

struct Patient patients[MAX_PATIENTS];
struct Record records[MAX_RECORDS];
int patientCount = 0;
int recordCount = 0;

void initializeSampleData();
int isStringEmpty(char str[]);
int isPhoneValid(char phone[]);
int isCardIdValid(char cardId[]);
int isCardIdExist(char cardId[]);
int findPatientPosition(char cardId[]);
void removeNewline(char* str);
void displayAllPatients();
void addNewPatient();
void updatePatientInfo();
void dischargePatient();
void displayPatientsWithPagination();
void searchPatient();
void sortPatients();
void addMedicalRecord();
void viewMedicalHistory();

void initializeSampleData() {
    strcpy(patients[0].cardId, "10001");
    strcpy(patients[0].name, "Pham Thai Phuc");
    strcpy(patients[0].phone, "0912345678");
    patients[0].debt = 1500000.0;
    patients[0].visitDays = 3;
    
    strcpy(patients[1].cardId, "10002");
    strcpy(patients[1].name, "Nguyen Minh Duc");
    strcpy(patients[1].phone, "0923456789");
    patients[1].debt = 430000.0;
    patients[1].visitDays = 1;
    
    strcpy(patients[2].cardId, "10003");
    strcpy(patients[2].name, "Bui Minh Tung");
    strcpy(patients[2].phone, "0934567890");
    patients[2].debt = 2500000.0;
    patients[2].visitDays = 7;
    
    strcpy(patients[3].cardId, "10004");
    strcpy(patients[3].name, "Nguyen Yen Chi");
    strcpy(patients[3].phone, "0967812317");
    patients[3].debt = 0.0;
    patients[3].visitDays = 1;
    
    strcpy(patients[4].cardId, "10005");
    strcpy(patients[4].name, "Luu Duc Anh");
    strcpy(patients[4].phone, "096495313");
    patients[4].debt = 3000000.0;
    patients[4].visitDays = 2;
    
    
    patientCount = 5;
}

int main() {
    int choice;
    char temp[10];
    
    initializeSampleData();
    
    printf("================= HE THONG QUAN LY BENH NHAN PHONG KHAM ================\n");
    
    while (1) {  
        printf("\n============================== MENU CHINH ==============================\n");
        printf("1. F01 - Tiep nhan benh nhan moi\n");
        printf("2. F02 - Cap nhat thong tin benh nhan\n");
        printf("3. F03 - Xuat vien\n");
        printf("4. F04 - Hien thi danh sach benh nhan\n");
        printf("5. F05 - Tim kiem benh nhan\n");
        printf("6. F06 - Sap xep danh sanh benh nhan \n");
        printf("7. F07 - Ghi nhan Kham Benh\n");
        printf("8. F08 - Xem lich su kham benh\n");
        printf("9. Thoat chuong trinh\n");
        printf("Lua chon cua ban (1-9): ");
        
        fgets(temp, sizeof(temp), stdin);
        if (sscanf(temp, "%d", &choice) != 1) {
            printf("LOI: Vui long nhap so!\n");
            continue;
        }
        system("cls");
        
        switch (choice) {
            case 1:
                addNewPatient();
                break;
            case 2:
                updatePatientInfo();
                break;
            case 3:
                dischargePatient();
                break;
            case 4:
                displayPatientsWithPagination();
                break;
            case 5:
                searchPatient();
                break;
            case 6:
                sortPatients();
                break;
            case 7:
                addMedicalRecord();
                break;
            case 8:
                viewMedicalHistory();
                break;
            case 9:
                printf("Cam on ban da su dung chuong trinh!\n");
                return 0;
            default:
                printf("LOI: Lua chon khong hop le!\n");
                break;
        }
    }
    
    return 0;
}

int isStringEmpty(char str[]) {
    if (strlen(str) == 0) {
        return 1;
    }
    return 0;
}

int isPhoneValid(char phone[]) {
    int i;
    if (strlen(phone) < 9) {
        return 0;
    }
    
    for (i = 0; phone[i] != '\0'; i++) {
        if (phone[i] < '0' || phone[i] > '9') {
            return 0;
        }
    }
    return 1;
}

int isCardIdValid(char cardId[]) {
    int i;
    if (strlen(cardId) > 5) {
        return 0;
    }
    
    for (i = 0; cardId[i] != '\0'; i++) {
        if (!isdigit(cardId[i])) {
            return 0;
        }
    }
    return 1;
}

int isCardIdExist(char cardId[]) {
    int i;
    for (i = 0; i < patientCount; i++) {
        if (strcmp(patients[i].cardId, cardId) == 0) {
            return 1;
        }
    }
    return 0;
}

int findPatientPosition(char cardId[]) {
    int i;
    for (i = 0; i < patientCount; i++) {
        if (strcmp(patients[i].cardId, cardId) == 0) {
            return i;
        }
    }
    return -1;
}

void removeNewline(char* str) {
    int len = strlen(str);
    if (len > 0 && str[len-1] == '\n') {
        str[len-1] = '\0';
    }
}

void displayAllPatients() {
    int i;
    
    printf("\n");
    printf("+--------+--------------------------+-------------+------------+----------+\n");
    printf("| MA SO  |          HO TEN          |   SO DT     |  CONG NO   | SO NGAY  |\n");
    printf("+--------+--------------------------+-------------+------------+----------+\n");
    
    if (patientCount == 0) {
        printf("|                          DANH SACH RONG                           |\n");
        printf("+--------+--------------------------+-------------+------------+----------+\n");
        return;
    }
    
    for (i = 0; i < patientCount; i++) {
        printf("| %-6s | %-24s | %-11s | %10.2f | %8d |\n", 
               patients[i].cardId,
               patients[i].name,
               patients[i].phone,
               patients[i].debt,
               patients[i].visitDays);
    }
    printf("+--------+--------------------------+-------------+------------+----------+\n");
    printf("Tong so benh nhan: %d\n", patientCount);
}

void searchPatient() {
    char searchName[50];
    int found = 0;
    int i;
    
    printf("\n=== TIM KIEM BENH NHAN ===\n");
    
    if (patientCount == 0) {
        printf("Danh sach benh nhan rong! Khong the tim kiem.\n");
        return;
    }
    
    printf("Nhap ten benh nhan can tim: ");
    fgets(searchName, sizeof(searchName), stdin);
    removeNewline(searchName);
    
    if (isStringEmpty(searchName)) {
        printf("LOI: Ten tim kiem khong duoc de trong!\n");
        return;
    }
    
    printf("\n");
    printf("+--------+--------------------------+-------------+------------+----------+\n");
    printf("| MA SO  |          HO TEN          |   SO DT     |  CONG NO   | SO NGAY  |\n");
    printf("+--------+--------------------------+-------------+------------+----------+\n");
    
    for (i = 0; i < patientCount; i++) {
        char tempName[50];
        strcpy(tempName, patients[i].name);
        
        for (int j = 0; tempName[j]; j++) {
            tempName[j] = tolower(tempName[j]);
        }
        
        for (int j = 0; searchName[j]; j++) {
            searchName[j] = tolower(searchName[j]);
        }
        
        if (strstr(tempName, searchName) != NULL) {
            printf("| %-6s | %-24s | %-11s | %10.2f | %8d |\n", 
                   patients[i].cardId,
                   patients[i].name,
                   patients[i].phone,
                   patients[i].debt,
                   patients[i].visitDays);
            found++;
        }
    }
    
    printf("+--------+--------------------------+-------------+------------+----------+\n");
    
    if (found == 0) {
        printf("Khong tim thay benh nhan nao co ten chua: '%s'\n", searchName);
    } else {
        printf("Tim thay %d benh nhan.\n", found);
    }
}

void sortPatients() {
    int choice;
    char temp[10];
    
    printf("\n=== SAP XEP DANH SACH BENH NHAN ===\n");
    
    if (patientCount == 0) {
        printf("Danh sach benh nhan rong! Khong the sap xep.\n");
        return;
    }
    
    printf("\n--- CHON KIEU SAP XEP ---\n");
    printf("1. Sap xep theo cong no (Tang dan)\n");
    printf("2. Sap xep theo cong no (Giam dan)\n");
    printf("0. Thoat\n");
    printf("Lua chon cua ban: ");
    
    fgets(temp, sizeof(temp), stdin);
    if (sscanf(temp, "%d", &choice) != 1) {
        printf("LOI: Vui long nhap so!\n");
        return;
    }
    
    if (choice == 0) {
        printf("Thoat che do sap xep.\n");
        return;
    }
    
    int i, j;
    struct Patient tempPatient;
    
    switch (choice) {
        case 1:
            for (i = 0; i < patientCount - 1; i++) {
                for (j = 0; j < patientCount - i - 1; j++) {
                    if (patients[j].debt > patients[j + 1].debt) {
                        tempPatient = patients[j];
                        patients[j] = patients[j + 1];
                        patients[j + 1] = tempPatient;
                    }
                }
            }
            printf("Da sap xep theo cong no (Tang dan).\n");
            break;
            
        case 2:
            for (i = 0; i < patientCount - 1; i++) {
                for (j = 0; j < patientCount - i - 1; j++) {
                    if (patients[j].debt < patients[j + 1].debt) {
                        tempPatient = patients[j];
                        patients[j] = patients[j + 1];
                        patients[j + 1] = tempPatient;
                    }
                }
            }
            printf("Da sap xep theo cong no (Giam dan).\n");
            break;
            
        default:
            printf("LOI: Lua chon khong hop le!\n");
            return;
    }
    
    printf("\nDANH SACH SAU KHI SAP XEP:\n");
    displayAllPatients();
}

void addNewPatient() {
    struct Patient newPatient;
    char temp[100];
    
    printf("\n=== TIEP NHAN BENH NHAN MOI ===\n");
    
    if (patientCount >= MAX_PATIENTS) {
        printf("LOI: Danh sach benh nhan da day!\n");
        return;
    }
    
    printf("\nDANH SACH HIEN TAI:\n");
    displayAllPatients();
    
    while (1) {
        printf("\nNhap ma ho so (toi da 5 ky tu so): ");
        fgets(newPatient.cardId, sizeof(newPatient.cardId), stdin);
        removeNewline(newPatient.cardId);
        if (isStringEmpty(newPatient.cardId)) {
            printf("LOI: Ma ho so khong duoc de trong!\n");
        } else if (!isCardIdValid(newPatient.cardId)) {
            printf("LOI: Ma ho so khong hop le! Chi duoc nhap toi da 5 ky tu so.\n");
        } else if (isCardIdExist(newPatient.cardId)) {
            printf("LOI: Ma ho so '%s' da ton tai!\n", newPatient.cardId);
        } else {
            break;
        }
    }

    while (1) {
        printf("Nhap ten benh nhan: ");
        fgets(newPatient.name, sizeof(newPatient.name), stdin);
        removeNewline(newPatient.name);
        
        if (isStringEmpty(newPatient.name)) {
            printf("LOI: Ten benh nhan khong duoc de trong!\n");
        } else {
            break;
        }
    }
    
    while (1) {
        printf("Nhap so dien thoai: ");
        fgets(newPatient.phone, sizeof(newPatient.phone), stdin);
        removeNewline(newPatient.phone);
        
        if (isStringEmpty(newPatient.phone)) {
            printf("LOI: So dien thoai khong duoc de trong!\n");
        } else if (!isPhoneValid(newPatient.phone)) {
            printf("LOI: So dien thoai phai co it nhat 9 chu so va chi chua ky tu so!\n");
        } else {
            break;
        }
    }
    
    while (1) {
        printf("Nhap cong no: ");
        fgets(temp, sizeof(temp), stdin);
        
        if (sscanf(temp, "%lf", &newPatient.debt) != 1) {
            printf("LOI: Cong no phai la so!\n");
        } else if (newPatient.debt <= 0) {
            printf("LOI: Cong no phai lon hon 0!\n");
        } else {
            break;
        }
    }
    
    newPatient.visitDays = 0;
    
    patients[patientCount] = newPatient;
    patientCount++;
    
    printf("\nTHEM BENH NHAN THANH CONG!\n");
    
    printf("\nDANH SACH SAU KHI THEM:\n");
    displayAllPatients();
}

void updatePatientInfo() {
    char cardId[10];
    char temp[100];
    int position;
    int choice;
    
    printf("\n=== CAP NHAT THONG TIN BENH NHAN ===\n");
    
    printf("\nDANH SACH HIEN TAI:\n");
    displayAllPatients();
    
    if (patientCount == 0) {
        printf("Khong co benh nhan nao de cap nhat!\n");
        return;
    }
    
    printf("\nNhap ma ho so can cap nhat: ");
    fgets(cardId, sizeof(cardId), stdin);
    removeNewline(cardId);
    
    position = findPatientPosition(cardId);
    if (position == -1) {
        printf("LOI: Khong tim thay benh nhan voi ma so: %s\n", cardId);
        return;
    }
    
    printf("\nTim thay benh nhan:\n");
    printf("+--------+--------------------------+-------------+------------+----------+\n");
    printf("| MA SO  |          HO TEN          |   SO DT     |  CONG NO   | SO NGAY  |\n");
    printf("+--------+--------------------------+-------------+------------+----------+\n");
    printf("| %-6s | %-24s | %-11s | %10.2f | %8d |\n", 
           patients[position].cardId,
           patients[position].name,
           patients[position].phone,
           patients[position].debt,
           patients[position].visitDays);
    printf("+--------+--------------------------+-------------+------------+----------+\n");
    
    while (1) {
        printf("\n--- CHON THONG TIN CAN CAP NHAT ---\n");
        printf("1. Cap nhat ten benh nhan\n");
        printf("2. Cap nhat so dien thoai\n");
        printf("3. Cap nhat cong no\n");
        printf("0. Thoat cap nhat\n");
        printf("Lua chon cua ban: ");
        
        fgets(temp, sizeof(temp), stdin);
        if (sscanf(temp, "%d", &choice) != 1) {
            printf("LOI: Vui long nhap so!\n");
            continue;
        }
        
        if (choice == 0) {
            break;
        }
        
        switch (choice) {
            case 1: {
                char newName[50];
                printf("Nhap ten moi: ");
                fgets(newName, sizeof(newName), stdin);
                removeNewline(newName);
                
                if (isStringEmpty(newName)) {
                    printf("LOI: Ten khong duoc de trong!\n");
                } else {
                    strcpy(patients[position].name, newName);
                    printf("Da cap nhat ten thanh cong!\n");
                    printf("\nDANH SACH SAU KHI CAP NHAT:\n");
                    displayAllPatients();
                }
                break;
            }
            
            case 2: {
                char newPhone[15];
                printf("Nhap so dien thoai moi: ");
                fgets(newPhone, sizeof(newPhone), stdin);
                removeNewline(newPhone);
                
                if (isStringEmpty(newPhone)) {
                    printf("LOI: So dien thoai khong duoc de trong!\n");
                } else if (!isPhoneValid(newPhone)) {
                    printf("LOI: So dien thoai phai co it nhat 9 chu so va chi chua ky tu so!\n");
                } else {
                    strcpy(patients[position].phone, newPhone);
                    printf("Da cap nhat so dien thoai thanh cong!\n");
                    printf("\nDANH SACH SAU KHI CAP NHAT:\n");
                    displayAllPatients();
                }
                break;
            }
            
            case 3: {
                double newDebt;
                printf("Nhap cong no moi: ");
                fgets(temp, sizeof(temp), stdin);
                
                if (sscanf(temp, "%lf", &newDebt) != 1) {
                    printf("LOI: Cong no phai la so!\n");
                } else if (newDebt <= 0) {
                    printf("LOI: Cong no phai lon hon 0!\n");
                } else {
                    patients[position].debt = newDebt;
                    printf("Da cap nhat cong no thanh cong!\n");
                    printf("\nDANH SACH SAU KHI CAP NHAT:\n");
                    displayAllPatients();
                }
                break;
            }
            
            default: {
                printf("LOI: Lua chon khong hop le!\n");
                break;
            }
        }
    }
    
    printf("Ket thuc cap nhat thong tin benh nhan.\n");
}

void dischargePatient() {
    char cardId[10];
    int position;
    char confirm;
    char temp[10];
    
    printf("\n=== XUAT VIEN BENH NHAN ===\n");
    
    printf("\nDANH SACH HIEN TAI:\n");
    displayAllPatients();
    
    if (patientCount == 0) {
        printf("Khong co benh nhan nao de xuat vien!\n");
        return;
    }
    
    printf("\nNhap ma ho so benh nhan can xuat vien: ");
    fgets(cardId, sizeof(cardId), stdin);
    removeNewline(cardId);
    
    position = findPatientPosition(cardId);
    if (position == -1) {
        printf("LOI: Khong tim thay benh nhan voi ma so: %s\n", cardId);
        return;
    }
    
    printf("\nThong tin benh nhan can xuat vien:\n");
    printf("+--------+--------------------------+-------------+------------+----------+\n");
    printf("| MA SO  |          HO TEN          |   SO DT     |  CONG NO   | SO NGAY  |\n");
    printf("+--------+--------------------------+-------------+------------+----------+\n");
    printf("| %-6s | %-24s | %-11s | %10.2f | %8d |\n", 
           patients[position].cardId,
           patients[position].name,
           patients[position].phone,
           patients[position].debt,
           patients[position].visitDays);
    printf("+--------+--------------------------+-------------+------------+----------+\n");
    
    if (patients[position].debt > 0) {
        printf("LOI: Benh nhan con cong no %.2f VND. Khong the xuat vien!\n", patients[position].debt);
        printf("Vui long thanh toan cong no truoc khi xuat vien.\n");
        return;
    }
    

    printf("\nBan co CHAC CHAN muon xuat vien benh nhan nay? (y/n): ");
    fgets(temp, sizeof(temp), stdin);
    sscanf(temp, " %c", &confirm);
    
    if (confirm == 'y' || confirm == 'Y') {
        int i;
        for (i = position; i < patientCount - 1; i++) {
            patients[i] = patients[i + 1];
        }
        patientCount--;
        
        printf("Xuat vien thanh cong cho benh nhan: %s\n", cardId);
        
        printf("\nDANH SACH SAU KHI XUAT VIEN:\n");
        displayAllPatients();
    } else {
        printf("Huy thao tac xuat vien.\n");
    }
}

void displayPatientsWithPagination() {
    int totalPages, currentPage = 1;
    int choice;
    char temp[10];
    
    printf("\n=== HIEN THI DANH SACH BENH NHAN ===\n");
    
    if (patientCount == 0) {
        printf("Danh sach benh nhan rong!\n");
        return;
    }
    
    totalPages = (patientCount + PATIENTS_PER_PAGE - 1) / PATIENTS_PER_PAGE;
    
    while (1) {
        printf("\nTrang hien tai: %d/%d\n", currentPage, totalPages);
        printf("\n");
        printf("+--------+--------------------------+-------------+------------+----------+\n");
        printf("| MA SO  |          HO TEN          |   SO DT     |  CONG NO   | SO NGAY  |\n");
        printf("+--------+--------------------------+-------------+------------+----------+\n");
        
        int startIndex = (currentPage - 1) * PATIENTS_PER_PAGE;
        int endIndex = startIndex + PATIENTS_PER_PAGE;
        if (endIndex > patientCount) {
            endIndex = patientCount;
        }
        
        if (startIndex >= patientCount) {
            printf("|                          KHONG CO DU LIEU                           |\n");
        } else {
            int i;
            for (i = startIndex; i < endIndex; i++) {
                printf("| %-6s | %-24s | %-11s | %10.2f | %8d |\n", 
                       patients[i].cardId,
                       patients[i].name,
                       patients[i].phone,
                       patients[i].debt,
                       patients[i].visitDays);
            }
        }
        printf("+--------+--------------------------+-------------+------------+----------+\n");
        printf("Hien thi %d-%d tren tong so %d benh nhan\n", 
               startIndex + 1, endIndex, patientCount);
        
        printf("\n=== DIEU HUONG ===\n");
        if (currentPage > 1) {
            printf("1. Trang truoc\n");
        }
        if (currentPage < totalPages) {
            printf("2. Trang sau\n");
        }
        printf("3. Chon trang cu the\n");
        printf("0. Thoat che do xem\n");
        printf("Lua chon cua ban: ");
        
        fgets(temp, sizeof(temp), stdin);
        if (sscanf(temp, "%d", &choice) != 1) {
            printf("LOI: Vui long nhap so!\n");
            continue;
        }
        
        switch (choice) {
            case 0:
                printf("Thoat che do xem danh sach.\n");
                return;
                
            case 1:
                if (currentPage > 1) {
                    currentPage--;
                } else {
                    printf("LOI: Ban dang o trang dau tien!\n");
                }
                break;
                
            case 2:
                if (currentPage < totalPages) {
                    currentPage++;
                } else {
                    printf("LOI: Ban dang o trang cuoi cung!\n");
                }
                break;
                
            case 3: {
                int pageNum;
                printf("Nhap so trang muon xem (1-%d): ", totalPages);
                fgets(temp, sizeof(temp), stdin);
                if (sscanf(temp, "%d", &pageNum) == 1) {
                    if (pageNum >= 1 && pageNum <= totalPages) {
                        currentPage = pageNum;
                    } else {
                        printf("LOI: So trang khong hop le! Vui long nhap tu 1 den %d\n", totalPages);
                    }
                } else {
                    printf("LOI: Vui long nhap so!\n");
                }
                break;
            }
                
            default:
                printf("LOI: Lua chon khong hop le!\n");
                break;
        }
        
        system("cls");
        printf("\n=== HIEN THI DANH SACH BENH NHAN ===\n");
    }
}

void addMedicalRecord() {
    char cardId[10];
    int patientPosition;
    char temp[100];
    
    printf("\n=== GHI NHAN KHAM BENH ===\n");
    
    printf("\nDANH SACH BENH NHAN HIEN TAI:\n");
    displayAllPatients();
    
    if (patientCount == 0) {
        printf("Khong co benh nhan nao de ghi nhan kham benh!\n");
        return;
    }
    
    printf("\nNhap ma ho so benh nhan: ");
    fgets(cardId, sizeof(cardId), stdin);
    removeNewline(cardId);
    
    patientPosition = findPatientPosition(cardId);
    if (patientPosition == -1) {
        printf("LOI: Khong tim thay benh nhan voi ma so: %s\n", cardId);
        return;
    }
    
    if (recordCount >= MAX_RECORDS) {
        printf("LOI: Danh sach ho so kham benh da day!\n");
        return;
    }
    
    printf("\nThong tin benh nhan:\n");
    printf("+--------+--------------------------+-------------+------------+----------+\n");
    printf("| MA SO  |          HO TEN          |   SO DT     |  CONG NO   | SO NGAY  |\n");
    printf("+--------+--------------------------+-------------+------------+----------+\n");
    printf("| %-6s | %-24s | %-11s | %10.2f | %8d |\n", 
           patients[patientPosition].cardId,
           patients[patientPosition].name,
           patients[patientPosition].phone,
           patients[patientPosition].debt,
           patients[patientPosition].visitDays);
    printf("+--------+--------------------------+-------------+------------+----------+\n");
    
    char recId[20];
    sprintf(recId, "REC%d", recordCount + 1);
    
    char date[20];
    int validDate = 0;
    
    while (!validDate) {
        printf("Nhap ngay kham (dd/mm/yyyy): ");
        fgets(date, sizeof(date), stdin);
        removeNewline(date);
        
        if (isStringEmpty(date)) {
            printf("LOI: Ngay kham khong duoc de trong!\n");
            continue;
        }
        
        if (strlen(date) != 10) {
            printf("LOI: Dinh dang ngay phai la dd/mm/yyyy (10 ky tu)\n");
            continue;
        }
        
        if (date[2] != '/' || date[5] != '/') {
            printf("LOI: Dinh dang ngay phai la dd/mm/yyyy (su dung dau /)\n");
            continue;
        }
        
        int day, month, year;
        char tempDate[20];
        strcpy(tempDate, date);
        
        for (int i = 0; i < strlen(tempDate); i++) {
            if (tempDate[i] == '/') {
                tempDate[i] = ' ';
            }
        }
        
        if (sscanf(tempDate, "%d %d %d", &day, &month, &year) != 3) {
            printf("LOI: Ngay, thang, nam phai la so!\n");
            continue;
        }
        
        if (year < 2020 || year > 2100) {
            printf("LOI: Nam phai tu 2020 den 2100\n");
            continue;
        }
        
        if (month < 1 || month > 12) {
            printf("LOI: Thang phai tu 1 den 12\n");
            continue;
        }
        
        if (day < 1) {
            printf("LOI: Ngay phai lon hon 0\n");
            continue;
        }
        
        int maxDay;
        switch (month) {
            case 1: case 3: case 5: case 7: case 8: case 10: case 12:
                maxDay = 31;
                break;
            case 4: case 6: case 9: case 11:
                maxDay = 30;
                break;
            case 2:
                if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
                    maxDay = 29;
                } else {
                    maxDay = 28;
                }
                break;
            default:
                maxDay = 0;
                break;
        }
        
        if (day > maxDay) {
            printf("LOI: Thang %d/%d chi co toi da %d ngay\n", month, year, maxDay);
            continue;
        }
        
        validDate = 1;
    }
    
    char status[20];
    while (1) {
        printf("Nhap trang thai kham (Vi du: 'Tai kham', 'Theo doi'): ");
        fgets(status, sizeof(status), stdin);
        removeNewline(status);
        
        if (isStringEmpty(status)) {
            printf("LOI: Trang thai kham khong duoc de trong!\n");
        } else {
            break;
        }
    }
    
    strcpy(records[recordCount].recId, recId);
    strcpy(records[recordCount].cardId, cardId);
    strcpy(records[recordCount].date, date);
    strcpy(records[recordCount].status, status);
    
    recordCount++;
    
    patients[patientPosition].visitDays++;
    
    printf("\nGHI NHAN KHAM BENH THANH CONG!\n");
    printf("Ma ho so kham: %s\n", recId);
    printf("Benh nhan: %s\n", patients[patientPosition].name);
    printf("Ngay kham: %s\n", date);
    printf("Trang thai: %s\n", status);
    printf("So ngay kham hien tai: %d\n", patients[patientPosition].visitDays);
}

void viewMedicalHistory() {
    char cardId[10];
    int patientPosition;
    int i;
    int found = 0;
    
    printf("\n=== XEM LICH SU KHAM BENH ===\n");
    
    printf("\nDANH SACH BENH NHAN HIEN TAI:\n");
    displayAllPatients();
    
    if (patientCount == 0) {
        printf("Khong co benh nhan nao de xem lich su!\n");
        return;
    }
    
    printf("\nNhap ma ho so benh nhan: ");
    fgets(cardId, sizeof(cardId), stdin);
    removeNewline(cardId);
    
    patientPosition = findPatientPosition(cardId);
    if (patientPosition == -1) {
        printf("LOI: Khong tim thay benh nhan voi ma so: %s\n", cardId);
        return;
    }
    
    printf("\nTHONG TIN BENH NHAN:\n");
    printf("+--------+--------------------------+-------------+------------+----------+\n");
    printf("| MA SO  |          HO TEN          |   SO DT     |  CONG NO   | SO NGAY  |\n");
    printf("+--------+--------------------------+-------------+------------+----------+\n");
    printf("| %-6s | %-24s | %-11s | %10.2f | %8d |\n", 
           patients[patientPosition].cardId,
           patients[patientPosition].name,
           patients[patientPosition].phone,
           patients[patientPosition].debt,
           patients[patientPosition].visitDays);
    printf("+--------+--------------------------+-------------+------------+----------+\n");
    
    printf("\nLICH SU KHAM BENH:\n");
    printf("+----------+------------+--------------------------+\n");
    printf("| MA KHAM  |   NGAY     |       TRANG THAI         |\n");
    printf("+----------+------------+--------------------------+\n");
    
    for (i = 0; i < recordCount; i++) {
        if (strcmp(records[i].cardId, cardId) == 0) {
            printf("| %-8s | %-10s | %-24s |\n", 
                   records[i].recId,
                   records[i].date,
                   records[i].status);
            found++;
        }
    }
    
    if (found == 0) {
        printf("|          KHONG CO LICH SU KHAM BENH           |\n");
    }
    printf("+----------+------------+--------------------------+\n");
    printf("Tong so lan kham: %d\n", found);
}
