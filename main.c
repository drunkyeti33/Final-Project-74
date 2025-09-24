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
    char consultingTopic[100];
    char consultDate[50];

    printf("Enter Consultant Name: ");
    fgets(consultantName, sizeof(consultantName), stdin);

    printf("Enter Client Name: ");
    fgets(clientName, sizeof(clientName), stdin);

    printf("Enter Consulting Topic: ");
    fgets(consultingTopic, sizeof(consultingTopic), stdin);

    printf("Enter Date of Consultation (dd/mm/yyyy): ");
    fgets(consultDate, sizeof(consultDate), stdin);

    consultantName[strcspn(consultantName, "\n")] = 0;
    clientName[strcspn(clientName, "\n")] = 0;
    consultingTopic[strcspn(consultingTopic, "\n")] = 0;
    consultDate[strcspn(consultDate, "\n")] = 0;

    printf("\nNew consultation added successfully!\n");
    printf("Consultant: %s\n", consultantName);
    printf("Client: %s\n", clientName);
    printf("Topic: %s\n", consultingTopic);
    printf("Date: %s\n", consultDate);
}
void searchConsult() {}

void updateConsult() {}

void deleteConsult() {}