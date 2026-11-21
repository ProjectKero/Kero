/* Entry point for the Wii build. */
void kero_main(void); /* src/game/main.c's main(), renamed for the port */

int main(int argc, char **argv) {
    (void) argc;
    (void) argv;
    kero_main();
    return 0;
}
