#include "header.h"


// Function to validate command line arguments 

int validate_cla(int argc, char *argv[], Flist **head)
{
    int i;

    
    // Check whether filenames are passed 
    if (argc <= 1)
    {
        printf("ERROR : Pass valid file names\n");

        return FAILURE;
    }

    
    // Traverse all command line arguments 
    for (i = 1; i < argc; i++)
    {
        /* Validate current file */
        if (validate_file(argv[i]) == SUCCESS)
        {
            /* Check whether file is duplicate */
            if (check_duplicate(*head, argv[i]) == SUCCESS)
            {
                /* Insert valid file into linked list */
                insert_at_last(head, argv[i]);
            }
            else
            {
                printf("INFO : %s is duplicate file\n", argv[i]);
            }
        }
        else
        {
            printf("INFO : %s is invalid file\n", argv[i]);
        }
    }

    
    // If no valid files are available 
    if (*head == NULL)
    {
        printf("ERROR : No valid files available\n");

        return FAILURE;
    }

    
    return SUCCESS;
}



// Function to validate individual file 

int validate_file(char *filename)
{
    FILE *fptr;

    
    // Check whether file has .txt extension 
    if (strstr(filename, ".txt") == NULL)
    {
        return FAILURE;
    }

    
    // Open file in read mode 
    fptr = fopen(filename, "r");

    
    // Check file opening 
    if (fptr == NULL)
    {
        return FAILURE;
    }

    
    // Move file pointer to end 
    fseek(fptr, 0, SEEK_END);

    
    // Check whether file is empty 
    if (ftell(fptr) == 0)
    {
        fclose(fptr);

        return FAILURE;
    }

    
    // Close file 
    fclose(fptr);

    
    return SUCCESS;
}



// Function to check duplicate filenames

int check_duplicate(Flist *head, char *filename)
{
    
    // Traverse file linked list 
    while (head != NULL)
    {
        // Compare filenames 
        if (strcmp(head->f_name, filename) == 0)
        {
            // Duplicate file found 
            return FAILURE;
        }

        
        head = head->link;
    }

    
    // File is unique 
    return SUCCESS;
}