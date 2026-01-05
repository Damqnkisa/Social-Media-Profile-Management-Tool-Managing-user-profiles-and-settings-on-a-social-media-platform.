#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct node
{
    char username[50];
    char bio[200];
    bool is_private;
    struct node *next;
}
node;

node *create_user(char *user, char *bio, bool privacy);
void print_profiles(node *head);
void find_user(node *head, char *user);
void free_memory(node *head);

int main(void)
{
    node *list = NULL;
    int choice;

    while (true)
    {
        printf("\n1. Create Profile\n2. List Profiles\n3. Search User\n4. Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) break;
        getchar();

        if (choice == 1)
        {
            char user[50], bio[200];
            int priv;

            printf("Username: ");
            fgets(user, sizeof(user), stdin);
            user[strcspn(user, "\n")] = 0;

            printf("Bio: ");
            fgets(bio, sizeof(bio), stdin);
            bio[strcspn(bio, "\n")] = 0;

            printf("Private (1 for Yes, 0 for No): ");
            scanf("%d", &priv);

            node *n = create_user(user, bio, (bool)priv);
            n->next = list;
            list = n;
        }
        else if (choice == 2)
        {
            print_profiles(list);
        }
        else if (choice == 3)
        {
            char target[50];
            printf("Target username: ");
            fgets(target, sizeof(target), stdin);
            target[strcspn(target, "\n")] = 0;
            find_user(list, target);
        }
        else if (choice == 4)
        {
            break;
        }
    }

    free_memory(list);
    return 0;
}

node *create_user(char *user, char *bio, bool privacy)
{
    node *n = malloc(sizeof(node));
    if (n == NULL) exit(1);

    strcpy(n->username, user);
    strcpy(n->bio, bio);
    n->is_private = privacy;
    n->next = NULL;
    
    return n;
}

void print_profiles(node *head)
{
    for (node *ptr = head; ptr != NULL; ptr = ptr->next)
    {
        printf("\nUser: %s\nBio: %s\nStatus: %s\n", 
               ptr->username, ptr->bio, ptr->is_private ? "Private" : "Public");
    }
}

void find_user(node *head, char *user)
{
    for (node *ptr = head; ptr != NULL; ptr = ptr->next)
    {
        if (strcmp(ptr->username, user) == 0)
        {
            printf("User found: %s (Bio: %s)\n", ptr->username, ptr->bio);
            return;
        }
    }
    printf("User not found.\n");
}

void free_memory(node *head)
{
    while (head != NULL)
    {
        node *tmp = head->next;
        free(head);
        head = tmp;
    }
}