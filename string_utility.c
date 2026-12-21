/*
 * String Processing Utility
 * Features: reverse, palindrome check, vowel count
 * 26GE005 Problem Solving Using C - Mini Project
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 200

/* ---------- Member 1: input + menu ---------- */

void readString(char s[])
{
    printf("Enter a string: ");
    if (fgets(s, MAX, stdin) == NULL)
        s[0] = '\0';
    s[strcspn(s, "\n")] = '\0';   /* remove trailing newline */
}

void showMenu(void)
{
    printf("\n===== String Processing Utility =====\n");
    printf("1. Reverse a string\n");
    printf("2. Check palindrome\n");
    printf("3. Count vowels\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");
}

/* ---------- Member 2: reverse + palindrome ---------- */

void reverseString(const char s[], char out[])
{
    int n = strlen(s);
    for (int i = 0; i < n; i++)
        out[i] = s[n - 1 - i];
    out[n] = '\0';
}

/* Ignores case, spaces and punctuation: "Madam, I'm Adam" -> palindrome */
int isPalindrome(const char s[])
{
    int i = 0, j = strlen(s) - 1;
    while (i < j)
    {
        while (i < j && !isalnum((unsigned char)s[i])) i++;
        while (i < j && !isalnum((unsigned char)s[j])) j--;
        if (tolower((unsigned char)s[i]) != tolower((unsigned char)s[j]))
            return 0;
        i++;
        j--;
    }
    return 1;
}

/* ---------- Member 3: vowel count + report ---------- */

int countVowels(const char s[], int counts[5])
{
    const char vowels[] = "aeiou";
    int total = 0;

    for (int k = 0; k < 5; k++)
        counts[k] = 0;

    for (int i = 0; s[i] != '\0'; i++)
    {
        char c = tolower((unsigned char)s[i]);
        for (int k = 0; k < 5; k++)
        {
            if (c == vowels[k])
            {
                counts[k]++;
                total++;
            }
        }
    }
    return total;
}

void printVowelReport(const char s[])
{
    int counts[5];
    int total = countVowels(s, counts);

    printf("Total vowels: %d\n", total);
    printf("a: %d  e: %d  i: %d  o: %d  u: %d\n",
           counts[0], counts[1], counts[2], counts[3], counts[4]);
}

/* ---------- main ---------- */

int main(void)
{
    char str[MAX], rev[MAX], line[20];
    int choice = 0;

    while (1)
    {
        showMenu();
        if (fgets(line, sizeof line, stdin) == NULL)
            break;
        if (sscanf(line, "%d", &choice) != 1)
        {
            printf("Invalid input. Enter a number 1-4.\n");
            continue;
        }

        switch (choice)
        {
        case 1:
            readString(str);
            reverseString(str, rev);
            printf("Reversed: %s\n", rev);
            break;
        case 2:
            readString(str);
            if (isPalindrome(str))
                printf("\"%s\" is a palindrome.\n", str);
            else
                printf("\"%s\" is NOT a palindrome.\n", str);
            break;
        case 3:
            readString(str);
            printVowelReport(str);
            break;
        case 4:
            printf("Bye!\n");
            return 0;
        default:
            printf("Invalid choice. Try 1-4.\n");
        }
    }
    return 0;
}
