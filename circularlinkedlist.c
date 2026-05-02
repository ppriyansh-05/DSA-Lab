#include <stdio.h>
#include <stdlib.h>

// Structure for Circular Linked List node
struct node {
    int data;
    struct node *next;
};

// Function to create a circular linked list
struct node* createList() {
    struct node *head = NULL, *temp = NULL, *newnode = NULL;
    int n, i, value;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++) {
        newnode = (struct node*) malloc(sizeof(struct node));
        if(newnode == NULL) {
            printf("Memory allocation failed!\n");
            exit(1);
        }

        printf("Enter data for node %d: ", i+1);
        scanf("%d", &value);

        newnode->data = value;
        newnode->next = NULL;

        if(head == NULL) {
            head = temp = newnode;
            head->next = head;  // circular link
        } else {
            temp->next = newnode;
            newnode->next = head;
            temp = newnode;
        }
    }
    return head;
}

// Display circular linked list
void displayList(struct node* head) {
    if(head == NULL) {
        printf("List is empty!\n");
        return;
    }
    struct node* temp = head;
    do {
        printf("%d", temp->data);
        temp = temp->next;
        if(temp != head) printf(" -> ");
    } while(temp != head);
    printf(" -> (back to head)\n");
}

// Reverse circular linked list
struct node* reverse(struct node* head) {
    if (head == NULL || head->next == head)
        return head;

    struct node *prev = NULL, *current = head, *next = NULL;

    do {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    } while (current != head);

    head->next = prev;   // old head should now point to new head
    head = prev;         // update head to new first node

    return head;
}

// Concatenate two circular linked lists
struct node* concatenate(struct node* head1, struct node* head2) {
    if(head1 == NULL) return head2;
    if(head2 == NULL) return head1;

    struct node *temp1 = head1, *temp2 = head2;

    // Find last nodes of both lists
    while(temp1->next != head1) temp1 = temp1->next;
    while(temp2->next != head2) temp2 = temp2->next;

    temp1->next = head2;
    temp2->next = head1;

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

            case 2: // Insert at beginning
                newnode = (struct node*) malloc(sizeof(struct node));
                printf("Enter data to insert at beginning: ");
                scanf("%d", &value);
                newnode->data = value;
                if(head == NULL) {
                    head = newnode;
                    head->next = head;
                } else {
                    temp = head;
                    while(temp->next != head) temp = temp->next;
                    newnode->next = head;
                    temp->next = newnode;
                    head = newnode;
                }
                printf("Inserted at beginning.\n");
                break;

            case 3: // Insert at end
                newnode = (struct node*) malloc(sizeof(struct node));
                printf("Enter data to insert at end: ");
                scanf("%d", &value);
                newnode->data = value;
                if(head == NULL) {
                    head = newnode;
                    head->next = head;
                } else {
                    temp = head;
                    while(temp->next != head) temp = temp->next;
                    temp->next = newnode;
                    newnode->next = head;
                }
                printf("Inserted at end.\n");
                break;

            case 4: // Insert at position
                newnode = (struct node*) malloc(sizeof(struct node));
                printf("Enter data to insert: ");
                scanf("%d", &value);
                newnode->data = value;

                printf("Enter position to insert at: ");
                scanf("%d", &pos);

                if(pos == 1) {
                    if(head == NULL) {
                        head = newnode;
                        head->next = head;
                    } else {
                        temp = head;
                        while(temp->next != head) temp = temp->next;
                        newnode->next = head;
                        temp->next = newnode;
                        head = newnode;
                    }
                } else {
                    temp = head;
                    for(i = 1; i < pos-1 && temp->next != head; i++) {
                        temp = temp->next;
                    }
                    newnode->next = temp->next;
                    temp->next = newnode;
                }
                printf("Inserted at position %d.\n", pos);
                break;

            case 5: // Delete from beginning
                if(head == NULL) {
                    printf("List is empty!\n");
                } else if(head->next == head) {
                    free(head);
                    head = NULL;
                } else {
                    temp = head;
                    while(temp->next != head) temp = temp->next;
                    struct node* del = head;
                    head = head->next;
                    temp->next = head;
                    free(del);
                }
                printf("Deleted from beginning.\n");
                break;

            case 6: // Delete from end
                if(head == NULL) {
                    printf("List is empty!\n");
                } else if(head->next == head) {
                    free(head);
                    head = NULL;
                } else {
                    temp = head;
                    struct node* prev = NULL;
                    while(temp->next != head) {
                        prev = temp;
                        temp = temp->next;
                    }
                    prev->next = head;
                    free(temp);
                }
                printf("Deleted from end.\n");
                break;

            case 7: // Delete from position
                if(head == NULL) {
                    printf("List is empty!\n");
                    break;
                }
                printf("Enter position to delete from: ");
                scanf("%d", &pos);

                if(pos == 1) {
                    if(head->next == head) {
                        free(head);
                        head = NULL;
                    } else {
                        temp = head;
                        while(temp->next != head) temp = temp->next;
                        struct node* del = head;
                        head = head->next;
                        temp->next = head;
                        free(del);
                    }
                } else {
                    temp = head;
                    struct node* prev = NULL;
                    for(i = 1; i < pos && temp->next != head; i++) {
                        prev = temp;
                        temp = temp->next;
                    }
                    if(i != pos) {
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
