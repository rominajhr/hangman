#include<iostream>
#include<cstring>
#include<stdlib.h>
#include <termios.h>
#include <unistd.h>
using namespace std;

struct account{
    char name[50];
    int score ,
        numOfGame[3][3];
    bool admin;
};

//functions
void mainMenu();
void creatAccount();
void game();
void tableOfBest();
void swapAcc(account & , account &);
void design(int , int);
void getHint(int , int&);
int showAcc();
int rando();
void changeAdmin();
bool password();
void addWord();

account acc[50];
account top[50];
account myAcc;
int numAcc = 1 , my;
char gameWord[3][3][20][30] = {{{"zip" , "key" , "bag" , "pen"} , {"wallet" , "money" , "laptop" , "phone"} , {"headphone" , "suitcase" , "newspaper" , "flashlight"}} ,
{{"nurse" , "vet" , "singer" , "doctor"} , {"firefighter" , "photographer" , "scientist" , "policeman"} , {"receptionist" , "graphic designer" , "computer technician" , "security guard"}},
{{"cat" , "cow" , "pig" , "bee"} , {"giraffe" , "gorilla" , "eagle" , "whale"} , {"grasshoper" , "kangaroo" , "caterpillar" , "tortoise"}}} 
, word[20];
bool guess[20] , hint , bossOn = false , enterAcc = false;

int main(){
    strcpy(acc[0].name , "\033[1;31mHangManMaster\033[0m");
    acc[0].score = 0;
    for(int i = 0;i < 3;i++){
        for(int j = 0;j < 3;j++)
            acc[0].numOfGame[i][j] = 0;
    }
    acc[0].admin = true;
    strcpy(top[0].name , "\033[1;31mHangManMaster\033[0m");
    top[0].score = 0;
    /*cout <<"\n\033[1;47m                    \033[0m\n";
    cout <<"\033[1;47m WELCOME TO HANGMAN \033[0m\n";
    cout <<"\033[1;47m                    \033[0m\n"<<endl;//*/
    mainMenu();
}

void mainMenu(){
    while(true){
        int order;
        cout<<"\n  ==========="<<endl;
        cout<<"   Main Menu \n  ===========\n\n\"choose a number\" \n\n"
        "1.Accounts \n"
        "2.Start the game \n"
        "3.Top 10 players \n"
        "4.Add an admin (Only boss can use this feature)\n"
        "5.Add or remove word (Only admins can use this feature)\n"
        "6.Exit\n"<<endl;
        Order:
        cin>>order;
        switch(order){
            case 1:
                X:
                cout<<"\n1.Creat account \t 2.Enter account\n"<<endl;
                int x;
                cin>>x;
                if(x == 1)
                    creatAccount();
                else if(x == 2){
                    enterAcc = true;
                    my = showAcc();
                    if(my == 0){
                        if(!password())
                            goto X;
                        else
                            bossOn = true;
                    }
                    else
                        bossOn = false;
                    myAcc = acc[my];
                    cout<<"\nYour account username : "<<myAcc.name<<endl;
                    cout<<"Your score : "<<myAcc.score<<endl;
                }
                else{
                    cout<<"\nPlease choose a valied number\n"<<endl;
                    goto X;
                }
                break;
            case 2:
                game();
                break;
            case 3:
                tableOfBest();
                break;
            case 4:
                changeAdmin();
                break;
            case 5:
                addWord();
                break;
            case 6:
                exit(0);
                break;
            default:
                cout<<"\nPlease choose a number between 1-4\n"<<endl;
                goto Order;
        }
    }
}

bool password(){
    termios oldt;
    tcgetattr(STDIN_FILENO, &oldt);
    termios newt = oldt;
    newt.c_lflag &= ~ECHO;
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    char passw[10] = "hangman" , pass[30];
    cout<<"\nEnter password : "; 
    cin.ignore(256 , '\n');
    cin.getline(pass,30);
    cout<<endl;
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if(!strcmp(pass , passw)){
        cout<<"\n\033[1;32mHello Boss!\033[0m\n"<<endl;
        return true;
    }
    cout<<"\n\033[2;31mOnly boss can enter this account -_-\033[0m\n"<<endl;
    return false;
}

void changeAdmin(){
    if(!bossOn){
        cout<<"\nOnly HangManMaster can use this feature!\n"<<endl;
        return;
    }
    if(numAcc == 1){
        cout<<"\nThere is no account\n"<<endl;
        return;
    }
    cout<<endl;
    for(int i = 1;i < numAcc;i++){
        cout<<i<<"."<<acc[i].name;
        if(acc[i].admin)
            cout<<" (Admin)";
        cout<<endl;
    }
    cout<<"\nChoose the account you want to change its administration status\n"<<endl;
    NewAdmin:
    int newAdmin;
    cin>>newAdmin;
    if(newAdmin <= 0 || newAdmin >= numAcc){
        cout<<"\nPlease choose a valied number\n"<<endl;
        goto NewAdmin;
    }
    if(acc[newAdmin].admin)
        cout<<"\nDo you want to remove its admin role?"<<endl;
    else
        cout<<"\nDo you want to give admin role to this account?"<<endl;
    cout<<"\n1.Yes\t2.No\n"<<endl;
    Y:
    int y;
    cin>>y;
    if(y==1)
        acc[newAdmin].admin = !acc[newAdmin].admin;
    else if(y != 2){
        cout<<"\nPlease choose a valied number\n"<<endl;
        goto Y;
    }
}

int rando(){
    static int rand = 1;
    if(rand == 3)
        rand = 0;
    return ++rand;
}

void swapAcc(account & acc1 , account & acc2){
        char c[50];
        int s = acc1.score;
        bool a = acc1.admin;
        strcpy(c , acc1.name);
        strcpy(acc1.name , acc2.name);
        strcpy(acc2.name , c);
        acc1.score = acc2.score;
        acc2.score = s;
        for(int i = 0;i < 3;i++){
            for(int j = 0;j < 3;j++){
                int n = acc1.numOfGame[i][j];
                acc1.numOfGame[i][j] = acc2.numOfGame[i][j];
                acc2.numOfGame[i][j] = n;
            }
        }
        acc1.admin = acc2.admin;
        acc2.admin = a;
}

void creatAccount(){
    bool findUsername = false;
    cout<<"\nPlease enter your username\n"<<endl;
    cin.ignore(256,'\n');
    //to find a unique username
    while(!findUsername){
        cin.getline(acc[numAcc].name,50);
        findUsername = true;
        for(int i = 0;i < numAcc;i++){
            if(strcmp(acc[numAcc].name , acc[i].name) == 0){
                cout<<"\nSorry! This username has already taken :( \n"
                "Please enter another username\n"<<endl;
                findUsername = false;
                break;
            }
        }
    }
    acc[numAcc].admin = false;
    strcpy(top[numAcc].name , acc[numAcc].name);
    acc[numAcc].score = top[numAcc].score = 0;
    for(int i = 0;i < 3;i++){
        for(int j = 0;j < 3 ;j++)
            acc[numAcc].numOfGame[i][j] = top[numAcc].numOfGame[i][j] = 0;
    }
    numAcc++;

    //sort
    for(int i = numAcc - 1;i >= 1;i--){
       if(strcmp(acc[i].name , acc[i - 1].name) < 0){
            swapAcc(acc[i] , acc[i - 1]);               
        }
        
        if(top[i].score > top[i - 1].score || (top[i].score == top[i - 1].score && strcmp(top[i].name , top[i - 1].name) < 0)){
            swapAcc(top[i] , top[i - 1]);
        }
    }
}

int showAcc(){
    cout<<endl;
    for(int i = 0;i < numAcc;i++){
        cout<<i + 1<<"."<<acc[i].name;
        if(acc[i].admin)
            cout<<" (Admin)";
        cout<<endl;
    }
    cout<<"\nEnter your account number\nIf you don't have an account enter 0 to creat one\n"<<endl;
    MyAcc:
    int my;
    cin>>my;
    if(my == 0){
        creatAccount();
    }
    else if(my < 0 || my > numAcc){
        cout<<"\nPlease choose a valied number\n"<<endl;
        goto MyAcc;
    }
    my--;
    if(my == -1)
        my = showAcc();
    return my;
}

void getHint(int length , int & rightanswer){
    hint = true;
    char h;
    int i;
    for(i = 0;i < length;i++){
        if(!guess[i]){
            h = word[i];
            guess[i] = true;
            rightanswer++;
            break;
        }
    }
    for(i = i + 1;i < length;i++){
        if(word[i] == h){
            guess[i] = true;
            rightanswer++;
        }
    }   
}

void game(){
    if(!enterAcc){
        cout<<"\nFirst enter an account\n"<<endl;
        return ;
    }
    system("clear");
    cout<<"\nYou are playing with \""<<myAcc.name<<"\" account\nIs this your account?\n1.Yes\t2.No\n"<<endl;
    T:
    int t;
    cin>>t;
    if(t == 2){
        cout<<"\nPlease first enter your account\n"<<endl;
        return ;
    }
    else if(t != 1){
        cout<<"\nPlease enter a valied number\n"<<endl;
        goto T;
    }
    cout<<"\nselect content\n"<<endl;
    cout<<"1.Personal   2.Jobs   3.Animals   4.Random\n"<<endl;
    Content:
    int content;
    cin>>content;
    if(content > 4 || content < 1){
        cout<<"\nplease choose a valied number\n"<<endl;
        goto Content;
    }
    if(content == 4)
        content = rando();
    content--;
    cout<<"\nSelect game difficulty level\n"<<endl;
    cout<<"1.Easy(1 score)   2.Medium(2 score)   3.Hard(3 score)   4.Random\n"<<endl;
    Difficulty:
    int difficulty;
    cin>>difficulty;
    if(difficulty > 4 || difficulty < 1){
        cout<<"\nplease choose a valied number\n"<<endl;
        goto Difficulty;
    }
    if(difficulty == 4)
        difficulty = rando();
    difficulty--;
    int mistake = 0 , rightanswer = 0;
    strcpy(word , gameWord[content][difficulty][myAcc.numOfGame[content][difficulty]]);
    myAcc.numOfGame[content][difficulty]++;
    int len = strlen(word);
    bool win = false;
    bool endGame = false;
    hint = false;
    for(int i = 0;i < len;i++){
        guess[i] = false;
        if(word[i] == ' '){
            guess[i] = true;
            rightanswer++;
        }
    }
    char c;
    while(!endGame && !win){
        system("clear");
        design(mistake , len);
        cin>>c;
        bool findIt = false;
        if(c == '1')
            getHint(len , rightanswer);
        else{
            for(int i = 0;i < len;i++){
                if(word[i] == c){
                    if(!guess[i]){
                        rightanswer++;
                        guess[i] = true;
                    }
                    findIt = true;
                }
            }
           if(!findIt){
                mistake++;
            }
            if(mistake == 5){
                endGame = true;
                system("clear");
                design(mistake , len);
            }
        }
        if(rightanswer == len){
            win = true;
            system("clear");
            cout<<"\t\tYOU MADE IT\n"<<endl;
            myAcc.score += difficulty + 1;
            acc[my].score += difficulty + 1;
        }
        cout<<"\t   The answer was : "<<word<<endl;
    }

    //sort tops
    int i;
    for(i = 0;i < numAcc && strcmp(myAcc.name , top[i].name);i++);
    top[i].score += difficulty + 1;
    for(;i >= 1;i--){
        if(top[i].score > top[i - 1].score){
            swapAcc(top[i] , top[i - 1]);
        }
        else if(top[i].score == top[i - 1].score){
            if(strcmp(top[i].name , top[i - 1].name) < 0){
                swapAcc(top[i] , top[i - 1]);               
            }
        }
        else
            break;
            
    }
    cout<<"\nWhat do you want to do next? (Choose a number)\n\n\t1.Start again\t2.Main menu\n"<<endl;
    int nextMove;
    cin>>nextMove;
    while(nextMove != 2 && nextMove != 1){
        cout<<"\nEnter 1 or 2\n"<<endl;
        cin>>nextMove;        
    }
    if(nextMove == 1)
        game();
}

void tableOfBest(){
    cout<<endl;
    for(int i = 0;i < 10 && i < numAcc;i++){
        cout<<i + 1<<"."<<top[i].name<<"\t score = "<<top[i].score<<endl;
    }
}

void design(int mistakeNum , int letterNum){
    switch(mistakeNum){
        case 0:
            cout<<"\t +-----+\n"
                  "\t       |\n"
                  "\t       |\n"
                  "\t       |\n"
                  "\t       |\n"
                  "\t       |\n"
                  "\t==========\n"<<endl;
                  break;
        case 1:
            cout<<"\t +-----+\n"
                  "\t |     |\n"
                  "\t       |\n"
                  "\t       |\n"
                  "\t       |\n"
                  "\t       |\n"
                  "\t==========\n"<<endl;
                  break;
        case 2:
            cout<<"\t +-----+\n"
                  "\t |     |\n"
                  "\t O     |\n"
                  "\t       |\n"
                  "\t       |\n"
                  "\t       |\n"
                  "\t==========\n"<<endl;
                  break;
        case 3:
            cout<<"\t +-----+\n"
                  "\t |     |\n"
                  "\t O     |\n"
                  "\t |     |\n"
                  "\t       |\n"
                  "\t       |\n"
                  "\t==========\n"<<endl;
                  break;
        case 4:
            cout<<"\t +-----+\n"
                  "\t |     |\n"
                  "\t O     |\n"
                  "\t/|\\    |\n"
                  "\t       |\n"
                  "\t       |\n"
                  "\t==========\n"<<endl;
                  break;
        case 5:
            cout<<"\t +-----+\n"
                  "\t |     |\n"
                  "\t O     |\n"
                  "\t/|\\    |\n"
                  "\t/ \\    |\n"
                  "\t       |\n"
                  "\t==========\n\n"
                  "   Oops! You made 5 mistakes "
                  "you died"<<endl;
                  return;    
    }
    cout<<"\nYour word has "<<letterNum<<" letter \nThe word you are looking for : ";
    for(int i = 0;i < letterNum;i++){
        if(guess[i])
            cout<<" "<<word[i]<<" ";
        else
            cout<<" _ ";
    }
    if(!hint){
        cout<<endl<<"\n*Do you need hint? (Type \"1\" for hint)\n(You can use hint once)\n\n";
    }
    else
        cout<<"\n\n\n";
    cout<<"Enter a letter : ";
}

void addWord(){
    if(!myAcc.admin){
        cout<<"\nOnly admins can use this feature\n"<<endl;
        return;
    }
    cout<<"\nselect content\n"<<endl;
    cout<<"1.Personal   2.Jobs   3.Animals\n"<<endl;
    Content:
    int content;
    cin>>content;
    if(content > 3 || content < 1){
        cout<<"\nplease choose a valied number\n"<<endl;
        goto Content;
    }
    content--;
    cout<<"\nSelect game difficulty level\n"<<endl;
    cout<<"1.Easy(1 score)   2.Medium(2 score)   3.Hard(3 score)\n"<<endl;
    Difficulty:
    int difficulty;
    cin>>difficulty;
    if(difficulty > 3 || difficulty < 1){
        cout<<"\nplease choose a valied number\n"<<endl;
        goto Difficulty;
    }
    difficulty--;
    cout<<"\nWhat do you want to do next?\n"
    "1.Add\t2.Remove\n"<<endl;
    WhatNext:
    int whatNext;
    cin>>whatNext;
    if(whatNext == 1){
        int i;
        for(i = 0;i < 20;i++){
            if(!strcmp(gameWord[content][difficulty][i] , "\0"))
                break;
        }
        char newWord[30];
        cout<<"\nEnter the word you want to add : ";
        cin.ignore(256 , '\n');
        cin.getline(newWord , 40);
        strcpy(gameWord[content][difficulty][i] , newWord);
    }
    else if(whatNext == 2){
        int i;
        for(i = 0;i < 20 && strcmp(gameWord[content][difficulty][i] , "\0");i++){
            cout<<i + 1<<"."<<gameWord[content][difficulty][i]<<endl;
        }
        cout<<"\nEnter the word you want to remove\n"<<endl;
        int removeWord;
        cin>>removeWord;
        removeWord--;
        for(i = removeWord + 1;i < 20 - 1 && strcmp(gameWord[content][difficulty][i] , "\0");i++){
            char temp[30];
            strcpy(gameWord[content][difficulty][i - 1] , gameWord[content][difficulty][i]);
        }
        strcpy(gameWord[content][difficulty][i - 1] , "\0");
    }
    else{
        cout<<"\nPlease choose a valied number\n"<<endl;
        goto WhatNext;
    }
}


