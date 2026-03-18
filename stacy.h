#ifndef STACY_H
#define STACY_H


#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>


#define RED     "\x1b[31m"
#define GREEN   "\x1b[32m"
#define YELLOW  "\x1b[33m"
#define BLUE    "\x1b[34m"
#define RESET   "\x1b[0m"

#define USERNAME_COLUMN_SIZE 32
#define EMAIL_COLUMN_SIZE 255


typedef struct{
    uint32_t id;
    char username[USERNAME_COLUMN_SIZE +1];
    char email[EMAIL_COLUMN_SIZE +1];
}__attribute__((packed))Row;


#define size_of_attribute(Struct,Attribute) sizeof(((Struct*)0)->Attribute)

static const uint32_t ID_SIZE = size_of_attribute(Row,id);

static const uint32_t USERNAME_SIZE = size_of_attribute(Row,username);
static const uint32_t EMAIL_SIZE = size_of_attribute(Row,email);

static const uint32_t ID_OFFSET = 0;
static const uint32_t USERNAME_OFFSET = ID_OFFSET + ID_SIZE;
static const uint32_t EMAIL_OFFSET = USERNAME_OFFSET + USERNAME_SIZE;
static const uint32_t ROW_SIZE = ID_SIZE + USERNAME_SIZE + EMAIL_SIZE;

#define TABLE_MAX_PAGES 100
static const uint32_t PAGE_SIZE = 4096;

static const uint32_t ROWS_PER_PAGE = PAGE_SIZE / ROW_SIZE;
static const uint32_t TABLE_MAX_ROWS = ROWS_PER_PAGE * TABLE_MAX_PAGES;

typedef struct{
    char* name;
    uint32_t number_of_rows;
    void* pages[TABLE_MAX_PAGES];
}Table;


typedef struct{
    char* buffer;
    size_t input_length;
    size_t buffer_length;
}InputBuffer;

typedef enum{

    INSERT_STATEMENT,
    SELECT_STATEMENT
}StatementType; 

typedef struct{

    StatementType type;
    Row row;
}DbCommand;


typedef enum{
    PREPARE_SUCCESS,
    PREPARE_SYNTAX_ERROR,
    PREPARE_UNKNOWN_COMMAND,
    PREPEARE_NEGATIVE_ID,
    PREPARE_PARSE_STRING_TOO_LONG
    

}StatementResults;

typedef enum{
    EXECUTE_SUCCESS,
    EXECUTE_FAILED,
    EXECUTE_TABLE_FULL
}ExecuteResult;

StatementResults prepare_statements(InputBuffer* input_buffer,DbCommand* command);
StatementResults prepare_insert(InputBuffer* input_buffer,DbCommand* command);



InputBuffer* new_input_buffer();

typedef enum{
    META_KNOWN_COMMAND_SUCCESS,
    META_UNKNOWN_COMMANDS

}MetaCommands;

ExecuteResult execute_insert_statement(Table* table,DbCommand* command);
ExecuteResult execute_select_statement(Table* table,DbCommand* command);
void clear_input_buffer();
MetaCommands execute_meta_commands(InputBuffer* input_buffer);


ExecuteResult execute_select_statement(Table* table,DbCommand* command);
void print_prompt();

void read_input(InputBuffer* input_buffer);

void print_db_banner();



Table* initiliaze_table();

ExecuteResult execute_database_commands(DbCommand* command,Table* table);

void print_row_format(Row* row);

void* free_table_allocation(Table* table);


void serialize_data(void* destination ,Row* source);

void deserialize_data(void* source, Row* destination);


void* row_to_select(Table* table,uint32_t row_number);

#endif