# Welcome to My Readline
***

## Task
The goal of this project is to implement a function that reads a line from a file descriptor (fd) and returns it as a dynamically allocated string. The function should stop reading when either a newline character is encountered or the end-of-file (EOF) is reached. The newline character should not be included in the returned string. The function should handle memory allocation and reallocation as needed, and ensure proper cleanup to avoid memory leaks.

## Description
The project solves the problem by creating a function, my_readline, which reads from a file descriptor one character at a time, reallocating memory as needed, and stops when a newline or EOF is encountered. The solution ensures that the newline character is not included in the returned string and handles memory allocation and reallocation efficiently. The project also includes initialization and cleanup functions to manage the global buffer used for reading lines.

## Installation
To install and build the project, you can use the provided Makefile. Run the following commands: Make
To clean up the build files, use: Make clean
To completely clean and rebuild the project, use: Make re



## Usage
To use the my_readline function, compile the project and run the executable with a filename as an argument. Here is an example:

./my_readline file.txt

### The Core Team
Alessandro Poggio

<span><i>Made at <a href='https://qwasar.io'>Qwasar SV -- Software Engineering School</a></i></span>
<span><img alt='Qwasar SV -- Software Engineering School's Logo' src='https://storage.googleapis.com/qwasar-public/qwasar-logo_50x50.png' width='20px' /></span>
