#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int randomNumber, guessed;
    int noofguesses = 0;
    int maxattempts = 5;
    int prevrange = -1;
    

    srand(time(0));
    //(max - min + 1) + min
    randomNumber = rand() % (10 - 1 + 1) + 1;
    printf("You have 5 attempts, Good Luck!\n");
    do{

    printf("Guess a number between 1-10: ");
    scanf("%d", &guessed);

    int range = abs(guessed - randomNumber);

    if (guessed == randomNumber) {
            noofguesses++;
            break;
    }

    if(prevrange != -1){
        if(range<prevrange){
            printf("Warmer!\t");
        }
        else if(range>prevrange){
            printf("Colder!\t");
        }
        
    }

    if(guessed>randomNumber){
        if(range > 2){
            printf("Too high, Shorter please\n");
        }
         else if(range <= 2){
            printf("Very close, Shorter please\n");
        }
        }
    

    else if(guessed<randomNumber){
        if( range > 2){
            printf("Too low, Bigger please\n");
        }
        else if(range <= 2){
            printf("Very close, Bigger please\n");
        }
        
    }
        prevrange=range;
        noofguesses++;

    }while(guessed!=randomNumber && noofguesses<maxattempts);

    if(guessed==randomNumber){
    printf("You guessed it in %d tries", noofguesses);
    }
    else{
        printf("Sorry you failed, it was %d", randomNumber);
    }
    
    return 0;
} 