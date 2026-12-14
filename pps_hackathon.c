/* Travel Itinerary Planner - PPS Hackathon (Project C-111)
   Functions: 1) add trip  2) add stop  3) day-wise plan  4) total & per-day cost
   Level up : warn when two stops overlap                                        */
#include <stdio.h>
#include <string.h>

#define MAX_TRIPS 5
#define MAX_STOPS 20

struct Stop {
    char  name[40];
    int   day, month, year;   /* date                      */
    int   hour, minute;       /* start time (24-hour)      */
    int   duration;           /* minutes spent at the stop */
    float cost;               /* money spent in rupees     */
};

struct Trip {
    char        name[40];
    int         stopCount;
    struct Stop stops[MAX_STOPS];
};

struct Trip trips[MAX_TRIPS];
int tripCount = 0;

/* ---------- small helpers ---------- */
void readLine(char *text, int size) {
    fgets(text, size, stdin);
    text[strcspn(text, "\n")] = '\0';
}

int readInt(const char *msg, int low, int high) {
    int value;
    while (1) {
        printf("%s", msg);
        if (scanf("%d", &value) == 1 && value >= low && value <= high) {
            getchar();               /* remove leftover newline */
            return value;
        }
        printf("  Invalid! Enter a number from %d to %d.\n", low, high);
        while (getchar() != '\n');   /* clear bad input */
    }
}

float readCost(const char *msg) {
    float value;
    while (1) {
        printf("%s", msg);
        if (scanf("%f", &value) == 1 && value >= 0) {
            getchar();
            return value;
        }
        printf("  Invalid! Cost cannot be negative.\n");
        while (getchar() != '\n');
    }
}

int dateKey(struct Stop s)  { return s.year * 10000 + s.month * 100 + s.day; }
int startMin(struct Stop s) { return s.hour * 60 + s.minute; }
int endMin(struct Stop s)   { return startMin(s) + s.duration; }

int chooseTrip(void) {
    int i;
    if (tripCount == 0) {
        printf("  No trip yet. Add a trip first.\n");
        return -1;
    }
    printf("\n  Your trips:\n");
    for (i = 0; i < tripCount; i++)
        printf("   %d. %s\n", i + 1, trips[i].name);
    return readInt("  Choose trip number: ", 1, tripCount) - 1;
}

/* ---------- 1) add a trip ---------- */
void addTrip(void) {
    if (tripCount == MAX_TRIPS) {
        printf("  Trip limit reached!\n");
        return;
    }
    printf("  Enter trip name: ");
    readLine(trips[tripCount].name, 40);
    trips[tripCount].stopCount = 0;
    tripCount++;
    printf("  Trip added successfully.\n");
}

/* ---------- level up: overlap check ---------- */
void checkOverlap(struct Trip *t, int newIndex) {
    int i;
    struct Stop n = t->stops[newIndex];
    for (i = 0; i < t->stopCount; i++) {
        if (i == newIndex) continue;
        struct Stop o = t->stops[i];
        if (dateKey(o) == dateKey(n) &&
            startMin(n) < endMin(o) && startMin(o) < endMin(n)) {
            printf("  WARNING: '%s' overlaps with '%s' on %02d-%02d-%04d!\n",
                   n.name, o.name, n.day, n.month, n.year);
        }
    }
}

/* ---------- 2) add stop ---------- */
void addStop(void) {
    int t = chooseTrip();
    if (t < 0) return;
    struct Trip *trip = &trips[t];
    if (trip->stopCount == MAX_STOPS) {
        printf("  Stop limit reached!\n");
        return;
    }
    struct Stop *s = &trip->stops[trip->stopCount];

    printf("  Stop name: ");
    readLine(s->name, 40);
    s->day      = readInt("  Day (1-31): ", 1, 31);
    s->month    = readInt("  Month (1-12): ", 1, 12);
    s->year     = readInt("  Year (e.g. 2026): ", 2000, 2100);
    s->hour     = readInt("  Start hour (0-23): ", 0, 23);
    s->minute   = readInt("  Start minute (0-59): ", 0, 59);
    s->duration = readInt("  Time spent there in minutes: ", 1, 1440);
    s->cost     = readCost("  Cost (Rs): ");

    trip->stopCount++;
    printf("  Stop added.\n");
    checkOverlap(trip, trip->stopCount - 1);
}

/* sort stops by date, then by time (bubble sort on a copy) */
void sortStops(struct Stop list[], int n) {
    int i, j;
    struct Stop temp;
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - 1 - i; j++) {
            long a = (long)dateKey(list[j])     * 10000 + startMin(list[j]);
            long b = (long)dateKey(list[j + 1]) * 10000 + startMin(list[j + 1]);
            if (a > b) {
                temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
}

/* ---------- 3) day-wise plan ---------- */
void showPlan(void) {
    int t = chooseTrip(), i, lastDate = -1;
    if (t < 0) return;
    struct Trip *trip = &trips[t];
    if (trip->stopCount == 0) {
        printf("  No stops added yet.\n");
        return;
    }
    struct Stop sorted[MAX_STOPS];
    for (i = 0; i < trip->stopCount; i++) sorted[i] = trip->stops[i];
    sortStops(sorted, trip->stopCount);

    printf("\n  ===== Day-wise plan: %s =====\n", trip->name);
    for (i = 0; i < trip->stopCount; i++) {
        if (dateKey(sorted[i]) != lastDate) {
            printf("\n  Date %02d-%02d-%04d\n", sorted[i].day, sorted[i].month, sorted[i].year);
            lastDate = dateKey(sorted[i]);
        }
        printf("    %02d:%02d - %02d:%02d  %-20s Rs %.2f\n",
               sorted[i].hour, sorted[i].minute,
               (endMin(sorted[i]) / 60) % 24, endMin(sorted[i]) % 60,
               sorted[i].name, sorted[i].cost);
    }
}

/* ---------- 4) total cost and cost per day ---------- */
void showCost(void) {
    int t = chooseTrip(), i;
    if (t < 0) return;
    struct Trip *trip = &trips[t];
    if (trip->stopCount == 0) {
        printf("  No stops added yet.\n");
        return;
    }
    struct Stop sorted[MAX_STOPS];
    for (i = 0; i < trip->stopCount; i++) sorted[i] = trip->stops[i];
    sortStops(sorted, trip->stopCount);

    float total = 0, dayCost = 0;
    printf("\n  ===== Cost report: %s =====\n", trip->name);
    for (i = 0; i < trip->stopCount; i++) {
        dayCost += sorted[i].cost;
        total   += sorted[i].cost;
        /* print when the date is about to change or the list ends */
        if (i == trip->stopCount - 1 || dateKey(sorted[i + 1]) != dateKey(sorted[i])) {
            printf("    %02d-%02d-%04d : Rs %.2f\n", sorted[i].day,
                   sorted[i].month, sorted[i].year, dayCost);
            dayCost = 0;
        }
    }
    printf("  ---------------------------\n");
    printf("  TOTAL COST : Rs %.2f\n", total);
}

/* ---------- main menu ---------- */
int main(void) {
    int choice;
    do {
        printf("\n===== TRAVEL ITINERARY PLANNER =====\n");
        printf(" 1. Add a trip\n 2. Add a stop\n 3. Show day-wise plan\n");
        printf(" 4. Show total cost and cost per day\n 5. Exit\n");
        choice = readInt("Enter choice: ", 1, 5);
        switch (choice) {
            case 1: addTrip();  break;
            case 2: addStop();  break;
            case 3: showPlan(); break;
            case 4: showCost(); break;
            case 5: printf("Thank you! Happy travels.\n"); break;
        }
    } while (choice != 5);
    return 0;
}