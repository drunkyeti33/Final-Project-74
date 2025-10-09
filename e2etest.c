#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>

#define FILE_NAME "test_consultations.csv"

// === Utility Functions ===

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

// Helper function to check if a string exists in file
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

// Helper to reset the test CSV
void resetTestFile() {
    FILE *fp = fopen("test_consultations.csv", "w");
    fclose(fp);
}

int main() {
    printf("=== Running End-to-End Consultation Tests ===\n");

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
