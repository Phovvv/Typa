#include <stddef.h>
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>  
#include <unistd.h> // to work with files
#include <termios.h> // that set the tty 
#include <signal.h> //handles the crash => put on the old termios 
#include <sys/ioctl.h> //gives me number of lines and char by line

static struct termios old_termios, new_termios;
static size_t text_length = 45;
static size_t text_height = 6;


void reset_terminal(){
    printf("\e]m"); //rst colors chg
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &old_termios);
}

void set_terminal(){
    tcgetattr(STDIN_FILENO, &old_termios);
    new_termios = old_termios;
    new_termios.c_lflag &= ~(ICANON | ECHO); // turn on non-cannonical input + off echo 
    new_termios.c_cc[VMIN] = 1;//waits until a key is pressed
    new_termios.c_cc[VTIME] = 0; // choose the first mode of non-cannonical input 
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &new_termios); //tcsaflush to empty the buffer before our changes
    atexit(reset_terminal); //save reset_terminal as the function to call when program quit but not with ctrl^c
}


char next_char(){
    return 'a';
}


void show(){
    struct winsize win_s;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &win_s) == -1 || win_s.ws_col < 45 || win_s.ws_row < 6){
        printf("Problem With Windows");
        return;
    }
    int col = win_s.ws_col;
    int rows = win_s.ws_row;
    for(int i = 0 ; i<(rows/2-text_height/2) ; ++i ){
        printf("\n");

    }
    for(int i = 0 ; i<text_height ; ++i){
        for( int j = 0 ; j<(col/2-text_length/2) ; ++j){
        printf(" ");
        }

        for(int j = 0 ; j < text_length ; ++j){
            char next_char = 'a';
            printf("%c", next_char);
        }
        for(int j = 0 ; j<(col/2-text_length/2) ; ++j){
        printf(" "); 
        }
        printf("\n");
    }

    for(int i = 0 ; i<(rows/2-text_height/2) ; ++i ){
        printf("\n");
    }

}

int main(){
    set_terminal();
    char c;
    show();
    while (read(STDIN_FILENO, &c, 1) == 1 && c!='q'){
        printf("%c", c );
        fflush(stdout); // forces the terminal to show
    }
    reset_terminal();
    return 0;

}
