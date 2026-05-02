#include <stdio.h>
#include <stdlib.h>

// Structure for Singly Linked List node
struct node {
    int data;
    struct node *next;
};

// Function to create a singly linked list and return its head
struct node* createList() {
    struct node *head = NULL, *temp = NULL, *newnode = NULL;
    int n, i, value;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++) {
        newnode = (struct node*) malloc(sizeof(struct node));
        if(newnode == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }

        printf("Enter data for node %d: ", i+1);
        scanf("%d", &value);

        newnode->data = value;
        newnode->next = NULL;

        if(head == NULL) {
            head = temp = newnode;   // first node
        } else {
            temp->next = newnode;    // link new node
            temp = newnode;
        }
    }
    return head;
}

// Function to display the list
void displayList(struct node* head) {
    struct node* temp = head;
    if (head == NULL) {
        printf("List is empty!\n");
        return;
    }

    while (temp != NULL) {
        printf("%d", temp->data);
        if (temp->next != NULL)
            printf(" -> ");
        temp = temp->next;
    }
    printf(" -> NULL\n");
}

// Function to reverse the list
struct node* reverse(struct node* head) {
    struct node *prev = NULL, *current = head, *next = NULL;

    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    return prev; // new head
}

// Function to concatenate two lists
struct node* concatenate(struct node* head1, struct node* head2) {
    if (head1 == NULL) return head2;
    if (head2 == NULL) return head1;

    struct node* temp = head1;
    while(temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = head2;
    return head1;
}

int main() {
    struct node *head = NULL, *head2 = NULL, *newnode, *temp;
    int choice, pos, i, value;

    while(1) {
        printf("\nMenu:\n");
        printf("1. Create List\n");
        printf("2. Insert at Beginning\n");
        printf("3. Insert at End\n");
        printf("4. Insert at Position\n");
        printf("5. Delete from Beginning\n");
        printf("6. Delete from End\n");
        printf("7. Delete from Position\n");
        printf("8. Reverse List\n");
        printf("9. Concatenate Two Lists\n");
        printf("10. Display List\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                head = createList();
                printf("List created successfully.\n");
                break;

            case 2:
                newnode = (struct node*) malloc(sizeof(struct node));
                printf("Enter data to insert at beginning: ");
                scanf("%d", &value);
                newnode->data = value;
                newnode->next = head;
                head = newnode;
                printf("Inserted at beginning.\n");
                break;

            case 3:
                newnode = (struct node*) malloc(sizeof(struct node));
                printf("Enter data to insert at end: ");
                scanf("%d", &value);
                newnode->data = value;
                newnode->next = NULL;
                if (head == NULL) {
                    head = newnode;
                } else {
                    temp = head;
                    while(temp->next != NULL) {
                        temp = temp->next;
                    }
                    temp->next = newnode;
                }
                printf("Inserted at end.\n");
                break;

            case 4:
                newnode = (struct node*) malloc(sizeof(struct node));
                printf("Enter data to insert: ");
                scanf("%d", &value);
                newnode->data = value;

                printf("Enter position to insert at: ");
                scanf("%d", &pos);

                if (pos == 1) {
                    newnode->next = head;
                    head = newnode;
                } else {
                    temp = head;
                    for(i = 1; i < pos-1 && temp != NULL; i++) {
                        temp = temp->next;
                    }
                    if(temp == NULL) {
                        printf("Invalid Position!\n");
                        free(newnode);
                    } else {
                        newnode->next = temp->next;
                        temp->next = newnode;
                    }
                }
                printf("Inserted at position %d.\n", pos);
                break;

            case 5:
                if(head == NULL) {
                    printf("List is empty!\n");
                } else {
                    temp = head;
                    head = head->next;
                    free(temp);
                    printf("Deleted from beginning.\n");
                }
                break;

            case 6:
                if(head == NULL) {
                    printf("List is empty!\n");
                } else if(head->next == NULL) {
                    free(head);
                    head = NULL;
                    printf("Deleted last node.\n");
                } else {
                    temp = head;
                    while(temp->next->next != NULL) {
                        temp = temp->next;
                    }
                    free(temp->next);
                    temp->next = NULL;
                    printf("Deleted from end.\n");
                }
                break;

            case 7:
                if(head == NULL) {
                    printf("List is empty!\n");
                    break;
                }
                printf("Enter position to delete from: ");
                scanf("%d", &pos);

                if(pos == 1) {
                    temp = head;
                    head = head->next;
                    free(temp);
                } else {
                    struct node* prev = head;
                    temp = head->next;
                    for(i = 2; i < pos && temp != NULL; i++) {
                        prev = temp;
                        temp = temp->next;
                    }
                    if(temp == NULL) {
                        printf("Invalid Position!\n");
                    } else {
                        prev->next = temp->next;
                        free(temp);
                    }
                }
                printf("Deleted from position %d.\n", pos);
                break;

            case 8:
                head = reverse(head);
                printf("List reversed.\n");
                break;

            case 9:
                printf("Create second list to concatenate:\n");
                head2 = createList();
                head = concatenate(head, head2);
                printf("Lists concatenated.\n");
                break;

            case 10:
                displayList(head);
                break;

            case 0:
                printf("Exiting...\n");
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}
