#ifndef HUNTERS_H
#define HUNTERS_H

#include "defs.h"


/**
 * @brief Initialize a hunter with default stats and starting room.
 * @param[in,out] hunter Hunter to initialize.
 * @param[in] house House used for placement.
 * @param[in] name Hunter name.
 * @param[in] id Hunter ID.
 * @return void
 */
void hunter_init(struct Hunter* hunter, struct House* house, const char* name, int id);

/**
 * @brief Add the hunter's newly gathered evidence to the shared case file.
 * @param[in,out] house House containing the case file.
 * @param[in] hunter Hunter providing evidence.
 * @return void
 */
void hunter_add_to_collection(struct House* house, struct Hunter* hunter);

/**
 * @brief creates a new hunter with a name and id.
 * @param[in,out] house House receiving the new hunter.
 * @param[in] name Hunter's name string.
 * @param[in] id Hunter ID number.
 * @return void
 */
void hunters_create(struct House* house);


/**
 * @brief Update the hunter's boredom and fear values.
 * @param[in,out] hunter Hunter whose stats are updated.
 * @return void
 */
void hunter_update_stats(struct Hunter *hunter);

/**
 * @brief Checks all conditions when hunters is at the van.
 * @param[in,out] hunter Hunter to evaluate.
 * @return void
 */
void hunter_van_check(struct Hunter *hunter);

/**
 * @brief Determine whether the hunter has enough evidence to leave.
 * @param[in] hunter Hunter being checked.
 * @return true if victory conditions are met.
 */
bool hunter_check_victory(struct Hunter* hunter);

/**
 * @brief Remove the hunter from the simulation and log their exit.
 * @param[in,out] hunter Hunter exiting.
 * @param[in] reason Reason the hunter exited.
 * @return void
 */
void hunter_exit(struct Hunter* hunter, enum LogReason reason);

/**
 * @brief Swap the hunter's currently equipped device.
 * @param[in,out] hunter Hunter performing a device swap.
 * @return void
 */
void hunter_swap_device(struct Hunter* hunter);

/**
 * @brief Check whether boredom or fear causes the hunter to exit.
 * @param[in,out] hunter Hunter to evaluate.
 * @return void
 */
void hunter_check_exit_conditions(struct Hunter* hunter);

/**
 * @brief Attempt to gather evidence from the hunter's current room.
 * @param[in,out] hunter Hunter gathering evidence.
 * @return void
 */
void hunter_gather_evidence(struct Hunter* hunter);

/**
 * @brief Moves the hunter to a connected room
 * @param[in,out] hunter Hunter that is moving.
 * @return void
 */
void hunter_move(struct Hunter* hunter);

/**
 * @brief Add a hunter to the given room's hunter list.
 * @param[in,out] room Room receiving the hunter.
 * @param[in,out] hunter Hunter being added.
 * @return true if added successfully.
 */
bool room_add_hunter(struct Room* room, struct Hunter* hunter);

/**
 * @brief Remove a hunter from the room's hunter list.
 * @param[in,out] room Room to modify.
 * @param[in,out] hunter Hunter being removed.
 * @return void
 */
void room_remove_hunter(struct Room *room, struct Hunter *hunter);


/**
 * @brief Push a room onto the hunter's room "bread crumb" stack.
 * @param[in,out] stack Stack to modify.
 * @param[in] room Room to push.
 * @return void
 */
void roomstack_push(struct RoomStack* stack, struct Room* room);

/**
 * @brief Pop the most recent room from the hunter’s stack.
 * @param[in,out] stack Stack to modify.
 * @return Pointer to the popped room.
 */
struct Room* roomstack_pop(struct RoomStack* stack);

/**
 * @brief Return the top room from the stack without removing it.
 * @param[in] stack Stack to inspect.
 * @return Pointer to the top room.
 */
struct Room* roomstack_peak(struct RoomStack* stack);


/**
 * @brief Execute a full hunter turn including movement, evidence, and exit checks.
 * @param[in,out] hunter Hunter taking a turn.
 * @return void
 */
void hunter_take_turn(struct Hunter* hunter);


#endif // HUNTERS_H