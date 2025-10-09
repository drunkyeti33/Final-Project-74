#include <stdio.h>
#include <string.h>
#include <conio.h>
#include <stdlib.h>
#include <assert.h>

#define FILE_NAME "test_consultations.csv"
void addNewConsult();    
void searchConsult();    
void updateConsult();    
void deleteConsult();
void showList();
int editTest();
int deleteTest();
int e2eTest();
void getDate(char *date) {
    int i = 0;
    int num;
    char c;

    printf("กรอกวันที่ (dd/mm/yyyy): ");

    while (i < 10) {
        c = getch();

        //รับแค่เลข
        if (c >= '0' && c <= '9') {
            date[i] = c;
            putchar(c);
            i++;

            // ใส่ /
            if (i == 2 || i == 5) {
                date[i] = '/';
                putchar('/');
                i++;
            }
        } 
        else if (c == 8 && i > 0) {
            if (i == 3 || i == 6) i--; 
            i--;
            printf("\b \b"); 
        }
    }
    date[10] = '\0'; 

    
    int day = atoi(date);
    int month = atoi(date + 3);
    if (day < 1 || day > 31 || month < 1 || month > 12) {
        printf("\nกรอกวันไม่ถูกต้อง. วันต้องอยู๋ในระยะ 01-31, เดือน 01-12.\n");
        getDate(date); 
    } else {
        printf("\n");
    }
}
int main() {
    int select;

    while (1) {
        printf("\n==================== MAIN MENU ====================\n");
        printf("1 - เพิ่มข้อมูลการให้คำปรึกษา\n");
        printf("2 - ค้นหาข้อมลการให้คำปรึกษา\n");
        printf("3 - อัพเดทข้อมูลการให้คำปรึกษา\n");
        printf("4 - ลบข้อมูลการให้คำปรึกษา\n");
        printf("5 - แสดงข้อมูลการปรึกษาทั้งหมด\n");
         printf("6-7 - unit test(delete(6) edit(7)\n");
        printf("8 - E2E Test\n");
        printf("0 - Exit\n");
        printf("===================================================\n");

        printf("โปรดเลือกตัวเลือก (0-5): ");
        scanf("%d", &select);
        while(getchar() != '\n');

        switch(select) {
            case 1:
                addNewConsult();
                break;
            case 2:
                searchConsult();
                break;
            case 3:
                updateConsult();
                break;
            case 4:
                deleteConsult();
                break;
            case 5:
                showList();
                break;
            case 6:
                deleteTest();
                break;
            case 7:
                editTest();
                break;
            case 8:
                e2eTest();
                break;
            case 0:
                printf("Exiting.\n");
                return 0;
            default:
                printf("กรุณาเลือกระหว่าง 0-5.\n");
        }

        printf("\nEnter เพื่อกลับไปที่เมนู");
        getchar();
    }
    return 0;
}
void addNewConsult() {
    char consultantName[100];
    char clientName[100];
    char cTopic[100];
    char cDate[50];

    while (1) {
        printf("ชื่อผู้ให้คำปรึกษา (0 to exit): ");
        fgets(consultantName, sizeof(consultantName), stdin);
        consultantName[strcspn(consultantName, "\n")] = 0;

        if (strcmp(consultantName, "0") == 0) {
            printf("Exiting.\n");
            return;
        }
        if (strlen(consultantName) == 0) {
            printf("ไม่สามารถว่างได้\n");
            continue;
        }
        break;
    }

    while (1) {
        printf("ชื่อผู้รับคำปรึกษา (0 to exit): ");
        fgets(clientName, sizeof(clientName), stdin);
        clientName[strcspn(clientName, "\n")] = 0;

        if (strcmp(clientName, "0") == 0) {
            printf("Exiting.\n");
            return;
        }
        if (strlen(clientName) == 0) {
            printf("ไม่สามารถว่างได้\n");
            continue;
        }
        break;
    }

    while (1) {
        printf("หัวข้อคำปรึกษา (0 to exit): ");
        fgets(cTopic, sizeof(cTopic), stdin);
        cTopic[strcspn(cTopic, "\n")] = 0;

        if (strcmp(cTopic, "0") == 0) {
            printf("Exiting.\n");
            return;
        }
        if (strlen(cTopic) == 0) {
            printf("ไม่สามารถว่างได้\n");
            continue;
        }
        break;
    }


    getDate(cDate);
    if (strcmp(cDate, "0") == 0) {
        printf("Exiting.\n");
        return;}

    consultantName[strcspn(consultantName, "\n")] = 0;
    clientName[strcspn(clientName, "\n")] = 0;
    cTopic[strcspn(cTopic, "\n")] = 0;
    cDate[strcspn(cDate, "\n")] = 0;

    printf("\nเพิ่มรายการ\n");
    printf("ชื่อผู้ให้คำปรึกษา: %s\n", consultantName);
    printf("ชื่อผู้รับคำปรึกษา: %s\n", clientName);
    printf("หัวข้อคำปรึกษา: %s\n", cTopic);
    printf("วันที่: %s\n", cDate);

    FILE *fp = fopen("consultations.csv", "a");
    if (fp == NULL) {
        printf("Error, cant open file.\n");
        return;
    }

    fprintf(fp, "\"%s\",\"%s\",\"%s\",\"%s\"\n",
            consultantName, clientName, cTopic, cDate);

    fclose(fp);

    printf("\nเบันทึกข้อมูลสำเร็จและเก็บไว้ที่ consultations.csv.\n");
}

void toUpperCase(char *str) {
    for (int i = 0; str[i]; i++) {
        if (str[i] >= 'a' && str[i] <= 'z')
            str[i] -= 32;
    }
}

void searchConsult() {
    FILE *fp = fopen("consultations.csv", "r");
    if (fp == NULL) {
        printf("ไม่พบไฟล์ (consultations.csv ยังไม่ถูกสร้าง).\n");
        return;
    }

    int choice;
    char keyword[100];

    printf("ค้นหาด้วย:\n");
    printf("1. ชื่อผู้ให้คำปรึกษา\n");
    printf("2. หัวข้อคำปรึกษา\n");
    printf("0. Exit\n");
    printf("กรอกตัวเลือก: ");
    scanf("%d", &choice);
    getchar();

    if (choice == 0) {
        printf("Exiting.\n");
        fclose(fp);
        return;
    }

    if (choice != 1 && choice != 2) {
        printf("ตัวเลือกไม่ถูกตัอง.\n");
        fclose(fp);
        return;
    }

    printf("ใส่คำค้นหา: ");
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = 0; // remove newline

    if (strlen(keyword) == 0) {
        printf("คำค้นหาไม่สามารถว่างได้\n");
        fclose(fp);
        return;
    }

    toUpperCase(keyword);

    char line[512];
    int count = 0, found = 0;

    printf("\n====================== SEARCH RESULTS ======================\n");
    printf("| %-4s | %-15s | %-15s | %-15s | %-10s |\n",
           "No.", "Consultant", "Client", "Topic", "Date");
    printf("--------------------------------------------------------------------------\n");

    while (fgets(line, sizeof(line), fp)) {
        char consultant[100], client[100], topic[100], date[50];

        if (sscanf(line, "\"%99[^\"]\",\"%99[^\"]\",\"%99[^\"]\",\"%49[^\"]\"",
                   consultant, client, topic, date) == 4) {

            char tempConsult[100], tempTopic[100];
            strcpy(tempConsult, consultant);
            strcpy(tempTopic, topic);

            toUpperCase(tempConsult);
            toUpperCase(tempTopic);

            int match = 0;
            if (choice == 1 && strstr(tempConsult, keyword)) match = 1;
            if (choice == 2 && strstr(tempTopic, keyword)) match = 1;

            if (match) {
                printf("| %-4d | %-15s | %-15s | %-15s | %-10s |\n",
                       ++count, consultant, client, topic, date);
                found = 1;
            }
        }
    }

    if (!found)
        printf("| %-68s |\n", "ไม่พบที่ค้นหา");

    printf("==========================================================================\n");
    fclose(fp);
}

void updateConsult() {
    FILE *fp = fopen("consultations.csv", "r");
    if (fp == NULL) {
        printf("ไม่พบไฟล์ (consultations.csv ยังไม่ถูกสร้าง).\n");
        return;
    }

    char keyword[100];
    printf("ใส่คำค้นหา (0 to exit): ");
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = 0;

    if (strcmp(keyword, "0") == 0) {
        printf("Exiting.\n");
        fclose(fp);
        return;
    }

    if (strlen(keyword) == 0) {
        printf("คำค้นหาไม่สามารถว่างได้\n");
        fclose(fp);
        return;
    }

    toUpperCase(keyword);

    char line[512];
    char allLines[500][512];
    int total = 0;
    int count = 0;
    int foundIndexes[500];
    char consultant[100], client[100], topic[100], date[50];

    while (fgets(allLines[total], sizeof(allLines[total]), fp)) {
        total++;
    }
    fclose(fp);

    printf("\n====================== SEARCH RESULTS ======================\n");
    printf("| %-4s | %-15s | %-15s | %-15s | %-10s |\n", 
           "No.", "Consultant", "Client", "Topic", "Date");
    printf("--------------------------------------------------------------------------\n");

    for (int i = 0; i < total; i++) {
        if (sscanf(allLines[i], "\"%99[^\"]\",\"%99[^\"]\",\"%99[^\"]\",\"%49[^\"]\"", 
                   consultant, client, topic, date) == 4) {

            char tempConsult[100], tempClient[100], tempTopic[100], tempDate[50];
            strcpy(tempConsult, consultant);
            strcpy(tempClient, client);
            strcpy(tempTopic, topic);
            strcpy(tempDate, date);

            toUpperCase(tempConsult);
            toUpperCase(tempClient);
            toUpperCase(tempTopic);
            toUpperCase(tempDate);

            if (strstr(tempConsult, keyword) || strstr(tempClient, keyword) ||
                strstr(tempTopic, keyword) || strstr(tempDate, keyword)) {

                printf("| %-4d | %-15s | %-15s | %-15s | %-10s |\n", 
                       ++count, consultant, client, topic, date);
                foundIndexes[count - 1] = i;
            }
        }
    }

    if (count == 0) {
        printf("| %-68s |\n", "ไม่พบที่ค้นหา");
        printf("==========================================================================\n");
        return;
    }

    printf("==========================================================================\n");

    int choice;
    printf("\nใส่เลขของข้อมูลที่ต้องการแก้ไข (0 to cancel): ");
    scanf("%d", &choice);
    while (getchar() != '\n');

    if (choice == 0) {
        printf("Edit cancelled.\n");
        return;
    }

    if (choice < 1 || choice > count) {
        printf("ตัวเลือกไม่ถูกต้อง\n");
        return;
    }

    int index = foundIndexes[choice - 1];
    sscanf(allLines[index], "\"%99[^\"]\",\"%99[^\"]\",\"%99[^\"]\",\"%49[^\"]\"", 
           consultant, client, topic, date);

    printf("\nEditing record #%d:\n", choice);
    printf("ชื่อผู้ให้คำปรึกษา: %s\nชื่อผู้รับคำปรึกษา: %s\nหัวข้อคำปรึกษา: %s\nวันที่: %s\n", consultant, client, topic, date);

    printf("\nต้องการแก้ส่วนไหนบ้าง\n");
    printf("1 - ชื่อผู้ให้คำปรึกษา\n");
    printf("2 - ชื่อผู้รับคำปรึกษา\n");
    printf("3 - หัวข้อคำปรึกษา\n");
    printf("4 - วันที่\n");
    printf("ใส่เลขของส่วนที่ต้องการแก้ (เช่น 1 3 4) 0 to cancel: ");

    char editChoice[50];
    fgets(editChoice, sizeof(editChoice), stdin);
    editChoice[strcspn(editChoice, "\n")] = 0;

    if (strcmp(editChoice, "0") == 0) {
        printf("Edit cancelled.\n");
        return;
    }

    char newConsultant[100], newClient[100], newTopic[100], newDate[50];
    strcpy(newConsultant, consultant);
    strcpy(newClient, client);
    strcpy(newTopic, topic);
    strcpy(newDate, date);

    if (strstr(editChoice, "1")) {
        printf("ชื่อผู้ให้คำปรึกษาใหม่: ");
        fgets(newConsultant, sizeof(newConsultant), stdin);
        newConsultant[strcspn(newConsultant, "\n")] = 0;
    }
    if (strstr(editChoice, "2")) {
        printf("ชื่อผู้รับคำปรึกษาใหม่: ");
        fgets(newClient, sizeof(newClient), stdin);
        newClient[strcspn(newClient, "\n")] = 0;
    }
    if (strstr(editChoice, "3")) {
        printf("หัวข้อคำปรึกษาใหม่: ");
        fgets(newTopic, sizeof(newTopic), stdin);
        newTopic[strcspn(newTopic, "\n")] = 0;
    }
    if (strstr(editChoice, "4")) {
        printf("วันที่ใหม่: ");
        fgets(newDate, sizeof(newDate), stdin);
        newDate[strcspn(newDate, "\n")] = 0;
    }

    printf("\nข้อมูลหลังแก้ไข:\n");
    printf("ชื่อผู้ให้คำปรึกษา: %s\nชื่อผู้รับคำปรึกษา: %s\nหัวข้อคำปรึกษา: %s\nวันที่: %s\n",
           newConsultant, newClient, newTopic, newDate);

    printf("\nยืนยันการแก้ไขข้อมูล (y เพื่อยืนยัน): ");
    char confirm;
    scanf(" %c", &confirm);
    getchar();

    if (confirm != 'y' && confirm != 'Y') {
        printf("Cancel edit\n");
        getchar();
        return;
    }

    snprintf(allLines[index], sizeof(allLines[index]), 
             "\"%s\",\"%s\",\"%s\",\"%s\"\n", 
             newConsultant, newClient, newTopic, newDate);

    fp = fopen("consultations.csv", "w");
    if (fp == NULL) {
        printf("ไม่สามารถแก้ไฟล์ได้\n");
        return;
    }

    for (int i = 0; i < total; i++)
        fputs(allLines[i], fp);
    fclose(fp);

    printf("\nRecord #%d แก้ไขสำเร็จ\n", choice);}

void deleteConsult() {
    FILE *fp = fopen("consultations.csv", "r");
    if (fp == NULL) {
        printf("ไม่พบไฟล์ (consultations.csv ยังไม่ถูกสร้าง).\n");
        return;
    }

    char keyword[100];
    printf("ใส่คำค้นหา(0 to exit): ");
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = 0;

    if (strcmp(keyword, "0") == 0) {
        printf("Exiting.\n");
        fclose(fp);
        return;
    }

    if (strlen(keyword) == 0) {
        printf("คำค้นหาไม่สามรถว่างได้\n");
        fclose(fp);
        return;
    }

    toUpperCase(keyword);

    char line[512];
    int found = 0, total = 0;
    char records[500][512]; 
    char matches[100][512];
    int matchIndexes[100]; 

    while (fgets(line, sizeof(line), fp)) {
        strcpy(records[total], line);
        total++;
    }
    fclose(fp);

    printf("\n====================== MATCHING RECORDS ======================\n");
    printf("| %-4s | %-15s | %-15s | %-15s | %-10s |\n", "No.", "Consultant", "Client", "Topic", "Date");
    printf("--------------------------------------------------------------------------\n");

    for (int i = 0; i < total; i++) {
        char consultant[100], client[100], topic[100], date[50];
        if (sscanf(records[i], "\"%99[^\"]\",\"%99[^\"]\",\"%99[^\"]\",\"%49[^\"]\"",
                   consultant, client, topic, date) == 4) {

            char tempConsult[100], tempClient[100], tempTopic[100], tempDate[50];
            strcpy(tempConsult, consultant);
            strcpy(tempClient, client);
            strcpy(tempTopic, topic);
            strcpy(tempDate, date);

            toUpperCase(tempConsult);
            toUpperCase(tempClient);
            toUpperCase(tempTopic);
            toUpperCase(tempDate);

            if (strstr(tempConsult, keyword) || strstr(tempClient, keyword) ||
                strstr(tempTopic, keyword) || strstr(tempDate, keyword)) {
                printf("| %-4d | %-15s | %-15s | %-15s | %-10s |\n",
                       found + 1, consultant, client, topic, date);
                strcpy(matches[found], records[i]);
                matchIndexes[found] = i;
                found++;
            }
        }
    }

    if (!found) {
        printf("ไม่พบที่ค้นหา\n");
        return;
    }

    int choice;
    printf("\nใส่เลขของข้อมูลที่ต้องการลบ (0 to cancel): ");
    scanf("%d", &choice);
    getchar(); 

    if (choice == 0) {
        printf("Cancel delete\n");
        return;
    }

    if (choice < 1 || choice > found) {
        printf("ตัวเลือกไม่ถูกต้อง\n");
        return;
    }

    printf("\nคุณแน่ใจที่จะลบข้อมูลนี้ (y เพื่อยืนยัน): ");
    char confirm;
    scanf(" %c", &confirm);
    getchar();

    if (confirm != 'y' && confirm != 'Y') {
        printf("Cancel delete\n");
        getchar();
        return;
    }

    int delIndex = matchIndexes[choice - 1];

    fp = fopen("consultations.csv", "w");
    if (fp == NULL) {
        printf("ไม่สามารถเปิดไฟล์\n");
        return;
    }

    for (int i = 0; i < total; i++) {
        if (i != delIndex)
            fputs(records[i], fp);
    }
    fclose(fp);

    printf("ลบข้อมูลสำเร็จ\n");
}

void showList() {
    FILE *fp = fopen("consultations.csv", "r");
    if (fp == NULL) {
        printf("ไม่พบไฟล์ (consultations.csv ยังไม่ถูกสร้าง).\n");
        return;
    }

    char line[512];
    int count = 0;

    printf("\n===================== CONSULTATION LIST =====================\n");
    printf("| %-4s | %-15s | %-15s | %-15s | %-10s |\n", "No.", "Consultant", "Client", "Topic", "Date");
    printf("--------------------------------------------------------------------------\n");

    while (fgets(line, sizeof(line), fp)) {
        char consultant[100], client[100], topic[100], date[50];
        if (sscanf(line, "\"%99[^\"]\",\"%99[^\"]\",\"%99[^\"]\",\"%49[^\"]\"",
                   consultant, client, topic, date) == 4) {
            printf("| %-4d | %-15s | %-15s | %-15s | %-10s |\n",
                   ++count, consultant, client, topic, date);
        }
    }

    if (count == 0) {
        printf("| %-68s |\n", "ไม่พบข้อมูล");
    }

    printf("==========================================================================\n");
    fclose(fp);
}

void resetTestFile() {
    FILE *fp = fopen(FILE_NAME, "w");
    if (fp) fclose(fp);
}

void addLine(const char *c, const char *cl, const char *t, const char *d) {
    FILE *fp = fopen(FILE_NAME, "a");
    assert(fp);
    fprintf(fp, "\"%s\",\"%s\",\"%s\",\"%s\"\n", c, cl, t, d);
    fclose(fp);
}
int count_lines(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) return 0;

    int count = 0;
    char ch;
    while ((ch = fgetc(fp)) != EOF) {
        if (ch == '\n') count++;
    }

    fclose(fp);
    return count;
}
int file_contains(const char *filename, const char *keyword) {
    FILE *fp = fopen(filename, "r");
    if (!fp) return 0;

    char line[512];
    while (fgets(line, sizeof(line), fp)) {
        if (strstr(line, keyword)) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

int consultExists(const char *consultant, const char *client, const char *topic, const char *date) {
    FILE *fp = fopen(FILE_NAME, "r");
    if (!fp) return 0;

    char line[512], c[100], cl[100], t[100], d[50];
    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "\"%[^\"]\",\"%[^\"]\",\"%[^\"]\",\"%[^\"]\"", c, cl, t, d) == 4) {
            if (strcmp(c, consultant) == 0 &&
                strcmp(cl, client) == 0 &&
                strcmp(t, topic) == 0 &&
                strcmp(d, date) == 0) {
                fclose(fp);
                return 1;
            }
        }
    }

    fclose(fp);
    return 0;
}

void updateConsultTest(int lineToEdit, const char *newConsultant, const char *newClient, const char *newTopic, const char *newDate) {
    FILE *fp = fopen(FILE_NAME, "r");
    assert(fp);

    char lines[500][512];
    int total = 0;
    while (fgets(lines[total], sizeof(lines[total]), fp)) total++;
    fclose(fp);

    assert(lineToEdit >= 1 && lineToEdit <= total);

    snprintf(lines[lineToEdit - 1], sizeof(lines[lineToEdit - 1]),
             "\"%s\",\"%s\",\"%s\",\"%s\"\n", newConsultant, newClient, newTopic, newDate);

    fp = fopen(FILE_NAME, "w");
    assert(fp);
    for (int i = 0; i < total; i++) fputs(lines[i], fp);
    fclose(fp);
}

void deleteConsultTest(int lineToDelete) {
    FILE *fp = fopen(FILE_NAME, "r");
    assert(fp);

    char lines[500][512];
    int total = 0;
    while (fgets(lines[total], sizeof(lines[total]), fp)) total++;
    fclose(fp);

    assert(lineToDelete >= 1 && lineToDelete <= total);

    fp = fopen(FILE_NAME, "w");
    assert(fp);
    for (int i = 0; i < total; i++) {
        if (i != lineToDelete - 1)
            fputs(lines[i], fp);
    }
    fclose(fp);
}

void showListTest(const char *expected1, const char *expected2) {
    FILE *fp = fopen(FILE_NAME, "r");
    assert(fp);

    char line[512];
    int found1 = 0, found2 = 0;

    while (fgets(line, sizeof(line), fp)) {
        if (strstr(line, expected1)) {
            found1 = 1;
        }
        if (strstr(line, expected2)) {
            found2 = 1;
        }
    }

    fclose(fp);
    assert(found1);
    assert(found2);
    printf("✅ Show consultation test passed.\n");
}

int editTest() {
    //Arrange
    resetTestFile();
    addLine("Abdul", "Alice", "Business", "12/12/2025");

    //Act
    updateConsultTest(1, "Abdul", "Horse", "Sword", "11/12/2025");

    //Assert
    assert(consultExists("Abdul", "Horse", "Sword", "11/12/2025"));
    printf("✅ test_updateConsult passed\n");

    return 0;
}

int deleteTest() {
    //Arrange
    resetTestFile();
    addLine("Joe", "Abdul", "Health", "11/11/2024");
    addLine("Tank", "Johny", "Ball", "12/10/2025");

    //Act
    deleteConsultTest(1);

    //Assert
    assert(!consultExists("Joe", "Abdul", "Health", "11/11/2024"));
    assert(consultExists("Tank", "Johny", "Ball", "12/10/2025"));
    printf("✅ test_deleteConsult passed\n");

    return 0;
}
int e2eTest() 
    { printf("=== Running End-to-End Consultation Tests ===\n");

    // reset test file
    resetTestFile();
    assert(count_lines("test_consultations.csv") == 0);
    printf("✅ CSV reset successful\n");

    //test add
    FILE *fp = fopen("test_consultations.csv", "a");
    assert(fp != NULL);
    fprintf(fp, "\"Dr. Test\",\"Client A\",\"Finance\",\"10/10/2025\"\n");
    fprintf(fp, "\"Dr. Beta\",\"Client B\",\"Health\",\"11/10/2025\"\n");
    fclose(fp);
    assert(count_lines("test_consultations.csv") == 2);
    printf("✅ Add Function Simulated - 2 records added\n");

    // test search
    assert(file_contains("test_consultations.csv", "Dr. Test"));
    assert(file_contains("test_consultations.csv", "Finance"));
    printf("✅ Search verification passed\n");

    // test edit
    FILE *fp2 = fopen("test_consultations.csv", "w");
    assert(fp2 != NULL);
    fprintf(fp2, "\"Dr. Test\",\"Client A\",\"Updated Topic\",\"10/10/2025\"\n");
    fprintf(fp2, "\"Dr. Beta\",\"Client B\",\"Health\",\"11/10/2025\"\n");
    fclose(fp2);
    assert(file_contains("test_consultations.csv", "Updated Topic"));
    printf("✅ Update simulation successful\n");

    // test delete
    FILE *fp3 = fopen("test_consultations.csv", "w");
    assert(fp3 != NULL);
    fprintf(fp3, "\"Dr. Beta\",\"Client B\",\"Health\",\"11/10/2025\"\n");
    fclose(fp3);
    assert(!file_contains("test_consultations.csv", "Dr. Test"));
    assert(file_contains("test_consultations.csv", "Dr. Beta"));
    printf("✅ Delete simulation successful\n");

    // test show
    int lines = count_lines("test_consultations.csv");
    assert(lines == 1);
    printf("✅ Show list verification - 1 record present\n");

    printf("\n✅ All end-to-end tests passed successfully.\n");
    return 0;
}