/* The FractumSeraph/OpenCE fork's desktop-only features on the 3DS: none.
 * Its engine asks these in many places whether a feature is on (the Shadowrun,
 * SPV3, Stubbs and OpenSauce modes, MCC maps, the desktop's lobby screen, the
 * films, the network monitor...) or tells them what happened; each answers
 * here as the feature's own code does when it is off (a scale is 1, a value
 * handed over comes back as it was). A new one a merge brings is added by
 * hand after its "off" answer is read in the fork's source. */
#include "cseries.h"
#include "cseries_windows.h"
#include "math/real_math.h"
#include "math/integer_math.h"
#include "bitmaps/bitmaps.h"
#include "bitmaps/bitmap_group.h"
#include "objects/objects.h"
#include "game/game_engine.h"
#include "game/players.h"
#include "networking/network_game_globals.h"
#include "networking/network_game_manager.h"
#include "interface/ui_widget.h"
#include "shadowrun_mode.h"
#include "../../linux/src/port_folders.h"
#include <stdarg.h>
#include <stddef.h>
#include <string.h>

void n3ds_xbox_path(const char *in, char *out, size_t size);
struct halo_ui_pointer; struct browser_game; struct network_invite_advertisement; struct hs_function_definition;
struct player_action; struct network_game; struct map_repo_transport; struct map_repo_game_hooks; struct map_index_entry;
struct discord_activity_game; struct render_model_effect; struct mcc_workshop_item; struct new_particle_data;
struct network_game_server_client_machine; struct render_camera; struct damage_data;

/* source/game/game_engine_shadowrun.c's: its place in the gametypes' table */
struct game_engine shadowrun_engine;

/* port/common/modes/shadowrun/game/shadowrun_abilities.c */
boolean shadowrun_abilities_biped_jump(long biped_index, real_plane3d const *ground_plane, real_vector3d *up)
{
	return FALSE;
}

/* port/common/modes/shadowrun/game/shadowrun_abilities.c */
void shadowrun_abilities_biped_physics(long biped_index, boolean airborne, boolean *climbs)
{
}

/* port/common/modes/shadowrun/game/shadowrun_abilities.c */
void shadowrun_abilities_biped_physics_done(long biped_index, real last_ground_k, boolean airborne, long no_material)
{
}

/* port/common/modes/shadowrun/game/shadowrun_abilities.c */
real shadowrun_abilities_camera_height_scale(long biped_index)
{
	return 1.0f;
}

/* port/common/modes/shadowrun/game/shadowrun_abilities.c */
long shadowrun_abilities_creature_caster(long object_index)
{
	return NONE;
}

/* port/common/modes/shadowrun/game/shadowrun_abilities.c */
boolean shadowrun_abilities_difficulty_command(char const *command, char const *arguments)
{
	return FALSE;
}

/* port/common/modes/shadowrun/game/shadowrun_abilities.c */
real shadowrun_abilities_difficulty_scale(real value, real lower, real upper)
{
	return value;
}

/* port/common/modes/shadowrun/game/shadowrun_abilities.c */
boolean shadowrun_abilities_drop_command(char const *arguments)
{
	return FALSE;
}

/* port/common/modes/shadowrun/game/shadowrun_abilities.c */
real shadowrun_abilities_gravity_scale(long biped_index)
{
	return 1.0f;
}

/* port/common/modes/shadowrun/game/shadowrun_abilities.c */
boolean shadowrun_abilities_loadout_command(char const *arguments)
{
	return FALSE;
}

/* port/common/modes/shadowrun/game/shadowrun_abilities.c */
void shadowrun_abilities_player_control(long player_index, word *control_flags)
{
}

/* port/common/modes/shadowrun/game/shadowrun_abilities.c */
boolean shadowrun_abilities_recording_command(char const *arguments)
{
	return FALSE;
}

/* port/common/modes/shadowrun/game/shadowrun_abilities.c */
void shadowrun_abilities_reset(void)
{
}

/* port/common/modes/shadowrun/game/shadowrun_abilities.c */
boolean shadowrun_abilities_spawn_command(char const *arguments)
{
	return FALSE;
}

/* port/common/modes/shadowrun/game/shadowrun_abilities.c */
long shadowrun_abilities_spirit_animal_melee(long unit_index)
{
	return NONE;
}

/* port/common/modes/shadowrun/game/shadowrun_abilities.c */
long shadowrun_abilities_tech_level(long player_index, long tech)
{
	return 0;
}

/* port/common/modes/shadowrun/game/shadowrun_abilities.c */
boolean shadowrun_abilities_touch_item(long player_index, long item_index)
{
	return FALSE;
}

/* port/common/modes/shadowrun/game/shadowrun_abilities.c */
void shadowrun_abilities_unit_animation_event(long unit_index)
{
}

/* port/common/modes/shadowrun/game/shadowrun_abilities.c */
void shadowrun_abilities_unit_update(long unit_index)
{
}

/* port/common/modes/shadowrun/game/shadowrun_abilities.c */
real shadowrun_abilities_weapon_error_scale(long player_index, long weapon_index)
{
	return 1.0f;
}

/* port/common/modes/shadowrun/game/shadowrun_abilities.c */
boolean shadowrun_settings_open(void)
{
	return FALSE;
}

/* source/game/game_engine_shadowrun.c */
struct game_variant *build_game_variant_shadowrun(struct game_variant *variant)
{
	memset(variant, 0, sizeof(*variant));
	return variant;
}

/* source/game/game_engine_shadowrun.c */
struct game_variant *build_game_variant_shadowrun_assault(struct game_variant *variant)
{
	memset(variant, 0, sizeof(*variant));
	return variant;
}

/* source/game/game_engine_shadowrun.c */
struct game_variant *build_game_variant_shadowrun_reversed(struct game_variant *variant)
{
	memset(variant, 0, sizeof(*variant));
	return variant;
}

/* source/game/game_engine_shadowrun.c */
void game_engine_shadowrun_assist(long player_index)
{
}

/* source/game/game_engine_shadowrun.c */
void game_engine_shadowrun_creature_killed(long dead_unit_index, long killing_object_index)
{
}

/* source/game/game_engine_shadowrun.c */
long game_engine_shadowrun_listed_rounds_to_win(void)
{
	return 0;
}

/* source/game/game_engine_shadowrun.c */
long game_engine_shadowrun_magic_kills(long player_index)
{
	return 0;
}

/* source/game/game_engine_shadowrun.c */
boolean game_engine_shadowrun_running(void)
{
	return FALSE;
}

/* source/game/game_engine_shadowrun.c */
boolean game_engine_shadowrun_shop(void)
{
	return FALSE;
}

/* source/game/game_engine_shadowrun.c */
void game_engine_shadowrun_slayer_killed(long killing_player_index, long dead_player_index, boolean friendly_fire)
{
}

/* source/game/game_engine_shadowrun.c */
void game_engine_shadowrun_slayer_new_map(void)
{
}

/* source/game/game_engine_shadowrun.c */
void game_engine_shadowrun_slayer_player_added(long player_index)
{
}

/* source/game/game_engine_shadowrun.c */
boolean game_engine_shadowrun_slayer_shop(void)
{
	return FALSE;
}

/* source/game/game_engine_shadowrun.c */
void game_engine_shadowrun_slayer_update(void)
{
}

/* port/common/modes/opensauce/game/opensauce_units.c */
boolean opensauce_units_active(void)
{
	return FALSE;
}

/* port/common/modes/opensauce/game/opensauce_units.c */
void opensauce_units_animation_key_frame(long unit_index, boolean final)
{
}

/* port/common/modes/opensauce/game/opensauce_units.c */
void opensauce_units_biped_seated_melee(long biped_index)
{
}

/* port/common/modes/opensauce/game/opensauce_units.c */
boolean opensauce_units_biped_seats_allowed(void)
{
	return FALSE;
}

/* port/common/modes/opensauce/game/opensauce_units.c */
boolean opensauce_units_boarder_of(long unit_index, long other_unit_index)
{
	return FALSE;
}

/* port/common/modes/opensauce/game/opensauce_units.c */
boolean opensauce_units_can_enter_seat(long unit_index, long target_unit_index, short seat_index, long *occupant_unit_index)
{
	if (occupant_unit_index)
		*occupant_unit_index = NONE;
	return FALSE;
}

/* port/common/modes/opensauce/game/opensauce_units.c */
boolean opensauce_units_ignores_seated(long unit_index, long other_unit_index)
{
	return FALSE;
}

/* port/common/modes/opensauce/game/opensauce_units.c */
boolean opensauce_units_rider_alarms(long rider_index)
{
	return FALSE;
}

/* port/common/modes/opensauce/game/opensauce_units.c */
boolean opensauce_units_rider_survives(long unit_index)
{
	return FALSE;
}

/* port/common/modes/opensauce/game/opensauce_units.c */
boolean opensauce_units_rides_biped(long biped_index)
{
	return FALSE;
}

/* port/common/modes/opensauce/game/opensauce_units.c */
boolean opensauce_units_seated_grenade_release(long unit_index)
{
	return FALSE;
}

/* port/common/modes/opensauce/game/opensauce_units.c */
struct unit_datum *opensauce_units_seat_parent(long object_index)
{
	return NULL;
}

/* port/common/modes/opensauce/game/opensauce_units.c */
short opensauce_units_seat_prevents_grenade(long unit_index, long weapon_index)
{
	return NONE;
}

/* port/common/modes/opensauce/game/opensauce_units.c */
boolean opensauce_units_state_property(short state, short property, short desired_state)
{
	return FALSE;
}

/* port/common/modes/opensauce/game/opensauce_units.c */
void opensauce_units_update(void)
{
}

/* port/common/ui/game/lobby_screen.c */
boolean lobby_screen_active(void)
{
	return FALSE;
}

/* port/common/ui/game/lobby_screen.c */
boolean lobby_screen_adding_players(void)
{
	return FALSE;
}

/* port/common/ui/game/lobby_screen.c */
boolean lobby_screen_add_players_back(struct widget_instance *screen, short controller, struct widget_instance const *widget, boolean *widget_gone)
{
	return FALSE;
}

/* port/common/ui/game/lobby_screen.c */
boolean lobby_screen_add_players_finish(struct widget_instance *screen, short controller)
{
	return FALSE;
}

/* port/common/ui/game/lobby_screen.c */
void lobby_screen_hosted_opened(void)
{
}

/* port/common/ui/game/lobby_screen.c */
boolean lobby_screen_host_returns_to_lobby(void)
{
	return FALSE;
}

/* port/common/ui/game/lobby_screen.c */
void lobby_screen_joined_from_list(void)
{
}

/* port/common/ui/game/lobby_screen.c */
void lobby_screen_pointer(struct halo_ui_pointer const *pointer)
{
}

/* port/common/ui/game/lobby_screen.c */
boolean lobby_screen_preview_active(void)
{
	return FALSE;
}

/* port/common/ui/game/lobby_screen.c */
int lobby_screen_preview_answer(void)
{
	return 0;
}

/* port/common/ui/game/lobby_screen.c */
boolean lobby_screen_preview_open(struct browser_game const *game, struct network_invite_advertisement const *advertisement, char const *invite)
{
	return FALSE;
}

/* port/common/ui/game/lobby_screen.c */
void lobby_screen_process(void)
{
}

/* port/common/ui/game/lobby_screen.c */
void lobby_screen_render(void)
{
}

/* port/common/ui/game/lobby_screen.c */
void lobby_screen_update(boolean menu_open)
{
}

/* port/common/modes/shadowrun/game/shadowrun_mode.c */
void shadowrun_lobby_roster_update(struct widget_instance *screen)
{
}

/* port/common/modes/shadowrun/game/shadowrun_mode.c */
boolean shadowrun_mode_active(void)
{
	return FALSE;
}

/* port/common/modes/shadowrun/game/shadowrun_mode.c */
boolean shadowrun_mode_build(char const *build, unsigned long size)
{
	return FALSE;
}

/* port/common/modes/shadowrun/game/shadowrun_mode.c */
char const *shadowrun_mode_campaign_row_level(long row)
{
	return NULL;
}

/* port/common/modes/shadowrun/game/shadowrun_mode.c */
short shadowrun_mode_campaign_rows(void)
{
	return 0;
}

/* port/common/modes/shadowrun/game/shadowrun_mode.c */
boolean shadowrun_mode_cheat_refused(char const *what)
{
	return FALSE;
}

/* port/common/modes/shadowrun/game/shadowrun_mode.c */
short shadowrun_mode_hud_messages_top(short top)
{
	return top;
}

/* port/common/modes/shadowrun/game/shadowrun_mode.c */
boolean shadowrun_mode_hud_replaces_stock(void)
{
	return FALSE;
}

/* port/common/modes/shadowrun/game/shadowrun_mode.c */
void shadowrun_mode_log(char const *format, ...)
{
}

/* port/common/modes/shadowrun/game/shadowrun_mode.c */
void shadowrun_mode_map_cannot_hold(long game_type)
{
}

/* port/common/modes/shadowrun/game/shadowrun_mode.c */
boolean shadowrun_mode_map_file(char const *map, char *file, long size)
{
	if (file && size > 0)
		file[0] = 0;
	return FALSE;
}

/* port/common/modes/shadowrun/game/shadowrun_mode.c */
char const *shadowrun_mode_map_name(char const *map)
{
	return NULL;
}

/* port/common/modes/shadowrun/game/shadowrun_mode.c */
short shadowrun_mode_weapon_slots(void)
{
	return 2; /* (SHADOWRUN_WEAPON_SLOTS_DEFAULT: the Xbox's two) */
}

/* port/linux/game/menu_functions.c */
short menu_functions_glyph_button(struct widget_instance *widget, short native)
{
	return native;
}

/* port/linux/game/menu_functions.c */
short menu_functions_glyph_offset(struct widget_instance *widget)
{
	return 0;
}

/* port/linux/game/menu_functions.c */
boolean menu_functions_glyph_text(struct widget_instance *widget, rectangle2d const *bounds)
{
	return FALSE;
}

/* port/linux/game/menu_functions.c */
boolean pc_menu_konami_event(boolean button, short index, short value)
{
	return FALSE;
}

/* port/linux/game/menu_functions.c */
void pc_menu_konami_keys(void)
{
}

/* port/linux/game/menu_functions.c */
boolean pc_menus_coop_online(void)
{
	return FALSE;
}

/* port/linux/game/menu_functions.c */
short pc_menu_settings_description_index(struct widget_instance *list_widget, short index)
{
	return index;
}

/* port/linux/game/menu_functions.c */
boolean pc_menu_setup_after_failed_menus(char const *map_name)
{
	return FALSE;
}

/* port/linux/game/menu_functions.c */
boolean pc_menu_setup_offered(void)
{
	return FALSE;
}

/* port/linux/game/menu_functions.c */
boolean pc_menu_setup_open(void)
{
	return FALSE;
}

/* port/linux/game/menu_functions.c */
boolean pc_menus_host_cooperative_choose(struct widget_instance *widget, char const *map_name, boolean *widget_deleted)
{
	return FALSE;
}

/* port/linux/game/menu_functions.c */
boolean pc_menus_host_cooperative_shown(void)
{
	return FALSE;
}

/* port/common/modes/opensauce/game/opensauce_scripts.c */
long opensauce_script_function_count(void)
{
	return 0;
}

/* port/common/modes/opensauce/game/opensauce_scripts.c */
long opensauce_script_function_find(char const *name)
{
	return NONE;
}

/* port/common/modes/opensauce/game/opensauce_scripts.c */
struct hs_function_definition *opensauce_script_function_get(long index)
{
	return NULL;
}

/* port/common/modes/opensauce/game/opensauce_scripts.c */
short opensauce_script_global_count(void)
{
	return 0;
}

/* port/common/modes/opensauce/game/opensauce_scripts.c */
short opensauce_script_global_find(char const *name)
{
	return NONE;
}

/* port/common/modes/opensauce/game/opensauce_scripts.c */
long opensauce_script_global_initial(short index)
{
	return 0;
}

/* port/common/modes/opensauce/game/opensauce_scripts.c */
char const *opensauce_script_global_name(short index)
{
	return NULL;
}

/* port/common/modes/opensauce/game/opensauce_scripts.c */
void opensauce_script_globals_collect(short room)
{
}

/* port/common/modes/opensauce/game/opensauce_scripts.c */
void opensauce_script_globals_reset(void)
{
}

/* port/common/modes/opensauce/game/opensauce_scripts.c */
short opensauce_script_global_type(short index)
{
	return 0;
}

/* port/common/modes/opensauce/game/opensauce_scripts.c */
void opensauce_scripts_game_state_loaded(void)
{
}

/* port/common/modes/opensauce/game/opensauce_scripts.c */
void opensauce_scripts_initialize_for_new_map(void)
{
}

/* port/linux/game/net_monitor.c */
void net_monitor_chat(int channel, int length, char const *text)
{
}

/* port/linux/game/net_monitor.c */
void net_monitor_correction(int kind, float distance, int snap)
{
}

/* port/linux/game/net_monitor.c */
void net_monitor_game_message(int message_type, int packet_type, int size, int stream)
{
}

/* port/linux/game/net_monitor.c */
void net_monitor_layout_bytes(int size)
{
}

/* port/linux/game/net_monitor.c */
void net_monitor_message_in(int type, int size, long game_time, int in_batch, int tick_sample)
{
}

/* port/linux/game/net_monitor.c */
void net_monitor_message_out(int type, int size)
{
}

/* port/linux/game/net_monitor.c */
void net_monitor_notice(char const *text, int length)
{
}

/* port/linux/game/net_monitor.c */
void net_monitor_player_name(wchar_t *name, int size)
{
}

/* port/linux/game/net_monitor.c */
void net_monitor_unit_state(long player_index)
{
}

/* port/linux/game/net_monitor.c */
void net_monitor_update(int main_menu_loaded, float seconds)
{
}

/* port/linux/game/net_monitor.c */
void net_monitor_warning(int warning, int type, int size)
{
}

/* port/linux/game/mcc_share.c */
boolean mcc_share_game_downloading(char const *level_name)
{
	return FALSE;
}

/* port/linux/game/mcc_share.c */
void mcc_share_game_handle_message(long machine_index, word const *message, word size, boolean from_stream)
{
}

/* port/linux/game/mcc_share.c */
boolean mcc_share_game_handles_message(word const *message, word size)
{
	return FALSE;
}

/* port/linux/game/mcc_share.c */
boolean mcc_share_game_holds_players(void)
{
	return FALSE;
}

/* port/linux/game/mcc_share.c */
boolean mcc_share_game_machine_active(long machine_index)
{
	return FALSE;
}

/* port/linux/game/mcc_share.c */
boolean mcc_share_game_machine_needs_map(long machine_index)
{
	return FALSE;
}

/* port/linux/game/mcc_share.c */
void mcc_share_game_peer_left(struct network_game_server_client_machine *machine)
{
}

/* port/linux/game/mcc_share.c */
void mcc_share_game_update(void)
{
}

/* port/common/modes/opensauce/game/opensauce_map.c */
boolean opensauce_map_active(void)
{
	return FALSE;
}

/* port/common/modes/opensauce/game/opensauce_map.c */
float opensauce_map_drawn_camouflage(float amount)
{
	return amount;
}

/* port/common/modes/opensauce/game/opensauce_map.c */
long opensauce_map_hud_hidden_when_zoomed(short local_player_index)
{
	return 0;
}

/* port/common/modes/opensauce/game/opensauce_map.c */
float opensauce_map_script_sound_gain(short gain_index)
{
	return 1.0f;
}

/* port/common/modes/opensauce/game/opensauce_map.c */
void opensauce_map_set_sound_gain(short gain_index, float gain)
{
}

/* port/common/modes/opensauce/game/opensauce_map.c */
short opensauce_maps_menus_level_rule(char const *map_name)
{
	return 0;
}

/* port/common/modes/opensauce/game/opensauce_map.c */
float opensauce_map_sound_gain(boolean music)
{
	return 1.0f;
}

/* port/common/modes/opensauce/game/opensauce_map.c */
boolean opensauce_map_stun_jumping_penalty(void)
{
	return FALSE;
}

/* port/linux/game/render_interpolation.c */
void render_interpolation_camera_cut(short local_player_index)
{
}

/* port/linux/game/render_interpolation.c */
void render_interpolation_cut(void)
{
}

/* port/linux/game/render_interpolation.c */
void render_interpolation_first_person_cut(short local_player_index)
{
}

/* port/linux/game/render_interpolation.c */
real_orientation const *render_interpolation_first_person_pose(short local_player_index, real_orientation const *orientations, short node_count, long weapon_index, long graph_index)
{
	return orientations;
}

/* port/linux/game/render_interpolation.c */
void render_interpolation_flashlight(long light_index, long unit_index, real_vector3d *forward, real_vector3d *up)
{
}

/* port/linux/game/render_interpolation.c */
boolean render_interpolation_particle_later(struct new_particle_data const *data, long object_index, short node_index, real fraction)
{
	return FALSE;
}

/* port/linux/game/render_interpolation.c */
void render_interpolation_particles_due(void)
{
}

/* port/linux/game/render_interpolation.c */
void render_interpolation_view_turn(long unit_index, real_point3d *position, real_vector3d *forward, real_vector3d *up)
{
}

/* port/common/modes/shadowrun/game/shadowrun_enemies.c */
void shadowrun_caster_decide_action(long actor_index)
{
}

/* port/common/modes/shadowrun/game/shadowrun_enemies.c */
void shadowrun_enemies_decide_action(long actor_index)
{
}

/* port/common/modes/shadowrun/game/shadowrun_enemies.c */
real shadowrun_enemies_escape_distance(long actor_index, boolean *untested)
{
	*untested = FALSE;
	return -1.0f;
}

/* port/common/modes/shadowrun/game/shadowrun_enemies.c */
boolean shadowrun_enemies_teleport_dodge(long actor_index, short escape_direction, real escape_distance, real_vector2d *alignment_vector, real ledge_avoidance_distance)
{
	return FALSE;
}

/* port/common/modes/shadowrun/game/shadowrun_enemies.c */
boolean shadowrun_enemies_teleport_dodges(long actor_index)
{
	return FALSE;
}

/* port/common/modes/shadowrun/game/shadowrun_enemies.c */
void shadowrun_mook_decide_action(long actor_index)
{
}

/* port/common/modes/shadowrun/game/shadowrun_enemies.c */
void shadowrun_necro_decide_action(long actor_index)
{
}

/* port/common/modes/shadowrun/game/shadowrun_enemies.c */
void shadowrun_ninja_decide_action(long actor_index)
{
}

/* port/common/modes/spv3/game/spv3_mode.c */
boolean spv3_mode_active(void)
{
	return FALSE;
}

/* port/common/modes/spv3/game/spv3_mode.c */
boolean spv3_mode_is_ui(char const *map_name)
{
	return FALSE;
}

/* port/common/modes/spv3/game/spv3_mode.c */
boolean spv3_mode_level_find(char const *file, char *name, long size)
{
	if (name && size > 0)
		name[0] = 0;
	return FALSE;
}

/* port/common/modes/spv3/game/spv3_mode.c */
boolean spv3_mode_level_name(char const *file, char *name, long size)
{
	if (name && size > 0)
		name[0] = 0;
	return FALSE;
}

/* port/common/modes/spv3/game/spv3_mode.c */
void spv3_mode_log(char const *format, ...)
{
}

/* port/common/modes/spv3/game/spv3_mode.c */
void spv3_mode_note_correction(char const *what)
{
}

/* port/common/modes/spv3/game/spv3_mode.c */
void spv3_mode_note_map_opened(char const *map_name, char const *path)
{
}

/* port/common/modes/spv3/game/spv3_mode.c */
boolean spv3_mode_own_ui_open(char const *map_name)
{
	return FALSE;
}

/* port/linux/game/films.c */
int film_file_is_film(char const *path)
{
	return 0;
}

/* port/linux/game/films.c */
int film_reader_next(long *tick, int *dequeued, long *count, long *players, struct player_action *actions, int *has_hash, unsigned long long *hash)
{
	return 0;
}

/* port/linux/game/films.c */
int film_reader_open(char const *path, unsigned long *seed, long *rules)
{
	return 0;
}

/* port/linux/game/films.c */
void film_record_actions(int dequeued, struct player_action const *actions)
{
}

/* port/linux/game/films.c */
void film_record_game_end(void)
{
}

/* port/linux/game/films.c */
void film_record_game_start(struct network_game const *game)
{
}

/* port/linux/game/films.c */
void film_record_tick_end(void)
{
}

/* port/linux/game/mcc_load_network_game.c */
int mcc_load_network_client_expired(void)
{
	return 0;
}

/* port/linux/game/mcc_load_network_game.c */
void mcc_load_network_disconnect(void)
{
}

/* port/linux/game/mcc_load_network_game.c */
void mcc_load_network_handle_message(long index, void const *data, unsigned size, int reliable)
{
}

/* port/linux/game/mcc_load_network_game.c */
int mcc_load_network_handles_message(void const *data, unsigned size)
{
	return 0;
}

/* port/linux/game/mcc_load_network_game.c */
int mcc_load_network_host_waiting(long index)
{
	return 0;
}

/* port/linux/game/mcc_load_network_game.c */
void mcc_load_network_peer_left(long index)
{
}

/* port/linux/game/mcc_load_network_game.c */
void mcc_load_network_start(struct network_game const *game)
{
}

/* port/linux/src/direct_join_platform.c */
int direct_command_line_address(char *text, int size)
{
	if (text && size > 0)
		text[0] = 0;
	return 0;
}

/* port/linux/src/direct_join_platform.c */
void direct_lookup_cancel(void)
{
}

/* port/linux/src/direct_join_platform.c */
int direct_lookup_result(unsigned char *address)
{
	return 0;
}

/* port/linux/src/direct_join_platform.c */
int direct_lookup_start(const char *host)
{
	return 0;
}

/* port/linux/src/direct_join_platform.c */
int direct_saved_read(char *text, int size)
{
	if (text && size > 0)
		text[0] = 0;
	return 0;
}

/* port/linux/src/direct_join_platform.c */
int direct_saved_write(const char *text)
{
	return 0;
}

/* port/linux/src/map_repo_game.c */
int map_repo_file_refused(const char *path, const char *map_name, char *message, int size)
{
	if (message && size > 0)
		message[0] = 0;
	return 0;
}

/* port/linux/src/map_repo_game.c */
int map_repo_game_refresh_now(void)
{
	return 0;
}

/* port/linux/src/map_repo_game.c */
void map_repo_game_refresh_soon(void)
{
}

/* port/linux/src/map_repo_game.c */
void map_repo_game_refresh_wait(int milliseconds)
{
}

/* port/linux/src/map_repo_game.c */
void map_repo_game_transport(struct map_repo_transport *transport, const struct map_repo_game_hooks *hooks)
{
}

/* port/linux/src/map_repo_game.c */
int map_repo_host_refused(const char *path, const char *map_name, char *message, int size)
{
	if (message && size > 0)
		message[0] = 0;
	return 0;
}

/* source/saved games/game_state_xbox.c */
void game_state_image_buffer_release(void)
{
}

/* source/saved games/game_state_xbox.c */
boolean game_state_read_core_header(const char *name, void *header, long header_size)
{
	return FALSE;
}

/* source/saved games/game_state_xbox.c */
boolean game_state_read_persistent_storage_header(void *header, long header_size)
{
	return FALSE;
}

/* source/saved games/game_state_xbox.c */
void *game_state_read_persistent_storage_image(long checksum_offset, long buffer_size)
{
	return NULL;
}

/* source/saved games/game_state_xbox.c */
void game_state_take_persistent_storage_image(void *image, long buffer_size)
{
}

/* port/linux/src/discord_activity.c */
int discord_activity_accept_json(char *json, int size, unsigned long nonce, const char *user_id)
{
	if (json && size > 0)
		json[0] = 0;
	return -1;
}

/* port/linux/src/discord_activity.c */
int discord_activity_event(const char *json, char *value, int size)
{
	if (value && size > 0)
		value[0] = 0;
	return 0;
}

/* port/linux/src/discord_activity.c */
int discord_activity_player_shares(const struct discord_activity_game *game)
{
	return 0;
}

/* port/linux/src/discord_activity.c */
int discord_activity_subscribe_json(char *json, int size, unsigned long nonce, const char *event)
{
	if (json && size > 0)
		json[0] = 0;
	return -1;
}

/* port/linux/game/halo2_mode.c */
boolean halo2_mode_active(void)
{
	return FALSE;
}

/* port/linux/game/halo2_mode.c */
int halo2_mode_game(void)
{
	return 0;
}

/* port/linux/game/halo2_mode.c */
int halo2_mode_title_of_map(char const *map_name)
{
	return 0;
}

/* port/linux/game/halo2_mode.c */
boolean halo3odst_mode_active(void)
{
	return FALSE;
}

/* port/linux/src/map_repo.c */
int map_repo_blocked(const unsigned char *sha256, const unsigned char *map_hash, long long now, char *reason, int reason_size)
{
	if (reason && reason_size > 0)
		reason[0] = 0;
	return 0;
}

/* port/linux/src/map_repo.c */
int map_repo_download(const struct map_repo_transport *transport, const char *name, unsigned int version, const char *path, long long now, struct map_index_entry *entry, int *missing, int *refused, char *why, int why_size)
{
	(void)transport;
	if (missing)
		*missing = 0;
	if (refused)
		*refused = 0;
	if (why && why_size > 0)
		why[0] = 0;
	return 0;
}

/* port/linux/src/map_repo.c */
int map_repo_enabled(void)
{
	return 0;
}

/* port/linux/src/map_repo.c */
int map_repo_has(const char *name, unsigned int version, long long now)
{
	return 0;
}

/* port/common/mcc/game/mcc_network.c */
word mcc_network_campaign_entry_size(void)
{
	return 0x4000; /* (more than any message holds: refused) */
}

/* port/common/mcc/game/mcc_network.c */
void mcc_network_handle_campaign(void const *entries, short count)
{
}

/* port/common/mcc/game/mcc_network.c */
void mcc_network_handle_inventories(void const *entries, short count)
{
}

/* port/common/mcc/game/mcc_network.c */
word mcc_network_inventory_entry_size(void)
{
	return 0x4000; /* (as above) */
}

/* port/common/modes/opensauce/game/opensauce_bsp_sets.c */
void opensauce_bsp_sets_game_state_loaded(void)
{
}

/* port/common/modes/opensauce/game/opensauce_bsp_sets.c */
void opensauce_bsp_sets_initialize_for_new_map(void)
{
}

/* port/common/modes/opensauce/game/opensauce_bsp_sets.c */
long opensauce_bsp_sets_sky(short sky_index, long definition_index)
{
	return definition_index;
}

/* port/common/modes/opensauce/game/opensauce_bsp_sets.c */
void opensauce_bsp_sets_structure_bsp_loaded(short structure_bsp_index)
{
}

/* port/common/modes/opensauce/game/opensauce_session.c */
int opensauce_maps_cooperative_level(char const *map_name)
{
	return 0;
}

/* port/common/modes/opensauce/game/opensauce_session.c */
int opensauce_maps_host_needs_delta(char const *map_name)
{
	return 0;
}

/* port/common/modes/opensauce/game/opensauce_session.c */
int opensauce_maps_join_refusal(char const *map_name, char *text, int size)
{
	if (text && size > 0)
		text[0] = 0;
	return 0;
}

/* port/common/modes/opensauce/game/opensauce_session.c */
int opensauce_maps_named_flagged(char const *map_name)
{
	return 0;
}

/* port/common/modes/opensauce/game/opensauce_survey.c */
void opensauce_survey_note_correction(char const *what)
{
}

/* port/common/modes/opensauce/game/opensauce_survey.c */
void opensauce_survey_note_missing_function(char const *name)
{
}

/* port/common/modes/opensauce/game/opensauce_survey.c */
void opensauce_survey_note_missing_global(char const *name)
{
}

/* port/common/modes/opensauce/game/opensauce_survey.c */
void opensauce_survey_scripts_summary(long dropped_scripts, long scripts, long dropped_globals, long globals)
{
}

/* port/common/modes/opensauce/game/opensauce_transforms.c */
void opensauce_transforms_game_state_loaded(void)
{
}

/* port/common/modes/opensauce/game/opensauce_transforms.c */
void opensauce_transforms_unit_animation_event(long unit_index, boolean ended)
{
}

/* port/common/modes/opensauce/game/opensauce_transforms.c */
void opensauce_transforms_unit_damaged(long unit_index, struct damage_data const *damage)
{
}

/* port/common/modes/opensauce/game/opensauce_transforms.c */
void opensauce_transforms_update(void)
{
}

/* port/common/modes/shadowrun/game/shadowrun_buy_menu.c */
void shadowrun_buy_menu_player_input(short local_player_index, real *throttle_forward, real *throttle_left, unsigned long *unit_control_flags, boolean accept, boolean back)
{
}

/* port/common/modes/shadowrun/game/shadowrun_buy_menu.c */
void shadowrun_buy_menu_rasterize(short local_player_index)
{
}

/* port/common/modes/shadowrun/game/shadowrun_buy_menu.c */
void shadowrun_buy_menu_reset(void)
{
}

/* port/common/modes/shadowrun/game/shadowrun_buy_menu.c */
boolean shadowrun_buy_menu_takes_start(short local_player_index)
{
	return FALSE;
}

/* port/common/modes/stubbs/game/stubbs_mode.c */
boolean stubbs_mode_active(void)
{
	return FALSE;
}

/* port/common/modes/stubbs/game/stubbs_mode.c */
unsigned long stubbs_mode_game_state_base(unsigned long halo_base)
{
	return halo_base;
}

/* port/common/modes/stubbs/game/stubbs_mode.c */
boolean stubbs_mode_script_types_pending(void)
{
	return FALSE;
}

/* port/common/modes/stubbs/game/stubbs_mode.c */
unsigned long stubbs_mode_tag_cache_region_size(unsigned long halo_size)
{
	return halo_size;
}

/* port/linux/src/ui_overlay.c */
float ui_overlay_prompt_button_size(int small)
{
	return small ? 14.0f : 18.0f;
}

/* port/linux/game/ce_session.c */
boolean ce_session_active(void)
{
	return FALSE;
}

/* port/linux/game/ce_session.c */
struct network_game *ce_session_game(void)
{
	return NULL;
}

/* port/linux/game/ce_session.c */
void ce_session_tick(void)
{
}

/* source/objects/door_portals.c */
void door_portals_light(long rasterizer_light_index, short cluster_index, real_point3d const *center, real radius)
{
}

/* source/objects/door_portals.c */
void door_portals_new_map(void)
{
}

/* source/objects/door_portals.c */
void door_portals_update(void)
{
}

/* port/linux/src/xbox_files.c */
const char *platform_folder(enum port_folder folder)
{
	(void)folder;
	return "sdmc:/halo-source"; /* (the data folder, for every kind of file) */
}

/* port/linux/src/xbox_files.c */
void platform_translate_path(const char *xbox_path, char *host_path, unsigned long host_path_size)
{
	n3ds_xbox_path(xbox_path, host_path, host_path_size);
}

/* port/linux/src/identity.c */
int identity_account_choice(const char *line, int owner, unsigned char *account)
{
	return 0;
}

/* port/linux/src/identity.c */
int identity_impersonates(const char *name, const char *handle, int cut)
{
	return 0;
}

/* port/linux/src/identity.c */
int identity_unverified_name(const unsigned short *name, int length, unsigned short *out, int size)
{
	int index, used = 0;

	/* (as identity.c: no name may look like a verified one, by its @) */
	if (!out || size < 1)
		return 0;
	for (index = 0; name && index < length && name[index] && used < size - 1; index++)
	{
		if (name[index] != '@' && name[index] != 0xFF20 && name[index] != 0xFE6B)
			out[used++] = name[index];
	}
	out[used] = 0;
	return used;
}

/* port/linux/game/keyboard_glyphs.c */
int keyboard_hud_inline(short icon, rectangle2d *cursor)
{
	return 0;
}

/* port/linux/game/keyboard_glyphs.c */
int keyboard_hud_prompt(short local_player, short icon, rectangle2d *cursor, pixel32 color)
{
	return 0;
}

/* port/linux/game/keyboard_glyphs.c */
void keyboard_score_hint(long player, wchar_t *text, long capacity)
{
}

/* port/common/modes/opensauce/game/opensauce_maps.c */
boolean opensauce_maps_header_online_allows(char const *map_name, void const *cache_header)
{
	return TRUE;
}

/* port/common/modes/opensauce/game/opensauce_maps.c */
unsigned long opensauce_maps_header_tag_cache_size(void const *cache_header, unsigned long custom_edition_size)
{
	return custom_edition_size;
}

/* port/common/modes/opensauce/game/opensauce_maps.c */
boolean opensauce_maps_pack_is_ui(char const *map_name)
{
	return FALSE;
}

/* port/common/modes/shadowrun/game/shadowrun_grapple.c */
boolean shadowrun_grapple_biped_physics(long biped_index, boolean airborne, real_vector3d *velocity, real_vector3d *movement_desired)
{
	return FALSE;
}

/* port/common/modes/shadowrun/game/shadowrun_grapple.c */
void shadowrun_grapple_reset(void)
{
}

/* port/common/modes/shadowrun/game/shadowrun_grapple.c */
void shadowrun_grapple_unit_update(long unit_index)
{
}

/* port/common/modes/shadowrun/game/shadowrun_network.c */
boolean shadowrun_network_console_host(void)
{
	return FALSE;
}

/* port/common/modes/shadowrun/game/shadowrun_network.c */
void shadowrun_network_console_link_client_frame(boolean joined, unsigned long host_address, long machine_index)
{
}

/* port/common/modes/shadowrun/game/shadowrun_network.c */
void shadowrun_network_console_link_host_frame(unsigned char const *machine_indices, unsigned long const *addresses, int count)
{
}

/* port/common/modes/stubbs/game/stubbs_functions.c */
long stubbs_function_count(void)
{
	return 0;
}

/* port/common/modes/stubbs/game/stubbs_functions.c */
long stubbs_function_find(char const *name)
{
	return NONE;
}

/* port/common/modes/stubbs/game/stubbs_functions.c */
struct hs_function_definition *stubbs_function_get(long index)
{
	return NULL;
}

/* port/linux/game/dualsense_game.c */
void dualsense_game_reset(void)
{
}

/* port/linux/game/dualsense_game.c */
void dualsense_game_update(void)
{
}

/* port/linux/game/first_person_body.c */
real_matrix4x3 const *first_person_body_node_matrices(long object_index)
{
	return object_get_node_matrices(object_index);
}

/* port/linux/game/first_person_body.c */
boolean first_person_body_shown(long object_index)
{
	return FALSE;
}

/* port/linux/src/halo2_files.c */
const char *halo2_files_set(void)
{
	return NULL;
}

/* port/linux/src/halo2_files.c */
const char *halo3_files_set(void)
{
	return NULL;
}

/* port/linux/src/d3d8_gl.c */
void halo_hdr_draw_kind(int kind)
{
}

/* port/linux/src/d3d8_gl.c */
void halo_mod_hud_draw(int active)
{
}

/* port/common/input/host/xinput_sdl.c */
int halo_keyboard_action_bound(int action)
{
	return 0;
}

/* port/common/input/host/xinput_sdl.c */
int platform_gamepad_describe(int index, char *name, size_t size)
{
	if (name && size > 0)
		name[0] = 0;
	return 0;
}

/* port/common/ui/game/hud_buttons.c */
void hud_buttons_view_dimmed(short local_player_index, real brightness)
{
}

/* port/common/ui/game/hud_buttons.c */
void hud_buttons_view_origin(float *x, float *y)
{
}

/* port/linux/game/mcc_admission_game.c */
void mcc_admission_handle_message(long machine,void const *message,unsigned size,int reliable)
{
}

/* port/linux/game/mcc_admission_game.c */
int mcc_admission_handles_message(void const *message,unsigned size)
{
	return 0;
}

/* port/common/mcc/game/mcc_object_names_network.c */
word mcc_object_names_entry_size(void)
{
	return 0x4000; /* (as above) */
}

/* port/common/mcc/game/mcc_object_names_network.c */
void mcc_object_names_receive(void const *entries, short count, long host_time)
{
}

/* port/linux/game/mcc_workshop.c */
int mcc_workshop_listing(char const name[128], struct mcc_workshop_item *item)
{
	return 0;
}

/* port/linux/game/mcc_workshop.c */
int mcc_workshop_map_title(char const *level, wchar_t const *catalog_name, char const *item_title, char *title, unsigned size)
{
	if (title && size > 0)
		title[0] = 0;
	return 0;
}

/* port/linux/game/menu_button_glyphs.c */
boolean menu_button_glyph_draw(short button, short port, rectangle2d const *bounds, rectangle2d const *clip, pixel32 color)
{
	return FALSE;
}

/* port/linux/game/menu_button_glyphs.c */
boolean menu_button_glyph_inline(short icon, short port, rectangle2d *cursor)
{
	return FALSE;
}

/* port/common/server/host/server_matchmaking.c */
boolean server_matchmaking_active(void)
{
	return FALSE;
}

/* port/common/server/host/server_matchmaking.c */
boolean server_matchmaking_pregame(struct network_game *game)
{
	return FALSE;
}

/* port/common/modes/shadowrun/game/shadowrun_layouts.c */
boolean shadowrun_layouts_apply(void)
{
	return FALSE;
}

/* port/common/modes/shadowrun/game/shadowrun_layouts.c */
boolean shadowrun_layouts_ctf_flags(void)
{
	return FALSE;
}

/* port/linux/game/shield_look.c */
void shield_look_apply(long object_index, long model_index, real_matrix4x3 const *nodes, struct render_model_effect *effect, boolean arms)
{
}

/* port/linux/game/shield_look.c */
void shield_look_reset(void)
{
}

/* source/bink/bink_playback.c */
boolean bink_playback_stop_for_texture_cache(void)
{
	return FALSE;
}

/* port/linux/game/ce_replay.c */
void ce_replay_check_tick(void)
{
}

/* port/linux/src/xbox_kernel.c */
LONG WINAPI CompareFileTime(CONST FILETIME *time1, CONST FILETIME *time2)
{
	if (time1->dwHighDateTime != time2->dwHighDateTime)
		return time1->dwHighDateTime < time2->dwHighDateTime ? -1 : 1;
	if (time1->dwLowDateTime != time2->dwLowDateTime)
		return time1->dwLowDateTime < time2->dwLowDateTime ? -1 : 1;
	return 0;
}

/* port/linux/src/controller_remap_input.c */
int controller_remap_camera_cycle(short port, int fast)
{
	return 0;
}

/* port/linux/src/delta_services/adapters/game_files_io.c */
void delta_adapter_game_files_poll(void)
{
}

/* port/common/content/game/gametype_files.c */
boolean gametype_files_read_game(char const *name, struct game_variant *variant, struct game_variant_options *options, unsigned char *modes)
{
	return FALSE;
}

/* port/linux/src/log_paths.c */
void log_paths_redact_line(char *line, size_t size)
{
}

/* port/common/mcc/game/mcc_game_speed.c */
void mcc_game_speed_receive(void const *entries, short count)
{
}

/* port/common/mcc/game/mcc_identity.c */
void const *mcc_identity_host_settings(void const *settings,long bytes,struct network_game *copy)
{
	if (!settings || bytes != sizeof(*copy))
		return NULL;
	memcpy(copy, settings, sizeof(*copy));
	memset(copy->mcc_content_sha256, 0, sizeof(copy->mcc_content_sha256));
	memset(copy->mcc_metadata_sha256, 0, sizeof(copy->mcc_metadata_sha256));
	return copy;
}

/* port/common/mcc/game/mcc_cache.c */
boolean mcc_level_name(char const *name)
{
	return FALSE;
}

/* port/linux/game/mcc_menu_text.c */
boolean mcc_menu_text_draw(long tag, short index, wchar_t const *text, long font, short justification, real_argb_color const *color, rectangle2d const *bounds, rectangle2d const *parent_clip)
{
	return FALSE;
}

/* port/common/mcc/game/mcc_pause.c */
boolean mcc_pause_owns(long handle)
{
	return FALSE;
}

/* port/linux/game/mcc_server.c */
wchar_t const *mcc_server_map_title(char const *level)
{
	return NULL;
}

/* port/linux/game/mod_bitmaps.c */
unsigned short mod_bitmaps_map_flags(long tag_index)
{
	return bitmap_group_get(tag_index)->flags;
}

/* port/common/modes/opensauce/game/opensauce_additive.c */
void opensauce_additive_first_person_offset(real_matrix4x3 *node_matrices, short node_count, struct render_camera const *camera)
{
}

/* port/common/server/host/server_platform.c */
int platform_clipboard_get(char *text, int size)
{
	if (text && size > 0)
		text[0] = 0;
	return 0;
}

/* port/linux/game/view_fov.c */
real render_reticle_scale(short local_player_index)
{
	return 1.0f;
}

/* port/common/modes/shadowrun/game/shadowrun_test_carry.c */
void shadowrun_test_carry_input(short local_player_index, real *throttle_forward, real *throttle_left, unsigned long *unit_control_flags)
{
}

/* port/linux/src/social.c */
int social_friends_privacy_fields(char *fields, int size, const char *requests, const char *join, const char *clan_presence, const char *page_presence)
{
	if (fields && size > 0)
		fields[0] = 0;
	return -1;
}

/* port/linux/game/touch_cinematic.c */
boolean touch_cinematic_button_enabled(void)
{
	return FALSE;
}

/* port/linux/src/usage_checkin.c */
void usage_checkin_update(void)
{
}

/* port/linux/game/viewmodel_shield.c */
void viewmodel_shield_apply(short local_player_index, long unit_index, long hands_model_index, real_matrix4x3 const *hands_node_matrices, real const *shown_functions, struct render_model_effect *effect)
{
}

/* source/sound/sound_dsound_xbox.c, whose mixer is engine_sounds.c's here:
 * sound_manager.c starts each permutation at its beginning on the 3DS */
void dsound_port_queue_sound_from(short virtual_channel_index, struct sound_permutation *sound, long byte_offset)
{
}
/* (the two rates a sound tag names: sound_definitions.h) */
unsigned long sound_samples_per_second(short sample_rate)
{
	return sample_rate == 1 ? 44100 : 22050;
}
