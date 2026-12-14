#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>  
#include <unistd.h> // to work with files
#include <termios.h> // that set the tty 
#include <signal.h> //handles the crash

static struct termios old_termios, new_termios;


void reset_terminal(){
    printf("\e]m"); //rst colors chg
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &old_termios);
}

void set_terminal(){
    tcgetattr(STDIN_FILENO, &old_termios);
    new_termios = old_termios;
    new_termios.c_lflag &= ~(ICANON | ECHO); // turn on non-cannonical input + off echo 
    new_termios.c_cc[VMIN] = 1;
    new_termios.c_cc[VTIME] = 0; // choose the first mode of non-cannonical input 
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &new_termios); //tcsaflush to empty the buffer before our changes
    atexit(reset_terminal); //save reset_terminal as the function to call when program quit but not with ctrl^c
}




int main(){
    set_terminal();
    char c;
    while (read(STDIN_FILENO, &c, 1) == 1 && c!='q'){
        printf("%c", c );
        fflush(stdout); // forces the terminal to show
    }
    reset_terminal();
    return 0;

}
