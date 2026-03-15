#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <time.h>
#include <pthread.h>
#include <stdint.h>
#include "ghost.h"
#include "helpers.h"


// ---- Ghost initialization ----
void ghost_init(struct Ghost* ghost, struct House* house) {
    ghost->ghost_id = DEFAULT_GHOST_ID;

    const enum GhostType* ghost_types = NULL;
    int num_ghosts = get_all_ghost_types(&ghost_types);

    int rand_index = rand_int_threadsafe(0, num_ghosts);
    ghost->ghost_type = ghost_types[rand_index];

    int rand_room = rand_int_threadsafe(0, house->room_count);
    ghost->current_room = &house->rooms[rand_room];

    ghost->boredom = 0;
    ghost->has_exited = false;
    house->rooms[rand_room].ghost = ghost;

    house->ghost = ghost;

    log_ghost_init(
        ghost->ghost_id,
        ghost->current_room->name,
        ghost->ghost_type
    );
}


// ---- Ghost behaviour ----
void ghost_update_stats(struct Ghost* ghost) {
    struct Room* room = ghost->current_room;
    
    bool hunters_present = false;
    for (int i = 0; i < MAX_ROOM_OCCUPANCY; i++) {
        if (room->hunters[i] != NULL) {
            hunters_present = true;
            break;
        }
    }

    if (hunters_present) {
        ghost->boredom = 0;
    } else {
        ghost->boredom += 1;
    }
}

void ghost_check_exit_condition(struct Ghost* ghost) {
    if (ghost->boredom > ENTITY_BOREDOM_MAX) {
        ghost->has_exited = true;
        
        log_ghost_exit(
            ghost->ghost_id,
            ghost->boredom,
            ghost->current_room->name
        );

        ghost->current_room = NULL;
    }
}

void ghost_take_action(struct Ghost* ghost) {
    enum GhostAction {
        GHOST_IDLE = 0,
        GHOST_HAUNT = 1,
        GHOST_MOVE = 2
    };

    int action = rand_int_threadsafe(0, 3);

    switch (action) {
        case GHOST_IDLE:
            log_ghost_idle(ghost->ghost_id, ghost->boredom, ghost->current_room->name);
            break;

        case GHOST_HAUNT:
            ghost_haunt(ghost);
            break;

        case GHOST_MOVE:
            ghost_move(ghost);
            break;
    }
}


// ---- Ghost actions ----
void ghost_haunt(struct Ghost* ghost) {
    const enum EvidenceType* all_evidence = NULL;
    int num_evidence = get_all_evidence_types(&all_evidence);

    EvidenceByte evidence_to_drop = 0;

    while (true) {
        int rand_index = rand_int_threadsafe(0, num_evidence);
        evidence_to_drop = all_evidence[rand_index];

        // check if this evidence is compatible with the ghost
        if (ghost->ghost_type & evidence_to_drop) {
            break;
        }
    }

    ghost->current_room->evidence |= evidence_to_drop;

    log_ghost_evidence(
        ghost->ghost_id,
        ghost->boredom,
        ghost->current_room->name,
        evidence_to_drop
    );
}

void ghost_move(struct Ghost* ghost) {
    struct Room* from_room = ghost->current_room;

    int rand_index = rand_int_threadsafe(0, from_room->num_connections);
    struct Room* to_room = from_room->connected_rooms[rand_index];

    // update room pointers
    from_room->ghost = NULL;
    to_room->ghost = ghost;
    ghost->current_room = to_room;

    log_ghost_move(
        ghost->ghost_id,
        ghost->boredom,
        from_room->name,
        to_room->name
    );
}


// ---- Ghost turn ----
void ghost_take_turn(struct Ghost* ghost) {
    // update boredom 
    ghost_update_stats(ghost);
    
    // check if exit condition is met
    ghost_check_exit_condition(ghost);
    
    // if not exited, take action
    if (!ghost->has_exited) {
        ghost_take_action(ghost);
    }
}

