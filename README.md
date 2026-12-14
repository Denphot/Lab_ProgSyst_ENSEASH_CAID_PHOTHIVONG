# Lab_ProgSyst_ENSEASH_CAID_PHOTHIVONG

The goal of these Lab sessions is to write a micro shell that can run commands.

## Question 1, Welcome Message and prompt :

( each questions code is in the file enseahvi.c for question i, here for Q1 its in the file enseahv1.c )

![image](screen/q1.png)

Here we can see in the terminal that our display have the intended behavior.

## Question 2, Input command and return output :

![image](screen/q2.png)

Here we tested the code on the fortune function ( who doesn't take any argument ).

## Question 3, Exiting the shell via 'exit' or ctrl+d :

![image](screen/q3.png)

We can see here that our exit command works as intended.

## Question 4, Return code or signal in the prompt :

![image](screen/q4.png)

Here we tested the code with several different case to ensure its functioning.

## Question 5, Measuring clock_gettime to get the execution time :

![image](screen/q5.png)

Here we tested the code with several call of ls and fortune, its displayed in ms for convenience.

## Question 6, Complex command execution with arguments :

![image](screen/q6.png)

Here we tested the code by making a new file and a new folder, unfortunately we couldn't use cd to go inside the folder.

![image](screen/q62.png)

Here we tried with more complex functions, we even managed to install an application through the micro shell.

![image](screen/q63.png)

Above you can see another example with the sleep command.

## Question 7, Redirections management :

![image](screen/q7.png)

In this here example, redirections are used to write the output of ls to the liste.txt file (Note that if it already exists, it will be rewritten due to the O_TRUNC flag).
The input redirection uses wc -l to count the number of lines in the liste.txt file.





