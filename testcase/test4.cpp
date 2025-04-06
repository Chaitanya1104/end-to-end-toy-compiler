int main() {
    int i = 0;

    // GOTO Statement Test
    goto label1;
    // printf("This will be skipped\n");

label1:
    //printf("Reached label1 using goto\n");

    // BREAK Statement Test
    for (i = 0; i < 5; i++) {
        if (i == 3) {
            //printf("Breaking at i = %d\n", i);
            break;  // Exits the loop when i == 3
        }
        //printf("Loop iteration: %d\n", i);
    }

    // CONTINUE Statement Test
    for (i = 0; i < 5; i++) {
        if (i == 2) {
            //printf("Skipping i = %d\n", i);
            continue;  // Skips the rest of the loop body when i == 2
        }
        //printf("Processing i = %d\n", i);
    }

    return 0;
}