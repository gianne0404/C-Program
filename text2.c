#include <stdio.h>
#include <stdlib.h>

struct date {
    int year;
    int month;
    int day;
};

struct student {
    int number;
    char name[10];
    double grade;
    struct date *birthday;
    struct student *next;
};

struct student *makeStudent(int number, const char *name,
                            double grade, int year,
                            int month, int day) {

    struct student *p = malloc(sizeof(struct student));

    if (p == NULL) {
        return NULL;
    }

    p->birthday = malloc(sizeof(struct date));

    if (p->birthday == NULL) {
        free(p);
        return NULL;
    }

    p->number = number;

    snprintf(p->name, sizeof(p->name), "%s", name);

    p->grade = grade;

    p->birthday->year = year;
    p->birthday->month = month;
    p->birthday->day = day;

    p->next = NULL;

    return p;
} 
                            

void freeList(struct student *head) {

    struct student *p = head;

    while (p != NULL) {
        struct student *next = p->next;

        free(p->birthday);
        free(p);

        p = next;
    }
}

int main(void) {

    struct student *head = NULL;
    struct student *tail = NULL;
    struct student *p;

    double total = 0.0;
    double average;
    struct student *best = NULL;

    struct student *s1 = makeStudent(
        2026111111, "Park", 3.42, 2005, 3, 15);

    struct student *s2 = makeStudent(
        2026222222, "Kim", 4.31, 2004, 11, 2);

    struct student *s3 = makeStudent(
        2026333333, "Lee", 2.98, 2006, 7, 21);

    if (s1 == NULL || s2 == NULL || s3 == NULL) {
        freeList(s1);
        freeList(s2);
        freeList(s3);
        printf("Memory allocation failed.\n");
        return 1;
    }


    int number, year, month, day;
    char name[10];
    double grade;

    printf("Enter student ID, name and grade:\n");

    if (scanf("%d %9s %lf", &number, name, &grade) != 3) {
        freeList(s1);
        freeList(s2);
        freeList(s3);
        return 1;
    }

    printf("Enter birthday (year month day):\n");

    // Second scanf
    if (scanf("%d %d %d", &year, &month, &day) != 3) {
        freeList(s1);
        freeList(s2);
        freeList(s3);
        return 1;
    }

    struct student *s4 = makeStudent(
        number, name, grade, year, month, day);

    if (s4 == NULL) {
        freeList(s1);
        freeList(s2);
        freeList(s3);
        printf("Memory allocation failed.\n");
        return 1;
    }


    head = s1;

    s1->next = s2;
    s2->next = s3;
    s3->next = s4;
    s4->next = NULL;


    int count = 1;

    for (p = head; p != NULL; p = p->next) {

        printf("\nStudent %d: ", count);

        printf("%d %s %.2f ", p->number,
               p->name, p->grade);

        printf("%04d-%02d-%02d\n",
               p->birthday->year,
               p->birthday->month,
               p->birthday->day);

        total += p->grade;

        if (best == NULL || p->grade > best->grade) {
            best = p;
        }

        count++;
    }

    

    average = total / 4.0;

    printf("\nTotal: %.2f\n", total);
    printf("Average: %.2f\n", average);
    printf("Best: %s\n", best->name);


    freeList(head);

    return 0;
}