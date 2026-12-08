#include <stdio.h>
#include <stdlib.h>
#include <string.h>
 
#define NAME_LEN 50
 
typedef struct Node {
    int user;
    struct Node *next;
} Node;
 
typedef struct {
    char name[NAME_LEN];
    Node *friends;
} User;
 
User *users = NULL;
int count = 0, capacity = 0;
 
void *check(void *p) {
    if (!p) {
        printf("Out of memory!\n");
        exit(1);
    }
    return p;
}
 
void readLine(const char *prompt, char *out, int size) {
    printf("%s", prompt);
    if (!fgets(out, size, stdin)) {
        printf("\n");
        exit(0);
    }
    if (!strchr(out, '\n')) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
    out[strcspn(out, "\n")] = '\0';
}
 
int findUser(const char *name) {
    for (int i = 0; i < count; i++)
        if (strcmp(users[i].name, name) == 0)
            return i;
    return -1;
}
 
int askUser(const char *prompt) {
    char name[NAME_LEN];
    readLine(prompt, name, NAME_LEN);
    int id = findUser(name);
    if (id == -1)
        printf("User '%s' not found.\n", name);
    return id;
}
 
int areFriends(int a, int b) {
    for (Node *n = users[a].friends; n; n = n->next)
        if (n->user == b)
            return 1;
    return 0;
}
void addUser(void) {
    char name[NAME_LEN];
    readLine("Enter name: ", name, NAME_LEN);

    if (name[0] == '\0') { printf("Name cannot be empty.\n"); return; }
    if (findUser(name) != -1) { printf("User already exists.\n"); return; }

    if (count == capacity) {
        capacity = capacity ? capacity * 2 : 4;
        users = check(realloc(users, capacity * sizeof(User)));
    }
    strcpy(users[count].name, name);
    users[count].friends = NULL;
    count++;
    printf("%s added.\n", name);
}

void addEdge(int from, int to) {
    Node *n = check(malloc(sizeof(Node)));
    n->user = to;
    n->next = users[from].friends;
    users[from].friends = n;
}

void removeEdge(int from, int to) {
    Node **p = &users[from].friends;
    while (*p) {
        if ((*p)->user == to) {
            Node *dead = *p;
            *p = dead->next;
            free(dead);
            return;
        }
        p = &(*p)->next;
    }
}
