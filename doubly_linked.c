#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int val;
    struct node* next;
} Node;

typedef struct list {
    int len;
    Node* head;
} List;

void insertFront(int val, List* l)
{
    Node* new = (Node*)malloc(sizeof(Node));

    if (new == NULL) {
        printf("Error, could not allocate memory\n");
        return;
    }

    new->val = val;
    new->next = l->head;
    l->head = new;

    l->len++;
    printf("Inserted %d at front\n", val);
}

void deleteFront(List* l)
{
    if (l->head == NULL) {
        printf("Error, cannot delete from empty list\n");
        return;
    }

    Node* temp = l->head;
    l->head = temp->next;

    printf("Deleted %d from front\n", temp->val);
    free(temp);
    l->len--;
}

void insertBack(int val, List* l)
{
    Node* new = (Node*)malloc(sizeof(Node));

    if (new == NULL) {
        printf("Error, could not allocate memory\n");
        return;
    }

    new->val = val;
    new->next = NULL;

    if (l->head == NULL) {
        l->head = new;
    } else {
        Node* temp = l->head;
        // walk to end of list
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = new;
    }

    l->len++;
    printf("Inserted %d at back\n", val);
}

void deleteBack(List* l)
{
    if (l->head == NULL) {
        printf("Error, cannot delete from empty list\n");
        return;
    }

    // only one item in list
    if (l->head->next == NULL) {
        printf("Deleted %d from back\n", l->head->val);
        free(l->head);
        l->head = NULL;
    } else {
        Node* temp = l->head;
        // walk to back
        while (temp->next->next != NULL)
            temp = temp->next;

        printf("Deleted %d from back\n", temp->next->val);
        free(temp->next);
        temp->next = NULL;
    }

    l->len--;
}

void findValue(int val, List* l)
{
    Node* temp = l->head;
    while (temp != NULL) {
        if (temp->val == val) {
            printf("%d is in the list\n", val);
            return;
        }
        temp = temp->next;
    }
    printf("%d is not in the list\n", val);
}

void printList(List* l)
{
    printf("List:");
    Node* temp = l->head;
    while (temp != NULL) {
        printf(" %d", temp->val);
        temp = temp->next;
    }
    printf("\n");
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        printf("Error, no input file given\n");
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error, couldn't open file: %s\n", argv[1]);
        return 1;
    }

    List l;
    l.len = 0;
    l.head = NULL;

    int command, val;
    while (fscanf(fp, "%d", &command) == 1)
    {
        switch(command) {
            case 0:
                fclose(fp);
                return 0;

            case 1: // insert front
                fscanf(fp, "%d", &val); // read in value
                insertFront(val, &l);
                break;

            case 2: // delete front
                deleteFront(&l);
                break;

            case 3: // insert back
                fscanf(fp, "%d", &val);
                insertBack(val, &l);
                break;

            case 4: // delete back
                deleteBack(&l);
                break;

            case 5: // find value
                fscanf(fp, "%d", &val);
                findValue(val, &l);
                break;

            case 6: // print list
                printList(&l);
                break;
        }
    }

    fclose(fp);
    return 0;
}
