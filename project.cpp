#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define MAX_PATIENT 100
#define MAX_RECORD 500

typedef struct {
    char cardId[10];
    char name[50];
    char phone[15];
    double debt;
    int visitDays;
} Patient;

typedef struct {
    char recId[20];
    char cardId[10];
    char date[20];
    char status[20];
} Record;
Patient patients[MAX_PATIENT] = {
    {"BN001", "Nguyen Van Minh",      "0912345678", 120000, 3},
    {"BN002", "Tran Thi Thu Ha",      "0987654321",  50000, 1},
    {"BN003", "Le Quang Huy",         "0909123456",      0, 5},
    {"BN004", "Pham Thi Hong Nhung",  "0911222333", 150000, 2},
    {"BN005", "Hoang Van Khoa",       "0933444555", 200000, 4},
    {"BN006", "Do Thi My Linh",       "0945566777",  80000, 2},
    {"BN007", "Vu Ngoc Anh",          "0956677888", 120000, 6},
    {"BN008", "Nguyen Thi Mai",       "0913456789",  60000, 1},
    {"BN009", "Tran Dinh Phuc",       "0988123456",  30000, 2},
    {"BN010", "Le Thi Bao Tran",      "0909345678",      0, 3},
    {"BN011", "Pham Minh Tuan",       "0912567890", 180000, 4},
    {"BN012", "Ho Thi Thanh Thao",    "0934765890",  70000, 1},
    {"BN013", "Bui Van Dat",          "0946789123",  40000, 3},
    {"BN014", "Vo Thi Ngoc Han",      "0957891234",  90000, 2},
    {"BN015", "Dang Xuan Truong",     "0968912345", 150000, 5},
    {"BN016", "Nguyen Thi Ngoc Phuong","0979123456", 110000, 2},
    {"BN017", "Phan Hoang Son",       "0919988776",  50000, 1},
    {"BN018", "Truong Thi Kim Oanh",  "0988776655",  25000, 3}
};
Record records[MAX_RECORD];
int patientCount = 18;
int recordCount = 0;
int nextRecId = 1;

int findPatientIndex(char cardId[]) {
    for (int i = 0; i < patientCount; i++) {
        if (strcmp(patients[i].cardId, cardId) == 0)
            return i;
    }
    return -1;
}
int isValidName(char s[]) {
    int hasLetter = 0;

    for (int i = 0; s[i]; i++) {
        if ((s[i] >= 'A' && s[i] <= 'Z') ||
            (s[i] >= 'a' && s[i] <= 'z'))
            hasLetter = 1;
    }
    return hasLetter;   
}

int recordExists(char cardId[], char date[]) {
    for (int i = 0; i < recordCount; i++) {
        if (strcmp(records[i].cardId, cardId) == 0 && strcmp(records[i].date, date) == 0)
            return 1;
    }
    return 0;
}

void xoa(){
	system("cls");
}
void capitalizeName(char s[]) {
    int len = strlen(s);

    for (int i = 0; i < len; i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') s[i] += 32;
    }

    if (s[0] >= 'a' && s[0] <= 'z') s[0] -= 32;

    for (int i = 1; i < len; i++) {
        if (s[i - 1] == ' ' && s[i] >= 'a' && s[i] <= 'z') {
            s[i] -= 32;
        }
    }
}

void  addPatient() {
    if (patientCount >= MAX_PATIENT) {
        printf("Danh sach benh nhan da day!\n");
        return;
    }

    Patient p;

    do {
        printf("Nhap cardId: ");
        fflush(stdin);
        gets(p.cardId);
        if (strlen(p.cardId) == 0)
            printf("cardId khong duoc rong!\n");
        else if (findPatientIndex(p.cardId) != -1) {
            printf("cardId da ton tai!\n");
            p.cardId[0] = '\0';
        }
    } while (strlen(p.cardId) == 0);

    do {
    printf("Nhap ten benh nhan: ");
    fflush(stdin);
    gets(p.name);

    if (strlen(p.name) == 0)
        printf("Ten khong duoc rong!\n");
    else if (!isValidName(p.name))
        printf("Ten khong hop le! Ten phai co chu cai, khong duoc la so.\n");

} while (strlen(p.name) == 0 || !isValidName(p.name));


	capitalizeName(p.name); 

    do {
        printf("Nhap so dien thoai: ");
        fflush(stdin);
        gets(p.phone);
        if (strlen(p.phone) == 0)
            printf("Phone khong duoc rong!\n");
        if (strlen(p.phone)<9 || strlen(p.phone)>11){
        	printf ("so dien thoai cua ban khong hop le! Hay nhap lai.\n");
		}
    } while (strlen(p.phone) == 0 || strlen(p.phone)<9 || strlen (p.phone)>11);

    do {
        printf("Nhap cong no ban dau (>0): ");
        scanf("%lf", &p.debt);
        if (p.debt <= 0)
            printf("Debt phai >0!\n");
    } while (p.debt <= 0);

    p.visitDays = 0;
    patients[patientCount++] = p;

    printf("Them benh nhan thanh cong!\n");
}

void updatePatient() {
    char id[10];
    printf("Nhap cardId can cap nhat: ");
    fflush(stdin);
    gets(id);

    int i = findPatientIndex(id);
    if (i == -1) {
        printf("Khong tim thay benh nhan! hoac da xuat vien!\n");
        return;
    } 

    Patient *p = &patients[i];

    char temp[50];

    do{
	printf("Phone (%s): ", p->phone);
    fflush(stdin);
    gets(temp);
    if (strlen(temp) > 0)
        strcpy(p->phone, temp);
     if (strlen(p->phone)<9 || strlen(p->phone)>11){
        	printf ("so dien thoai cua ban khong hop le! Hay nhap lai.\n");
		}
	}while(strlen(p->phone) == 0 || strlen(p->phone)<9 || strlen (p->phone)>11);
	printf ("cap nhap thanh cong \n");
    
}

void dischargePatient() {
    char id[10];
    printf("Nhap cardId can xuat vien: ");
    fflush(stdin);
    gets(id);

    int i = findPatientIndex(id);
    if (i == -1) {
        printf("Khong tim thay benh nhan!\n");
        return;
    }

    while (patients[i].debt > 0) {
        printf("\nBenh nhan dang con no: %.2lf VND\n", patients[i].debt);
        printf("Nhap so tien muon thanh toan (nhap 0 de huy): ");
        
        double pay;
        scanf("%lf", &pay);

        if (pay == 0) {
            printf("Da huy thanh toan. Khong xuat vien.\n");
            return;
        }

        if (pay < 0) {
            printf("So tien khong hop le!\n");
            continue;
        }

        if (pay < patients[i].debt) {
            patients[i].debt -= pay;
            printf("Da thanh toan %.2lf VND. So tien con no: %.2lf VND\n",
                   pay, patients[i].debt);
        } else {
            double extra = pay - patients[i].debt;
            printf("Da thanh toan het tien no\n");

            if (extra > 0)
                printf("Tien thua tra lai ban: %.2lf VND\n", extra);

            patients[i].debt = 0;
            break;
        }
    }

    for (int j = i; j < patientCount - 1; j++)
        patients[j] = patients[j + 1];

    patientCount--;
    printf("\nXuat vien thanh cong!\n");
}

void displayPatients() {
    if (patientCount == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    int perPage = 5;
    int page = 1;
    int totalPages = (patientCount + perPage - 1) / perPage;

    while(1){
    	xoa();
        printf("\n===================== DANH SACH BENH NHAN =====================\n");
        printf("Trang %d/%d\n", page, totalPages);

        printf("+-----+----------+------------------------------+-------------+------------+-----------+\n");
        printf("| STT | Card ID  | Ho ten                       | SDT         | Cong No    | So Ngay   |\n");
        printf("+-----+----------+------------------------------+-------------+------------+-----------+\n");
        int start = (page - 1) * perPage;
        int end = start + perPage;
        if (end > patientCount)
            end = patientCount;
        for (int i = start; i < end; i++) {
           printf("| %3d | %-8s | %-28s | %-11s | %10.2lf | %9d |\n",i + 1,patients[i].cardId,patients[i].name,patients[i].phone,patients[i].debt,patients[i].visitDays);
        }

        printf("+-----+----------+------------------------------+-------------+------------+-----------+\n");

    	int choice;
        printf("[1] Trang truoc   [2] Trang sau   [0] Thoat: ");
        scanf("%d", &choice);

        if (choice == 0) 
			break;
        if (choice == 1 && page >1) {
        		page--;
  	 		}
		if (choice == 2 && page < totalPages) {
        		page++;
    			}			
    }
}
    
void toLower(char s[]) {
    for (int i = 0; s[i]; i++) {
        if (s[i] >= 'A' && s[i] <= 'Z')
            s[i] += 32;
    }
} 

void trim(char s[]) {
    int start = 0;
    while (s[start] == ' ' || s[start] == '\t') start++;

    int end = strlen(s) - 1;
    while (end >= 0 && (s[end] == ' ' || s[end] == '\t')) end--;

    int len = end - start + 1;

    if (len <= 0) {
        s[0] = '\0';
        return;
    }

    memmove(s, s + start, len);
    s[len] = '\0';
}
int isBlank(char s[]) {
    for (int i = 0; s[i]; i++) {
        if (s[i] != ' ' && s[i] != '\t' && s[i] != '\n')
            return 0;
    }
    return 1;
}
void searchPatient() {
    char key[50];
    printf("Nhap ten can tim: ");
    fflush(stdin);
    fgets(key, sizeof(key), stdin);
    key[strcspn(key, "\n")] = 0;

    trim(key);

    if (strlen(key) == 0 || isBlank(key)) {
    printf("Chuoi tim kiem rong!\n");
    return;
	}

	if (!isValidName(key)) {
    printf("Tu khoa tim kiem khong hop le! Ten benh nhan khong duoc la  so.\n");
    return;
	}


    char keyLower[50];
    strcpy(keyLower, key);
    toLower(keyLower);

    int found = 0;
    int stt = 1;

    printf("\n===================== KET QUA TIM KIEM =====================\n");
    printf("+-----+----------+------------------------------+-------------+------------+-----------+\n");
    printf("| STT | Card ID  | Ho ten                       | SDT         | Cong No    | So Ngay   |\n");
    printf("+-----+----------+------------------------------+-------------+------------+-----------+\n");

    for (int i = 0; i < patientCount; i++) {
        char nameLower[50];
        strcpy(nameLower, patients[i].name);
        toLower(nameLower);

        if (strstr(nameLower, keyLower) != NULL) {
            printf("| %3d | %-8s | %-28s | %-11s | %10.2lf | %9d |\n",
                   stt++, patients[i].cardId, patients[i].name,
                   patients[i].phone, patients[i].debt, patients[i].visitDays);

            found = 1;
        }
    }

    printf("+-----+----------+------------------------------+-------------+------------+-----------+\n");

    if (!found)
        printf("Khong tim thay benh nhan!\n");
}



void sortPatients() {
    if (patientCount == 0) {
        printf("Danh sach rong!\n");
        return;
    }

    int type;
    printf("1. Tang dan\n2. Giam dan\nChon: ");
    scanf("%d", &type);

    for (int i = 0; i < patientCount - 1; i++) {
        for (int j = i + 1; j < patientCount; j++) {
            if ((type == 1 && patients[i].debt > patients[j].debt) || (type == 2 && patients[i].debt < patients[j].debt)) {
                Patient t = patients[i];
                patients[i] = patients[j];
                patients[j] = t;
            }
        }
    }

    printf("Sap xep xong!\n");
}

int isLeap(int y) {
    return (y % 400 == 0) || (y % 4 == 0 && y % 100 != 0);
}

int validDate(int d, int m, int y) {
    if (y < 1900 || y > 2100) return 0;
    if (m < 1 || m > 12) return 0;
    if (d < 1) return 0;

    int days[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};

    if (m == 2) {
        if (isLeap(y)) return d <= 29;
        else return d <= 28;
    }

    return d <= days[m];
}
int isValidStatus(char s[]) {
    if (strlen(s) == 0) return 0;

    int hasLetter = 0;
    int hasDigit = 0;
    int hasSpecial = 0;

    for (int i = 0; s[i]; i++) {
        if ((s[i] >= 'A' && s[i] <= 'Z') ||
            (s[i] >= 'a' && s[i] <= 'z'))
            hasLetter = 1;
        else if (s[i] >= '0' && s[i] <= '9')
            hasDigit = 1;
        else
            hasSpecial = 1;
    }

    if (hasDigit && !hasLetter && !hasSpecial) return 0;
    if (hasSpecial && !hasLetter && !hasDigit) return 0;
    if (!hasLetter) return 0;

    return 1;
}

void addRecord() {
    char id[10];
    printf("Nhap cardId: ");
    fflush(stdin);
    gets(id);

    int idx = findPatientIndex(id);
    if (idx == -1) {
        printf("Khong tim thay benh nhan co ma [%s]!\n", id);
        return;
    }

    char date[20];
    int d, m, y;

    while (1) {
        printf("Nhap ngay kham (dd/mm/yyyy): ");
        fflush(stdin);
        gets(date);

        if (sscanf(date, "%d/%d/%d", &d, &m, &y) != 3) {
            printf("Dinh dang sai! Vi du: 05/11/2024\n");
            continue;
        }

        if (!validDate(d, m, y)) {
            printf("Ngay thang nam khong hop le! Vui long nhap lai.\n");
            continue;
        }

        break;
    }

    if (recordExists(id, date)) {
        printf("Benh nhan [%s] da co lich kham vao ngay nay!\n", id);
        return;
    }

    Record r;
    sprintf(r.recId, "REC%03d", nextRecId++);

    strcpy(r.cardId, id);
    strcpy(r.date, date);

    printf("Nhap trang thai: ");
    
    int choice;
    
    printf("\nChon trang thai:\n");
    printf("[1] Tai kham\n");
    printf("[2] Theo doi\n");
    printf("[3] Khac\n");
    printf("Nhap lua chon: ");
    scanf("%d", &choice);
    fflush(stdin);

    if (choice == 1) {
        strcpy(r.status, "Tai kham");
    } 
    else if (choice == 2) {
        strcpy(r.status, "Theo doi");
    } 
    else if (choice == 3) {
        do {
            printf("Nhap trang thai (khong rong, phai co chu cai, khong duoc toan so): ");
            fflush(stdin);
            gets(r.status);

            if (!isValidStatus(r.status)) {
                printf("? Trang thai khong hop le! Vui long nhap lai.\n");
            }
        } while (!isValidStatus(r.status));
    } 
    else {
        printf("Lua chon khong hop le! Dat mac dinh 'Theo doi'.\n");
        strcpy(r.status, "Theo doi");
    }

    records[recordCount++] = r;
    patients[idx].visitDays++;

    printf("Ghi nhan lich kham thanh cong cho benh nhan [%s] vao ngay [%s]!\n", id, date);
}


void viewHistory() {
    char id[10];
    printf("Nhap cardId: ");
    fflush(stdin);
    gets(id);

   int idx = findPatientIndex(id);
    if (idx == -1) {
        printf("Khong tim thay benh nhan!\n");
        return;
    }
    printf("\n===================== LICH SU KHAM BENH =====================\n");
    printf("Benh nhan: %s - %s\n", patients[idx].cardId, patients[idx].name);

    printf("+---------+------------+--------------------------+\n");
    printf("| Id REC  | Ngay kham  | Trang thai               |\n");
    printf("+---------+------------+--------------------------+\n");

    int found = 0;
    for (int i = 0; i < recordCount; i++) {
        if (strcmp(records[i].cardId, id) == 0) {
             printf("| %-7s | %-10s | %-24s |\n",records[i].recId,records[i].date,records[i].status);
            found = 1;
        }
    }
	printf("+---------+------------+--------------------------+\n");
    if (!found)
        printf("Khong co lich su kham!\n");

}
int main() {
	xoa();
	int c;
    do {
    	printf("\n\t\t---------------menu---------------");
        printf("\n\t\t1. Tiep nhan benh nhan");
        printf("\n\t\t2. Cap nhat benh nhan");
        printf("\n\t\t3. Xuat vien");
        printf("\n\t\t4. Hien thi danh sach");
        printf("\n\t\t5. Tim kiem benh nhan theo ten");
        printf("\n\t\t6. Sap xep theo cong no");
        printf("\n\t\t7. Ghi nhan lan kham");
        printf("\n\t\t8. Xem lich su kham");
        printf("\n\t\t0. Thoat");
        printf("\n\t\t----------------------------------");
        printf("\n nhap lua chon cua ban: ");
        scanf("%d", &c);

        switch (c) {
            case 1:
            	xoa();
				addPatient(); 
				break;
            case 2:
            	xoa();
				updatePatient(); 
				break;
            case 3: 
            	xoa();
				dischargePatient(); 
				break;
            case 4:
				xoa(); 
				displayPatients(); 
				break;
            case 5:
				xoa(); 
				searchPatient(); 
				break;
            case 6:
				xoa(); 
				sortPatients(); 
				break;
            case 7:
				xoa(); 
				addRecord(); 
				break;
            case 8:
				xoa(); 
				viewHistory(); 
				break;
            case 0:
				xoa(); 
				printf("cam on ban da su dung\n"); 
				break;
            default: printf("loi: lua cho cua ban khong hop le\n");
        }
    } while (c != 0);
    return 0;
}
