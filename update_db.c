#include "header.h"


// Function to update database from backup file //

int update_db(Mnode *hash_table[], char *filename)
{
    FILE *fptr;

    char str[500];

    
    // Open backup file in read mode //
    fptr = fopen(filename, "r");

    // Check file opening //
    if (fptr == NULL)
    {
        return FAILURE;
    }

    
    // Read backup file line by line //
    while (fgets(str, sizeof(str), fptr) != NULL)
    {
        int index;

        char word[50];

        int file_count;

        
        // Remove newline character //
        str[strcspn(str, "\n")] = '\0';

        
        // Ignore invalid lines //
        if (str[0] != '#')
        {
            continue;
        }

        
        char *token;

        
        // Skip '#' and get first token //
        token = strtok(str + 1, ";");

        if (token == NULL)
            continue;

        
        // Extract hash index //
        index = atoi(token);

        
        // Extract word //
        token = strtok(NULL, ";");

        if (token == NULL)
            continue;

        strcpy(word, token);

        
        // Extract file count //
        token = strtok(NULL, ";");

        if (token == NULL)
            continue;

        file_count = atoi(token);

        
        // Create main node //
        Mnode *new_main;

        create_main_node(&new_main, word);

        
        // Update file count //
        new_main->f_count = file_count;

        
        // Pointers for sub node linked list //
        Snode *sub_head = NULL;

        Snode *sub_last = NULL;

        
        int i;

        
        // Create sub nodes based on file count //
        for (i = 0; i < file_count; i++)
        {
            char fname[50];

            int w_count;

            
            // Extract filename //
            token = strtok(NULL, ";");

            if (token == NULL)
                break;

            strcpy(fname, token);

            
            // Extract word count //
            token = strtok(NULL, ";");

            if (token == NULL)
                break;

            w_count = atoi(token);

            
            // Create sub node //
            Snode *new_sub;

            create_sub_node(&new_sub, fname);

            
            // Update word count //
            new_sub->w_count = w_count;

            
            /* Link sub nodes */
            if (sub_head == NULL)
            {
                sub_head = new_sub;

                sub_last = new_sub;
            }
            else
            {
                sub_last->sub_link = new_sub;

                sub_last = new_sub;
            }
        }

        
        // Attach sub node list to main node //
        new_main->sub_link = sub_head;

        
        // Insert main node into hash table //
        if (hash_table[index] == NULL)
        {
            // First node at index //
            hash_table[index] = new_main;
        }
        else
        {
            // Traverse till last main node //
            Mnode *temp = hash_table[index];

            while (temp->main_link != NULL)
            {
                temp = temp->main_link;
            }

            
            /* Attach new main node */
            temp->main_link = new_main;
        }
    }

    
    // Close backup file //
    fclose(fptr);

    
    return SUCCESS;
}