#include "header.h"


// Function to insert file node at last //

int insert_at_last(Flist **head, char *f_name)
{
    Flist *new;
    Flist *temp;

    
    / Allocate memory for new node //
    new = malloc(sizeof(Flist));

    // Check memory allocation /
    if (new == NULL)
    {
        return FAILURE;
    }

    
    // Store filename and initialize link //
    strcpy(new->f_name, f_name);
    new->link = NULL;

    
    // If list is empty -> make new node as first node //
    if (*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }

    
    // Traverse till last node //
    temp = *head;

    while (temp->link != NULL)
    {
        temp = temp->link;
    }

    
    // Attach new node at end //
    temp->link = new;

    return SUCCESS;
}



// Function to print file linked list //

void print_list(Flist *head)
{
    // Check if list is empty //
    if (head == NULL)
    {
        printf("INFO : File list is empty\n");
        return;
    }

    
    printf("\nValidated Files :\n");

    
    // Traverse and print filenames //
    while (head != NULL)
    {
        printf("%s -> ", head->f_name);

        head = head->link;
    }

    
    // End of linked list //
    printf("NULL\n");
}