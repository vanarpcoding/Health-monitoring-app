#include<stdio.h>
#include<stdlib.h>
#include<string.h>
int z = 0, i = 0, j = 0, c = 0;
char a[16], ac[20], stk[15], act[10];
// Function to check if any reduction is possible right now
int checkReducePossible() {
    for(z = 0; z < c; z++) {
        if(stk[z] == 'i')
            return 1;
    }
    for(z = 0; z < c - 2; z++) {
        if(stk[z] == 'E' && stk[z+1] == '+' && stk[z+2] == 'E')
            return 1;
    }
    for(z = 0; z < c - 2; z++) {
        if(stk[z] == 'E' && stk[z+1] == '*' && stk[z+2] == 'E')
            return 1;
    }
    return 0;
}
// Perform one reduction
void check() {
    strcpy(ac,"REDUCE TO E -> ");  

    // E -> i
    for(z = 0; z < c; z++) {
        if(stk[z] == 'i') {
            printf("%si", ac);
            stk[z] = 'E'; // FIX: no truncation here
            printf("\n%s\t%s$\t", stk, a); 
            return; // only one reduction per call
        }
    }
    // E -> E+E
    for(z = 0; z < c - 2; z++) {
        if(stk[z] == 'E' && stk[z + 1] == '+' && stk[z + 2] == 'E') {
            printf("%sE+E", ac);
            stk[z] = 'E';
            // Shift remaining symbols left
            memmove(&stk[z+1], &stk[z+3], strlen(&stk[z+3])+1);
            printf("\n%s\t%s$\t", stk, a);
            i = i - 2;
            return;
        }
    }
    // E -> E*E
    for(z = 0; z < c - 2; z++) {
        if(stk[z] == 'E' && stk[z + 1] == '*' && stk[z + 2] == 'E') {
            printf("%sE*E", ac);
            stk[z] = 'E';
            memmove(&stk[z+1], &stk[z+3], strlen(&stk[z+3])+1);
            printf("\n%s\t%s$\t", stk, a);
            i = i - 2;
            return;
        }
    }
}
int main() {
    printf("GRAMMAR is -\nE->E+E \nE->E*E \nE->i\n");    
    printf("Enter the string: ");
    scanf("%s", a); 
    c = strlen(a); 
    strcpy(act,"SHIFT"); 
    printf("\nstack \t input \t action"); 
    printf("\n\t%s$\t", a); 
    // Initialize stack with $
    stk[0] = '$';
    stk[1] = '\0';
    i = 1; // stack pointer after $
    for(j = 0; j < c; ) {
        // Check for ambiguity: both shift and reduce possible
        if (checkReducePossible() && j < c) {
            char choice[10];
            printf("\nAmbiguity detected! Enter choice (Shift/Reduce): ");
            scanf("%s", choice);
            if(strcmp(choice,"Reduce")==0 || strcmp(choice,"reduce")==0) {
                check(); // perform one reduction
                continue; // check again before shifting
            }
            // else fall through to shift
        }
        // SHIFT
        printf("%s", act); 
        stk[i] = a[j];     
        stk[i + 1] = '\0';
        a[j] = ' ';
        printf("\n%s\t%s$\t", stk, a); 
        i++;
        j++;
        // Try auto reduce after shift
        check(); 
    }
    // Final reductions after input consumed
    while(checkReducePossible()) {
        check();
    }
    // Acceptance check
    if(stk[0] == '$' && stk[1] == 'E' && stk[2] == '\0') {
        int allSpaces = 1;
        for(z = 0; z < c; z++) {
            if(a[z] != ' ')
                allSpaces = 0;
        }
        if(allSpaces) {
            printf("\nAccept\n");
            return 0;
        }
    }
    printf("\nReject\n");
    return 0;
}

