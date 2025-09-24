#include <stdio.h>
#include <string.h>

void addNewConsult();    
void searchConsult();    
void updateConsult();    
void deleteConsult();

int main() {
    int select;

    printf("Feature:\n");
    printf("1 - Add New Consult\n");
    printf("2 - Search Consult\n");
    printf("3 - Update Consult\n");
    printf("4 - Delete Consult\n");

    printf("Enter your choice (1-4): ");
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
        default:
            printf("Invalid.\n");
	}

    return 0;
}
void addNewConsult() {
    char consultantName[100];
    char clientName[100];
    char consultationTopic[100];
    char consultationDate[50];

    printf("Enter Consultant Name: ");
    fgets(consultantName, sizeof(consultantName), stdin);

    printf("Enter Client Name: ");
    fgets(clientName, sizeof(clientName), stdin);

    printf("Enter consultation Topic: ");
    fgets(consultationTopic, sizeof(consultationTopic), stdin);

    printf("Enter Date of Consultation (dd/mm/yyyy): ");
    fgets(consultationDate, sizeof(consultationDate), stdin);

    consultantName[strcspn(consultantName, "\n")] = 0;
    clientName[strcspn(clientName, "\n")] = 0;
    consultationTopic[strcspn(consultationTopic, "\n")] = 0;
    consultationDate[strcspn(consultationDate, "\n")] = 0;

    printf("\nNew consultation added successfully!\n");
    printf("Consultant: %s\n", consultantName);
    printf("Client: %s\n", clientName);
    printf("Topic: %s\n", consultationTopic);
    printf("Date: %s\n", consultationDate);

    FILE *fp = fopen("consultations.csv", "a");
    if (fp == NULL) {
        printf("Error, Can't open file.\n");
        return;
    }

    fprintf(fp, "\"%s\",\"%s\",\"%s\",\"%s\"\n",
            consultantName, clientName, consultationTopic, consultationDate);

    fclose(fp);

    printf("\nNew consultation added successfully and saved to consultations.csv!\n");
}
void searchConsult() {}

void updateConsult() {}

void deleteConsult() {}