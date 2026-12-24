#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STUDENTS 100
#define MAX_ASSIGNMENTS 100
#define MAX_ANNOUNCEMENTS 100
#define MAX_EVENTS 100

#define NAME_LEN 60
#define ROLL_LEN 20
#define BRANCH_LEN 40
#define TEXT_LEN 120
#define DATE_LEN 20
#define STATUS_LEN 20

#define STUDENT_FILE "students.txt"
#define ASSIGNMENT_FILE "assignments.txt"
#define ANNOUNCEMENT_FILE "announcements.txt"
#define EVENT_FILE "events.txt"

typedef struct {
    char name[NAME_LEN];
    char roll[ROLL_LEN];
    char branch[BRANCH_LEN];
    char skills[TEXT_LEN];
    char interests[TEXT_LEN];
    char clubs[TEXT_LEN];
} Student;

typedef struct {
    char subject[NAME_LEN];
    char title[TEXT_LEN];
    char deadline[DATE_LEN];
    char status[STATUS_LEN];
} Assignment;

typedef struct {
    char title[TEXT_LEN];
    char message[TEXT_LEN];
    char date[DATE_LEN];
} Announcement;

typedef struct {
    char title[TEXT_LEN];
    char date[DATE_LEN];
    char description[TEXT_LEN];
} Event;

Student students[MAX_STUDENTS];
Assignment assignments[MAX_ASSIGNMENTS];
Announcement announcements[MAX_ANNOUNCEMENTS];
Event events[MAX_EVENTS];

int studentCount = 0;
int assignmentCount = 0;
int announcementCount = 0;
int eventCount = 0;

void heading(void);
void showMainMenu(void);
void pauseScreen(void);
void clearInputBuffer(void);
void readLine(const char *prompt, char *destination, int size);
int readChoice(void);
int containsIgnoreCase(const char *text, const char *word);

void loadAllData(void);
void saveStudents(void);
void saveAssignments(void);
void saveAnnouncements(void);
void saveEvents(void);

void batchDirectoryMenu(void);
void addStudent(void);
void displayStudents(void);
void searchStudent(void);
void sortStudentsByName(void);

void findBuddy(void);
void announcementsMenu(void);
void addAnnouncement(void);
void displayAnnouncements(void);

void assignmentMenu(void);
void addAssignment(void);
void displayAssignments(void);
void updateAssignmentStatus(void);

void batchHelp(void);
void importantDatesMenu(void);
void addEvent(void);
void displayEvents(void);
void globalSearch(void);

int main(void)
{
    int choice;

    loadAllData();

    do {
        heading();
        showMainMenu();
        choice = readChoice();

        switch (choice) {
            case 1:
                batchDirectoryMenu();
                break;
            case 2:
                findBuddy();
                break;
            case 3:
                announcementsMenu();
                break;
            case 4:
                assignmentMenu();
                break;
            case 5:
                batchHelp();
                break;
            case 6:
                importantDatesMenu();
                break;
            case 7:
                globalSearch();
                break;
            case 0:
               
                saveStudents();
                saveAssignments();
                saveAnnouncements();
                saveEvents();
                printf("\n  Your data has been saved. Thank you for using PeerLink!\n");
                break;
            default:
                printf("\n  Please choose a number from 0 to 7.\n");
                pauseScreen();
        }
    } while (choice != 0);

    return 0;
}

/* -------------------- GENERAL USER INTERFACE -------------------- */

void heading(void)
{
    printf("\n");
    printf("============================================================\n");
    printf("                    P E E R L I N K                         \n");
    printf("             Batch Coordination System                      \n");
    printf("============================================================\n");
}

void showMainMenu(void)
{
    printf("\n  MAIN MENU\n");
    printf("  ----------------------------------------------------------\n");
    printf("   1. Batch Directory       - manage student profiles\n");
    printf("   2. Find a Buddy          - search by skill or interest\n");
    printf("   3. What's New?           - batch announcements\n");
    printf("   4. Assignment Tracker    - deadlines and status\n");
    printf("   5. Batch Help            - find someone who knows a topic\n");
    printf("   6. Important Dates       - events, exams and activities\n");
    printf("   7. Search Everything     - search all saved information\n");
    printf("   0. Exit                  - save and close PeerLink\n");
    printf("  ----------------------------------------------------------\n");
    printf("  Students: %d | Assignments: %d | Announcements: %d | Events: %d\n",
           studentCount, assignmentCount, announcementCount, eventCount);
    printf("  ----------------------------------------------------------\n");
}

void pauseScreen(void)
{
    char temp[8];
    printf("\n  Press ENTER to continue...");
    fgets(temp, sizeof(temp), stdin);
}

void clearInputBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
       
    }
}

void readLine(const char *prompt, char *destination, int size)
{
    size_t length;

    printf("%s", prompt);

    if (fgets(destination, size, stdin) == NULL) {
        destination[0] = '\0';
        return;
    }

    length = strlen(destination);

    if (length > 0 && destination[length - 1] == '\n') {
        destination[length - 1] = '\0';
    } else {
        clearInputBuffer();
    }
}

int readChoice(void)
{
    char input[30];
    char *endPointer;
    long value;

    readLine("\n  Enter your choice: ", input, sizeof(input));

    value = strtol(input, &endPointer, 10);

    if (input[0] == '\0' || *endPointer != '\0') {
        return -1;
    }

    return (int)value;
}

int containsIgnoreCase(const char *text, const char *word)
{
    size_t i, j;
    size_t textLength = strlen(text);
    size_t wordLength = strlen(word);

    if (wordLength == 0) {
        return 1;
    }

    if (wordLength > textLength) {
        return 0;
    }

    for (i = 0; i <= textLength - wordLength; i++) {
        for (j = 0; j < wordLength; j++) {
            if (tolower((unsigned char)text[i + j]) !=
                tolower((unsigned char)word[j])) {
                break;
            }
        }

        if (j == wordLength) {
            return 1;
        }
    }

    return 0;
}
void loadAllData(void)
{
    FILE *file;

  
    file = fopen(STUDENT_FILE, "r");
    if (file != NULL) {
        while (studentCount < MAX_STUDENTS &&
               fscanf(file, " %59[^|]|%19[^|]|%39[^|]|%119[^|]|%119[^|]|%119[^\n]",
                      students[studentCount].name,
                      students[studentCount].roll,
                      students[studentCount].branch,
                      students[studentCount].skills,
                      students[studentCount].interests,
                      students[studentCount].clubs) == 6) {
            studentCount++;
        }
        fclose(file);
    }


    file = fopen(ASSIGNMENT_FILE, "r");
    if (file != NULL) {
        while (assignmentCount < MAX_ASSIGNMENTS &&
               fscanf(file, " %59[^|]|%119[^|]|%19[^|]|%19[^\n]",
                      assignments[assignmentCount].subject,
                      assignments[assignmentCount].title,
                      assignments[assignmentCount].deadline,
                      assignments[assignmentCount].status) == 4) {
            assignmentCount++;
        }
        fclose(file);
    }

    file = fopen(ANNOUNCEMENT_FILE, "r");
    if (file != NULL) {
        while (announcementCount < MAX_ANNOUNCEMENTS &&
               fscanf(file, " %119[^|]|%119[^|]|%19[^\n]",
                      announcements[announcementCount].title,
                      announcements[announcementCount].message,
                      announcements[announcementCount].date) == 3) {
            announcementCount++;
        }
        fclose(file);
    }

   
    file = fopen(EVENT_FILE, "r");
    if (file != NULL) {
        while (eventCount < MAX_EVENTS &&
               fscanf(file, " %119[^|]|%19[^|]|%119[^\n]",
                      events[eventCount].title,
                      events[eventCount].date,
                      events[eventCount].description) == 3) {
            eventCount++;
        }
        fclose(file);
    }
}

void saveStudents(void)
{
    int i;
    FILE *file = fopen(STUDENT_FILE, "w");

    if (file == NULL) {
        printf("\n  Error: Could not save student data.\n");
        return;
    }

    for (i = 0; i < studentCount; i++) {
        fprintf(file, "%s|%s|%s|%s|%s|%s\n",
                students[i].name, students[i].roll, students[i].branch,
                students[i].skills, students[i].interests, students[i].clubs);
    }

    fclose(file);
}

void saveAssignments(void)
{
    int i;
    FILE *file = fopen(ASSIGNMENT_FILE, "w");

    if (file == NULL) {
        printf("\n  Error: Could not save assignment data.\n");
        return;
    }

    for (i = 0; i < assignmentCount; i++) {
        fprintf(file, "%s|%s|%s|%s\n",
                assignments[i].subject, assignments[i].title,
                assignments[i].deadline, assignments[i].status);
    }

    fclose(file);
}

void saveAnnouncements(void)
{
    int i;
    FILE *file = fopen(ANNOUNCEMENT_FILE, "w");

    if (file == NULL) {
        printf("\n  Error: Could not save announcement data.\n");
        return;
    }

    for (i = 0; i < announcementCount; i++) {
        fprintf(file, "%s|%s|%s\n",
                announcements[i].title, announcements[i].message,
                announcements[i].date);
    }

    fclose(file);
}

void saveEvents(void)
{
    int i;
    FILE *file = fopen(EVENT_FILE, "w");

    if (file == NULL) {
        printf("\n  Error: Could not save event data.\n");
        return;
    }

    for (i = 0; i < eventCount; i++) {
        fprintf(file, "%s|%s|%s\n",
                events[i].title, events[i].date, events[i].description);
    }

    fclose(file);
}


void batchDirectoryMenu(void)
{
    int choice;

    do {
        heading();
        printf("\n  BATCH DIRECTORY\n");
        printf("  1. Add a student\n");
        printf("  2. View all students\n");
        printf("  3. Search student by name or roll number\n");
        printf("  4. Sort students by name\n");
        printf("  0. Back to main menu\n");

        choice = readChoice();

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: sortStudentsByName(); break;
            case 0: break;
            default:
                printf("\n  Invalid option.\n");
                pauseScreen();
        }
    } while (choice != 0);
}

void addStudent(void)
{
    Student *s;

    if (studentCount >= MAX_STUDENTS) {
        printf("\n  Student list is full.\n");
        pauseScreen();
        return;
    }

    heading();
    printf("\n  ADD STUDENT PROFILE\n");
    printf("  (Do not use the | character in your answers.)\n\n");

    s = &students[studentCount];

    readLine("  Student name: ", s->name, sizeof(s->name));
    readLine("  Roll number: ", s->roll, sizeof(s->roll));
    readLine("  Branch: ", s->branch, sizeof(s->branch));
    readLine("  Skills (example: C, Python, Web Development): ",
             s->skills, sizeof(s->skills));
    readLine("  Interests: ", s->interests, sizeof(s->interests));
    readLine("  Clubs: ", s->clubs, sizeof(s->clubs));

    if (s->name[0] == '\0' || s->roll[0] == '\0') {
        printf("\n  Name and roll number cannot be empty. Record not added.\n");
    } else {
        studentCount++;
        saveStudents();
        printf("\n  Student profile added successfully!\n");
    }

    pauseScreen();
}

void displayStudents(void)
{
    int i;

    heading();
    printf("\n  BATCH DIRECTORY - %d STUDENT(S)\n", studentCount);
    printf("  ----------------------------------------------------------\n");

    if (studentCount == 0) {
        printf("  No student profiles saved yet.\n");
    }

    for (i = 0; i < studentCount; i++) {
        printf("\n  Student %d\n", i + 1);
        printf("  Name      : %s\n", students[i].name);
        printf("  Roll No.  : %s\n", students[i].roll);
        printf("  Branch    : %s\n", students[i].branch);
        printf("  Skills    : %s\n", students[i].skills);
        printf("  Interests : %s\n", students[i].interests);
        printf("  Clubs     : %s\n", students[i].clubs);
        printf("  ----------------------------------------------------------\n");
    }

    pauseScreen();
}

void searchStudent(void)
{
    char keyword[NAME_LEN];
    int i, found = 0;

    heading();
    readLine("\n  Enter a name or roll number to search: ",
             keyword, sizeof(keyword));

    for (i = 0; i < studentCount; i++) {
        if (containsIgnoreCase(students[i].name, keyword) ||
            containsIgnoreCase(students[i].roll, keyword)) {
            printf("\n  Found: %s | Roll: %s | Branch: %s\n",
                   students[i].name, students[i].roll, students[i].branch);
            printf("  Skills: %s\n  Interests: %s\n  Clubs: %s\n",
                   students[i].skills, students[i].interests, students[i].clubs);
            found = 1;
        }
    }

    if (!found) {
        printf("\n  No matching student found.\n");
    }

    pauseScreen();
}

void sortStudentsByName(void)
{
    int i, j;
    Student temporary;

    for (i = 0; i < studentCount - 1; i++) {
        for (j = 0; j < studentCount - i - 1; j++) {
            if (strcmp(students[j].name, students[j + 1].name) > 0) {
                temporary = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temporary;
            }
        }
    }

    saveStudents();
    printf("\n  Students have been sorted alphabetically by name.\n");
    pauseScreen();
}


void findBuddy(void)
{
    char keyword[TEXT_LEN];
    int i, found = 0;

    heading();
    printf("\n  FIND A BUDDY\n");
    printf("  Search for a classmate by skill or interest.\n");
    readLine("\n  Enter a skill or interest (example: Python): ",
             keyword, sizeof(keyword));

    for (i = 0; i < studentCount; i++) {
        if (containsIgnoreCase(students[i].skills, keyword) ||
            containsIgnoreCase(students[i].interests, keyword)) {
            printf("\n  MATCH: %s\n", students[i].name);
            printf("  Roll No.: %s | Branch: %s\n",
                   students[i].roll, students[i].branch);
            printf("  Skills: %s\n  Interests: %s\n",
                   students[i].skills, students[i].interests);
            found = 1;
        }
    }

    if (!found) {
        printf("\n  No matching buddy found. Try another keyword.\n");
    }

    pauseScreen();
}


void announcementsMenu(void)
{
    int choice;

    do {
        heading();
        printf("\n  WHAT'S NEW?\n");
        printf("  1. View announcements\n");
        printf("  2. Add announcement\n");
        printf("  0. Back to main menu\n");

        choice = readChoice();

        switch (choice) {
            case 1: displayAnnouncements(); break;
            case 2: addAnnouncement(); break;
            case 0: break;
            default:
                printf("\n  Invalid option.\n");
                pauseScreen();
        }
    } while (choice != 0);
}

void addAnnouncement(void)
{
    Announcement *a;

    if (announcementCount >= MAX_ANNOUNCEMENTS) {
        printf("\n  Announcement list is full.\n");
        pauseScreen();
        return;
    }

    heading();
    printf("\n  ADD BATCH ANNOUNCEMENT\n");
    a = &announcements[announcementCount];

    readLine("  Announcement title: ", a->title, sizeof(a->title));
    readLine("  Message: ", a->message, sizeof(a->message));
    readLine("  Date (DD-MM-YYYY): ", a->date, sizeof(a->date));

    if (a->title[0] == '\0') {
        printf("\n  Title cannot be empty. Announcement not added.\n");
    } else {
        announcementCount++;
        saveAnnouncements();
        printf("\n  Announcement saved successfully!\n");
    }

    pauseScreen();
}

void displayAnnouncements(void)
{
    int i;

    heading();
    printf("\n  LATEST BATCH ANNOUNCEMENTS\n");

    if (announcementCount == 0) {
        printf("\n  No announcements available.\n");
    }

    for (i = 0; i < announcementCount; i++) {
        printf("\n  [%d] %s\n", i + 1, announcements[i].title);
        printf("      Date: %s\n", announcements[i].date);
        printf("      %s\n", announcements[i].message);
        printf("  ----------------------------------------------------------\n");
    }

    pauseScreen();
}


void assignmentMenu(void)
{
    int choice;

    do {
        heading();
        printf("\n  ASSIGNMENT TRACKER\n");
        printf("  1. View assignments\n");
        printf("  2. Add assignment\n");
        printf("  3. Update completion status\n");
        printf("  0. Back to main menu\n");

        choice = readChoice();

        switch (choice) {
            case 1: displayAssignments(); break;
            case 2: addAssignment(); break;
            case 3: updateAssignmentStatus(); break;
            case 0: break;
            default:
                printf("\n  Invalid option.\n");
                pauseScreen();
        }
    } while (choice != 0);
}

void addAssignment(void)
{
    Assignment *a;

    if (assignmentCount >= MAX_ASSIGNMENTS) {
        printf("\n  Assignment list is full.\n");
        pauseScreen();
        return;
    }

    heading();
    printf("\n  ADD ASSIGNMENT\n");
    a = &assignments[assignmentCount];

    readLine("  Subject: ", a->subject, sizeof(a->subject));
    readLine("  Assignment name: ", a->title, sizeof(a->title));
    readLine("  Deadline (DD-MM-YYYY): ", a->deadline, sizeof(a->deadline));

    strcpy(a->status, "Pending");

    if (a->title[0] == '\0') {
        printf("\n  Assignment name cannot be empty. Record not added.\n");
    } else {
        assignmentCount++;
        saveAssignments();
        printf("\n  Assignment added with status: Pending\n");
    }

    pauseScreen();
}

void displayAssignments(void)
{
    int i;

    heading();
    printf("\n  ASSIGNMENT LIST\n");

    if (assignmentCount == 0) {
        printf("\n  No assignments saved yet.\n");
    }

    for (i = 0; i < assignmentCount; i++) {
        printf("\n  %d. %s - %s\n", i + 1,
               assignments[i].subject, assignments[i].title);
        printf("     Deadline: %s\n", assignments[i].deadline);
        printf("     Status  : %s\n", assignments[i].status);
        printf("  ----------------------------------------------------------\n");
    }

    pauseScreen();
}

void updateAssignmentStatus(void)
{
    int number;
    char input[20];

    heading();

    if (assignmentCount == 0) {
        printf("\n  There are no assignments to update.\n");
        pauseScreen();
        return;
    }

    displayAssignments();

    printf("\n  Enter assignment number to update (1-%d): ", assignmentCount);
    if (fgets(input, sizeof(input), stdin) == NULL) {
        pauseScreen();
        return;
    }
    number = atoi(input);

    if (number < 1 || number > assignmentCount) {
        printf("\n  Invalid assignment number.\n");
    } else {
        printf("\n  1. Pending\n  2. Completed\n");
        printf("  Choose new status: ");

        if (fgets(input, sizeof(input), stdin) == NULL) {
            pauseScreen();
            return;
        }

        if (input[0] == '1') {
            strcpy(assignments[number - 1].status, "Pending");
        } else if (input[0] == '2') {
            strcpy(assignments[number - 1].status, "Completed");
        } else {
            printf("\n  Invalid status. No change made.\n");
            pauseScreen();
            return;
        }

        saveAssignments();
        printf("\n  Assignment status updated successfully!\n");
    }

    pauseScreen();
}


void batchHelp(void)
{
    char topic[TEXT_LEN];
    int i, found = 0;

    heading();
    printf("\n  BATCH HELP\n");
    printf("  Find classmates who may be able to help with a topic.\n");

    readLine("\n  Enter the topic (example: java): ",
             topic, sizeof(topic));

    for (i = 0; i < studentCount; i++) {
        if (containsIgnoreCase(students[i].skills, topic)) {
            printf("\n  %s may be able to help.\n", students[i].name);
            printf("  Roll No.: %s | Skills: %s\n",
                   students[i].roll, students[i].skills);
            found = 1;
        }
    }

    if (!found) {
        printf("\n  No matching profile found for that topic.\n");
    }

    pauseScreen();
}


void importantDatesMenu(void)
{
    int choice;

    do {
        heading();
        printf("\n  IMPORTANT DATES\n");
        printf("  1. View dates and events\n");
        printf("  2. Add a date or event\n");
        printf("  0. Back to main menu\n");

        choice = readChoice();

        switch (choice) {
            case 1: displayEvents(); break;
            case 2: addEvent(); break;
            case 0: break;
            default:
                printf("\n  Invalid option.\n");
                pauseScreen();
        }
    } while (choice != 0);
}

void addEvent(void)
{
    Event *e;

    if (eventCount >= MAX_EVENTS) {
        printf("\n  Event list is full.\n");
        pauseScreen();
        return;
    }

    heading();
    printf("\n  ADD IMPORTANT DATE / EVENT\n");
    e = &events[eventCount];

    readLine("  Event title: ", e->title, sizeof(e->title));
    readLine("  Date (DD-MM-YYYY): ", e->date, sizeof(e->date));
    readLine("  Description: ", e->description, sizeof(e->description));

    if (e->title[0] == '\0') {
        printf("\n  Event title cannot be empty. Record not added.\n");
    } else {
        eventCount++;
        saveEvents();
        printf("\n  Event saved successfully!\n");
    }

    pauseScreen();
}

void displayEvents(void)
{
    int i;

    heading();
    printf("\n  UPCOMING DATES AND EVENTS\n");

    if (eventCount == 0) {
        printf("\n  No dates or events saved yet.\n");
    }

    for (i = 0; i < eventCount; i++) {
        printf("\n  %d. %s\n", i + 1, events[i].title);
        printf("     Date: %s\n", events[i].date);
        printf("     Details: %s\n", events[i].description);
        printf("  ----------------------------------------------------------\n");
    }

    pauseScreen();
}


void globalSearch(void)
{
    char keyword[TEXT_LEN];
    int i, found = 0;

    heading();
    printf("\n  SEARCH EVERYTHING\n");
    readLine("\n  Enter a keyword: ", keyword, sizeof(keyword));

    printf("\n  SEARCH RESULTS\n");
    printf("  ----------------------------------------------------------\n");

    for (i = 0; i < studentCount; i++) {
        if (containsIgnoreCase(students[i].name, keyword) ||
            containsIgnoreCase(students[i].roll, keyword) ||
            containsIgnoreCase(students[i].branch, keyword) ||
            containsIgnoreCase(students[i].skills, keyword) ||
            containsIgnoreCase(students[i].interests, keyword) ||
            containsIgnoreCase(students[i].clubs, keyword)) {
            printf("  [STUDENT] %s | Roll: %s | Skills: %s\n",
                   students[i].name, students[i].roll, students[i].skills);
            found = 1;
        }
    }

    for (i = 0; i < assignmentCount; i++) {
        if (containsIgnoreCase(assignments[i].subject, keyword) ||
            containsIgnoreCase(assignments[i].title, keyword) ||
            containsIgnoreCase(assignments[i].deadline, keyword) ||
            containsIgnoreCase(assignments[i].status, keyword)) {
            printf("  [ASSIGNMENT] %s - %s | Deadline: %s | %s\n",
                   assignments[i].subject, assignments[i].title,
                   assignments[i].deadline, assignments[i].status);
            found = 1;
        }
    }

    for (i = 0; i < announcementCount; i++) {
        if (containsIgnoreCase(announcements[i].title, keyword) ||
            containsIgnoreCase(announcements[i].message, keyword) ||
            containsIgnoreCase(announcements[i].date, keyword)) {
            printf("  [ANNOUNCEMENT] %s | %s\n",
                   announcements[i].title, announcements[i].date);
            found = 1;
        }
    }

    for (i = 0; i < eventCount; i++) {
        if (containsIgnoreCase(events[i].title, keyword) ||
            containsIgnoreCase(events[i].date, keyword) ||
            containsIgnoreCase(events[i].description, keyword)) {
            printf("  [EVENT] %s | %s\n", events[i].title, events[i].date);
            found = 1;
        }
    }

    if (!found) {
        printf("  No matching information found.\n");
    }

    printf("  ----------------------------------------------------------\n");
    pauseScreen();
}
