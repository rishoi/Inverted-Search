#include "header.h"


// Create database //

int create_db(Flist *head, Mnode *hash_table[])
{
    char word[50];
    int index;

    FILE *fptr;

    
    // Traverse through all files in file linked list //
    while (head != NULL)
    {
        // Open current file in read mode //
        fptr = fopen(head->f_name, "r");

        // If file not opened, move to next file //
        if (fptr == NULL)
        {
            head = head->link;
            continue;
        }

        
        // Read file word by word //
        while (fscanf(fptr, "%s", word) != EOF)
        {
            // Find hash index using first character //
            index = get_index(word[0]);

            
            // If hash index is empty -> create first main node //
            if (hash_table[index] == NULL)
            {
                Mnode *new_main;
                Snode *new_sub;

                
                // Create main node for word //
                create_main_node(&new_main, word);

                // Create sub node for filename //
                create_sub_node(&new_sub, head->f_name);

                
                // Initialize counts //
                new_main->f_count = 1;
                new_sub->w_count = 1;

                
                // Link sub node to main node //
                new_main->sub_link = new_sub;

                
                // Store main node in hash table //
                hash_table[index] = new_main;
            }

            
            // If index already contains nodes //
            else
            {
                Mnode *temp = hash_table[index];
                Mnode *prev = NULL;

                
                // Traverse main nodes to search word //
                while (temp != NULL)
                {
                    // If word already exists //
                    if (strcmp(temp->word, word) == 0)
                    {
                        Snode *s_temp = temp->sub_link;

                        
                        // Search filename in sub nodes //
                        while (s_temp != NULL)
                        {
                            // Same file found //
                            if (strcmp(s_temp->f_name, head->f_name) == 0)
                            {
                                // Increase word count //
                                s_temp->w_count++;
                                break;
                            }

                            s_temp = s_temp->sub_link;
                        }

                        
                        // File not present in sub list //
                        if (s_temp == NULL)
                        {
                            Snode *new_sub;

                            // Create new sub node for new file //
                            create_sub_node(&new_sub, head->f_name);

                            new_sub->w_count = 1;

                            // Insert sub node at beginning //
                            new_sub->sub_link = temp->sub_link;

                            temp->sub_link = new_sub;

                            // Increase file count //
                            temp->f_count++;
                        }

                        // Word processed, stop searching //
                        break;
                    }

                    prev = temp;
                    temp = temp->main_link;
                }

                
                // Word not found in main list /
                if (temp == NULL)
                {
                    Mnode *new_main;
                    Snode *new_sub;

                    
                    // Create new main node and sub node //
                    create_main_node(&new_main, word);

                    create_sub_node(&new_sub, head->f_name);

                    
                    // Initialize counts //
                    new_main->f_count = 1;
                    new_sub->w_count = 1;

                    
                    // Link sub node to main node //
                    new_main->sub_link = new_sub;

                    
                    // Attach new main node at end //
                    prev->main_link = new_main;
                }
            }
        }

        // Close current file //
        fclose(fptr);

        // Move to next file //
        head = head->link;
    }

    return SUCCESS;
}



// Function to create main node //

int create_main_node(Mnode **new_main, char *word)
{
    // Allocate memory for main node //
    *new_main = malloc(sizeof(Mnode));

    // Check memory allocation //
    if (*new_main == NULL)
    {
        return FAILURE;
    }

    
    // Store word in node //
    strcpy((*new_main)->word, word);

    // Initialize values //
    (*new_main)->f_count = 0;
    (*new_main)->sub_link = NULL;
    (*new_main)->main_link = NULL;

    return SUCCESS;
}



// Function to create sub node //

int create_sub_node(Snode **new_sub, char *f_name)
{
    // Allocate memory for sub node //
    *new_sub = malloc(sizeof(Snode));

    // Check memory allocation //
    if (*new_sub == NULL)
    {
        return FAILURE;
    }

    
    // Store filename //
    strcpy((*new_sub)->f_name, f_name);

    // Initialize values //
    (*new_sub)->w_count = 0;
    (*new_sub)->sub_link = NULL;

    return SUCCESS;
}



// Function to calculate hash index //

int get_index(char ch)
{
    // Convert character to lowercase //
    ch = tolower(ch);

    
    // If alphabet -> return index 0 to 25 //
    if (ch >= 'a' && ch <= 'z')
    {
        return ch - 'a';
    }

    
    // Special characters and digits -> index 26 //
    return 26;
}