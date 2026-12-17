#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int randomNumber, guessed;
    int noofguesses = 0;
    int maxattempts = 5;
    int prevrange = -1;
    
    time_t startTime, currentTime;
    int timeLimit = 30; 

    srand(time(0));
    startTime = time(NULL);  
    
    //(max - min + 1) + min
    randomNumber = rand() % (10 - 1 + 1) + 1;

    printf("You have %d seconds and %d attempts. Good luck!\n\n", timeLimit, maxattempts);

    do {
        printf("Guess a number between 1-10: ");
        scanf("%d", &guessed);

        currentTime = time(NULL);
        if (difftime(currentTime, startTime) >= timeLimit) {
            printf("\nTime's up!\n");
            break;
        }

        int range = abs(guessed - randomNumber);

        if (guessed == randomNumber) {
            noofguesses++;
            break;
        }

        if(prevrange != -1){
            if(range < prevrange){
                printf("Warmer!\t");
            }
            else if(range > prevrange){
                printf("Colder!\t");
            }
        }

        if(guessed > randomNumber){
            if(range > 2){
                printf("Too high, Shorter please\n");
            }
            else if(range <= 2){
                printf("Very close, Shorter please\n");
            }
        }
        else if(guessed < randomNumber){
            if(range > 2){
                printf("Too low, Bigger please\n");
            }
            else if(range <= 2){
                printf("Very close, Bigger please\n");
            }
        }
        
        prevrange = range;
        noofguesses++;

    } while(guessed != randomNumber && noofguesses < maxattempts);

    if(guessed == randomNumber){
        printf("You guessed it in %d tries!\n", noofguesses);
    }
    else{
        printf("Sorry you failed, it was %d\n", randomNumber);
    }
    
    return 0;
}