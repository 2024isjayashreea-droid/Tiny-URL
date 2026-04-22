#include <stdio.h>
#include <string.h>

#define MAX 100

struct URLMap {
    char longURL[200];
    char shortCode[10];
};

struct URLMap urlDB[MAX];
int count = 0;


int hashFunction(char *url) {
    int sum = 0;
    for (int i = 0; url[i] != '\0'; i++) {
        sum += url[i];
    }
    return sum % 1000;
}

void shortenURL(char *longURL) {
    int code = hashFunction(longURL);
    sprintf(urlDB[count].shortCode,"https://tinyurl.com/%03d", code);
    strcpy(urlDB[count].longURL, longURL);
    count++;
    printf("Shortened URL: %s\n", urlDB[count-1].shortCode);
}

void retrieveURL(char *shortCode) {
    for (int i = 0; i < count; i++) {
        if (strcmp(urlDB[i].shortCode, shortCode) == 0) {
            printf("Original URL: %s\n", urlDB[i].longURL);
            return;
        }
    }
    printf("Short code not found!\n");
}

int main() {
    int choice;
    char input[200];
    while (1) {
        printf("\n1. Shorten URL\n2. Retrieve URL\n3. Exit\nEnter choice: ");
        scanf("%d", &choice);
        if (choice == 1) {
            printf("Enter long URL: ");
            scanf("%s", input);
            shortenURL(input);
        } else if (choice == 2) {
            printf("Enter short code: ");
            scanf("%s", input);
            retrieveURL(input);
        } else {
            break;
        }
    }
    return 0;
}