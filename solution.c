// solution.c
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define SEATS 48  // Total number of seats on the plane

// ── STRUCT DEFINITION ────────────────────────────────────────────
// Each seat holds an ID, assignment status, and passenger name
typedef struct {
    int  seat_id;           // Seat number (1-48)
    int  is_assigned;       // 0 = empty, 1 = assigned
    char last_name[50];     // Passenger last name
    char first_name[50];    // Passenger first name
} Seat;

// ── FUNCTION PROTOTYPES ──────────────────────────────────────────
void init_seats(Seat seats[]);
void show_empty_count(Seat seats[]);
void show_empty_seats(Seat seats[]);
int  compare_names(const void *a, const void *b);
void show_alphabetical(Seat seats[]);
void assign_seat(Seat seats[]);
void delete_seat(Seat seats[]);
void second_menu(Seat seats[]);

// ── INITIALIZE SEATS ─────────────────────────────────────────────
// Sets all seats to empty with no passenger name assigned
void init_seats(Seat seats[]) {
    for (int i = 0; i < SEATS; i++) {
        seats[i].seat_id     = i + 1;   // Seat IDs start at 1
        seats[i].is_assigned = 0;        // All seats start empty
        strcpy(seats[i].last_name,  ""); // Clear last name
        strcpy(seats[i].first_name, ""); // Clear first name
    }
}

// ── 1. SHOW NUMBER OF EMPTY SEATS ────────────────────────────────
// Counts and prints how many seats are currently unassigned
void show_empty_count(Seat seats[]) {
    int count = 0;
    for (int i = 0; i < SEATS; i++)
        if (!seats[i].is_assigned) count++; // Increment if seat is empty
    printf("\nNumber of empty seats: %d\n", count);
}

// ── 2. SHOW LIST OF EMPTY SEATS ──────────────────────────────────
// Prints the seat ID of every unassigned seat
void show_empty_seats(Seat seats[]) {
    printf("\nEmpty Seats:\n");
    printf("%-10s\n", "Seat ID");
    printf("----------\n");
    for (int i = 0; i < SEATS; i++)
        if (!seats[i].is_assigned)          // Only print if seat is empty
            printf("%-10d\n", seats[i].seat_id);
}

// ── COMPARATOR FOR QSORT ─────────────────────────────────────────
// Sorts by last name first, then first name if last names are the same
int compare_names(const void *a, const void *b) {
    Seat *seatA = (Seat *)a;
    Seat *seatB = (Seat *)b;
    int last = strcmp(seatA->last_name, seatB->last_name); // Compare last names
    if (last != 0) return last;                             // Sort by last name if different
    return strcmp(seatA->first_name, seatB->first_name);   // Sort by first name if last names match
}

// ── 3. SHOW ALPHABETICAL LIST OF PASSENGERS ──────────────────────
// Copies assigned seats into a temp array, sorts them, and prints the list
void show_alphabetical(Seat seats[]) {
    Seat temp[SEATS]; // Temporary array to hold only assigned seats
    int  count = 0;

    // Copy only assigned seats into the temp array
    for (int i = 0; i < SEATS; i++) {
        if (seats[i].is_assigned) {
            temp[count] = seats[i]; // Copy the whole struct
            count++;
        }
    }

    // Handle the case where no seats are assigned yet
    if (count == 0) {
        printf("\nNo passengers assigned yet.\n");
        return; // Exit immediately — nothing to sort or print
    }

    // Sort only the filled portion of temp (count elements, not SEATS)
    qsort(temp, count, sizeof(Seat), compare_names);

    // Print the sorted passenger list
    printf("\n%-10s %-20s %-20s\n", "Seat ID", "Last Name", "First Name");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-10d %-20s %-20s\n",
               temp[i].seat_id,
               temp[i].last_name,
               temp[i].first_name);
    }
}

// ── 4. ASSIGN A CUSTOMER TO A SEAT ───────────────────────────────
// Prompts for a seat number and passenger name, with abort option at each step
void assign_seat(Seat seats[]) {
    int seat_num;
    printf("\nEnter seat number to assign (1-%d), or 0 to abort: ", SEATS);
    scanf("%d", &seat_num);

    // Allow user to abort before entering any data
    if (seat_num == 0) {
        printf("Assignment aborted.\n");
        return;
    }

    // Validate seat number range
    if (seat_num < 1 || seat_num > SEATS) {
        printf("Invalid seat number.\n");
        return;
    }

    // Check if seat is already taken
    if (seats[seat_num - 1].is_assigned) {
        printf("Seat %d is already assigned.\n", seat_num);
        return;
    }

    // Get first name with abort option
    char first[50], last[50];
    printf("Enter first name (or 'abort' to cancel): ");
    scanf("%s", first);
    if (strcmp(first, "abort") == 0) {
        printf("Assignment aborted.\n");
        return;
    }

    // Get last name with abort option
    printf("Enter last name (or 'abort' to cancel): ");
    scanf("%s", last);
    if (strcmp(last, "abort") == 0) {
        printf("Assignment aborted.\n");
        return;
    }

    // Assign the seat and store passenger info
    seats[seat_num - 1].is_assigned = 1;
    strcpy(seats[seat_num - 1].first_name, first);
    strcpy(seats[seat_num - 1].last_name,  last);
    printf("Seat %d assigned to %s %s.\n", seat_num, first, last);
}

// ── 5. DELETE A SEAT ASSIGNMENT ───────────────────────────────────
// Prompts for a seat number and clears the assignment if it exists
void delete_seat(Seat seats[]) {
    int seat_num;
    printf("\nEnter seat number to delete (1-%d), or 0 to abort: ", SEATS);
    scanf("%d", &seat_num);

    // Allow user to abort before making any changes
    if (seat_num == 0) {
        printf("Deletion aborted.\n");
        return;
    }

    // Validate seat number range
    if (seat_num < 1 || seat_num > SEATS) {
        printf("Invalid seat number.\n");
        return;
    }

    // Check if seat is actually assigned before trying to delete
    if (!seats[seat_num - 1].is_assigned) {
        printf("Seat %d is already empty.\n", seat_num);
        return;
    }

    // Confirm deletion by showing who is being removed
    printf("Removing assignment for %s %s from seat %d.\n",
           seats[seat_num - 1].first_name,
           seats[seat_num - 1].last_name,
           seat_num);

    // Clear the seat assignment
    seats[seat_num - 1].is_assigned = 0;
    strcpy(seats[seat_num - 1].first_name, "");
    strcpy(seats[seat_num - 1].last_name,  "");
}

// ── SECOND LEVEL MENU ─────────────────────────────────────────────
// Displays the flight management menu and loops until user returns to main
void second_menu(Seat seats[]) {
    int choice;
    do {
        printf("\n--- Second Level Menu ---\n");
        printf("1. Show number of empty seats\n");
        printf("2. Show list of empty seats\n");
        printf("3. Show alphabetical list of passengers\n");
        printf("4. Assign a customer to a seat\n");
        printf("5. Delete a seat assignment\n");
        printf("6. Return to Main Menu\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        // Call the appropriate function based on user input
        switch (choice) {
            case 1: show_empty_count(seats);  break;
            case 2: show_empty_seats(seats);  break;
            case 3: show_alphabetical(seats); break;
            case 4: assign_seat(seats);       break;
            case 5: delete_seat(seats);       break;
            case 6: printf("Returning to Main Menu...\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 6); // Keep showing menu until user selects Return
}

// ── MAIN / FIRST LEVEL MENU ───────────────────────────────────────
// Entry point — manages two independent flight seat arrays
int main() {
    Seat outbound[SEATS]; // Seat array for the outbound flight
    Seat inbound[SEATS];  // Seat array for the inbound flight

    // Initialize both flights with empty seats
    init_seats(outbound);
    init_seats(inbound);

    int choice;
    do {
        // Display the top-level flight selection menu
        printf("\n=== Colossus Airlines Reservation System ===\n");
        printf("1. Outbound Flight\n");
        printf("2. Inbound Flight\n");
        printf("3. Quit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        // Route to the correct flight's seat array
        switch (choice) {
            case 1: second_menu(outbound); break; // Manage outbound seats
            case 2: second_menu(inbound);  break; // Manage inbound seats
            case 3: printf("Goodbye!\n");  break; // Exit the program
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 3); // Keep showing main menu until user quits

    return 0;
}