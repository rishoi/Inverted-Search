#include "header.h"


// Function to save database into backup file //

int save_db(Mnode *hash_table[], char *filename)
{
    int i;

    FILE *fptr;

    
    // Open backup file in write mode //
    fptr = fopen(filename, "w");

    // Check file opening //
    if (fptr == NULL)
    {
        return FAILURE;
    }

    
    // Traverse all hash table indexes //
    for (i = 0; i < HASH_SIZE; i++)
    {
        // Point to main node at current index //
        Mnode *m_temp = hash_table[i];

        
        // Skip empty indexes //
        if (m_temp == NULL)
        {
            continue;
        }

        
        // Traverse all main nodes //
        while (m_temp != NULL)
        {
            // Save index, word and file count //
            fprintf(fptr,
                    "#%d;%s;%d;",
                    i,
                    m_temp->word,
                    m_temp->f_count);

            
            // Traverse sub node list //
            Snode *s_temp = m_temp->sub_link;

            while (s_temp != NULL)
            {
                // Save filename and word count //
                fprintf(fptr,
                        "%s;%d;",
                        s_temp->f_name,
                        s_temp->w_count);

                s_temp = s_temp->sub_link;
            }

            
            // Mark end of one database entry //
            fprintf(fptr, "#\n");

            
            // Move to next main node //
            m_temp = m_temp->main_link;
        }
    }

    
    // Close backup file //
    fclose(fptr);

    
    return SUCCESS;
}