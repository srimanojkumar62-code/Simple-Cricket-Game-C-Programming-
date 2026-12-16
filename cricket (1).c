#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BALLS 12     /* 2 overs */
#define WICKETS 2

/* Get a number from 1 to 6 from the user */
int readNumber(void)
{
    char line[64];
    int n;

    while (1) {
        printf("Enter a number (1-6): ");
        if (fgets(line, sizeof line, stdin) == NULL)
            exit(0);
        if (sscanf(line, "%d", &n) == 1 && n >= 1 && n <= 6)
            return n;
        printf("Invalid input.\n");
    }
}

/* Play one innings. target = 0 means first innings */
int playInnings(int userBatting, int target)
{
    int history[BALLS];          /* runs per ball, -1 = wicket */
    int score = 0, wickets = 0, ball;

    printf("\n--- %s batting ---\n", userBatting ? "You are" : "Computer is");

    for (ball = 0; ball < BALLS && wickets < WICKETS; ball++) {
        printf("\nBall %d of %d\n", ball + 1, BALLS);
        int user = readNumber();
        int comp = rand() % 6 + 1;
        printf("You: %d  Computer: %d\n", user, comp);

        if (user == comp) {
            wickets++;
            history[ball] = -1;
            printf("WICKET!\n");
        } else {
            int runs = userBatting ? user : comp;
            score += runs;
            history[ball] = runs;
            printf("%d run(s)\n", runs);
        }
        printf("Score: %d/%d\n", score, wickets);

        if (target > 0 && score >= target)
            break;
    }

    int played = ball < BALLS && wickets < WICKETS ? ball + 1 : ball;
    printf("\nBall by ball: ");
    for (int i = 0; i < played; i++) {
        if (history[i] == -1)
            printf("W ");
        else
            printf("%d ", history[i]);
    }
    printf("\n");
    return score;
}

int main(void)
{
    srand((unsigned)time(NULL));

    printf("===== SIMPLE CRICKET GAME =====\n");
    printf("2 overs, 2 wickets. Same number as computer = WICKET.\n");

    int yourScore = playInnings(1, 0);
    printf("\nTarget for computer: %d\n", yourScore + 1);
    int compScore = playInnings(0, yourScore + 1);

    printf("\n===== RESULT =====\n");
    printf("You: %d   Computer: %d\n", yourScore, compScore);
    if (yourScore > compScore)
        printf("You WIN!\n");
    else if (compScore > yourScore)
        printf("Computer WINS!\n");
    else
        printf("Match TIED!\n");

    return 0;
}
