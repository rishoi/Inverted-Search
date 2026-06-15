#include "header.h"


// Function to display database //

int display_db(Mnode *hash_table[])
{
    int i;

    Mnode *m_temp;
    Snode *s_temp;

    
    // Print table heading //
    printf("\n====================================================================================================\n");

    printf("%-10s %-15s %-15s %-20s %-10s\n",
           "Index",
           "Word",
           "Filecount",
           "Filename",
           "Wordcount");

    printf("====================================================================================================\n");


    // Traverse all hash table indexes //
    for (i = 0; i < HASH_SIZE; i++)
    {
        /* Point to main node at current index */
        m_temp = hash_table[i];

        
        // Traverse all main nodes //
        while (m_temp != NULL)
        {
            /* Point to first sub node */
            s_temp = m_temp->sub_link;

            
            // Print first subnode details along with main node details //
            printf("%-10d %-15s %-15d %-20s %-10d\n",
                   i,
                   m_temp->word,
                   m_temp->f_count,
                   s_temp->f_name,
                   s_temp->w_count);

            
            // Move to next sub node //
            s_temp = s_temp->sub_link;

            
            // Print remaining subnodes //
            while (s_temp != NULL)
            {
                // Main node columns kept empty for formatting //
                printf("%-10s %-15s %-15s %-20s %-10d\n",
                       "",
                       "",
                       "",
                       s_temp->f_name,
                       s_temp->w_count);

                s_temp = s_temp->sub_link;
            }

            
            // Separator line after each word entry //
            printf("----------------------------------------------------------------------------------------------------\n");

            // Move to next main node //
            m_temp = m_temp->main_link;
        }
    }

    
    return SUCCESS;
}