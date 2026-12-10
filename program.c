#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50

typedef struct FriendNode
{
    int user_index;
    struct FriendNode *next;
} FriendNode;

typedef struct
{
    char name[MAX_NAME_LENGTH + 1];
    FriendNode *friends;
} User;

typedef struct
{
    int user_index;
    int mutual_friend_count;
} FriendSuggestion;

User *users = NULL;
int user_count = 0;
int user_capacity = 0;

void *checkedAllocation(void *allocation)
{
    if (allocation == NULL)
    {
        fprintf(stderr, "Out of memory.\n");
        exit(1);
    }
    return allocation;
}

int readLine(const char *prompt, char *buffer, int buffer_size)
{
    printf("%s", prompt);
    if (fgets(buffer, buffer_size, stdin) == NULL)
    {
        printf("\n");
        exit(0);
    }
    if (strchr(buffer, '\n') == NULL)
    {
        int next_character = getchar();
        if (next_character != '\n' && next_character != EOF)
        {
            while (next_character != '\n' && next_character != EOF)
            {
                next_character = getchar();
            }
            buffer[0] = '\0';
            printf("Input is too long.\n");
            return 0;
        }
    }
    buffer[strcspn(buffer, "\n")] = '\0';
    return 1;
}

void trimNameWhitespace(char *name)
{
    char *first_character = name;
    while (isspace((unsigned char)*first_character))
    {
        first_character++;
    }

    char *last_character = first_character + strlen(first_character);
    while (last_character > first_character &&
           isspace((unsigned char)last_character[-1]))
    {
        last_character--;
    }

    *last_character = '\0';
    if (first_character != name)
    {
        memmove(name, first_character,
                (size_t)(last_character - first_character) + 1);
    }
}

int findUserByName(const char *name)
{
    for (int i = 0; i < user_count; i++)
    {
        if (strcmp(users[i].name, name) == 0)
            return i;
    }
    return -1;
}

int askForUserIndex(const char *prompt)
{
    char name[MAX_NAME_LENGTH + 1];
    if (!readLine(prompt, name, sizeof name))
        return -1;
    trimNameWhitespace(name);

    int user_index = findUserByName(name);
    if (user_index == -1)
    {
        printf("User '%s' not found.\n", name);
    }
    return user_index;
}

int areFriends(int first_user_index, int second_user_index)
{
    for (FriendNode *friend = users[first_user_index].friends;
         friend != NULL;
         friend = friend->next)
    {
        if (friend->user_index == second_user_index)
        {
            return 1;
        }
    }
    return 0;
}

void addUser(void)
{
    char name[MAX_NAME_LENGTH + 1];
    if (!readLine("Enter name: ", name, sizeof name))
        return;
    trimNameWhitespace(name);

    if (name[0] == '\0')
    {
        printf("Name cannot be empty.\n");
        return;
    }
    if (findUserByName(name) != -1)
    {
        printf("User already exists.\n");
        return;
    }

    if (user_count == user_capacity)
    {
        user_capacity = user_capacity == 0 ? 4 : user_capacity * 2;
        users = checkedAllocation(
            realloc(users, (size_t)user_capacity * sizeof *users));
    }
    strcpy(users[user_count].name, name);
    users[user_count].friends = NULL;
    user_count++;
    printf("%s added.\n", name);
}

void addFriendLink(int user_index, int friend_index)
{
    FriendNode *new_friend = checkedAllocation(malloc(sizeof *new_friend));
    new_friend->user_index = friend_index;
    new_friend->next = users[user_index].friends;
    users[user_index].friends = new_friend;
}

void removeFriendLink(int user_index, int friend_index)
{
    FriendNode **link = &users[user_index].friends;
    while (*link != NULL)
    {
        if ((*link)->user_index == friend_index)
        {
            FriendNode *removed_friend = *link;
            *link = removed_friend->next;
            free(removed_friend);
            return;
        }
        link = &(*link)->next;
    }
}

void addFriendship(void)
{
    int first_user_index = askForUserIndex("First user: ");
    if (first_user_index == -1)
    {
        return;
    }

    int second_user_index = askForUserIndex("Second user: ");
    if (second_user_index == -1)
    {
        return;
    }

    if (first_user_index == second_user_index)
    {
        printf("A user cannot befriend themselves.\n");
        return;
    }
    if (areFriends(first_user_index, second_user_index))
    {
        printf("They are already friends.\n");
        return;
    }

    addFriendLink(first_user_index, second_user_index);
    addFriendLink(second_user_index, first_user_index);
    printf("%s and %s are now friends.\n",
           users[first_user_index].name, users[second_user_index].name);
}

void removeFriendship(void)
{
    int first_user_index = askForUserIndex("First user: ");
    if (first_user_index == -1)
    {
        return;
    }
    int second_user_index = askForUserIndex("Second user: ");
    if (second_user_index == -1)
    {
        return;
    }

    if (!areFriends(first_user_index, second_user_index))
    {
        printf("They are not friends.\n");
        return;
    }

    removeFriendLink(first_user_index, second_user_index);
    removeFriendLink(second_user_index, first_user_index);
    printf("Friendship removed.\n");
}

void showNetwork(void)
{
    if (user_count == 0)
    {
        printf("Network is empty.\n");
        return;
    }

    for (int user_index = 0; user_index < user_count; user_index++)
    {
        printf("%s ->", users[user_index].name);
        for (FriendNode *friend = users[user_index].friends;
             friend != NULL;
             friend = friend->next)
        {
            printf(" %s", users[friend->user_index].name);
        }
        printf("\n");
    }
}

void printPath(const int *parent, int user_index)
{
    if (parent[user_index] != user_index)
    {
        printPath(parent, parent[user_index]);
        printf(" -> ");
    }
    printf("%s", users[user_index].name);
}

void shortestPath(void)
{
    int start_user_index = askForUserIndex("From user: ");
    if (start_user_index == -1)
    {
        return;
    }
    int target_user_index = askForUserIndex("To user: ");
    if (target_user_index == -1)
    {
        return;
    }

    int *queue = checkedAllocation(
        malloc((size_t)user_count * sizeof *queue));
    int *parent = checkedAllocation(
        malloc((size_t)user_count * sizeof *parent));
    for (int i = 0; i < user_count; i++)
    {
        parent[i] = -1;
    }

    int queue_start = 0;
    int queue_end = 0;
    queue[queue_end++] = start_user_index;
    parent[start_user_index] = start_user_index;

    while (queue_start < queue_end &&
           parent[target_user_index] == -1)
    {
        int current_user_index = queue[queue_start++];
        for (FriendNode *friend = users[current_user_index].friends;
             friend != NULL;
             friend = friend->next)
        {
            if (parent[friend->user_index] == -1)
            {
                parent[friend->user_index] = current_user_index;
                queue[queue_end++] = friend->user_index;
            }
        }
    }

    if (parent[target_user_index] == -1)
    {
        printf("No connection found.\n");
    }
    else
    {
        int degree_of_separation = 0;
        for (int user_index = target_user_index;
             user_index != start_user_index;
             user_index = parent[user_index])
        {
            degree_of_separation++;
        }

        printf("Shortest connection: ");
        printPath(parent, target_user_index);
        printf("\nDegree of separation: %d\n", degree_of_separation);
    }
    free(queue);
    free(parent);
}

void depthFirstSearch(int user_index, int *visited)
{
    visited[user_index] = 1;
    printf("%s ", users[user_index].name);
    for (FriendNode *friend = users[user_index].friends;
         friend != NULL;
         friend = friend->next)
    {
        if (!visited[friend->user_index])
        {
            depthFirstSearch(friend->user_index, visited);
        }
    }
}

void showGroups(void)
{
    if (user_count == 0)
    {
        printf("Network is empty.\n");
        return;
    }

    int *visited = checkedAllocation(
        calloc((size_t)user_count, sizeof *visited));
    int group_number = 0;
    for (int user_index = 0; user_index < user_count; user_index++)
    {
        if (!visited[user_index])
        {
            printf("Group %d: ", ++group_number);
            depthFirstSearch(user_index, visited);
            printf("\n");
        }
    }
    free(visited);
}

void suggestFriends(void)
{
    int user_index = askForUserIndex("Suggest friends for: ");
    if (user_index == -1)
    {
        return;
    }

    FriendSuggestion *suggestions = checkedAllocation(
        malloc((size_t)user_count * sizeof *suggestions));
    int suggestion_count = 0;

    for (int candidate_index = 0;
         candidate_index < user_count;
         candidate_index++)
    {
        if (candidate_index == user_index ||
            areFriends(user_index, candidate_index))
        {
            continue;
        }

        int mutual_friend_count = 0;
        for (FriendNode *friend = users[user_index].friends;
             friend != NULL;
             friend = friend->next)
        {
            if (areFriends(friend->user_index, candidate_index))
            {
                mutual_friend_count++;
            }
        }

        if (mutual_friend_count > 0)
        {
            suggestions[suggestion_count].user_index = candidate_index;
            suggestions[suggestion_count].mutual_friend_count =
                mutual_friend_count;
            suggestion_count++;
        }
    }

    if (suggestion_count == 0)
    {
        printf("No suggestions.\n");
    }
    else
    {
        for (int i = 0; i < suggestion_count; i++)
        {
            for (int j = i + 1; j < suggestion_count; j++)
            {
                int has_more_mutual_friends =
                    suggestions[j].mutual_friend_count >
                    suggestions[i].mutual_friend_count;
                int wins_alphabetical_tie =
                    suggestions[j].mutual_friend_count ==
                        suggestions[i].mutual_friend_count &&
                    strcmp(users[suggestions[j].user_index].name,
                           users[suggestions[i].user_index].name) < 0;

                if (has_more_mutual_friends || wins_alphabetical_tie)
                {
                    FriendSuggestion temporary = suggestions[i];
                    suggestions[i] = suggestions[j];
                    suggestions[j] = temporary;
                }
            }
        }

        for (int i = 0; i < suggestion_count; i++)
        {
            int suggested_user_index = suggestions[i].user_index;
            printf("%s (%d mutual)\n",
                   users[suggested_user_index].name,
                   suggestions[i].mutual_friend_count);
        }
    }
    free(suggestions);
}

void freeNetwork(void)
{
    for (int user_index = 0; user_index < user_count; user_index++)
    {
        FriendNode *friend = users[user_index].friends;
        while (friend != NULL)
        {
            FriendNode *next_friend = friend->next;
            free(friend);
            friend = next_friend;
        }
    }
    free(users);
}

int main(void)
{
    char choice[10];

    while (1)
    {
        printf("\n===== Social Network Connection Finder =====\n"
               "1. Add user\n"
               "2. Add friendship\n"
               "3. Remove friendship\n"
               "4. Show network\n"
               "5. Find shortest connection (BFS)\n"
               "6. Show friend groups (DFS)\n"
               "7. Suggest friends\n"
               "0. Exit\n");
        if (!readLine("Choice: ", choice, sizeof choice))
            continue;

        if (strlen(choice) != 1)
        {
            printf("Invalid choice.\n");
            continue;
        }

        switch (choice[0])
        {
        case '1':
            addUser();
            break;
        case '2':
            addFriendship();
            break;
        case '3':
            removeFriendship();
            break;
        case '4':
            showNetwork();
            break;
        case '5':
            shortestPath();
            break;
        case '6':
            showGroups();
            break;
        case '7':
            suggestFriends();
            break;
        case '0':
            freeNetwork();
            return 0;
        default:
            printf("Invalid choice.\n");
        }
    }
}