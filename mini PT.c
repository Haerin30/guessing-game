//Cris M. Toring
//Michael James Melicor
//CCS 104 - B (TTh 10:30AM - 12:00PM)

#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<time.h>   // for timer

// Linear search: returns index if found, -1 otherwise
int linear_search(char answers[][21], int n, char guess[]) {
    for (int i = 0; i < n; i++) {
        if (strcasecmp(answers[i], guess) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    char scrambled[] = "s r t a e";
    char answers[][21] = {
        "art","rat","are","eat","ate","ear","era","tar", //3 letters common to rare
        "star","rate","seat","rest","east","tars","arts","tsar", //4 letters common to rare
        "stare","tears","rates","taser","aster" // 5 letters common to rare
    };

    int n = 21;
    int found[21] = {0};

    char guess[22];
    int score = 0, foundCount = 0;

    // Timer setup
    time_t start = time(NULL);   // record start time
    int limit = 180;             // 3 minutes = 180 seconds

    printf("Welcome to Word twist!\n");
    printf("You have 3 minutes to guess the words!\n");
    printf("Guess the words! Type 'exit' to quit.\n\n");
    printf("Scrambled letters: %s\n\n", scrambled);

    while (foundCount < n) {
        // Check timer
        time_t now = time(NULL);
        int elapsed = now - start;         // seconds passed
        int remaining = limit - elapsed;   // seconds left

        if (remaining <= 0) {
            printf("\nTime's up! The 2 minutes are over.\n");
            break;
        }

        printf("Time left: %d seconds\n", remaining);
        printf("Enter guess: ");
        if (!fgets(guess, sizeof(guess), stdin)) break;
        guess[strcspn(guess, "\n")] = 0;

        if (strcmp(guess, "exit") == 0) break;

        int index = linear_search(answers, n, guess);

        system("cls"); // clear screen

        if (index >= 0) {
            if (!found[index]) {
                found[index] = 1;
                foundCount++;
                int points = index + 1;
                score += points;

                printf("Guess the words! Type 'exit' to quit.\n\n");
                printf("Scrambled letters: %s\n\n", scrambled);
                printf("word found: %d/21\n\n", foundCount);
                printf("score: %d\n\n", score);
                printf("Correct! +%d points\n\n", points);
            } else {
                printf("Guess the words! Type 'exit' to quit.\n\n");
                printf("Scrambled letters: %s\n\n", scrambled);
                printf("word found: %d/21\n\n", foundCount);
                printf("score: %d\n\n", score);
                printf("You already guessed '%s'!\n\n", guess);
            }
        } else {
            score -= 1;
            printf("Guess the words! Type 'exit' to quit.\n\n");
            printf("Scrambled letters: %s\n\n", scrambled);
            printf("word found: %d/21\n\n", foundCount);
            printf("score: %d -1 point\n\n", score);
            printf("'%s' is not in the list.\n\n", guess);
        }
    }

    printf("\nGame over. Final score: %d (%d/%d words found)\n", score, foundCount, n);
    return 0;
}
