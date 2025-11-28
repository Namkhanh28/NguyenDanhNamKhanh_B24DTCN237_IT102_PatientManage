#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_PATIENTS 100
#define MAX_RECORDS 500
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
} HistoryRecord;


void safeInput(char *str, int size) {
    fgets(str, size, stdin);
    str[strcspn(str, "\n")] = '\0';
}

void normalizeName(char *name) {
    int capitalizeNext = 1;
    for (int i = 0; name[i] != '\0'; i++) {
        if (name[i] == ' ') {
            capitalizeNext = 1;
        } else {
            if (capitalizeNext && name[i] >= 'a' && name[i] <= 'z')
                name[i] -= 32;
            if (!capitalizeNext && name[i] >= 'A' && name[i] <= 'Z')
                name[i] += 32;
            capitalizeNext = 0;
        }
    }
}

int isLeapYear(int year){
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}
int validateDate(int day,int month,int year){
    if(year<1){
    	 return 0;
	} 
	 
    if(month <1 || month>12){
    	return 0;
	}
    int daysInMonth[]={31,28,31,30,31,30,31,31,30,31,30,31};
    if(month==2 && isLeapYear(year)) daysInMonth[1]=29;
    if(day<1 || day>daysInMonth[month-1]){
    	return 0;
	}
	
    return 1;
}
void inputValidDate(int *day,int *month,int *year){
    while(1){
        printf("Nhap ngay: "); 
		scanf("%d", day);
        printf("Nhap thang: "); 
		scanf("%d", month);
        printf("Nhap nam: "); 
		scanf("%d", year); getchar();
        if(validateDate(*day,*month,*year)) 
		break;
        printf("Ngay/thang/nam khong hop le! Nhap lai.\n");
    }
}


int findPatientByCardId(Patient list[], int length, char *id) {
    for (int i = 0; i < length; i++) {
        if (strcmp(list[i].cardId, id) == 0)
            return i;
    }
    return -1;
}

int findPatientByName(Patient list[], int length) {
    if (length == 0) {
        printf("Danh sach rong! Khong the tim kiem.\n");
        return 1;
    }

    char keyword[30];
    printf("Hay nhap ten cua benh nhan: ");
    safeInput(keyword, sizeof(keyword));

    if (strlen(keyword) == 0) {
        printf("Loi: Ten tim kiem khong duoc de trong!\n");
        return 1;
    }

    char keywordLower[30];
    strcpy(keywordLower, keyword);
    for (int i = 0; keywordLower[i]; i++) {
        if (keywordLower[i] >= 'A' && keywordLower[i] <= 'Z')
            keywordLower[i] += 32;
    }

    printf("\n--- Ket qua tim kiem voi tu khoa \"%s\" ---\n", keyword);

    int found = 0;

    for (int i = 0; i < length; i++) {
        char nameLower[50];
        strcpy(nameLower, list[i].name);

        for (int j = 0; nameLower[j]; j++) {
            if (nameLower[j] >= 'A' && nameLower[j] <= 'Z')
                nameLower[j] += 32;
        }

        if (strstr(nameLower, keywordLower) != NULL) {
        	printf("+------+---------------------------+--------------+--------------------------------+------------------+\n");
            printf("| STT  | Ten                       | Card ID      | So dien thoai                  | Cong no          |\n");
            printf("+------+---------------------------+--------------+--------------------------------+------------------+\n");
            printf("| %-4d | %-25s | %-12s | %-30s | %-16.2lf |\n",
               i + 1,
               list[i].name,
               list[i].cardId,
               list[i].phone,
               list[i].debt);
            printf("+------+---------------------------+--------------+--------------------------------+------------------+\n"); 
            found = 1;
        }
    }

    if (!found) {
        printf("Khong tim thay benh nhan nao phu hop.\n");
    }

    return found;
}


int addPatient(Patient list[], int *length) {
    if (*length >= MAX_PATIENTS) {
        printf("Danh sach benh nhan da day!\n");
        return 0;
    }
    Patient newPt;

    while (1) {
        printf("Nhap ma ho so (cardId): ");
        safeInput(newPt.cardId, sizeof(newPt.cardId));
        if (strlen(newPt.cardId) == 0) {
            printf("CardID khong duoc de trong!\n");
            continue;
        }
        if (findPatientByCardId(list, *length, newPt.cardId) != -1) {
            printf("CardID da ton tai!\n");
            continue;
        }
        break;
    }

    while (1) {
        printf("Nhap ten benh nhan: ");
        safeInput(newPt.name, sizeof(newPt.name));
        if (strlen(newPt.name) == 0) {
            printf("Ten khong duoc de trong!\n");
            continue;
        }
        normalizeName(newPt.name);
        break;
    }

    while (1) {
        printf("Nhap so dien thoai: ");
        safeInput(newPt.phone, sizeof(newPt.phone));

        int valid = 1;
        if (strlen(newPt.phone) < 9)
            valid = 0;

        for (int i = 0; newPt.phone[i] != '\0'; i++) {
            if (newPt.phone[i] < '0' || newPt.phone[i] > '9') {
                valid = 0;
                break;
            }
        }

        if (!valid) {
            printf("SDT khong hop le! Phai tu 9 so tro len.\n");
            continue;
        }
        break;
    }

   while (1) {
    char temp[20];
    printf("Nhap cong no ban dau: ");
    safeInput(temp, sizeof(temp));
    if (scanf(temp, "%lf", &newPt.debt) != 1 || newPt.debt < 0) {
        printf("Cong no phai la so >= 0!\n");
        continue;
    }
    break;
}
    newPt.visitDays = 0;

    list[*length] = newPt;
    (*length)++;
    printf("Them benh nhan thanh cong!\n");
    return 1;
}

void displayPatients(Patient list[], int length) {
    if (length == 0) {
        printf("Danh sach rong!\n");
        return;
    }
    system("cls");
    printf("\n===== DANH SACH BENH NHAN (FULL) =====\n");
    printf("+------+---------------------------+--------------+--------------------------------+------------------+\n");
    printf("| STT  | Ten                       | Card ID      | So dien thoai                  | Cong no          |\n");
    printf("+------+---------------------------+--------------+--------------------------------+------------------+\n");

    for (int i = 0; i < length; i++) {
        printf("| %-4d | %-25s | %-12s | %-30s | %-16.2lf |\n",
               i + 1,
               list[i].name,
               list[i].cardId,
               list[i].phone,
               list[i].debt);
        printf("+------+---------------------------+--------------+--------------------------------+------------------+\n");       
    }

    printf("+------+---------------------------+--------------+--------------------------------+------------------+\n");

    
    char choosePaging;
    printf("\nBan co muon xem theo tung trang (Y/N)? ");
    scanf(" %c", &choosePaging);   
    getchar();

    if (choosePaging == 'N' || choosePaging == 'n') {
        return;   
    }
    int perPage = 5;
    int totalPages = (length + perPage - 1) / perPage;
    int page;
     system("cls");
    while (1) {
        printf("\n===== DANH SACH BENH NHAN (Co %d trang) =====\n", totalPages);
        printf("Nhap so trang muon xem (1 - %d), nhap 0 de thoat: ", totalPages);
        scanf("%d", &page);
        getchar();

        if (page == 0) {
        	system("cls");
            //printf("Thoat phan trang.\n");
            return;
        }

        if (page < 1 || page > totalPages) {
            printf("Trang khong hop le!\n");
            continue;
        }

        int start = (page - 1) * perPage;
        int end = start + perPage;
        if (end > length) end = length;

        printf("\n===== TRANG %d/%d =====\n", page, totalPages);
        printf("+------+---------------------------+--------------+--------------------------------+------------------+\n");
        printf("| STT  | Ten                       | Card ID      | So dien thoai                  | Cong no          |\n");
        printf("+------+---------------------------+--------------+--------------------------------+------------------+\n");

        for (int i = start; i < end; i++) {
            printf("| %-4d | %-25s | %-12s | %-30s | %-16.2lf |\n",
                   i + 1,
                   list[i].name,
                   list[i].cardId,
                   list[i].phone,
                   list[i].debt);
         printf("+------+---------------------------+--------------+--------------------------------+------------------+\n");
        }

        printf("+------+---------------------------+--------------+--------------------------------+------------------+\n");
    }
}


int searchPatient(Patient list[], int length) {
    char id[10];
    printf("Nhap CardID can tim: ");
    safeInput(id, sizeof(id));
    int index = findPatientByCardId(list, length, id);

    if (index == -1) {
        printf("Khong tim thay benh nhan!\n");
        return -1;
    }


    printf("Tim thay benh nhan:\n\n");

    printf("+------+---------------------------+--------------+--------------------------------+------------------+\n");
    printf("| STT  | Ten                       | Card ID      | So dien thoai                  | Cong no          |\n");
    printf("+------+---------------------------+--------------+--------------------------------+------------------+\n");

    printf("| %-4d | %-25s | %-12s | %-30s | %-16.2lf |\n",
           index + 1,
           list[index].name,
           list[index].cardId,
           list[index].phone,
           list[index].debt);

    printf("+------+---------------------------+--------------+--------------------------------+------------------+\n");

    return index;
}

void updatePatient(Patient list[], int length) {
    if (length == 0) {
        printf("Danh sach rong! Khong the cap nhat.\n");
        return;
    }

    char id[10];
    printf("Nhap CardID can cap nhat: ");
    safeInput(id, sizeof(id));

    int index = findPatientByCardId(list, length, id);
    if (index == -1) {
        printf("Khong tim thay benh nhan!\n");
        return;
    }

    if (strlen(list[index].phone) == 0) {
        printf("Benh nhan da xuat vien! Khong the cap nhat.\n");
        return;
    }

    char newPhone[15];
    while (1) {
        printf("Nhap SDT moi: ");
        safeInput(newPhone, sizeof(newPhone));

        int valid = 1;
        if (strlen(newPhone) < 9)
            valid = 0;

        for (int i = 0; newPhone[i] != '\0'; i++) {
            if (newPhone[i] < '0' || newPhone[i] > '9') {
                valid = 0;
                break;
            }
        }

        if (!valid) {
            printf("SDT khong hop le! Phai tu 9 so tro len.\n");
            continue;
        }
        break;
    }

    strcpy(list[index].phone, newPhone);
    printf("Cap nhat thanh cong!\n");
}



void dischargePatient(Patient list[], int *length) {
    if (*length == 0) {
        printf("Danh sach rong! Khong co benh nhan de xuat vien.\n");
        return;
    }

    char id[10];
    while (1) {
        printf("Nhap CardID can xuat vien: ");
        safeInput(id, sizeof(id));
        if (strlen(id) == 0) {
            printf("CardID khong duoc de trong!\n");
            continue;
        }
        break;
    }

    int index = findPatientByCardId(list, *length, id);
    if (index == -1) {
        printf("KHONG TIM THAY THONG TIN BENH NHAN!\n");
        return;
    }

    if (list[index].debt > 0) {
        printf("Benh nhan con cong no %.2lf! Khong the xuat vien.\n", list[index].debt);
        return;
    }

    char confirm;
    printf("Ban co muon xuat vien cho benh nhan nay? (Y/N): ");
    scanf(" %c", &confirm);
    getchar();
    if (confirm != 'Y' && confirm != 'y') {
        printf("Da huy thao tac xuat vien.\n");
        return;
    }

    for (int i = index; i < (*length) - 1; i++) {
        list[i] = list[i + 1];
    }
    (*length)--;

    printf("BENH NHAN XUAT VIEN THANH CONG!\n");

    if (*length > 0) {
        printf("\n===== DANH SACH BENH NHAN HIEN TAI =====\n");
        printf("+------+---------------------------+--------------+--------------------------------+------------------+\n");
        printf("| STT  | Ten                       | Card ID      | So dien thoai                  | Cong no          |\n");
        printf("+------+---------------------------+--------------+--------------------------------+------------------+\n");
        for (int i = 0; i < *length; i++) {
            printf("| %-4d | %-25s | %-12s | %-30s | %-16.2lf |\n",
                   i + 1,
                   list[i].name,
                   list[i].cardId,
                   list[i].phone,
                   list[i].debt);
            printf("+------+---------------------------+--------------+--------------------------------+------------------+\n");
        }
    } else {
        printf("Danh sach benh nhan hien tai rong!\n");
    }
}

void sortPatientsByDebt(Patient list[], int length, int type) {
    for (int i = 0; i < length - 1; i++) {
        for (int j = i + 1; j < length; j++) {
            if ((type == 1 && list[i].debt > list[j].debt) ||
                (type == 2 && list[i].debt < list[j].debt)) {
                Patient tmp = list[i];
                list[i] = list[j];
                list[j] = tmp;
            }
        }
    }
    printf("\n===== DANH SACH BENH NHAN (FULL) =====\n");
    printf("+------+---------------------------+--------------+--------------------------------+------------------+\n");
    printf("| STT  | Ten                       | Card ID      | So dien thoai                  | Cong no          |\n");
    printf("+------+---------------------------+--------------+--------------------------------+------------------+\n");

    for (int i = 0; i < length; i++) {
        printf("| %-4d | %-25s | %-12s | %-30s | %-16.2lf |\n",
               i + 1,
               list[i].name,
               list[i].cardId,
               list[i].phone,
               list[i].debt);
        printf("+------+---------------------------+--------------+--------------------------------+------------------+\n");       
    }
    printf("+------+---------------------------+--------------+--------------------------------+------------------+\n");
  
}
int isDuplicateVisit(HistoryRecord records[], int length, char *cardId, char *date) {
    for (int i = 0; i < length; i++) {
        if (strcmp(records[i].cardId, cardId) == 0 &&
            strcmp(records[i].date, date) == 0) {
            return 1;   // bị trùng
        }
    }
    return 0;
}
void addHistoryRecord(Patient list[], int patientLength, HistoryRecord records[], int *recordLength){
    char cardId[10];
    printf("Nhap CardID benh nhan: ");
    safeInput(cardId,sizeof(cardId));
    if(strlen(cardId)==0){ printf("CardID khong duoc de trong!\n"); 
	    return; }

    int pIndex = findPatientByCardId(list,patientLength,cardId);
    if(pIndex==-1){ printf("KHONG TIM THAY BENH NHAN!\n"); 
	    return; }
    int day,month,year;
    inputValidDate(&day,&month,&year);
    char date[20];
    sprintf(date,"%02d/%02d/%04d",day,month,year);

    if(isDuplicateVisit(records,*recordLength,cardId,date)){
        printf("Benh nhan da co lich kham vao ngay %s!\n",date);
        return;
    }

    char status[20];
    printf("Nhap trang thai kham: ");
    safeInput(status,sizeof(status));

    HistoryRecord newR;
    printf(newR.recId,"REC%04d",*recordLength+1);
    strcpy(newR.cardId,cardId);
    strcpy(newR.date,date);
    strcpy(newR.status,status);

    records[*recordLength]=newR;
    (*recordLength)++;
    list[pIndex].visitDays++;
    printf("Them lich su kham BENH THANH CONG!\n");
}


void viewHistory(Patient list[], int patientLength,HistoryRecord records[], int recordLength){
    char cardId[10];
    printf("Nhap CardID can xem lich su: ");
    safeInput(cardId, sizeof(cardId));

    if (strlen(cardId) == 0) {
        printf("CardID khong duoc de trong!\n");
        return;
    }

    int pIndex = findPatientByCardId(list, patientLength, cardId);
    if (pIndex == -1) {
        printf("KHONG TIM THAY BENH NHAN!\n");
        return;
    }
    
 printf("\n===== LICH SU KHAM BENH CUA %s (CardID: %s) =====\n",list[pIndex].name, cardId);
    printf("+--------+--------------+----------------------+---------------------+\n");
    printf("|  STT   |   Ma ho so   |      Ngay kham       |      Trang thai     |\n");
    printf("+--------+--------------+----------------------+---------------------+\n");

    int found = 0;
    int stt = 1;

    for (int i = 0; i < recordLength; i++) {
        if (strcmp(records[i].cardId, cardId) == 0) {
            printf("| %-6d | %-12s | %-20s | %-19s |\n",
                   stt,
                   records[i].recId,
                   records[i].date,
                   records[i].status);

            stt++;
            found = 1;
        }
    }

    printf("+--------+--------------+----------------------+---------------------+\n");
    if (!found) {
        printf("Benh nhan chua co lich su kham nao!\n");
    }
}

void printMainMenu() {
    printf("-------------- Management Patient ----------\n");
    printf("1. Tiep nhan benh nhan\n");
    printf("2. Cap nhat thong tin benh nhan\n");
    printf("3. Xuat vien\n");
    printf("4. Hien thi danh sach benh nhan\n");
    printf("5. Tim kiem benh nhan\n");
    printf("6. Sap xep theo cong no\n");
    printf("7. Ghi nhan kham benh \n");
    printf("8. Xem lich su kham\n");
    printf("9. Thoat\n");
    printf("---------------------------------------------\n");
}

int main() {
	HistoryRecord recordList[200];
    int recordCount = 0;

    Patient patients[100] = {
        {"001", "Nguyen Van Anh", "0912345678", 300000, 2},
        {"002", "Tran Thi Han", "0987654321", 150000, 1},
        {"003", "Le Van C", "0901122334", 500000, 3},
        {"004", "Pham Thi D", "0933445566", 0, 1},
        {"005", "Hoang Van E", "0977889900", 700000, 5},
        {"006", "Nguyen Thi F", "0922334455", 200000, 2},
        {"007", "Bui Van G", "0944667788", 1200000, 7},
        {"008", "Do Thi H", "0911998877", 250000, 2},
        {"009", "Phan Van I", "0966885544", 0, 1},
        {"010", "Vo Thi K", "0933557799", 900000, 4}
    };

    int length = 10;
    int choice;

    while (1) {
        printMainMenu();
        printf("Chon chuc nang: ");

        if (scanf("%d", &choice) != 1) {
            printf("Vui long nhap so!\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        switch (choice) {
            case 1:
                system("cls");
                addPatient(patients, &length);
                break;

            case 2:
                system("cls");
                updatePatient(patients, length);
                break;

            case 3:
                dischargePatient(patients, &length);
                break;

            case 4:
                system("cls");
                displayPatients(patients, length);
                break;

            case 5: {
                system("cls");
                int tab;
                printf("Ban muon tim theo ten hay theo CardID?\n");
                printf("1. Tim theo ten (nhieu ket qua)\n");
                printf("2. Tim theo CardID (1 ket qua)\n");
                printf("Lua chon: ");
                scanf("%d", &tab);
                while (getchar() != '\n');
                if (tab == 1)
                    findPatientByName(patients, length);
                else if (tab == 2)
                    searchPatient(patients, length);
                else
                    printf("Lua chon khong hop le!\n");
                break;
            }

            case 6: {
                system("cls");
                int type;
                printf("1. Tang dan  2. Giam dan\nLua chon: ");
                scanf("%d", &type);
                while (getchar() != '\n');
                if (type == 1 || type == 2)
                    sortPatientsByDebt(patients, length, type);
                else
                    printf("Lua chon khong hop le!\n");
                break;
            }
            case 7:
               system("cls");
               addHistoryRecord(patients, length, recordList, &recordCount);
               break;

            case 8:
               system("cls");
               viewHistory(patients, length, recordList, recordCount);
               break;


            case 9:
            	exit(1);
                printf("Thoat chuong trinh.\n");
                break; 

            default:
                printf("Lua chon khong hop le!\n");
        }
    }
    return 0;
}
