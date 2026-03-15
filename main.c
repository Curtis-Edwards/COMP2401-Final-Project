#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "defs.h"
#include "helpers.h"
#include "ghost.h"
#include "hunters.h"

int main() {

    struct House house = {0};
    struct CaseFile case_file = {0};
    house_init(&house, &case_file);

    struct Ghost ghost;
    ghost_init(&ghost, &house);

    printf("Starting simulation...\n\n");
    
    hunters_create(&house);

    // simulation loop
    bool exit_condition_met = false;

    while (!exit_condition_met) {
        exit_condition_met = true; // assume done until proven otherwise

        if (!ghost.has_exited) {
            ghost_take_turn(&ghost);
        }

        for (int i = 0; i < house.hunter_count; i++) {

            struct Hunter* h = house.hunters[i];

            // Skip hunters who have exited
            if (h->has_exited) {
                continue;
            }

            exit_condition_met = false; // at least one hunter is still active

            hunter_take_turn(h);

        }
    }
    print_results_screen(&house);
    house_cleanup(&house);
    
    printf("\nProgram Finsihed.\n");
    return 0;
}
