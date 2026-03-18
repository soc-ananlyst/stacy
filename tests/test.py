#! /usr/bin/python3

import subprocess

def run_script(commands):
    process = subprocess.Popen(['../stacy'],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.PIPE,text=True)

    input_string = "\n".join(commands) + "\n .exit \n"
    output = process.communicate(input=input_string)




def insert_select():
    commands = [
        "insert 1 user user@email.com",
        "select",
        ".exit"
                ]
    
    output = run_script(commands=commands)

    
    assert "[+]Query Ok!...." in output
    assert "(1 user user@email.com)" in output




    
    

