/* engine_modes_off.c - the parts of the fork's Halo 2 and Halo 3 modes that the 3DS does not have

   The engine's own files ask the modes' files at many places (HALO2 in port/include/halo2_hooks.h). The
   3DS has the ones that decide how a Halo 2 multiplayer game plays (port/linux/game/halo2, see
   sources.json and engine_halo2.c); the rest - Halo 3, Halo 2's campaign and its enemies, the modes'
   own menus, HUD, sounds, particles, shadows, films and medals - is not in this build. Here is what each
   of those functions answers in a game its mode has no say in, which is what the fork's own function
   answers then, so that the engine goes on as it always did.

   No prototypes: a caller sees only the answer, in r0 or, for a real, in s0. The ARM hard-float calling
   convention gives the arguments the same way, whole numbers and pointers in r0 to r3 and reals in s0 on,
   each counted by itself: SAME(name, b) hands back the second of the first kind, SAME_REAL(name, a) the
   first of the second. */

#define NOTHING(name) void name(void) { }
#define IS(name, answer) long name(void) { return (answer); }
#define ZERO(name) IS(name, 0)
#define REAL(name, answer) float name(void) { return (answer); }
#define SAME(name, which) long name(long a, long b, long c, long d) { (void)a; (void)b; (void)c; (void)d; return which; }
#define SAME_REAL(name, which) float name(float a, float b) { (void)a; (void)b; return which; }

/* h2_ai */
IS(h2_ai_actor_may_speak, 1)
IS(h2_ai_behaviour_enabled, 1)
IS(h2_ai_constant_sound_heard, 1)
IS(h2_ai_range_spawn, -1)
IS(h2_ai_spec_cover_allowed, -1)
NOTHING(h2_ai_actor_orders)
NOTHING(h2_ai_actor_output)
NOTHING(h2_ai_actors_activation_by_location)
NOTHING(h2_ai_behaviour_voice)
NOTHING(h2_ai_debug_los)
NOTHING(h2_ai_fire_log_burst)
NOTHING(h2_ai_fire_log_hit)
NOTHING(h2_ai_fire_log_shot)
NOTHING(h2_ai_magic_sight_update)
NOTHING(h2_ai_range_see)
NOTHING(h2_ai_shield_glow_damage)
NOTHING(h2_ai_spec_burst_begin)
NOTHING(h2_ai_spec_burst_pause)
NOTHING(h2_ai_spec_legendary_vitality)
NOTHING(h2_ai_spec_shot)
NOTHING(h2_ai_unit_killed_by_script)
NOTHING(h2_ai_vehicle_action_done)
REAL(h2_ai_spec_speed_scale, 1.0f)
SAME(h2_ai_spec_trigger_delay, b)
SAME_REAL(h2_ai_destination_tolerance, a)
SAME_REAL(h2_ai_spec_rate_of_fire, a)
ZERO(h2_ai_actor_style_no_cover)
ZERO(h2_ai_actors_always_active)
ZERO(h2_ai_character_vitality)
ZERO(h2_ai_command_scripts_in_actor)
ZERO(h2_ai_crouch_disallowed)
ZERO(h2_ai_danger_crouch)
ZERO(h2_ai_danger_values)
ZERO(h2_ai_encounter_relocate)
ZERO(h2_ai_fire_pattern)
ZERO(h2_ai_harness_kill)
ZERO(h2_ai_harness_location_vehicle)
IS(h2_ai_harness_named, -1)
ZERO(h2_ai_object_cannot_die)
ZERO(h2_ai_perception)
ZERO(h2_ai_route_launch)
ZERO(h2_ai_running)
ZERO(h2_ai_spec_deaf_to)
ZERO(h2_ai_spec_full_damage)
ZERO(h2_ai_spec_leader_rule)
ZERO(h2_ai_spec_no_friend_knowledge)
ZERO(h2_ai_thread_command_script_describe)
ZERO(h2_ai_thread_is_command_script)
ZERO(h2_seat_blocks_avoidance)

/* h2_hud */
IS(h2_hud_motion_sensor_listed, 1)
IS(h2_hud_nav_point_arrow, -1)
NOTHING(game_engine_play_h2_announcement)
NOTHING(h2_hud_aimed_name_tick)
NOTHING(h2_hud_mp_event)
NOTHING(h2_hud_mp_event_named)
NOTHING(h2_hud_nav_point_goal)
NOTHING(h2_hud_nav_point_tint)
NOTHING(h2_hud_sounds_update)
REAL(h2_hud_scores_rate, 1.0f)
ZERO(h2_hud_aimed_name_draw)
ZERO(h2_hud_draw_scores)
ZERO(h2_hud_draw_status)
ZERO(h2_hud_kill_told)
ZERO(h2_hud_message_picture)
ZERO(h2_hud_messages_style)
ZERO(h2_hud_motion_sensor)
ZERO(h2_hud_motion_sensor_every_tick)
ZERO(h2_hud_motion_sensor_moving)
ZERO(h2_hud_motion_sensor_offhand_fire)
ZERO(h2_hud_mp_event_audience_sound)
ZERO(h2_hud_mp_event_count)
ZERO(h2_hud_mp_event_line)
ZERO(h2_hud_nav_point_draw)
ZERO(h2_hud_respawn_line)
ZERO(h2_hud_scores_open)
ZERO(h2_hud_sounds_active)
ZERO(h2_hud_weapon_pickup_text)
ZERO(h2_hud_weapon_prompt_show)

/* h3_gameplay */
IS(h3_gameplay_powerup_in_reach, -1)
IS(h3_gameplay_powerup_spawn_due, -1)
NOTHING(h3_beam_first_person_aim)
NOTHING(h3_gameplay_camo_ding)
NOTHING(h3_gameplay_item_reached)
NOTHING(h3_gameplay_item_spawned)
NOTHING(h3_gameplay_powerup_spawned)
NOTHING(h3_gameplay_reload_update)
NOTHING(h3_gameplay_starting_weapon_place)
NOTHING(h3_gameplay_variant_defaults)
REAL(h3_gameplay_neutral_start_rating, 0.0f)
REAL(h3_gameplay_powerup_speed, 1.0f)
SAME(h3_gameplay_hill_move_ticks, a)
SAME(h3_gameplay_reload_ticks, c)
SAME(h3_held_weapon_drawn, b)
SAME_REAL(h3_gameplay_position_accept, a)
SAME_REAL(h3_gameplay_position_blend, a)
ZERO(h3_gameplay_boarding_seats_skipped)
ZERO(h3_gameplay_ctf_flag_reset)
ZERO(h3_gameplay_death_is_own)
ZERO(h3_gameplay_neutral_start)
ZERO(h3_gameplay_powerup_reach_rules)
ZERO(h3_gameplay_powerup_take)
ZERO(h3_gameplay_seat_speed_rules)
ZERO(h3_gameplay_seat_vehicle_nearer)
ZERO(h3_gameplay_shield_hands)
ZERO(h3_gameplay_shield_look)

/* h3_spec_vehicles */
IS(h3_camera_switch_by_pad, 1)
IS(h3_spec_boarding_enters_seat, 1)
IS(h3_spec_vehicle_flip_allowed, 1)
NOTHING(h3_spec_boarding_hit)
NOTHING(h3_spec_vehicle_blast_begin)
NOTHING(h3_spec_vehicle_blast_end)
NOTHING(h3_spec_vehicle_died)
NOTHING(h3_spec_vehicle_govern)
REAL(h3_spec_vehicle_boost_scale, 1.0f)
SAME(h3_spec_vehicle_ground_material, b)
SAME_REAL(h3_spec_hover_water_depth, a)
SAME_REAL(h3_spec_object_water_depth, a)
SAME_REAL(h3_spec_vehicle_body_damage, b)
ZERO(h3_chase_camera_cut)
ZERO(h3_chase_camera_place)
ZERO(h3_spec_boarding_strike_ticks)
ZERO(h3_spec_splatter)
ZERO(h3_spec_turret_refuses_seat)
ZERO(h3_spec_turret_rider_hit)
ZERO(h3_spec_vehicle_boosting)
ZERO(h3_spec_vehicle_ejection_own)
ZERO(h3_vehicle_flip_prompt)
ZERO(h3_vehicle_seat_prompt)
ZERO(h3_vehicle_seat_third_person)

/* h3_spec_weapons */
IS(h3_spec_weapon_press_rule, -1)
NOTHING(h3_spec_aim_levels)
NOTHING(h3_spec_aim_point)
NOTHING(h3_spec_aim_weapon)
NOTHING(h3_spec_hit_log)
NOTHING(h3_spec_hit_point_log)
NOTHING(h3_spec_impact_log)
NOTHING(h3_spec_projectile_struck)
NOTHING(h3_spec_weapon_round)
NOTHING(h3_spec_weapon_trigger_note)
REAL(h3_spec_laser_beam, 1.0f)
SAME(h3_spec_aim_target, a)
SAME(h3_spec_head_material, d)
SAME(h3_spec_weapon_shell_ticks, c)
SAME_REAL(h3_spec_impact_velocity, a)
SAME_REAL(h3_spec_projectile_scale, a)
ZERO(h3_spec_bounce_goes_on)
ZERO(h3_spec_damage_class_scale)
ZERO(h3_spec_slow_bounce_ends)
ZERO(h3_spec_weapon_charge_only)
ZERO(h3_spec_weapon_discharge)
ZERO(h3_spec_weapon_next_round_set)
ZERO(h3_spec_weapon_release_round)

/* h3_spec_rules */
IS(h3_spec_ctf_touch_return, -1)
IS(h3_spec_weapon_may_fire, 1)
NOTHING(h3_spec_explosion_spike_done)
NOTHING(h3_spec_game_state_loaded)
NOTHING(h3_spec_king_contested)
NOTHING(h3_spec_log_explosion)
NOTHING(h3_spec_seat_hold)
NOTHING(h3_spec_weapon_fired)
REAL(h3_spec_explosion_spike_object, 1.0f)
SAME(h3_spec_oddball_ticks, a)
SAME_REAL(h3_spec_oddball_carrier_speed, a)
ZERO(h3_spec_carrier_refuses_seat)
ZERO(h3_spec_ctf_touch_return_timed)
ZERO(h3_spec_damage_stops_at_shield)
ZERO(h3_spec_king_uncontested)
ZERO(h3_spec_no_falling_damage)
ZERO(h3_spec_player_fall)
ZERO(h3_spec_rules)
ZERO(h3_spec_seat_held)
ZERO(h3_spec_weapon_burst_pending)

/* h2_sound */
IS(h2_sound_play_on_object, -1)
IS(h2_sound_promotion_start, 1)
IS(h2_sound_source_animation_named, -1)
IS(h2_sound_vessel, -1)
NOTHING(h2_sound_source_log)
NOTHING(h2_sound_start_log)
NOTHING(h2_sounds_update)
REAL(h2_sound_doppler_factor, 1.0f)
REAL(h2_sound_pitch_range_gain, 1.0f)
REAL(h2_sound_random_gain_variance, 0.0f)
IS(h2_sound_animation_events, -1)
ZERO(h2_sound_animation_source)
ZERO(h2_sound_exists)
ZERO(h2_sound_local)
ZERO(h2_sound_local_loop)
ZERO(h2_sound_play_at)
ZERO(h2_sound_promotion_has)
ZERO(h2_sound_promotion_superseded)
IS(h2_sound_source_events, -1)
ZERO(h2_sound_source_frames)

/* h3_anim */
IS(h3_anim_base_steps, 1)
NOTHING(h3_anim_ai_move_speeds)
NOTHING(h3_anim_blend_walk)
NOTHING(h3_anim_hit_note)
NOTHING(h3_anim_pickup_swapped)
NOTHING(h3_anim_ping_rules)
NOTHING(h3_anim_player_melee)
NOTHING(h3_anim_pose_screen)
NOTHING(h3_anim_switch_ready)
ZERO(h3_anim_bullet_push)
ZERO(h3_anim_no_flinch)
ZERO(h3_anim_spec)
ZERO(h3_anim_swap_ticks_extra)
ZERO(h3_anim_switch_on_release)
ZERO(h3_anim_switch_put_away)
ZERO(h3_anim_throw_release)
ZERO(h3_anim_throw_rules)
ZERO(h3_anim_turn_threshold)

/* h2_scripts */
NOTHING(h2_crates_area_of_effect)
NOTHING(h2_device_animation_events)
NOTHING(h2_scripts_dispose_from_old_map)
NOTHING(h2_scripts_game_state_reverted)
NOTHING(h2_scripts_look_test_input)
NOTHING(h2_scripts_object_function_values)
NOTHING(h2_scripts_update)
NOTHING(h2_unit_animation_effect)
ZERO(h2_scripts_cache)
ZERO(h2_scripts_device_move)
ZERO(h2_scripts_function_get)
ZERO(h2_scripts_function_index_valid)
ZERO(h2_scripts_level)
ZERO(h2_scripts_object_function_value)
ZERO(h2_scripts_object_hidden)
ZERO(h2_scripts_postprocess)

/* h3_spec_physics */
NOTHING(h3_phys_blast_push)
NOTHING(h3_phys_crouch_velocity)
NOTHING(h3_phys_death_rules)
NOTHING(h3_phys_jumped)
NOTHING(h3_phys_movement)
NOTHING(h3_phys_not_blast)
NOTHING(h3_phys_push_clip)
NOTHING(h3_phys_ram)
NOTHING(h3_phys_throttle)
REAL(h3_phys_throttle_most, 1.0f)
ZERO(h3_phys_deaths_by_side)
ZERO(h3_phys_hull_pivot)
ZERO(h3_phys_hull_spin_set)
ZERO(h3_phys_landing)
ZERO(h3_phys_landing_animation)
ZERO(h3_phys_projectile_speed)
ZERO(h3_phys_small_throttle)

/* h3_gametypes */
IS(h3_gametypes_juggernaut_pick, -1)
IS(h3_gametypes_slayer_penalty, -1)
NOTHING(h3_gametypes_ctf_swap_timer)
NOTHING(h3_gametypes_player_died)
NOTHING(h3_gametypes_state_target_read)
NOTHING(h3_gametypes_update)
REAL(h3_gametypes_damage_scale, 1.0f)
REAL(h3_gametypes_gravity_scale, 1.0f)
SAME(h3_gametypes_set_item, a)
SAME(h3_gametypes_state_target, b)
ZERO(h3_gametypes_gives_weapons)
IS(h3_gametypes_kill_scores, 1)
ZERO(h3_gametypes_one_team_plays)
ZERO(h3_gametypes_refuses_pick_up)
ZERO(h3_gametypes_refuses_seat)
ZERO(h3_gametypes_territories_level)
ZERO(h3_gametypes_variant_by_name)

/* the modes' test harness */
NOTHING(h2_ai_range_animations)
NOTHING(h2_ai_range_describe)
NOTHING(h3_gameplay_test_actions)
ZERO(h2_ai_harness_kill_enemies)
ZERO(h2_ai_range_set_orders)
IS(h2_ai_range_squad, -1)
ZERO(h2_ai_range_squads)
ZERO(h2_ai_range_variants)

/* h2_medals */
IS(h2_medals_network_entry_size, 56)
IS(h2_medals_test_stick_damage, -1)
NOTHING(h2_medals_boarded)
NOTHING(h2_medals_bomb_planted)
NOTHING(h2_medals_flag_grabbed)
NOTHING(h2_medals_flag_returned)
NOTHING(h2_medals_game_start)
NOTHING(h2_medals_head_shot)
NOTHING(h2_medals_king_kill)
NOTHING(h2_medals_network_handle)
NOTHING(h2_medals_network_send)
NOTHING(h2_medals_network_send_all)
NOTHING(h2_medals_territory_changed)
NOTHING(h2_medals_update)
SAME(h2_medals_damage_marks, c)
ZERO(h2_medals_test_head_shot)

/* h2_dual_fp */
IS(h2_fp_turning_overlays, 1)
NOTHING(h2_dual_fp_draw)
NOTHING(h2_dual_fp_pose)
NOTHING(h2_dual_fp_right_arm)
NOTHING(h2_fp_sway)
SAME(h2_fp_blend_frames, b)
SAME(h2_fp_moving_blend, b)
SAME_REAL(h2_fp_sway_rate, a)
ZERO(h2_dual_fp_is_left)
ZERO(h2_dual_fp_markers)
ZERO(h2_dual_fp_set)
ZERO(h2_flare_hidden)
ZERO(h2_fp_set_changed)

/* h3_film */
IS(h3_film_host_watches, -1)
IS(h3_film_main_tick_limit, -1)
NOTHING(h3_film_actions)
NOTHING(h3_film_client_state_begin)
NOTHING(h3_film_client_state_end)
NOTHING(h3_film_game_load)
NOTHING(h3_film_reconcile)
NOTHING(h3_film_report_damage)
NOTHING(h3_film_tick_end)
SAME(h3_film_dequeued, a)
ZERO(h3_film_holds)
ZERO(h3_film_machine_is_client)
ZERO(h3_film_main_waits)
ZERO(h3_film_skip_asked)
ZERO(h3_film_theater_watching)

/* h2_particle_styles */
NOTHING(h2_particle_style_stretch)
NOTHING(h3_particle_motion_set)
REAL(h2_particle_style_nearer, 0.0f)
ZERO(h2_effect_acceleration_entry)
ZERO(h2_particle_life_style)
ZERO(h2_particle_marked)
ZERO(h2_particle_style_beam)
ZERO(h2_particle_style_both_sides)
ZERO(h2_particle_style_edge)
ZERO(h2_particle_style_layers)
ZERO(h2_particle_style_mesh)
ZERO(h2_particle_style_motion)
ZERO(h2_particle_style_tier)

/* ragdolls_props */
IS(ragdolls_props_network_entry_size, 36)
NOTHING(ragdolls_props_map_left)
NOTHING(ragdolls_props_network_handle_states)
NOTHING(ragdolls_props_network_host_tick)
NOTHING(ragdolls_props_note_area_damage)
NOTHING(ragdolls_props_note_damage)
NOTHING(ragdolls_props_note_struck_node)
NOTHING(ragdolls_props_reset)
NOTHING(ragdolls_props_swing_nodes_apply)
NOTHING(ragdolls_props_test_command)
NOTHING(ragdolls_props_tick)
SAME(ragdolls_props_made_by_name, a)

/* h3_sound1 */
NOTHING(h3_sound1_footstep)
NOTHING(h3_sound1_item_landed)
NOTHING(h3_sound1_melee_hit)
NOTHING(h3_sound1_particle_collision)
NOTHING(h3_sound1_projectile_hit)
NOTHING(h3_sound1_unit_event)
NOTHING(h3_sound1_vehicle_contact)
NOTHING(h3_sound1_vehicle_crash)
NOTHING(h3_sound1_weapon_round)
ZERO(h3_sound1_ce_impulse)
ZERO(h3_sound1_hud_sounds)

/* h2_menu */
NOTHING(h2_menu_join_from_outside)
ZERO(h2_menu_feedback_sound)
ZERO(h2_menu_lobby_draw)
ZERO(h2_menu_lobby_shown)
ZERO(h2_menu_pause_has_controller)
ZERO(h2_menu_pointer_take)
ZERO(h2_menu_pointer_wanted)
ZERO(h2_menu_postgame_wanted)
ZERO(h2_menu_scene)

/* h2_particle_draw */
NOTHING(h2_particle_move)
NOTHING(h2_particle_shed)
NOTHING(h2_particle_sort)
NOTHING(h2_sprite_true_aspect)
REAL(h2_particle_turn, 0.0f)
SAME(h2_particle_physics, b)
SAME(h2_particle_sprite_room, b)
ZERO(h2_particle_draw_mesh)
ZERO(h2_particle_rules)

/* h2_jolt_hull */
NOTHING(h2_jolt_hull_center)
NOTHING(h2_jolt_hull_push)
NOTHING(h2_jolt_hull_turn)
NOTHING(h2_jolt_hulls_tick)
ZERO(h2_jolt_hull_begin)
ZERO(h2_jolt_hull_engine_rukus)
ZERO(h2_jolt_hull_of)
ZERO(h2_jolt_hull_touching)

/* h3_hud_messages */
NOTHING(h3_hud_messages_draw)
NOTHING(h3_hud_messages_update)
NOTHING(h3_hud_prompt_weapon_note)
ZERO(h3_hud_messages_ball_reset)
ZERO(h3_hud_messages_flag_captured)
ZERO(h3_hud_messages_flag_returned)
ZERO(h3_hud_messages_level)
ZERO(h3_hud_prompt_weapon_draw)

/* h3_equipment */
IS(h3_equipment_net_entry_size, 44)
NOTHING(h3_equipment_net_handle)
NOTHING(h3_equipment_net_host_tick)
NOTHING(h3_equipment_net_send_all)
ZERO(h3_equipment_net_refuses_hit)
ZERO(h3_equipment_projectile_line)
ZERO(h3_equipment_shields)
ZERO(h3_equipment_test_command)

/* h3_objphys */
NOTHING(h3_objphys_area)
NOTHING(h3_objphys_network_host_tick)
NOTHING(h3_objphys_tick)
SAME(h3_objphys_item_ground_point, c)
ZERO(h3_objphys_damage)
ZERO(h3_objphys_item_slide)
ZERO(h3_objphys_owns_push)

/* h2_campaign */
IS(h2_campaign_level_index, -1)
NOTHING(h2_campaign_bsp_switched)
NOTHING(h2_instance_location_fallback)
ZERO(h2_campaign_instance_off_bsp)
ZERO(h2_campaign_placement_bsps)
ZERO(h2_trigger_volume_node_matrix)

/* h2_font */
NOTHING(h2_font_text_begin)
NOTHING(h2_font_text_character)
NOTHING(h2_font_text_flush)
ZERO(h2_font_button_middle)
ZERO(h2_font_is_halo2)
ZERO(h2_font_tag_atlas)

/* h2_run */
NOTHING(h2_run_log)
ZERO(h2_run_enabled)
ZERO(h2_run_level)
ZERO(h2_run_watched_kind)

/* h3_ai_round2 */
NOTHING(h3_ai2_burst_begin)
NOTHING(h3_ai2_target_weight)
NOTHING(h3_ai2_tracking)
ZERO(h3_ai2_awareness)
ZERO(h3_ai2_full_sight)
ZERO(h3_ai3_round_unguided)

/* h3_appearance */
IS(h3_appearance_net_entry_size, 86)
NOTHING(h3_appearance_net_client_tick)
NOTHING(h3_appearance_net_handle)
NOTHING(h3_appearance_net_host_tick)
NOTHING(h3_appearance_net_send_all)

/* h2_emblem_net */
IS(h2_emblem_net_entry_size, 14)
NOTHING(h2_emblem_net_client_tick)
NOTHING(h2_emblem_net_handle)
NOTHING(h2_emblem_net_host_tick)
NOTHING(h2_emblem_net_send_all)
ZERO(h2_emblem_net_lobby_message)

/* h3_host_migration */
IS(h3_host_migration_entry_size, 16)
IS(h3_host_migration_rejoin_message, 1)
NOTHING(h3_host_migration_client_tick)
NOTHING(h3_host_migration_handle)
NOTHING(h3_host_migration_host_tick)
ZERO(h3_host_migration_host_leaving)

/* h3_medals */
NOTHING(h3_medals_flag_captured)
NOTHING(h3_medals_game_start)
NOTHING(h3_medals_update)
SAME(h3_medals_damage_marks, c)
ZERO(h3_medals_level)

/* h3_theater */
IS(h3_theater_first_person_view_unit, -1)
ZERO(h3_theater_camera)
ZERO(h3_theater_hides)
ZERO(h3_theater_hides_first_person_weapon)
ZERO(h3_theater_hud_draw)

/* hud1_zoom */
ZERO(hud1_zoom_first_person_on_foot)
ZERO(hud1_zoom_hides_prompt)
ZERO(hud1_zoom_scope_owned)
ZERO(hud1_zoom_view)
ZERO(hud1_zoom_weapon_shown)

/* h3_ai */
IS(h3_nav_actor_ground_surface, -1)
NOTHING(h3_ai_actor_orders)
NOTHING(h3_nav_actor_path)
SAME(h3_nav_actor_path_end, c)
ZERO(h3_ai_unit_berserk_seat)

/* forge */
IS(forge_network_entry_size, 64)
NOTHING(forge_network_handle)
NOTHING(forge_network_host_tick)
NOTHING(forge_network_send_all)
ZERO(forge_network_holds)

/* h3_spec_player */
NOTHING(h3_spec_player_melee_unzoom)
NOTHING(h3_spec_player_seat_look_clamp)
REAL(h3_spec_player_level_speed_scale, 1.0f)
ZERO(h3_spec_player_seat_look)

/* h3_campaign */
NOTHING(h3_level_structure_bsp_leaving)
ZERO(h3_campaign_coop_client_structure_bsp)
ZERO(h3_campaign_coop_zone_mask)
ZERO(h3_cinematic_skip)

/* h3_frame */
NOTHING(h3_first_person_view)
NOTHING(h3_screen_effect_start)
REAL(h3_first_person_view_pitch, 0.0f)
REAL(h3_first_person_weapon_scale, 1.0f)

/* h3_water */
NOTHING(h3_water_biped_movement)
SAME(h3_water_underwater_override, b)
SAME_REAL(h3_water_depth_override, a)
ZERO(h3_water_surface_crossing)

/* h3_hitreg */
NOTHING(h3_hitreg_forget)
NOTHING(h3_hitreg_test_update)
REAL(h3_hitreg_instant_reach, -1.0f)
ZERO(h3_hitreg_noted_impact)

/* h3_net */
NOTHING(h3_net_address_joined)
ZERO(h3_net_front_end_ready)
ZERO(h3_net_join_address)
ZERO(h3_net_score_seconds)

/* h2_dialogue */
NOTHING(h2_dialogue_speech_notified)
ZERO(h2_dialogue_communication)
ZERO(h2_dialogue_damage)
IS(h2_dialogue_speech_play, -1)

/* h2_port_stubs */

/* h3_level */
NOTHING(h3_level_native_bitmaps_warm)
NOTHING(h3_level_structure_bsp_entered)
ZERO(h3_level_direct_loaded)

/* h2_cinematics */
NOTHING(h2_cinematics_node_matrices)
ZERO(h2_cinematics_camera_frame)

/* h3_object_light */
NOTHING(h3_object_light_structure_loaded)
SAME(h3_first_person_lighting, b)
SAME(h3_obj8_draw_colours, c)

/* h3_hud_waypoints */
NOTHING(h3_hud_waypoints_players)
ZERO(h3_hud_waypoints_goal)
ZERO(h3_hud_waypoints_players_drawn)

/* h2_playtest */
NOTHING(h2_play_level)
NOTHING(h2_play_summary)
NOTHING(h2_play_update)

/* h3_coop */
ZERO(h3_coop_campaign_level)
ZERO(h3_coop_spawn_location)
ZERO(h3_coop_spawn_spread)

/* h2_sun_shadows */
NOTHING(h2_sun_shadows_cast)
NOTHING(h2_sun_shadows_object_end)
ZERO(h2_sun_shadows_object_begin)

/* h2_shadows */
REAL(h2_shadows_view_alpha, 0.0f)
ZERO(h2_shadows_level)
ZERO(h2_shadows_object)

/* h2_skulls */
REAL(h2_skulls_vitality_scale, 1.0f)
ZERO(h2_skull_on)
ZERO(h2_skulls_anger_weapon)

/* title_results_game */
NOTHING(title_results_damage)
NOTHING(title_results_player_killed)
NOTHING(title_results_shots)

/* xinput_sdl */
NOTHING(test_input_hold_pad)
ZERO(halo_keyboard_prompts_player)

/* h3_survival */
ZERO(h3_survival_death)
ZERO(h3_survival_tough_luck)

/* h2_progress */
ZERO(h2_progress_campaign_won)
ZERO(h2_progress_coop_won)

/* h3_ai_round1 */
SAME(h3_ai1_position_groups, c)
IS(h3_ai1_grenades_allowed, 1)

/* h2_script_text */
NOTHING(h2_script_text_draw)
NOTHING(h2_script_text_messages_bottom)

/* h2_ai_budget */
IS(h2_ai_budget_prop_slot, 1)
ZERO(h2_ai_budget_active)

/* h3_spec_ai3 */
ZERO(h3_ai3_blow_owns)
ZERO(h3_ai3_damage_blocked)

/* h2_ai_melee */
ZERO(h2_ai_melee_owns)

/* h3_vehicle_stall */
NOTHING(h3_vehicle_stall_damage)
ZERO(h3_vehicle_stalled)

/* h3_menu_basic */
ZERO(h3_menu_basic_map_picture)
ZERO(h3_menu_basic_map_title)

/* h3_weapon_camera */
NOTHING(h3_weapon_camera_shoulder)
ZERO(h3_weapon_camera_following)

/* h3_impact_effects */
IS(h3_impact_second_effect, -1)
SAME(h3_impact_effect, c)

/* player_models */
SAME(player_models_unit, b)

/* h3_auto_turret */
ZERO(h3_support_weapon_definition)

/* h3_pause */
ZERO(h3_pause_has_controller)

/* d3d8_gl */
NOTHING(xgpu_draw_label_model)

/* h2_weapon_counter */
SAME(h2_weapon_counter_shader, b)

/* h3_report */
ZERO(h3_report_wanted)

/* h3_hud_scoreboard */
ZERO(h3_hud_scoreboard_draw)

/* h3_menu */
ZERO(h3_outside_objects_find)

/* h2_stencil_shadows */
ZERO(h2_stencil_shadows_cast)

/* rasterizer_xbox_draw_primitives */
NOTHING(rasterizer_dynamic_vertices_give_back)

/* sound_dsound_xbox */
NOTHING(dsound_virtual_set_doppler_factor)

/* h2_render_nodes */
NOTHING(h2_render_nodes_complete)

/* title_report_game */
ZERO(title_report_line)

/* h2_state_trace */
NOTHING(h2_state_trace_tick)

/* h2_level_keep */

/* h2_spec_probe */
NOTHING(h2_spec_probe_tick_end)

/* mcc_checkpoint */
ZERO(mcc_checkpoint_script_storage)

/* lang */
SAME(lang_text_wide, a)

/* h2_ai_wander */
ZERO(h2_guard_wander)

/* h3_damage_response */
ZERO(h3_damage_response_screen_flash)

/* h3_hud_anims */
ZERO(h3_hud_anims_sweep_hidden)

/* h2_lobby_info */
ZERO(h2_lobby_info_message)

/* h3_spec_melee */
ZERO(h3_spec_unit_can_be_assassinated)

/* h2_loading */
ZERO(h2_loading_pregame_draw)

/* h2_object_lighting */
ZERO(h2_lighting_surface_at_point)

/* the modes' own menus, HUD and controls (halo2_mode.c; the rest of it: engine_halo2.c) */
ZERO(halo2_cheat_deathless)
ZERO(halo2_frame_limits_old)
ZERO(halo2_mode_controls_dual_key)
SAME(halo2_mode_controls_keyboard, a)
ZERO(halo2_mode_controls_keys_down)
ZERO(halo2_mode_front_end_joins)
ZERO(halo2_mode_hud_draw)
ZERO(halo2_mode_hud_shown)
ZERO(halo2_mode_join_invite)
ZERO(halo2_mode_menu_draw)
ZERO(halo2_mode_menu_lobby_draw)
ZERO(halo2_mode_menu_lobby_holds_input)
ZERO(halo2_mode_menu_lobby_see_through)
ZERO(halo2_mode_menu_lobby_shown)
ZERO(halo2_mode_menu_music_off)
ZERO(halo2_mode_menu_over_hud)
ZERO(halo2_mode_menu_pause_open_controller)
ZERO(halo2_mode_menu_pointer_take)
ZERO(halo2_mode_menu_scene)
ZERO(halo2_mode_menu_takes_keyboard)
ZERO(halo2_mode_prompt_button_text)
ZERO(halo2_mode_shell_active)
ZERO(halo2_mode_shell_map_name)
ZERO(halo2_mode_shell_note)
ZERO(halo3_mode_sky_depth)
NOTHING(halo2_mode_controls_buttons)
NOTHING(halo2_mode_join_profile)
NOTHING(halo3_mode_coop_client_update)
NOTHING(halo3_mode_update)

/* h2_glass.c, h2_level.c and the map files' reader (h2_cache.c) */
ZERO(h2_glass_area)
ZERO(h2_glass_break_effect)
ZERO(h2_glass_damage)
ZERO(h2_glass_melee_apply)
ZERO(h2_glass_melee_begin)
ZERO(h2_glass_melee_ray)
ZERO(h2_glass_net_set_broken)
ZERO(h2_glass_net_tick)
ZERO(h2_glass_object_hit)
ZERO(h2_glass_object_pane_count)
ZERO(h2_glass_object_pane_flags)
ZERO(h2_glass_on)
ZERO(h2_cache_at)
ZERO(h2_cache_block)
ZERO(h2_cache_read32)
ZERO(h2_cache_scenario_path)
ZERO(h2_cache_string)
ZERO(h2_cache_tag_get)
ZERO(h2_cache_tag_name)
IS(h3_contrail_on, 1)
IS(h2_cache_reference, -1)
IS(h2_cache_tag_find, -1)
ZERO(halo2_mode_movie_path)
int halo2_checkpoint_to_profile(int begin) { (void)begin; return 0; }

/* h2_lighting: the lightmaps' light on objects is the console's own (the 3DS draws levels with its own code) */
NOTHING(h2_lighting_baked_object_placed)
NOTHING(h2_lighting_object_lightmap_color)
SAME(h2_light_flare_color, b)
ZERO(h2_lens_flare_not_first_person)
unsigned char h2_lighting_overbright(void) { return 0; }

/* h2_range: the fork's weapon test range */
NOTHING(h2_range_command)
NOTHING(h2_range_damage)
NOTHING(h2_range_projectile_new)
NOTHING(h2_range_shot)
NOTHING(h2_range_update)
REAL(h2_range_trigger_override, -1.0f)
unsigned long h2_range_control_flags(float *forward) { *forward = 0.0f; return 0; }
