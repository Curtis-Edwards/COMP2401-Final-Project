#ifndef GHOST_H
#define GHOST_H

#include "defs.h"


/**
 * @brief Initialize the ghost and place it in a random room.
 * @param[in,out] ghost Ghost to initialize.
 * @param[in] house House containing available rooms.
 * @return void
 */
void ghost_init(struct Ghost* ghost, struct House* house);


/**
 * @brief Update ghost boredom based on hunter presence.
 * @param[in,out] ghost Ghost whose stats are updated.
 * @return void
 */
void ghost_update_stats(struct Ghost* ghost);

/**
 * @brief Check whether the ghost should exit the house.
 * @param[in,out] ghost Ghost being evaluated.
 * @return void
 */
void ghost_check_exit_condition(struct Ghost* ghost);

/**
 * @brief Execute the ghost's chosen action for the turn.
 * @param[in,out] ghost Ghost performing an action.
 * @return void
 */
void ghost_take_action(struct Ghost* ghost);


/**
 * @brief Haunt the current room and generate potential evidence.
 * @param[in,out] ghost Ghost performing a haunt.
 * @return void
 */
void ghost_haunt(struct Ghost* ghost);

/**
 * @brief Move the ghost to an adjacent room.
 * @param[in,out] ghost Ghost that is moving.
 * @return void
 */
void ghost_move(struct Ghost* ghost);


/**
 * @brief Perform a full ghost turn including stats, actions, and exit checks.
 * @param[in,out] ghost Ghost taking its turn.
 * @return void
 */
void ghost_take_turn(struct Ghost* ghost);

#endif // GHOST_H