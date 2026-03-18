#! /usr/bin/python3

import subprocess


def run_script():
    process = subprocess.Popen(['../stacy'],stdin=subprocess.PIPE)