//
//  main.c
//  online movie ticket reservation
//
//  Created by Al Mubin on 5/9/25.
//
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MOVIES 3   // মোট মুভির সংখ্যা
#define MAX_SEATS 30   // প্রতিটি মুভির জন্য সিট সংখ্যা
#define USERNAME "mubin"   // লগইন ইউজারনেম
#define PASSWORD "1234"    // লগইন পাসওয়ার্ড

int main(void) {
    // মুভির নাম লিস্ট আকারে রাখা
    char movies[MAX_MOVIES][50] = {
        "Avengers: Endgame",
        "Inception",
        "The Dark Knight"
    };

    int seats[MAX_MOVIES][MAX_SEATS]; // সিট বুকিং ট্র্যাক করার জন্য (0 = খালি, 1 = বুকড)
    int ticketPrice = 200;  // প্রতি টিকিটের দাম
    int choice, movieChoice, seatNumber, numTickets, totalCost;
    char uname[20], pass[20];
    int attempt = 0;

    // -------- LOGIN PART --------
    while (attempt < 3) {   // সর্বোচ্চ ৩ বার চেষ্টা করার সুযোগ
        printf("\n=== LOGIN ===\n");
        printf("Enter username: ");
        scanf("%s", uname);
        printf("Enter password: ");
        scanf("%s", pass);

        // ইউজারনেম আর পাসওয়ার্ড চেক করা হচ্ছে
        if (strcmp(uname, USERNAME) == 0 && strcmp(pass, PASSWORD) == 0) {
            printf("Login successful!\n");
            break;
        } else {
            printf("Wrong username or password!\n");
        }
        attempt++;
    }
    if (attempt == 3) {   // ৩ বার চেষ্টা শেষে ব্যর্থ হলে প্রোগ্রাম বন্ধ
        printf("Too many attempts! Exiting...\n");
        return 0;
    }

    // -------- FILE থেকে সিট ডাটা লোড করা --------
    FILE *f = fopen("seats.dat", "rb");
    if (f == NULL) {
        // যদি ফাইল না থাকে, সব সিট খালি করে দেয়া হবে
        for (int i = 0; i < MAX_MOVIES; i++) {
            for (int j = 0; j < MAX_SEATS; j++) {
                seats[i][j] = 0;
            }
        }
    } else {
        // ফাইল থাকলে সেখান থেকে সিট বুকিং স্ট্যাটাস পড়া হবে
        fread(seats, sizeof(seats), 1, f);
        fclose(f);
    }

    // -------- MAIN MENU --------
    while (1) {
        printf("\n=== MOVIE TICKET RESERVATION ===\n");
        printf("1. Show Movies\n");
        printf("2. Reserve Ticket\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            // মুভি লিস্ট দেখানো
            printf("\nAvailable Movies:\n");
            for (int i = 0; i < MAX_MOVIES; i++) {
                printf("%d. %s\n", i + 1, movies[i]);
            }
        }
        else if (choice == 2) {
            // টিকিট বুকিং প্রক্রিয়া শুরু
            printf("\nAvailable Movies:\n");
            for (int i = 0; i < MAX_MOVIES; i++) {
                printf("%d. %s\n", i + 1, movies[i]);
            }

            printf("Choose a movie: ");
            scanf("%d", &movieChoice);

            if (movieChoice < 1 || movieChoice > MAX_MOVIES) {
                printf("Invalid movie choice!\n");
                continue;
            }
            movieChoice--; // ইনডেক্স 0 থেকে শুরু করার জন্য

            // সিট স্ট্যাটাস দেখানো
            printf("\nSeats for %s:\n", movies[movieChoice]);
            for (int i = 0; i < MAX_SEATS; i++) {
                if (seats[movieChoice][i] == 0) printf("[%d] ", i + 1);
                else printf("[X] "); // বুক করা সিট
                if ((i + 1) % 10 == 0) printf("\n"); // ১০ টা সিট পর নতুন লাইন
            }
            printf("\n");

            // কাস্টমারের নাম এবং ফোন নাম্বার নেয়া
            char customerName[50];
            char phone[20];
            printf("Enter your name: ");
            scanf("%s", customerName);
            printf("Enter your phone number: ");
            scanf("%s", phone);

            printf("How many tickets do you want to book? ");
            scanf("%d", &numTickets);

            totalCost = 0;
            // প্রতিটি টিকিট বুকিং প্রক্রিয়া
            for (int t = 0; t < numTickets; t++) {
                printf("Enter seat number (1-%d): ", MAX_SEATS);
                scanf("%d", &seatNumber);

                if (seatNumber < 1 || seatNumber > MAX_SEATS) {
                    printf("Invalid seat number!\n");
                    t--; // ভুল হলে আবার চেষ্টা
                    continue;
                }

                if (seats[movieChoice][seatNumber - 1] == 1) {
                    // আগে থেকেই বুকড
                    printf("Seat %d already booked! Choose another.\n", seatNumber);
                    t--;
                } else {
                    // নতুন বুকিং
                    seats[movieChoice][seatNumber - 1] = 1;
                    printf("Seat %d booked successfully!\n", seatNumber);
                    totalCost += ticketPrice;
                }
            }

            // বুকিং সারসংক্ষেপ দেখানো
            printf("\n--- BOOKING SUMMARY ---\n");
            printf("Customer: %s\n", customerName);
            printf("Phone: %s\n", phone);
            printf("Movie: %s\n", movies[movieChoice]);
            printf("Tickets booked: %d\n", numTickets);
            printf("Ticket Price: %d\n", ticketPrice);
            printf("Total Cost: %d\n", totalCost);
        }
        else if (choice == 3) {
            // প্রস্থান করার আগে ডাটা ফাইলে সেভ করা
            f = fopen("seats.dat", "wb");
            if (f != NULL) {
                fwrite(seats, sizeof(seats), 1, f);
                fclose(f);
            }
            printf("Thank you for using the system!\n");
            break;
        }
        else {
            printf("Invalid choice!\n");
        }
    }

    return 0;
}
