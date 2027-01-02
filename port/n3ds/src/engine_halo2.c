/* engine_halo2.c - which games of this console are Halo 2's, in the place of the fork's halo2_mode.c

   On a computer Halo 2 is a mode the whole program is started in. Here it is a map's: a game on a Halo 2 level
   (h2_<level>.map, made on a computer: docs/HALO2-LEVELS.md) is a game of the fork's Halo 2 mode, by the same
   rules and with the same messages, so that computers in that mode and consoles play together; every other game
   is Halo's as ever. Beside a level is its h2_<level>.nst, what the mode's rules read from Halo 2's own map file
   on a computer (titles/h2_load_state.c), with that file's identity, which the hosts of such games send.

   The names: h2_lockout here is lockout@halo2 there, maps_halo2\lockout.halo2 in the game's messages
   (map_families.c).

   SPDX-License-Identifier: GPL-3.0-or-later */

#include "cseries.h"
#include "math/real_math.h"
#include "cache/cache_files.h"
#include "tag_files/tag_files.h"
#include "scenario/scenario.h"
#include "units/units.h"
#include "units/unit_definitions.h"
#include "units/biped_definitions.h"
#include "items/weapons.h"
#include "items/weapon_definitions.h"
#include "objects/objects.h"
#include "objects/object_definitions.h"
#include "networking/network_game_manager.h"
#include "networking/network_game_globals.h"
#include "networking/network_client_manager.h"
#include "networking/network_server_manager.h"
#include "networking/network_server_manager_internal.h"
#include "halo2_mode.h"
boolean h2_rules_level(void);
boolean h2_damage_rules(void);
#include "h2_vehicle_physics.h"
#include "items/h2_weapon_fields.h"
#include "../titles/h2_make_state.h"

#include <stdio.h>
#include <string.h>

enum { LEVEL_NAME=32, KIND_SHIFT=28 };

/* changes with every map loaded (scenario.c's own, halo_scenario_generation, is h2_engine_stubs.c's here) */
unsigned long halo_map_generation;
extern unsigned long halo_scenario_generation;
/* no setting of the modes' changes while the game runs */
volatile unsigned long halo_settings_generation=1;
/* the modes' campaign AI's, scripts' and films' (engine_modes_off.c has their functions) */
boolean h2_ai_loaded,h2_cinematics_ever;
static long const no_variables;
long const *const h2_scripts_variable_count=&no_variables;
/* the mode's test harness' */
unsigned long h2_run_activity,h2_run_beats;
unsigned long h2_run_shot_due;
char h2_run_shot_kind[16],h2_run_shot_pending[120],h2_run_wait_text[96];
long h2_run_shot_pending_count;
boolean h2_run_shots_every,h2_run_skippable,h2_run_wait_seen;

extern void platform_log(char const *format,...);
extern void platform_show_message(char const *title,char const *text);
extern unsigned long h2_load_state_identity(char const *path);
extern boolean h2_load_state_read(char const *path);
extern void h2_tag_map_set_other_set(boolean other_set);

/* the game of the map loaded: 0 none or the menus', 1 Halo's, 2 Halo 2's */
static int loaded;
/* (a joiner) the map its host last said */
static char noted[128];
/* and that map by the name the host gave, where it is the level's alone: what it is told of the map must say the same
   (its lobby waits for each machine to say it has the map, by name) */
static char noted_as[128];

/* a map's name as this console has it, h2_<level>, by any of its names (kept until four more are asked); NULL for a
   map that is not Halo 2's */
static char const *level_name(char const *map_name)
{
    static char names[4][LEVEL_NAME];
    static int next;
    char const *name=map_name?strrchr(map_name,'\\'):NULL,*end;
    size_t length;
    name=name?name+1:map_name;
    if(!name) return NULL;
    if(!_strnicmp(name,"h2_",3)) return name[3] && strlen(name)<LEVEL_NAME?name:NULL;
    end=strstr(name,"@halo2");
    if(end?end[6]!=0:_strnicmp(map_name,"maps_halo2\\",11) || !(end=strrchr(name,'.')) || _stricmp(end,".halo2")) return NULL;
    length=(size_t)(end-name);
    if(!length || length>=LEVEL_NAME-3) return NULL;
    next=(next+1)&3;
    snprintf(names[next],LEVEL_NAME,"h2_%.*s",(int)length,name);
    return names[next];
}
/* (map_families.c) the names the game's messages carry */
static unsigned long identity_of(char const *map_name);
boolean n3ds_halo2_wire_name(char const *map,char *wire,long size)
{
    char const *name=level_name(map);
    if(!name || !identity_of(name)) return FALSE;
    if(noted_as[0] && !global_network_game_server_get() && !_stricmp(name,noted)) {
        snprintf(wire,(size_t)size,"%s",noted_as);
        return TRUE;
    }
    snprintf(wire,(size_t)size,"maps_halo2\\%s.halo2",name+3);
    return TRUE;
}
boolean n3ds_halo2_from_wire_name(char const *wire,char *map,long size)
{
    char const *name=level_name(wire);
    if(!name || !_strnicmp(wire,"h2_",3)) return FALSE;
    if(size>0) snprintf(map,(size_t)size,"%s",name);
    return TRUE;
}

/* a level's files' identity by its state file, the last ones asked kept; 0 for a level that is not on the card */
static volatile int kept_count;
static unsigned long identity_of(char const *map_name)
{
    extern boolean n3ds_engine_map_installed(char const *name);
    extern int n3ds_input_platform_original_model(void);
    static struct { char name[LEVEL_NAME]; unsigned long identity; } kept[32];
    int const count=kept_count;
    unsigned long identity;
    char const *name=level_name(map_name);
    char path[96];
    int i;
    if(!name || n3ds_input_platform_original_model()) return 0;
    for(i=0;i<count;++i) if(!_stricmp(kept[i].name,name)) return kept[i].identity;
    snprintf(path,sizeof(path),"sdmc:/halo-source/%s.nst",name);
    identity=n3ds_engine_map_installed(name)?h2_load_state_identity(path):0;
    i=count<(int)NUMBEROF(kept)?count:count-1;
    snprintf(kept[i].name,sizeof(kept[i].name),"%s",name);
    kept[i].identity=identity;
    kept_count=i+1;
    return identity;
}

/* (ui_map_list.c, and a level just downloaded) whether a level can be played: itself and its state file */
boolean n3ds_halo2_level_ready(char const *map_name) { return identity_of(map_name)!=0; }
/* (map_download.c) a level came on the card: every level asked after again */
void n3ds_halo2_levels_changed(void) { kept_count=0; }

/* the map the game this console hosts or is in is on, in the menus */
static char const *session_map(void)
{
    struct network_game_server *server=global_network_game_server_get();
    struct network_game_client *client=global_network_game_client_get();
    struct network_game *game=server?network_game_server_get_game(server):NULL;
    if(game) return game->map.name;
    if(!client) {noted[0]=0;return NULL;}
    if(noted[0]) return noted;
    game=network_game_client_get_game(client);
    return game?game->map.name:NULL;
}

int halo2_mode_game(void)
{
    /* (the lists' and the lobby's threads ask it too: they get what the game's own thread was last told, as the
       session's maps and the kept identities are that thread's) */
    extern int n3ds_on_game_thread(void);
    static volatile int said;
    if(loaded) return said=loaded==2?2:0;
    if(!n3ds_on_game_thread()) return said;
    return said=identity_of(session_map())?2:0;
}
boolean halo2_mode_active(void) { return halo2_mode_game()==2; }
boolean halo3_mode_active(void) { return FALSE; }
boolean halo3odst_mode_active(void) { return FALSE; }

/* (network_client_manager.c) the map a host's game record says, before it is looked at. A computer may name its
   level alone (lockout, levels\test\lockout\lockout: a server's playlist's): one of Halo 2's in a game said to be Halo
   2's, or on the very files this console's was made from */
static int joining;
void n3ds_halo2_note_joining(int title) { joining=title; }
void n3ds_halo2_note_map(char *map_name,long size,unsigned long version)
{
    char const *name=strrchr(map_name,'\\');
    char level[LEVEL_NAME];
    unsigned long mine;
    name=name?name+1:map_name;
    noted_as[0]=0;
    if(!level_name(map_name) && !strpbrk(name,"@/.") && (!strpbrk(map_name,"\\") || !_strnicmp(map_name,"levels\\",7)) &&
       name[0] && strlen(name)<LEVEL_NAME-3) {
        snprintf(level,sizeof(level),"h2_%s",name);
        mine=identity_of(level);
        if(joining==2 || (mine && mine==(version&0xFFFFFFFFUL))) {
            snprintf(noted_as,sizeof(noted_as),"%s",map_name);
            snprintf(map_name,(size_t)size,"%s",level);
        }
    }
    snprintf(noted,sizeof(noted),"%s",map_name);
}

/* (browser_screen.c) the level a host's name is of, whether it is on the card or not: one of Halo 2's, or its name
   alone in a game said to be Halo 2's */
char const *n3ds_halo2_level_named(char const *map_name)
{
    static char level[LEVEL_NAME];
    char const *name=level_name(map_name);
    if(!name && joining==2) {
        name=strrchr(map_name,'\\');
        name=name?name+1:map_name;
        if(!name[0] || strpbrk(name,"@/.") || strlen(name)>=LEVEL_NAME-3) return NULL;
        snprintf(level,sizeof(level),"h2_%s",name);
        return level;
    }
    return name;
}
/* (titles.h) */
void n3ds_halo2_listed_map(int title,char *map,int size)
{
    extern unsigned int n3ds_level_download_bytes(char const *name);
    char const *name=level_name(map);
    char level[LEVEL_NAME];
    if(!name && title==2) {
        name=strrchr(map,'\\');
        name=name?name+1:map;
        if(!name[0] || strpbrk(name,"@/.") || strlen(name)>=LEVEL_NAME-3) return;
        snprintf(level,sizeof(level),"h2_%s",name);
        name=level;
    }
    if(name && n3ds_level_download_bytes(name)) {
        char own[LEVEL_NAME];
        snprintf(own,sizeof(own),"%s",name);
        snprintf(map,(size_t)size,"%s",own);
    }
}
/* (network_client_manager.c) a joined host's level that is not on the card offered to download: the game is left */
boolean n3ds_halo2_level_offered(char const *map_name)
{
    extern int map_download_possible(char const *name);
    extern void browser_screen_map_missing(char const *file,unsigned long version);
    char const *name=level_name(map_name);
    if(!name || identity_of(name) || !map_download_possible(name)) return FALSE;
    browser_screen_map_missing(name,0);
    return TRUE;
}

int halo2_mode_title_of_map(char const *map_name) { return identity_of(map_name)?2:0; }

/* (titles.h) the title this console reads a game of a title as: Halo 2's as its own too on a New 3DS, which has or can
   download its levels */
int n3ds_title_own_for(int title)
{
    extern int n3ds_input_platform_original_model(void);
    extern int title_current(void);
    return title==1 || (title==2 && !n3ds_input_platform_original_model())?title:title_current();
}

unsigned long halo2_mode_map_identity(char const *map_name) { return identity_of(map_name); }
boolean halo2_mode_map_installed(char const *map_name) { return identity_of(map_name)!=0; }
void halo2_mode_map_name_identity(char *map_name,long size) { (void)map_name; (void)size; }

void h2_menu_join_refused(char const *text) { platform_show_message("Could not join the game",text); }

boolean halo2_mode_join_refused(char const *map_name,unsigned long version,struct network_game_client *client)
{
    char const *name=level_name(map_name);
    unsigned long mine;
    char text[192];
    (void)client;
    h2_tag_map_set_other_set(FALSE);
    if(!name) return FALSE;
    mine=identity_of(name);
    if(!mine) {
        snprintf(text,sizeof(text),"The Halo 2 level %s isn't on your SD card.",halo2_mode_map_title(name));
        h2_menu_join_refused(text);
        return TRUE;
    }
    version&=0xFFFFFFFFUL;
    if(version>>31) {
        h2_menu_join_refused("This game is on a custom Halo 2 map.");
        return TRUE;
    }
    /* a level made from other files than the host's: joined, and left again if the host's digest of the level it
       plays is another (h2_net_stamp.c) - but for the two maps whose objects were never measured to be the same */
    if(version!=mine) {
        if(version>>KIND_SHIFT && version>>KIND_SHIFT!=mine>>KIND_SHIFT &&
           (!_stricmp(name,"h2_needle") || !_stricmp(name,"h2_street_sweeper"))) {
            h2_menu_join_refused("This host's Halo 2 files are other ones than your level was made from.");
            return TRUE;
        }
        platform_log("halo2: joining the game on %s: the host's files are %08lx, ours %08lx",name,version,mine);
    }
    h2_tag_map_set_other_set(TRUE);
    return FALSE;
}
boolean halo2_mode_join_message(char const *text) { (void)text; return FALSE; }
boolean halo2_mode_remote_machine_refused(unsigned long address) { (void)address; return FALSE; }
int halo2_mode_title_playable(int title) { (void)title; return FALSE; }
boolean halo2_mode_switch_to_title(int title,char const *link,unsigned long address)
{
    (void)title; (void)link; (void)address;
    return FALSE;
}

/* (cache_files.c) a map's tags loaded: every kept answer about the last one asked again, and a Halo 2 level's rules
   read from its state file */
void halo2_mode_level_loaded(char const *map_name,long scenario_tag_index)
{
    extern void h2_player_physics_map_loaded(char const *scenario_name);
    extern void h2_bipeds_overshields_map_loaded(void);
    extern void h2_rules_level_forget(void);
    char const *scenario=scenario_tag_index!=NONE?tag_get_name(scenario_tag_index):"",*name=level_name(map_name);
    char path[96];
    boolean halo2=name && identity_of(name);
    snprintf(path,sizeof(path),"sdmc:/halo-source/%s.nst",name?name:"");
    if(!h2_load_state_read(halo2?path:"") && halo2) platform_log("halo2: %s could not be read",path);
    loaded=halo2?2:strstr(scenario,"levels\\ui")?0:1;
    halo_map_generation++;
    halo_scenario_generation++;
    h2_player_physics_map_loaded(halo2?scenario:"");
    if(halo2) h2_bipeds_overshields_map_loaded();
    if(halo2) platform_log("halo2: %s, files %08lx",scenario,identity_of(name));
}
void halo2_mode_level_sounds_unloaded(void) { }
void halo2_mode_level_unloaded(void) { loaded=0; }

/* the rules, as halo2_mode.c asks them of h2_rules.c */
int halo2_mode_rules_vehicle_remap(void) { return 0; }
int halo2_mode_rules_vehicle_placement(void const *placement,int *allowed)
{
    boolean h2_rules_level(void);
    boolean h2_rules_vehicle_placement_allowed(void const *placement);
    if(loaded!=2 || !h2_rules_level()) return 0;
    *allowed=h2_rules_vehicle_placement_allowed(placement)?1:0;
    return 1;
}
int halo2_mode_rules_vehicles_by_placement(void)
{
    boolean h2_rules_level(void);
    return loaded==2 && h2_rules_level();
}
long halo2_mode_rules_vehicle_set_remap(long definition,int set,int team0,int team1)
{
    char const *name,*kinds[2]={NULL,NULL};
    if(!halo2_mode_rules_vehicles_by_placement()) return -2;
    if(set==1) return NONE;
    if(set==0 || (set==2 && (team0==0 || team0==2) && (team1==0 || team1==2)) || (team0 && team0!=set) ||
       (team1 && team1!=set)) return definition;
    if(set==2) kinds[0]="warthog";
    else if(set==3) kinds[0]="ghost";
    else if(set==4) {kinds[0]="scorpion";kinds[1]="wraith";}
    else return definition;
    name=definition!=NONE?tag_get_name(definition):NULL;
    return name && (strstr(name,kinds[0]) || (kinds[1] && strstr(name,kinds[1])))?definition:NONE;
}
int halo2_mode_rules_update_items(void)
{
    boolean h2_rules_update_items(void);
    return loaded==2 && h2_rules_update_items();
}
void halo2_mode_rules_starting_grenades(int nine_or_more_players,long *fragmentation,long *plasma)
{
    boolean h2_rules_starting_grenades(boolean nine_or_more_players,long *fragmentation,long *plasma);
    if(loaded==2) h2_rules_starting_grenades(nine_or_more_players?TRUE:FALSE,fragmentation,plasma);
}

/* the levels' names, as Halo 2's menus say them (h2_<file>, or the file alone) */
char const *halo2_mode_map_title(char const *file)
{
    static char const *const titles[][2]={
        {"ascension","Ascension"},{"backwash","Backwash"},{"beavercreek","Beaver Creek"},
        {"burial_mounds","Burial Mounds"},{"coagulation","Coagulation"},{"colossus","Colossus"},
        {"containment","Containment"},{"cyclotron","Ivory Tower"},{"deltatap","Sanctuary"},{"derelict","Desolation"},
        {"dune","Relic"},{"elongation","Elongation"},{"foundation","Foundation"},{"gemini","Gemini"},
        {"headlong","Headlong"},{"highplains","Tombstone"},{"lockout","Lockout"},{"midship","Midship"},
        {"needle","Uplift"},{"street_sweeper","District"},{"triplicate","Terminal"},{"turf","Turf"},
        {"warlock","Warlock"},{"waterworks","Waterworks"},{"zanzibar","Zanzibar"}};
    size_t i;
    if(file && !_strnicmp(file,"h2_",3)) file+=3;
    for(i=0;file && i<NUMBEROF(titles);++i) if(!_stricmp(titles[i][0],file)) return titles[i][1];
    return file;
}

/* what an engine with the modes asks of them that need their own code or an answer of another kind */
long h2_fp_animations(struct weapon_definition const *definition,long unit_index)
{
    (void)unit_index;
    return definition->weapon.interface_definition.first_person_animations.index;
}
long h2_fp_model(struct weapon_definition const *definition,long unit_index)
{
    (void)unit_index;
    return definition->weapon.interface_definition.first_person_model.index;
}
struct weapon_definition *h3_first_person_definition(struct weapon_datum const *weapon)
{
    return weapon_definition_get(weapon->definition_index);
}
struct real_matrix4x3 *h2_dual_fp_node_matrix(short local,short node_index)
{
    static struct real_matrix4x3 none;
    (void)local; (void)node_index;
    return &none;
}
real h3_spec_explosion_capsule(long object_index,real_point3d const *epicenter,real_point3d *point)
{
    (void)epicenter;
    *point=object_get(object_index)->object.bounding_sphere_center;
    return 0.0f;
}
byte object_region_permutation_get(long object_index,short region_index)
{
    struct object_datum *object=object_index!=NONE?object_try_and_get(object_index):NULL;
    short count;
    byte *permutations;
    if(!object || region_index<0) return 0;
    permutations=object_get_region_permutations(object_index,&count);
    return region_index<count?permutations[region_index]:0;
}
boolean h2_ai_melee_reach(long actor_index,real distance,real engine_range)
{
    (void)actor_index;
    return distance<engine_range;
}
char const *h2_ai_actor_order_name(long actor_index) { (void)actor_index; return "-"; }

/* h2_weapons.c's and h2_vehicles.c's, whose files make a level: a loaded level's weapon fields, by the level's state
   file (the names it says them under), and the vehicle definition's flags */
enum { WEAPONS=32 };
static struct h2_weapon_fields h2w_loaded_fields[WEAPONS];
static long h2w_loaded_count;
H2_LOAD_STATE(h2w_loaded_fields);
H2_LOAD_STATE(h2w_loaded_count);
struct h2_weapon_fields const *h2_weapon_fields_get(long definition_index)
{
    long i;
    if(!h2_damage_rules()) return NULL;
    for(i=0;i<h2w_loaded_count;++i) if(h2w_loaded_fields[i].definition_index==definition_index) return &h2w_loaded_fields[i];
    return NULL;
}
unsigned long h2_vehicle_physics_definition_flags(long definition_index)
{
    struct h2vp_definition const *definition=h2_vehicle_physics_definition(definition_index);
    return definition?definition->vehicle_flags:0;
}
boolean h2_model_marker_every_permutation(void) { return h2_rules_level(); }

/* the digest of this level in a computer's Slayer game, as it was made (h2_tag_map.c logs it beside this console's own) */
static unsigned long h2_play_digest;
H2_LOAD_STATE(h2_play_digest);
unsigned long n3ds_halo2_play_digest(void) { return loaded==2?h2_play_digest:0; }

/* no forge, and Halo 3's vehicles no more */
boolean forge_canvas_item_removed(long equipment_index) { (void)equipment_index; return FALSE; }
boolean forge_canvas_item_due(long equipment_index) { (void)equipment_index; return FALSE; }
void forge_canvas_item_made(long equipment_index,long object_index) { (void)equipment_index; (void)object_index; }
boolean h3_vehicle_stall_slowing(long vehicle_index,real *deceleration)
{
    (void)vehicle_index; (void)deceleration;
    return FALSE;
}
#undef fopen
FILE *h2_run_host_fopen(char const *path,char const *mode) { return fopen(path,mode); }
void h2_make_state_register(void *block,unsigned long size,char const *name)
{
    /* (what the level's make leaves on a computer: what of it a game reads is in the state file, or found by name) */
    (void)block; (void)size; (void)name;
}

/* the mode's menus, screens, maps and controls: none */
long halo2_mode_file_length_limit(void const *header) { (void)header; return 0x11600000L; }
unsigned long halo2_mode_tag_cache_size(unsigned long halo_size) { return halo_size; }
boolean halo2_mode_direct_header(char const *map_name,void *header) { (void)map_name; (void)header; return FALSE; }
void halo2_mode_direct_unload(char const *map_name) { (void)map_name; }
void halo2_mode_level_load(char const *map_name,boolean on) { (void)map_name; (void)on; }
boolean halo2_mode_map_path(char const *map_name,char *path,long size) { (void)map_name; (void)path; (void)size; return FALSE; }
boolean halo2_mode_refuses_map(char const *map_name,char *reason,long size) { (void)map_name; (void)reason; (void)size; return FALSE; }
long halo2_mode_list_maps(boolean campaign,void (*found)(char const *file,char const *title,void *context),void *context)
{
    (void)campaign; (void)found; (void)context;
    return 0;
}
boolean halo2_mode_map_picture(short frame,void **bitmap) { (void)frame; (void)bitmap; return FALSE; }
short halo2_mode_map_picture_frame(char const *file) { (void)file; return NONE; }
char const *halo2_mode_shell_map(char const *ui_map_name) { return ui_map_name; }
