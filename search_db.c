#include "header.h"


// Function to search word in database //

int search_db(Mnode *hash_table[], char *word)
{
    int index;

    
    // Find hash index using first character //
    index = get_index(word[0]);

    
    // If index is empty -> word not present //
    if (hash_table[index] == NULL)
    {
        printf("INFO : Word not found\n");

        return FAILURE;
    }

    
    // Point to main node list //
    Mnode *m_temp = hash_table[index];

    
    // Traverse all main nodes //
    while (m_temp != NULL)
    {
        // Check whether word matches //
        if (strcmp(m_temp->word, word) == 0)
        {
            printf("\nWord Found Successfully\n");

            printf("----------------------------------\n");

            
            // Print word details //
            printf("Word        : %s\n", m_temp->word);

            printf("File Count  : %d\n", m_temp->f_count);

            
            // Traverse sub node list //
            Snode *s_temp = m_temp->sub_link;

            while (s_temp != NULL)
            {
                /* Print filename and word count */
                printf("File Name   : %s\n", s_temp->f_name);

                printf("Word Count  : %d\n", s_temp->w_count);

                
                s_temp = s_temp->sub_link;
            }

            printf("----------------------------------\n");

            
            return SUCCESS;
        }

        
        // Move to next main node //
        m_temp = m_temp->main_link;
    }

    
    // Word not found after traversal //
    printf("INFO : Word not found\n");

    
    return FAILURE;
}