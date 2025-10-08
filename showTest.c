#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define FILE_NAME "test_consultations.csv"

void addLine(const char *c, const char *cl, const char *t, const char *d) {
    FILE *fp = fopen(FILE_NAME, "a");
    assert(fp);
    fprintf(fp, "\"%s\",\"%s\",\"%s\",\"%s\"\n", c, cl, t, d);
    fclose(fp);
}

int countConsultations() {
    FILE *fp = fopen(FILE_NAME, "r");
    if (!fp) return 0;
    char line[512];
    int count = 0;
    while (fgets(line, sizeof(line), fp)) count++;
    fclose(fp);
    return count;
}

void resetTestFile() {
    FILE *fp = fopen(FILE_NAME, "w");
    if (fp) fclose(fp);
}

int main() {
    //Arrange
    resetTestFile();
    addLine("A", "B", "C", "01/01/2025");
    addLine("D", "E", "F", "02/02/2025");

    //Act
    int count = countConsultations();

    //Assert
    assert(count == 2);
    printf("test_showConsult passed\n");

    return 0;
}
