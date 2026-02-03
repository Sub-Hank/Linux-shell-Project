\# Linux Shell Implementation in C



\*\*Author:\*\* Subhankar Baidya  

\*\*Course:\*\* CPE 435 -03, University of Alabama in Huntsville  

\*\*Lab:\*\* Lab-03 – Build Your Own Linux Shell  

\*\*Date:\*\* 05 February 2025  



---



\## Project Overview



This project demonstrates the development of a custom \*\*Linux shell\*\* using \*\*C\*\*, showcasing an understanding of:



\- Command parsing and execution

\- Input/output redirection

\- Inter-process communication using pipes

\- Process management with `fork()` and `execvp()`



The shell simulates basic functionality of common UNIX/Linux shells such as `bash` or `sh`, allowing users to execute commands, redirect I/O, and chain commands via pipes.



---



\## Key Features



\- \*\*Execute commands\*\*: Run standard Linux commands (e.g., `ls`, `date`, `cat`) with arguments.  

\- \*\*Input/Output redirection\*\*: Support for `<` and `>` operators (e.g., `ls -l > output.txt`).  

\- \*\*Piping\*\*: Single-level pipes (`|`) connecting the output of one command to another (e.g., `ls -l | sort`).  

\- \*\*Exit\*\*: Terminate the shell gracefully using `exit`.  



---



\## Technical Highlights



\- \*\*Parsing Commands:\*\* Utilizes `strtok\_r()` to tokenize input while supporting multiple arguments and whitespace handling.  

\- \*\*Redirection:\*\* Implements `dup2()` for redirecting standard input and output streams.  

\- \*\*Pipes:\*\* Uses `pipe()` to create a communication channel between child processes for piping commands.  

\- \*\*Process Management:\*\* Forks child processes for command execution and waits for completion using `waitpid()`.  

\- \*\*Execution:\*\* Leverages `execvp()` for dynamic command execution with arbitrary arguments.



This project demonstrates practical understanding of \*\*Linux system calls, process management, and inter-process communication\*\*, which are foundational skills for systems programming, operating systems, and cybersecurity applications.



---



\## Compilation and Execution



\### Compile the Shell

```bash

gcc -o myshell myshell.c





Run the Shell

./myshell





The shell presents a prompt:



myshell>



Example Usage

myshell> ls -l

myshell> date

myshell> ls -l > a.txt

myshell> ls -l | sort

myshell> ls -l | sort > b.txt

myshell> exit



Sample Observations



Commands execute correctly, producing expected output.



Redirection works seamlessly: ls -l > a.txt creates a file with the output of ls -l.



Piping functions as intended: ls -l | sort sorts the directory listing.



The shell handles process creation, termination, and cleanup efficiently.



Demonstrates practical use of low-level Linux system calls and inter-process communication.

