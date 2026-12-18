#include <stddef.h>
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>  
#include <unistd.h> // to work with files
#include <termios.h> // that set the tty 
#include <signal.h> //handles the crash => put on the old termios 
#include <sys/ioctl.h> //gives me number of lines and char by line

typedef struct word {int length ; char string[9];} word ;  // define type word as struct word

static struct termios old_termios, new_termios;
static size_t text_length = 45;
static size_t text_height = 6;
static size_t word_nbr = 50;
static word text[50];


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

int char_to_int(char a){
    switch (a) {
        case ('0'):
            return(0);
        case ('1'):
            return(1);
        case ('2'):
            return(2);
        case ('3'):
            return(3);
        case ('4'):
            return(4);
        case ('5'):
            return(5);
        case ('6'):
            return(6);
        case ('7'):
            return(7);
        case ('8'):
            return(8);
        case ('9'):
            return(9);
    }
    return(0);
}


void assign_word( word* wrd ){
    FILE* fptr = fopen("words.txt", "r");
    char nbl;
    fgets(&nbl, 1, fptr);
    int inbrltr = char_to_int(nbl);
    char word_char[9];
    fgets(word_char, inbrltr, fptr);
    wrd->length=inbrltr;
    for(int i = 0 ; i < 9 ; ++i ){ //could replace that by memcpy
        wrd->string[i] = word_char[i];
    }
}


void assign_text(word* txt[word_nbr]){
    for (int i = 0 ; i<word_nbr ; ++i){
    assign_word(txt[i]);
    }
}


char next_char(size_t line_pos){
    word w1 = { .length = 4, .string = "blob"};
    for (int i = 0 ; i < w1.length ; ++i){
        if (line_pos - text_length < w1.length){
            return(' ');
        } 
    }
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
            char next_c = next_char(j);
            printf("%c", next_c);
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
