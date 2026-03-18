#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "stacy.h"


void print_prompt()
{
    printf("\nstacy>> ");
    fflush(stdout);
}


InputBuffer* new_input_buffer(){
    InputBuffer* input_buffer = (InputBuffer*)malloc(sizeof(InputBuffer));
    
    input_buffer->buffer = NULL;

    input_buffer->buffer_length = 0;
    input_buffer->input_length = 0;

    return input_buffer;


}

Table* initiliaze_table()
{
    Table* table = (Table*)malloc(sizeof(Table));
    table->number_of_rows = 0;
    table->name = NULL;
    
    for(uint32_t i = 0; i < TABLE_MAX_PAGES; i++)
    {
        table->pages[i] = NULL;
    }

    return table;
}

void* free_table_allocation(Table* table)
{
    for(int i = 0;table->pages[i];i++)
    {
        free(table->pages[i]);
    }

    free(table);
}


StatementResults prepare_statements (InputBuffer* input_buffer,DbCommand* command)
{
    if(strncmp(input_buffer->buffer,"insert",6) == 0)
    {
        return prepare_insert(input_buffer,command);
        /*
        command->type = INSERT_STATEMENT;

        int arguments_passed = sscanf(input_buffer->buffer, "insert %d %31s %253s",&(command->row.id),command->row.username,command->row.email);

        

        if(arguments_passed < 3)
        {
            return PREPARE_SYNTAX_ERROR;
        }

        return PREPARE_SUCCESS;
        */
    }
    if(strcmp(input_buffer->buffer,"select")== 0)
    {
        command->type = SELECT_STATEMENT;


        return PREPARE_SUCCESS;
    }

    return PREPARE_UNKNOWN_COMMAND;
}


void clear_input_buffer(InputBuffer* input_buffer)
{
    free(input_buffer->buffer);
    free(input_buffer);

}

/// @brief executes all commands known by the database eg INSERT,and SELECT STATEMENTS
/// @param command 
/// @param table 
/// @return 
ExecuteResult execute_database_commands(DbCommand* command,Table* table)
{
    switch (command->type)
    {
    case (INSERT_STATEMENT):
        
        return execute_insert_statement(table,command);
        //return EXECUTE_SUCCESS;
        
    case (SELECT_STATEMENT):
        return execute_select_statement(table,command);
        //return EXECUTE_SUCCESS;
    default:
        
        return EXECUTE_FAILED;
        break;
    }

    return EXECUTE_FAILED;

}


void read_input(InputBuffer* input_buffer)
{
    size_t user_input = getline(&(input_buffer->buffer),&(input_buffer->buffer_length),stdin);

    if(user_input <= 0)
    {
        printf("%sInvalid arguments:error parsing arguments%s",RED,RESET);
        exit(EXIT_FAILURE);
    }

    input_buffer->buffer_length = user_input -1;
    input_buffer->buffer[user_input -1] = 0;

    // fgets(input_buffer->buffer,sizeof(input_buffer->buffer),stdin);
    // input_buffer->buffer[sizeof(input_buffer->buffer) -1] = '\0';
}



void serialize_data(void* destination ,Row* source)
{
    memcpy(destination + ID_OFFSET,&(source->id),ID_SIZE);
    memcpy(destination + USERNAME_OFFSET,&(source->username),USERNAME_SIZE);
    memcpy(destination + EMAIL_OFFSET,&(source->email),EMAIL_SIZE);

}

void deserialize_data(void* source, Row* destination)
{
    memcpy(&(destination->id),source + ID_OFFSET,ID_SIZE);
    memcpy(&(destination->username),source + USERNAME_OFFSET,USERNAME_SIZE);
    memcpy(&(destination->email),source + EMAIL_OFFSET,EMAIL_SIZE);
}

StatementResults prepare_insert(InputBuffer* input_buffer,DbCommand* command)
{
    command->type = INSERT_STATEMENT;

    char* keyword = strtok(input_buffer->buffer," ");
    char* id_string = strtok(NULL, " ");
    char* username = strtok(NULL," ");
    char* email = strtok(NULL," ");


    int id = atoi(id_string);


    if(id_string == NULL || username == NULL || email == NULL )
    {
        return PREPARE_SYNTAX_ERROR;
    }

    if(id < 0)
    {
        return PREPEARE_NEGATIVE_ID;
    }

    if(strlen(email) > EMAIL_COLUMN_SIZE)
    {
        return PREPARE_PARSE_STRING_TOO_LONG;
    }
    if(strlen(username) > USERNAME_COLUMN_SIZE)
    {
        return PREPARE_PARSE_STRING_TOO_LONG;
    }

    command->row.id = id;
    strcpy(command->row.username,username);
    strcpy(command->row.email,email);

    return PREPARE_SUCCESS;

}

void* row_to_select(Table* table,uint32_t row_number)
{
    uint32_t page_number  = row_number / ROWS_PER_PAGE;

    void* page = table->pages[page_number];

    if(page == NULL)
    {
        page = table->pages[page_number] = malloc(PAGE_SIZE);
    }

    uint32_t row_offset = row_number % ROWS_PER_PAGE;
    uint32_t bytes_offset = row_offset * ROW_SIZE;

    return (char*) page + bytes_offset;
}

void print_row_format(Row* row)
{
    printf("(%d %s %s)\n",row->id,row->username,row->email);
}

ExecuteResult execute_insert_statement(Table* table,DbCommand* command)
{
    if(table->number_of_rows >= TABLE_MAX_ROWS)
    {
        printf("%sexecute table is full operation failed%s",RED,RESET);
        return EXECUTE_FAILED;
    }
    
    Row* operation_row = &(command->row);
   
    serialize_data(row_to_select(table,table->number_of_rows),operation_row);
    table->number_of_rows +=1;

    return EXECUTE_SUCCESS;
}




ExecuteResult execute_select_statement(Table* table,DbCommand* command)
{
    Row row;

    for(uint32_t i = 0; i < table->number_of_rows;i++)
    {
        deserialize_data(row_to_select(table,i),&row);
        print_row_format(&row);

        
    }

    return EXECUTE_SUCCESS;
}

MetaCommands execute_meta_commands(InputBuffer* input_buffer)
{
    Table* table = initiliaze_table();
    if(strcmp(input_buffer->buffer,".exit") == 0)
    {
        free(table);
        exit(EXIT_SUCCESS);
        return META_KNOWN_COMMAND_SUCCESS;
    }

    if(strcmp(input_buffer->buffer,".help")== 0)
    {
        printf("This is the help page\n");
        return META_KNOWN_COMMAND_SUCCESS;
    }
    if(strcmp(input_buffer->buffer,".clear") == 0)
    {
        system("clear");
        return META_KNOWN_COMMAND_SUCCESS;
    }

    return META_UNKNOWN_COMMANDS;

    

}

void print_db_banner()
{
    printf("\n\n%s====================================%s\n\n",YELLOW,RESET);

     printf("\n\n \t\t%sSTACY%s\t\t\n\n",BLUE,RESET);

      printf("\n\n%s===================================%s\n\n",YELLOW,RESET);
}