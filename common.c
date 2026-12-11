#include "bloodbank.h"

void readLine(char text[], int size)
{
    if (fgets(text, size, stdin) != NULL) {
        text[strcspn(text, "\n")] = '\0';
    } else {
        text[0] = '\0';
    }
}

int readInt(void)
{
    char text[50];
    char *end;
    long value;

    readLine(text, sizeof(text));
    value = strtol(text, &end, 10);

    if (end == text || *end != '\0' || value < -2147483647L ||
        value > 2147483647L) {
        return -1;
    }

    return (int)value;
}
