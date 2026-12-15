#ifndef IZS64_GAME_H
#define IZS64_GAME_H
/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Game input, frame pacing and haptics. ABI declarations only. */
#include "advanced_types.h"
#ifdef __cplusplus
extern "C" {
#endif

izs_status_t izs_game_controller_enumerate(izs_data_buffer* out_controllers);
izs_status_t izs_game_controller_open(uint64_t controller_id, izs_game_controller_t* out_controller);
izs_status_t izs_game_controller_read(izs_game_controller_t controller, izs_data_buffer* out_state);
izs_status_t izs_game_input_map_create(const izs_game_input_map* map, izs_game_input_map_t* out_map);
izs_status_t izs_game_input_map_apply(izs_game_controller_t controller, izs_game_input_map_t map);
izs_status_t izs_game_frame_pacing_configure(uint64_t target_period_ns, uint32_t flags);
izs_status_t izs_game_haptic_play(izs_game_controller_t controller, const izs_haptic_effect* effect);
izs_status_t izs_game_controller_close(izs_game_controller_t controller);

#ifdef __cplusplus
}
#endif
#endif /* IZS64_GAME_H */
