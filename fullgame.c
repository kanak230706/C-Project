#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

// ---------------- LOGIN SYSTEM (UNCHANGED) ----------------

void hashPassword(const char *password, char *hashed) {
    const char key[] = "SecretKey123!@#";
    int keyLen = strlen(key);
    for (int i = 0; password[i] != '\0'; i++)
        hashed[i] = password[i] ^ key[i % keyLen];
    hashed[strlen(password)] = '\0';
}

int checkSpecial(const char *password) {
    for (int i = 0; password[i]; i++)
        if (!isalnum(password[i])) return 1;
    return 0;
}

// ---------------- YOUR GAME LOGIC (CLEANED & UNIFIED) ----------------

void playGame(int min, int max, int maxAttempts, int timed, int timeLimit) {
    int target, guess;
    int attempts = 0;
    int prevRange = -1;

    time_t startTime;
    if (timed) startTime = time(NULL);

    target = rand() % (max - min + 1) + min;
    int threshold = (max - min + 1) / 10;

    printf("\nGuess the number between %d and %d\n", min, max);
    if (timed)
        printf("⏱ Time: %d seconds | Attempts: %d\n", timeLimit, maxAttempts);
    else
        printf("🎯 Attempts: %d\n", maxAttempts);

    while (attempts < maxAttempts) {
        if (timed && difftime(time(NULL), startTime) >= timeLimit) {
            printf("\n⏰ Time's up!\n");
            break;
        }

        printf("Enter guess: ");
        if (scanf("%d", &guess) != 1) {
            while (getchar() != '\n');
            continue;
        }

        int range = abs(guess - target);

        if (guess == target) {
            attempts++;
            printf("🏆 Correct! You guessed it in %d tries.\n", attempts);
            return;
        }

        if (prevRange != -1) {
            if (range < prevRange) printf("Warmer!\t");
            else if (range > prevRange) printf("Colder!\t");
        }

        if (guess > target) {
            if (range > threshold) printf("Too high, shorter please\n");
            else printf("Very close, shorter please\n");
        } else {
            if (range > threshold) printf("Too low, bigger please\n");
            else printf("Very close, bigger please\n");
        }

        prevRange = range;
        attempts++;
    }

    printf("\n❌ You failed! The number was %d\n", target);
}

// ---------------- MODE MENUS ----------------

void classicMode() {
    int choice;
    printf("\n1. Easy\n2. Medium\n3. Hard\n4. Extreme\nChoice: ");
    scanf("%d", &choice);

    if (choice == 1) playGame(1, 10, 5, 0, 0);
    else if (choice == 2) playGame(1, 100, 7, 0, 0);
    else if (choice == 3) playGame(1, 1000, 10, 0, 0);
    else if (choice == 4) playGame(1, 10000, 15, 0, 0);
}

void timedMode() {
    int choice;
    printf("\n1. Easy\n2. Medium\n3. Hard\n4. Extreme\nChoice: ");
    scanf("%d", &choice);

    if (choice == 1) playGame(1, 10, 5, 1, 30);
    else if (choice == 2) playGame(1, 100, 7, 1, 45);
    else if (choice == 3) playGame(1, 1000, 10, 1, 60);
    else if (choice == 4) playGame(1, 10000, 15, 1, 90);
}

void customMode() {
    int min, max, attempts;
    printf("\nEnter minimum range: ");
    scanf("%d", &min);
    printf("Enter maximum range: ");
    scanf("%d", &max);
    printf("Enter attempts: ");
    scanf("%d", &attempts);

    playGame(min, max, attempts, 0, 0);
}

// ---------------- MAIN ----------------

int main() {
    srand(time(NULL));

    int choice;
    char username[20], password[20], fileUser[20], filePass[20];
    char hashed[20], fileHashed[20];
    FILE *fp;

    while (1) {
        printf("\n1. Register\n2. Login\n3. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Username: ");
            scanf("%19s", username);

            printf("Password (special char required): ");
            scanf("%19s", password);

            if (!checkSpecial(password)) {
                printf("❌ Password must contain special character\n");
                continue;
            }

            hashPassword(password, hashed);
            fp = fopen("Number.txt", "a");
            fprintf(fp, "%s %s\n", username, hashed);
            fclose(fp);
            printf("✅ Registered\n");
        }

        else if (choice == 2) {
            int found = 0;
            printf("Username: ");
            scanf("%19s", username);
            printf("Password: ");
            scanf("%19s", password);

            hashPassword(password, hashed);
            fp = fopen("Number.txt", "r");

            while (fscanf(fp, "%19s %19s", fileUser, fileHashed) == 2) {
                if (!strcmp(username, fileUser) && !strcmp(hashed, fileHashed)) {
                    found = 1;
                    break;
                }
            }
            fclose(fp);

            if (!found) {
                printf("❌ Login failed\n");
                continue;
            }

            printf("\n✅ Welcome %s\n", username);

            while (1) {
                printf("\n1. Classic\n2. Timed\n3. Custom\n4. Logout\nChoice: ");
                scanf("%d", &choice);

                if (choice == 1) classicMode();
                else if (choice == 2) timedMode();
                else if (choice == 3) customMode();
                else if (choice == 4) break;
            }
        }

        else break;
    }
    return 0;
}
