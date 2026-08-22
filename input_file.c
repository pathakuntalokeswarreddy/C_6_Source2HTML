/* Project: Source_to_HTML
   This Project converts plain text of c code into an HTML Page 
*/
#include <stdio.h>
#include <string.h>

void greeting(void);
float pi = 3.14;

int main() {
    int value = 5;
    char ch='A'; 
    int arr[5] = {1, 2, 3, 4, 5};
    int hx = 0x1A3F;

    greeting();

    // For loop
    for (int i = 0; i < value; i++) {
        printf("Source2HTML!\n");
    }

    return 0;
}

void greeting(void) {
    printf("Welcome to Project!..");
}