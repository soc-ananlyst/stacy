#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "stacy.h"




int main(int argc, char* arrgv[]){
    Table* table = initiliaze_table();
    InputBuffer* input_buffer = new_input_buffer();
    //print_db_banner();

    while (true)
    {
        //print_db_banner();
        print_prompt();  //print the prompt until the user exits
        read_input(input_buffer);


        if(input_buffer->buffer[0] == '.')
        {
            switch (execute_meta_commands(input_buffer))
            {
            case (META_KNOWN_COMMAND_SUCCESS):
                printf("[+]Query Ok!");
            
                continue; // do not exit the loop
            case (META_UNKNOWN_COMMANDS):
                printf("%sInvalid or malformed command%s: '%s'\n",RED,RESET,input_buffer->buffer);
                printf("please use '.help' command to see list of commands\n");
                continue;
            }

        }
        else
        {

        
            
            DbCommand command;
            

            switch (prepare_statements(input_buffer,&command))
            {
            case (PREPARE_SUCCESS):
                /* code */
                break;
            case (PREPARE_SYNTAX_ERROR):
                printf("syntax error invalid query syntax: %s%s%s\n",YELLOW,input_buffer->buffer,RESET);
                printf("please use '.help' command to see list of commands\n");
                continue;
            case (PREPARE_UNKNOWN_COMMAND):
                printf("%sInvalid command%s: %s\n",RED,RESET,input_buffer->buffer);
                printf("please use '.help' command to see list of commands\n");
                continue;
            case (PREPARE_PARSE_STRING_TOO_LONG):
                printf("Error: string too long for specified column size");
                continue;
            case (PREPEARE_NEGATIVE_ID):
                printf("Invalid ID:cannot be a negative value");
                continue;
            
            default:
                return PREPARE_UNKNOWN_COMMAND;
                break;
            }

            switch (execute_database_commands(&command,table))
            {
            case (EXECUTE_SUCCESS):
                printf("[+]Query Ok!....\n"); //
                break;
            
            case (EXECUTE_FAILED):
                printf("[-]Failed to execute!...\n");
                break;
            
            default:
                break;
            }
        }
    }
    

}