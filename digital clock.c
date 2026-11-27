
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}
void waitOneSecond() {
#ifdef _WIN32
    Sleep(1000);
#else
    sleep(1);
#endif
}
int main() {
    time_t currentTime;
    struct tm *localTime;
    int choice;
    printf("          DIGITAL CLOCK\n");
    printf("\nSelect Time Format:\n");
    printf("1. 12-Hour Format\n");
    printf("2. 24-Hour Format\n");
    printf("\nEnter your choice: ");
    if (scanf("%d", &choice) != 1 ||
        (choice != 1 && choice != 2)) {
        printf("Invalid choice!\n");
        return 1;
    }
    printf("\nDigital Clock Started!\n");
    printf("Press Ctrl+C to exit.\n");
    while (1) {
        currentTime = time(NULL);
        localTime = localtime(&currentTime);
        if (localTime == NULL) {
            printf("Unable to read system time.\n");
            return 1;
        }
        clearScreen();
        printf("\n");
        printf("---- DIGITAL clock--- ");
        if (choice == 1) {
            printf("\nTime : %02d:%02d:%02d %s\n",
                   (localTime->tm_hour % 12 == 0)
                       ? 12 : localTime->tm_hour % 12,
                   localTime->tm_min,
                   localTime->tm_sec,
                   localTime->tm_hour >= 12 ? "PM" : "AM");
        } else {
            printf("Time :  %02d:%02d:%02d\n",
                   localTime->tm_hour,
                   localTime->tm_min,
                   localTime->tm_sec);
        }
        printf("Date : %02d-%02d-%d\n",
               localTime->tm_mday,
               localTime->tm_mon + 1,
               localTime->tm_year + 1900);
        printf("Day  : %s\n",
               (char*[]) {
                   "Sunday", "Monday", "Tuesday",
                   "Wednesday", "Thursday",
                   "Friday", "Saturday"
               }[localTime->tm_wday]);
        printf("\nPress Ctrl+C to stop the clock.\n");
        waitOneSecond();
    }
    return 0;
}
