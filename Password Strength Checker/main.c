#include <stdio.h>
#include <string.h>

int main()
{
    char password[100];
    int i = 0;
    int length = 0;
    int hasUpper = 0;
    int hasLower = 0;
    int hasDigit = 0;
    int hasSpecial = 0;
    int score = 0;

    printf("Enter a password: ");
    scanf("%s", password);


    while(password[i] != '\0') {
        char c = password[i];


        if(c >= 'A' && c <= 'Z') {
            hasUpper = 1;
        }

        else if(c >= 'a' && c <= 'z') {
            hasLower = 1;
        }

        else if(c >= '0' && c <= '9') {
            hasDigit = 1;
        }

        else {
            hasSpecial = 1;
        }

        i++;
    }
    length = i;


    if(length >= 8) {
        score = score + 1;
    }


    score = score + hasUpper + hasLower + hasDigit + hasSpecial;

    printf("\nPassword Strength Result:\n");
    printf("-------------------------\n");


    if(score < 3) {
        printf("Strength: WEAK\n");
    }
    else if(score < 5) {
        printf("Strength: MODERATE\n");
    }
    else {
        printf("Strength: STRONG\n");
    }

    return 0;
}
