#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define FILE_NAME "test_consultations.csv"

void addNewConsultTest(const char *consultant, const char *client, const char *topic, const char *date) {
    FILE *fp = fopen(FILE_NAME, "a");
    assert(fp != NULL);
    fprintf(fp, "\"%s\",\"%s\",\"%s\",\"%s\"\n", consultant, client, topic, date);
    fclose(fp);
}

int consultExists(const char *consultant, const char *client, const char *topic, const char *date) {
    FILE *fp = fopen(FILE_NAME, "r");
    if (!fp) return 0;
    char line[512];
    char c[100], cl[100], t[100], d[50];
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

void resetTestFile() {
    FILE *fp = fopen(FILE_NAME, "w");
    if (fp) fclose(fp);
}

int main() {
    //Arrange
    resetTestFile();
    const char *consultant = "Joe";
    const char *client = "Abdul";
    const char *topic = "Business";
    const char *date = "12/12/2555";

    //Act
    addNewConsultTest(consultant, client, topic, date);

    //Assert
    assert(consultExists(consultant, client, topic, date));
    printf("✅ test_addConsult passed\n");

    return 0;
}
