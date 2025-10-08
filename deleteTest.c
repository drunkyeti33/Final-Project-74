#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define FILE_NAME "test_consultations.csv"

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

void addLine(const char *c, const char *cl, const char *t, const char *d) {
    FILE *fp = fopen(FILE_NAME, "a");
    assert(fp);
    fprintf(fp, "\"%s\",\"%s\",\"%s\",\"%s\"\n", c, cl, t, d);
    fclose(fp);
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

void resetTestFile() {
    FILE *fp = fopen(FILE_NAME, "w");
    if (fp) fclose(fp);
}

int main() {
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
