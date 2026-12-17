#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int randomNumber, guessed;
    int noofguesses = 0;
    int maxattempts;
    int prevrange = -1;
    int Range1, Range2;

    printf("Minimum range:\n");
    scanf("%d", &Range1);
    printf("Maximum Range:\n");
    scanf("%d", &Range2);

    srand(time(0));
    //(max - min + 1) + min
    randomNumber = rand() % (Range2 - Range1 + 1) + Range1;

    int threshold = (Range2 - Range1 + 1)/10;

    printf("Choose number of attempts:\n");
    scanf("%d", &maxattempts);
    do{

    printf("Guess a number: ");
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
        if(range > threshold){
            printf("Too high, Shorter please\n");
        }
         else if(range <= threshold){
            printf("Very close, Shorter please\n");
        }
        }
    

    else if(guessed<randomNumber){
        if( range > threshold){
            printf("Too low, Bigger please\n");
        }
        else if(range <= threshold){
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
