#include <stdio.h>
#include <string.h>
#include <conio.h>
#include <stdlib.h>

void addNewConsult();    
void searchConsult();    
void updateConsult();    
void deleteConsult();
void showList();
void getDate(char *date) {
    int i = 0;
    int num;
    char c;

    printf("Enter Date of Consultation (dd/mm/yyyy)(0 to exit): ");

    while (i < 10) {
        c = getch();

        //รับแค่เลข
        if (c >= '0' && c <= '9') {
            date[i] = c;
            putchar(c);
            i++;

            // Insert /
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
        printf("\nInvalid date. Day must be 01-31, Month 01-12.\n");
        getDate(date); 
    } else {
        printf("\n");
    }
}
int main() {
    int select;

    printf("Feature:\n");
    printf("1 - Add New Consult\n");
    printf("2 - Search Consult\n");
    printf("3 - Update Consult\n");
    printf("4 - Delete Consult\n");
    printf("5 - Show All Consultations\n");

    printf("Enter your choice (1-5): ");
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
        default:
            printf("Invalid.\n");
	}

    return 0;
}
void addNewConsult() {
    char consultantName[100];
    char clientName[100];
    char cTopic[100];
    char cDate[50];

    printf("Enter Consultant Name(0 to exit): ");
    fgets(consultantName, sizeof(consultantName), stdin);
    if (consultantName[0] == '0' && consultantName[1] == '\n') {
        printf("Exiting.\n");
        return;}

    printf("Enter Client Name(0 to exit): ");
    fgets(clientName, sizeof(clientName), stdin);
    if (clientName[0] == '0' && clientName[1] == '\n') {
        printf("Exiting.\n");
        return;}

    printf("Enter consultation Topic(0 to exit): ");
    fgets(cTopic, sizeof(cTopic), stdin);
    if (cTopic[0] == '0' && cTopic[1] == '\n') {
        printf("Exiting.\n");
        return;}

    getDate(cDate);
    if (strcmp(cDate, "0") == 0) {
        printf("Exiting.\n");
        return;}

    consultantName[strcspn(consultantName, "\n")] = 0;
    clientName[strcspn(clientName, "\n")] = 0;
    cTopic[strcspn(cTopic, "\n")] = 0;
    cDate[strcspn(cDate, "\n")] = 0;

    printf("\nNew consultation added.\n");
    printf("Consultant: %s\n", consultantName);
    printf("Client: %s\n", clientName);
    printf("Topic: %s\n", cTopic);
    printf("Date: %s\n", cDate);

    FILE *fp = fopen("consultations.csv", "a");
    if (fp == NULL) {
        printf("Error, cant open file.\n");
        return;
    }

    fprintf(fp, "\"%s\",\"%s\",\"%s\",\"%s\"\n",
            consultantName, clientName, cTopic, cDate);

    fclose(fp);

    printf("\nNew consultation added successfully and saved to consultations.csv.\n");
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
        printf("No consultations found (consultations.csv not created yet).\n");
        return;
    }

    char keyword[100];
    printf("Enter keyword to search (or 0 to exit): ");
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = 0;

    if (strcmp(keyword, "0") == 0) {
        printf("Exiting.\n");
        fclose(fp);
        return;
    }

    if (strlen(keyword) == 0) {
        printf("Keyword cant be empty.\n");
        fclose(fp);
        return;
    }

    toUpperCase(keyword);

    char line[512];
    int count = 0, found = 0;

    printf("\n====================== SEARCH RESULTS ======================\n");
    printf("| %-4s | %-15s | %-15s | %-15s | %-10s |\n", "No.", "Consultant", "Client", "Topic", "Date");
    printf("--------------------------------------------------------------------------\n");

    while (fgets(line, sizeof(line), fp)) {
        char consultant[100], client[100], topic[100], date[50];

        if (sscanf(line, "\"%99[^\"]\",\"%99[^\"]\",\"%99[^\"]\",\"%49[^\"]\"",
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
                found = 1;
            }
        }
    }

    if (!found) {
        printf("| %-68s |\n", "No match found.");
    }

    printf("==========================================================================\n");
    fclose(fp);
}

void updateConsult() {
    FILE *fp = fopen("consultations.csv", "r");
    if (fp == NULL) {
        printf("No consultations found (consultations.csv not created yet).\n");
        return;
    }

    char keyword[100];
    printf("Enter keyword to search (or 0 to exit): ");
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = 0;

    if (strcmp(keyword, "0") == 0) {
        printf("Exiting.\n");
        fclose(fp);
        return;
    }

    if (strlen(keyword) == 0) {
        printf("Keyword cant be empty.\n");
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
        printf("| %-68s |\n", "No match found.");
        printf("==========================================================================\n");
        return;
    }

    printf("==========================================================================\n");

    int choice;
    printf("\nEnter the record you want to edit (0 to cancel): ");
    scanf("%d", &choice);
    while (getchar() != '\n');

    if (choice == 0) {
        printf("Edit cancelled.\n");
        return;
    }

    if (choice < 1 || choice > count) {
        printf("Invalid record.\n");
        return;
    }

    int index = foundIndexes[choice - 1];
    sscanf(allLines[index], "\"%99[^\"]\",\"%99[^\"]\",\"%99[^\"]\",\"%49[^\"]\"", 
           consultant, client, topic, date);

    printf("\nEditing record #%d:\n", choice);
    printf("Consultant: %s\nClient: %s\nTopic: %s\nDate: %s\n", consultant, client, topic, date);

    printf("\nต้องการแก้ส่วนไหนบ้าง\n");
    printf("1 - Consultant Name\n");
    printf("2 - Client Name\n");
    printf("3 - Topic\n");
    printf("4 - Date\n");
    printf("ใส่เลขของส่วนที่ต้องการแก้ (เช่น 1 3 4) or 0 to cancel: ");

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
        printf("Enter new Consultant Name: ");
        fgets(newConsultant, sizeof(newConsultant), stdin);
        newConsultant[strcspn(newConsultant, "\n")] = 0;
    }
    if (strstr(editChoice, "2")) {
        printf("Enter new Client Name: ");
        fgets(newClient, sizeof(newClient), stdin);
        newClient[strcspn(newClient, "\n")] = 0;
    }
    if (strstr(editChoice, "3")) {
        printf("Enter new Topic: ");
        fgets(newTopic, sizeof(newTopic), stdin);
        newTopic[strcspn(newTopic, "\n")] = 0;
    }
    if (strstr(editChoice, "4")) {
        printf("Enter new Date: ");
        fgets(newDate, sizeof(newDate), stdin);
        newDate[strcspn(newDate, "\n")] = 0;
    }

    printf("\nข้อมูลหลังแก้:\n");
    printf("Consultant: %s\nClient: %s\nTopic: %s\nDate: %s\n",
           newConsultant, newClient, newTopic, newDate);

    printf("\nยืนยันการแก้ไขข้อมูล (y to confirm): ");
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
        printf("Error editting file.\n");
        return;
    }

    for (int i = 0; i < total; i++)
        fputs(allLines[i], fp);
    fclose(fp);

    printf("\nRecord #%d successfully updated!\n", choice);}

void deleteConsult() {
    FILE *fp = fopen("consultations.csv", "r");
    if (fp == NULL) {
        printf("No consultations found (consultations.csv not created yet).\n");
        return;
    }

    char keyword[100];
    printf("Enter keyword to search(or 0 to exit): ");
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = 0;

    if (strcmp(keyword, "0") == 0) {
        printf("Exiting.\n");
        fclose(fp);
        return;
    }

    if (strlen(keyword) == 0) {
        printf("Keyword cannot be empty.\n");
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
        printf("No matching records found.\n");
        return;
    }

    int choice;
    printf("\nEnter the record to delete (0 to cancel): ");
    scanf("%d", &choice);
    getchar(); 

    if (choice == 0) {
        printf("Cancel delete\n");
        return;
    }

    if (choice < 1 || choice > found) {
        printf("Invalid record number.\n");
        return;
    }

    printf("\nAre you sure you want to delete this record? (y to confirm): ");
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
        printf("Error opening file for writing.\n");
        return;
    }

    for (int i = 0; i < total; i++) {
        if (i != delIndex)
            fputs(records[i], fp);
    }
    fclose(fp);

    printf("Record deleted.\n");
}

void showList() {
    FILE *fp = fopen("consultations.csv", "r");
    if (fp == NULL) {
        printf("No consultations found (consultations.csv not created yet).\n");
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
        printf("| %-68s |\n", "No consultations recorded yet.");
    }

    printf("==========================================================================\n");
    fclose(fp);
}
