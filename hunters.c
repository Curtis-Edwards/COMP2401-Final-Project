#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <time.h>
#include <pthread.h>
#include <stdint.h>
#include "hunters.h"
#include "helpers.h"

// ---- Hunter initialization ----
void hunter_init(struct Hunter* hunter, struct House* house, const char* name, int id) {
    hunter->current_room = house->starting_room;

    const enum EvidenceType* devices = NULL;
    int num_devices = get_all_evidence_types(&devices);
    int rand_index = rand_int_threadsafe(0, num_devices);
    hunter->current_device = devices[rand_index];

    strncpy(hunter->name, name, MAX_HUNTER_NAME - 1);
    hunter->hunter_id = id;
    hunter->fear = 0;
    hunter->boredom = 0;
    hunter->has_exited = false;
    hunter->return_to_exit = false;
    hunter->log_reason = LR_EVIDENCE; // just default it to anything

    hunter->room_stack.head = NULL;
    hunter->case_file = house->case_file;

    log_hunter_init(
        hunter->hunter_id,
        hunter->current_room->name,
        hunter->name,
        hunter->current_device
    );
}

void hunter_add_to_collection(struct House* house, struct Hunter* hunter) {
    if (house->hunter_count == house->hunter_capacity) {
        int new_capacity;

        if (house->hunter_capacity == 0)
            new_capacity = 1;
        else
            new_capacity = house->hunter_capacity + 1;

        struct Hunter** new_list = malloc(new_capacity * sizeof(struct Hunter*));
        if (!new_list) {
            return;
        }

        for (int i = 0; i < house->hunter_count; i++) {
            new_list[i] = house->hunters[i];
        }

        // free old block
        if (house->hunters != NULL) {
            free(house->hunters);
        }

        house->hunters = new_list;
        house->hunter_capacity = new_capacity;
    }

    house->hunters[house->hunter_count++] = hunter;
}

void hunters_create(struct House* house) {
    char name[MAX_HUNTER_NAME];
    int id;

    while (true) {
        printf("Enter hunter name (or 'done' to finish): ");
        if (fgets(name, sizeof(name), stdin) == NULL) {
            break;
        }

        // Remove newline
        name[strcspn(name, "\n")] = 0;

        if (strcmp(name, "done") == 0) {
            break;
        }

        printf("Enter hunter ID: ");
        if (scanf("%d%*c", &id) != 1) {
            break;
        }

        struct Hunter* hunter = malloc(sizeof(struct Hunter));
        if (!hunter) {
            return;
        }

        hunter_init(hunter, house, name, id);
        hunter_add_to_collection(house, hunter);
    }
}

// JUST A FUNTION TO TEST OUTPUTS, WILL BE REMOVED LATER
void hunters_create_helper(struct House* house, char* name, int id) {
    struct Hunter* hunter = malloc(sizeof(struct Hunter));
    hunter_init(hunter, house, name, id);
    hunter_add_to_collection(house, hunter);
}

// ---- Hunter behaviour ----
void hunter_update_stats(struct Hunter* hunter) {
    struct Room* room = hunter->current_room;
    if (room->ghost != NULL) {
        hunter->boredom = 0;
        hunter->fear += 1;
    } else {
        hunter->boredom += 1;
    }
}



void hunter_van_check(struct Hunter* hunter) {
    struct Room* room = hunter->current_room;

    if (!room->is_exit) {
        return;
    }

    hunter->return_to_exit = false;

    if (hunter_check_victory(hunter)) {
        hunter_exit(hunter, LR_EVIDENCE);
    } else {
        hunter_swap_device(hunter);
    }


}

bool hunter_check_victory(struct Hunter* hunter) {
    EvidenceByte mask = hunter->case_file->collected;

    if (evidence_is_valid_ghost(mask)) {
        return true;
    }
    return false;
}

void hunter_exit(struct Hunter* hunter, enum LogReason reason) {
    roomstack_cleanup(&hunter->room_stack);
    hunter->has_exited = true;
    hunter->log_reason = reason;
    room_remove_hunter(hunter->current_room, hunter);

    
    log_exit(
        hunter->hunter_id,
        hunter->boredom,
        hunter->fear,
        hunter->current_room->name,
        hunter->current_device,
        reason
    );
}

void hunter_swap_device(struct Hunter* hunter) {
    const enum EvidenceType* types = NULL;
    int count = get_all_evidence_types(&types);

    enum EvidenceType current_device = hunter->current_device;
    enum EvidenceType new_device = current_device;

    // re-roll until device changes
    while (new_device == hunter->current_device) {
        int idx = rand_int_threadsafe(0, count);
        new_device = types[idx];
    }

    hunter->current_device = new_device;

    log_swap(
        hunter->hunter_id,
        hunter->boredom,
        hunter->fear,
        current_device,
        new_device
    );
}

void hunter_check_exit_conditions(struct Hunter* hunter) {
    if (hunter->boredom > ENTITY_BOREDOM_MAX) {
        hunter_exit(hunter, LR_BORED);
    } else if (hunter->fear > HUNTER_FEAR_MAX) {
        hunter_exit(hunter, LR_AFRAID);
    }
}

void hunter_gather_evidence(struct Hunter* hunter) {
    struct Room* room = hunter->current_room;
    EvidenceByte room_mask = room->evidence;
    EvidenceByte device_mask = hunter->current_device;

    if ((room_mask & device_mask) != 0) {
        room->evidence &= ~device_mask;
        hunter->case_file->collected |= device_mask;
        
        log_evidence(
            hunter->hunter_id,
            hunter->boredom,
            hunter->fear,
            room->name,
            hunter->current_device
        );

        if (!room->is_exit) {
            hunter->return_to_exit = true;

            log_return_to_van(
                hunter->hunter_id,
                hunter->boredom,
                hunter->fear,
                hunter->current_room->name,
                hunter->current_device,
                true
            );
        }
    }
    else {
        // 20% chance to return to van and swap gear
        if (rand_int_threadsafe(0, 5) == 0) {
            if (!room->is_exit) {
                hunter->return_to_exit = true;

                log_return_to_van(
                    hunter->hunter_id,
                    hunter->boredom,
                    hunter->fear,
                    hunter->current_room->name,
                    hunter->current_device,
                    true
                );
            }
        }
    }
}


// ---- Hunter movement ----
void hunter_move(struct Hunter* hunter) {
    struct Room* current = hunter->current_room;
    struct Room* target = NULL;

    if (hunter->return_to_exit) {
        // returning to van
        target = roomstack_pop(&hunter->room_stack);
        if (target == NULL) {
            // don't move, already at van
            hunter->return_to_exit = false;
            return;
        }

        if (!room_add_hunter(target, hunter)) {
            // don't move, capacity full
            return;
        }
        room_remove_hunter(current, hunter);

        hunter->current_room = target;

        log_move(
            hunter->hunter_id,
            hunter->boredom,
            hunter->fear,
            current->name,
            target->name,
            hunter->current_device
        );


        if (target->is_exit) {
            hunter->return_to_exit = false;

            log_return_to_van(
                hunter->hunter_id,
                hunter->boredom,
                hunter->fear,
                hunter->current_room->name,
                hunter->current_device,
                false
            );
        }
    } else {
        // exploring
        int index = rand_int_threadsafe(0, current->num_connections);
        target = current->connected_rooms[index];

        if (!room_add_hunter(target, hunter)) {
            // don't move, capacity full
            return;
        }
        room_remove_hunter(current, hunter);
        roomstack_push(&hunter->room_stack, current);

        hunter->current_room = target;

        log_move(
            hunter->hunter_id,
            hunter->boredom,
            hunter->fear,
            current->name,
            target->name,
            hunter->current_device
        );
    }
}

bool room_add_hunter(struct Room* room, struct Hunter* hunter) {
    if (room == NULL || hunter == NULL) {
        return false;
    }

    // check if room at max capacity
    if (room->num_hunters >= MAX_ROOM_OCCUPANCY) {
        return false;
    }

    room->hunters[room->num_hunters] = hunter;
    room->num_hunters++;

    return true;
}

void room_remove_hunter(struct Room* room, struct Hunter* hunter) {
    if (room == NULL || hunter == NULL) {
        return;
    }

    for (int i = 0; i < room->num_hunters; i++) {
        if (room->hunters[i] == hunter) {

            // shift remaining hunters left
            for (int j = i; j < room->num_hunters - 1; j++) {
                room->hunters[j] = room->hunters[j + 1];
            }

            // clear final slot
            room->hunters[room->num_hunters - 1] = NULL;
            room->num_hunters--;

            return;
        }
    }
}


// ---- "Bread crumb" helpers ----
void roomstack_push(struct RoomStack* stack, struct Room* room) {
    if (!stack || !room) {
        return; 
    }
    struct RoomNode* node = malloc(sizeof(struct RoomNode));
    if (!node) {
        return;
    }
    node->room = room;
    node->next = stack->head;
    stack->head = node;
}

struct Room* roomstack_pop(struct RoomStack* stack) {
    if (stack == NULL || stack->head == NULL) {
        return NULL;
    }

    struct RoomNode* node = stack->head;
    stack->head = node->next;

    struct Room* room = node->room;
    free(node);
    return room;
}

struct Room* roomstack_peak(struct RoomStack* stack) {
    if (stack == NULL || stack->head == NULL) {
        return NULL;   // stack is empty
    }

    return stack->head->room;
}


// ---- Hunter(s) turns ----
void hunter_take_turn(struct Hunter* hunter) {
    // update stats
    hunter_update_stats(hunter);
    
    // check if hunter is bored or overcome with fear
    hunter_check_exit_conditions(hunter);
    
    // if not exited...
    if (!hunter->has_exited) {
        // attempt to gather evidence
        hunter_gather_evidence(hunter);
        
        // plan out the hunters move
        hunter_move(hunter);

        // complete checks when at van
        hunter_van_check(hunter);
    }
}
