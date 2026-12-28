# Kevin's Brilliant Shell
## I. What is this ?
My introductory project to learning system programming, I tried to code a Unix shell for this project.
I also implement many things I learn from networking in here.

## II. Features
- Commands work like a normal Linux shell. Only runnable on Linux OS. (ls,cat,echo,...)
- Built-in commands: cd, help, quit, wordle
- Special commands: wordle : A command that allows you to play wordle in the shell :D
- Pipes (Using multiple commands link together using "|")
- Networking features (port scan & device scan)
- Low-level multiplayer game in terminal (rock paper scissor and connect 4)

## III.Installation Guide
Install the shell binary file in release on Linux computer. Then go into terminal in the same directory and type "./shell" to run it.
On WSL, go to your File Explorer, find the directory that you installed the shell in, and then Shift+Rightclick and select "Open Linux shell here"

## IV. How to use
- Type Linux bash commands and the shell executes them for you. 
- Type "wordle" to play Wordle in the shell.
- For the command to scan your port, type portscan <argument1> <argument2>. 1st argument is the IP address you want to scan (can try by scanning your local 127.0.0.1), second is the maximum number of ports you want to scan, (I suggest just give a big number, my command caps it down).
- For the command to scan devices in a network. Find the IP address of the network you're connecting to using ipconfig, then type devicescan Ip_address into the shell. Only putting in first 3 number in the Ip address only.
- For the rock paper scissors game, you need to have 2 terminals open to play with another person. One of you host the server by typing rpshost. Then the server is up and it will send you a code to connect. Now go into another terminal if you have already hosting the server in the current terminal and type rpsplay <roomcode> using the roomcode the server gave you. Then, wait for the other person to join in the same way using rpsplay and you two can start playing rock paper scissors.
- For the Connect 4 game, it works the same way. One of you host a server using cfourhost and then get the room code. Then type cfourplay with the roomcode to join the room and start playing Connect 4.



## V. AI declaration
- AI was used to explain c syntaxes, idioms.
- AI was used to ask for functions to print in colors (for Wordle)
- AI was used to ask for how to linked the .txt file into the binary file so it is not dependent on an extra .txt file
- AI was used to ask for syntaxes related to networking as there were a lot of functions and constants that I do not understand

## VI. Resource credits
- [Shell Guide](https://brennan.io/2015/01/16/write-a-shell-in-c/)
- [Pipe Guide1](https://linuxvox.com/blog/almost-perfect-c-shell-piping/#2-how-shells-handle-pipes-the-big-picture)
- [Pipe Guide2](https://www.cs.toronto.edu/~rupert/209/lec09.pdf)
- [Wordle wordlist](https://gist.github.com/DevilXD/6ad6cc1fe37872d069a795edd51233b2#file-wordle_words-txt)

