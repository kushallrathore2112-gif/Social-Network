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

void addFriendship(void) {
    int a = askUser("First user: ");
    if (a == -1) return;
    int b = askUser("Second user: ");
    if (b == -1) return;

    if (a == b) { printf("A user cannot befriend themselves.\n"); return; }
    if (areFriends(a, b)) { printf("They are already friends.\n"); return; }

    addEdge(a, b);
    addEdge(b, a);
    printf("%s and %s are now friends.\n", users[a].name, users[b].name);
}

void removeFriendship(void) {
    int a = askUser("First user: ");
    if (a == -1) return;
    int b = askUser("Second user: ");
    if (b == -1) return;

    if (!areFriends(a, b)) { printf("They are not friends.\n"); return; }

    removeEdge(a, b);
    removeEdge(b, a);
    printf("Friendship removed.\n");
}

void showNetwork(void) {
    if (count == 0) { printf("Network is empty.\n"); return; }
    for (int i = 0; i < count; i++) {
        printf("%s ->", users[i].name);
        for (Node *n = users[i].friends; n; n = n->next)
            printf(" %s", users[n->user].name);
        printf("\n");
    }
}

void printPath(const int *parent, int v) {
    if (parent[v] != v) {
        printPath(parent, parent[v]);
        printf(" -> ");
    }
    printf("%s", users[v].name);
}

void shortestPath(void) {
    int src = askUser("From user: ");
    if (src == -1) return;
    int dest = askUser("To user: ");
    if (dest == -1) return;

    int *queue = check(malloc(count * sizeof(int)));
    int *parent = check(malloc(count * sizeof(int)));
    for (int i = 0; i < count; i++)
        parent[i] = -1;

    int front = 0, rear = 0;
    queue[rear++] = src;
    parent[src] = src;

    while (front < rear && parent[dest] == -1) {
        int u = queue[front++];
        for (Node *n = users[u].friends; n; n = n->next) {
            if (parent[n->user] == -1) {
                parent[n->user] = u;
                queue[rear++] = n->user;
            }
        }
    }

    if (parent[dest] == -1) {
        printf("No connection found.\n");
    } else {
        int steps = 0;
        for (int v = dest; v != src; v = parent[v])
            steps++;
        printf("Shortest connection: ");
        printPath(parent, dest);
        printf("\nDegree of separation: %d\n", steps);
    }
    free(queue);
    free(parent);
}