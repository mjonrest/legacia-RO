// Copyright (c) rAthena Dev Teams - Licensed under GNU GPL
// For more information, see LICENCE in the main folder

/**
 * Custom Atcommands
 * Place the body of custom atcommands in this file.
 * Format:
 *	ACMD_FUNC(command_name)
 *	{
 *		<code>;
 *	}
 **/

//ACMD_FUNC(newcommand)
//{
//	clif_displaymessage(fd, "It works!");
//	clif_specialeffect(&sd->bl, EF_HEARTCASTING, AREA);
//	return 0;
//}


/*==========================================
* @afk
*------------------------------------------*/
ACMD_FUNC(afk) {
 
        nullpo_retr(-1, sd);
								
		if( pc_isdead(sd) ) {
		clif_displaymessage(fd, "Cannot @afk if you are dead.");
		return -1;
		}

                if( map_getmapflag(sd->m, MF_AUTOTRADE) == battle_config.autotrade_mapflag )
                {

                if(map_getmapflag(sd->m, MF_PVP)  || map_getmapflag(sd->m, MF_GVG)){
                clif_displaymessage(fd, "You may not use the @afk maps PVP or GVG.");
                return -1;}

                        sd->state.autotrade = 1;
			if (battle_config.autotrade_monsterignore)
			sd->state.block_action |= PCBLOCK_IMMUNE;

			pc_setsit(sd);
                        skill_sit(sd,1);
                        clif_sitting(*sd);
			clif_changelook(sd,LOOK_HEAD_TOP,471);
                        clif_specialeffect(sd, 234,AREA);                       
                        if( battle_config.afk_timeout )
                        {
                                int timeout = atoi(message);
                                status_change_start(NULL, sd, SC_AUTOTRADE, 10000,0,0,0,0, ((timeout > 0) ? min(timeout,battle_config.afk_timeout) : battle_config.afk_timeout)*60000,0);
                        }
                        clif_authfail_fd(fd, 15);
                } else
                        clif_displaymessage(fd, "@afk is not allowed on this map.");
        return 0;
}

#include <map/pc.hpp>
#include <map/battle.hpp>
#include <map/skill.hpp>
#include <map/clif.hpp>
#include <map/pc.hpp>
#include <map/status.hpp>

// Optional: define RC_* if not present (fallback)
#ifndef RC_PLAYER_HUMAN
#define RC_FORMLESS      0
#define RC_UNDEAD        1
#define RC_BRUTE         2
#define RC_PLANT         3
#define RC_INSECT        4
#define RC_FISH          5
#define RC_DEMON         6
#define RC_DEMIHUMAN     7
#define RC_ANGEL         8
#define RC_DRAGON        9
#define RC_PLAYER_HUMAN  10
#define RC_PLAYER_DORAM  11
#define RC_ALL           12   // added for completeness
#endif

// ===== Helper display names =====
static const char* race_names[] = {
    "Formless", "Undead", "Brute", "Plant", "Insect", "Fish",
    "Demon", "Demi-Human", "Angel", "Dragon",
    "Player Human", "Player Doram", "All"          // added "All"
};

static const char* size_names[] = { "Small", "Medium", "Large" };

static const char* class_names[] = {
    "Normal", "Boss", "Guardian", "Battlefield", "Unknown", "Unknown", "All"
};

static const char* element_names[] = {
    "Neutral", "Water", "Earth", "Fire", "Wind",
    "Poison", "Holy", "Dark", "Ghost", "Undead"
};

static const int RACE_COUNT = sizeof(race_names)/sizeof(race_names[0]);

// ===== Helper access functions =====
static const char* get_race_name(int race) {
    if (race >= 0 && race < RACE_COUNT)
        return race_names[race];
    return "Unknown";
}

static const char* get_size_name(int sz) {
    return (sz >= 0 && sz < 3) ? size_names[sz] : "Unknown";
}

static const char* get_class_name(int cls) {
    return (cls >= 0 && cls < (int)(sizeof(class_names)/sizeof(class_names[0])))
        ? class_names[cls] : "Unknown";
}

static const char* get_element_name(int ele) {
    return (ele >= 0 && ele < (int)(sizeof(element_names)/sizeof(element_names[0])))
        ? element_names[ele] : "Unknown";
}

ACMD_FUNC(resist) {
    char resis_state[100];
    char info[CHAT_SIZE_MAX];
    int j, count = 0;

    struct {
        const char* format;
        int value;
    } info_table[] = {
        { NULL, 0 },
        { "   [ %d ] Small size resist", 0 },
        { "   [ %d ] Medium size resist", 0 },
        { "   [ %d ] Large size resist", 0 },
        { "   [ %d ] Normal class resist", 0 },
        { "   [ %d ] Boss class resist", 0 },
        { "   [ %d ] Guardian class resist", 0 },
        { "   [ %d ] Battlefield class resist", 0 },
        { "   [ %d ] Formless race resist", 0 },
        { "   [ %d ] Undead race resist", 0 },
        { "   [ %d ] Brute race resist", 0 },
        { "   [ %d ] Plant race resist", 0 },
        { "   [ %d ] Insect race resist", 0 },
        { "   [ %d ] Fish race resist", 0 },
        { "   [ %d ] Demon race resist", 0 },
        { "   [ %d ] Demi-Human race resist", 0 },
        { "   [ %d ] Angel race resist", 0 },
        { "   [ %d ] Dragon race resist", 0 },
        { "   [ %d ] Player race resist", 0 },
        { "   [ %d ] Resistance from Goblin", 0 },
        { "   [ %d ] Resistance from Kobold", 0 },
        { "   [ %d ] Resistance from Orc", 0 },
        { "   [ %d ] Resistance from Golem", 0 },
        { "   [ %d ] Resistance from Guardian", 0 },
        { "   [ %d ] Resistance from Ninja", 0 },
        { "   [ %d ] Resistance from GVG", 0 },
        { "   [ %d ] Resistance from Battlefield", 0 },
        { "   [ %d ] Resistance from Treasure", 0 },
        { "   [ %d ] Resistance from Biolab", 0 },
        { "   [ %d ] Resistance from Manuk", 0 },
        { "   [ %d ] Resistance from Splendide", 0 },
        { "   [ %d ] Resistance from Scaraba", 0 },
        { "   [ %d ] Neutral element resist", 0 },
        { "   [ %d ] Water element resist", 0 },
        { "   [ %d ] Earth element resist", 0 },
        { "   [ %d ] Fire element resist", 0 },
        { "   [ %d ] Wind element resist", 0 },
        { "   [ %d ] Poison element resist", 0 },
        { "   [ %d ] Holy element resist", 0 },
        { "   [ %d ] Dark element resist", 0 },
        { "   [ %d ] Ghost element resist", 0 },
        { "   [ %d ] Undead element resist", 0 },
        { "   [ %d ] Neutral element defense", 0 },
        { "   [ %d ] Water element defense", 0 },
        { "   [ %d ] Earth element defense", 0 },
        { "   [ %d ] Fire element defense", 0 },
        { "   [ %d ] Wind element defense", 0 },
        { "   [ %d ] Poison element defense", 0 },
        { "   [ %d ] Holy element defense", 0 },
        { "   [ %d ] Dark element defense", 0 },
        { "   [ %d ] Ghost element defense", 0 },
        { "   [ %d ] Undead element defense", 0 },
        { "   [ %d ] Long range damage resist", 0 },
        { "   [ %d ] Melee damage resist", 0 },
        { "   [ %d ] Weapon immunity", 0 },
        { "   [ %d ] Magic immunity", 0 },
        { "   [ %d ] Misc immunity", 0 },
        { NULL, 0 }
    };

    memset(resis_state, '\0', sizeof(resis_state));
    memset(info, '\0', sizeof(info));
    info_table[0].format = resis_state;

    // resistances (unchanged)
    for (j = 0; j <= 2; j++)
        info_table[j + 1].value = sd->indexed_bonus.subsize[SZ_ALL] + sd->indexed_bonus.subsize[j];
    for (j = 0; j <= 3; j++)
        info_table[j + 4].value = sd->indexed_bonus.subclass[CLASS_ALL] + sd->indexed_bonus.subclass[j];
    for (j = 0; j <= 10; j++)
        info_table[j + 8].value = sd->indexed_bonus.subrace[RC_FORMLESS] + sd->indexed_bonus.subrace[j];
    for (j = 0; j <= 13; j++)
        info_table[j + 19].value = sd->indexed_bonus.subrace2[j];
    for (j = 0; j <= 9; j++)
        info_table[j + 32].value = sd->indexed_bonus.subele[ELE_ALL] + sd->indexed_bonus.subele_script[ELE_ALL] +
                                  sd->indexed_bonus.subele[j] + sd->indexed_bonus.subele_script[j];
    for (j = 0; j <= 9; j++)
        info_table[j + 42].value = sd->indexed_bonus.subdefele[ELE_ALL] + sd->indexed_bonus.subdefele[j];

    info_table[52].value = sd->bonus.long_attack_def_rate;
    info_table[53].value = sd->bonus.near_attack_def_rate;
    info_table[54].value = sd->special_state.no_weapon_damage;
    info_table[55].value = sd->special_state.no_magic_damage;
    info_table[56].value = sd->special_state.no_misc_damage;

    for (j = 1; info_table[j].format != NULL; j++) {
        if (info_table[j].value != 0)
            count++;
    }

    if (count == 0) {
        sprintf(resis_state, "You don't have any resistance.");
        clif_messagecolor(sd, color_table[COLOR_RED], resis_state, false, SELF);
    } else {
        sprintf(resis_state, "======== Resistance ========");
        clif_messagecolor(sd, color_table[COLOR_WHITE], resis_state, false, SELF);
    }

    for (j = 1; info_table[j].format != NULL; j++) {
        sprintf(info, info_table[j].format, info_table[j].value);
        if (info_table[j].value > 0 && info_table[j].value <= 70)
            clif_messagecolor(sd, color_table[COLOR_CYAN], info, false, SELF);
        else if (info_table[j].value > 70)
            clif_messagecolor(sd, color_table[COLOR_YELLOW], info, false, SELF);
        else if (info_table[j].value < 0)
            clif_messagecolor(sd, color_table[COLOR_RED], info, false, SELF);
    }

    // ===== Damage Bonuses Physical (merged left+right) =====
    sprintf(resis_state, "======== Damage Bonuses (Physical) ========");
    clif_messagecolor(sd, color_table[COLOR_WHITE], resis_state, false, SELF);

    // Size bonuses
    for (j = 0; j < SZ_MAX; j++) {
        int total = sd->right_weapon.addsize[j] + sd->left_weapon.addsize[j];
        if (total != 0) {
            sprintf(info, "   [ %d ] vs %s Size", total, get_size_name(j));
            clif_messagecolor(sd, color_table[COLOR_CYAN], info, false, SELF);
        }
    }

    // Race bonuses (including RC_ALL)
    for (j = 0; j < RACE_COUNT; j++) {
        int total = sd->right_weapon.addrace[j] + sd->left_weapon.addrace[j];
        if (total != 0) {
            sprintf(info, "   [ %d ] vs %s", total, get_race_name(j));
            clif_messagecolor(sd, color_table[COLOR_CYAN], info, false, SELF);
        }
    }

    // Class bonuses
    for (j = 0; j < CLASS_MAX; j++) {
        int total = sd->right_weapon.addclass[j] + sd->left_weapon.addclass[j];
        if (total != 0) {
            sprintf(info, "   [ %d ] vs %s Class", total, get_class_name(j));
            clif_messagecolor(sd, color_table[COLOR_CYAN], info, false, SELF);
        }
    }

    // ===== Magic Damage Bonuses =====
    sprintf(resis_state, "======== Magic Damage Bonuses ========");
    clif_messagecolor(sd, color_table[COLOR_WHITE], resis_state, false, SELF);

    for (j = 0; j < RACE_COUNT; j++) {
        if (sd->indexed_bonus.magic_addrace[j] != 0) {
            sprintf(info, "   [ %d ] Magic vs %s", sd->indexed_bonus.magic_addrace[j], get_race_name(j));
            clif_messagecolor(sd, color_table[COLOR_CYAN], info, false, SELF);
        }
    }

    for (j = 0; j < CLASS_MAX; j++) {
        if (sd->indexed_bonus.magic_addclass[j] != 0) {
            sprintf(info, "   [ %d ] Magic vs Class %s", sd->indexed_bonus.magic_addclass[j], get_class_name(j));
            clif_messagecolor(sd, color_table[COLOR_CYAN], info, false, SELF);
        }
    }

    for (j = 0; j < SZ_MAX; j++) {
        if (sd->indexed_bonus.magic_addsize[j] != 0) {
            sprintf(info, "   [ %d ] Magic vs %s Size", sd->indexed_bonus.magic_addsize[j],
                    j == SZ_SMALL ? "Small" : j == SZ_MEDIUM ? "Medium" : "Large");
            clif_messagecolor(sd, color_table[COLOR_CYAN], info, false, SELF);
        }
    }

    // ===== Ranged Arrow Damage Bonuses =====
    sprintf(resis_state, "======== Ranged Arrow Damage Bonuses ========");
    clif_messagecolor(sd, color_table[COLOR_WHITE], resis_state, false, SELF);

    for (j = 0; j < RACE_COUNT; j++) {
        if (sd->indexed_bonus.arrow_addrace[j] != 0) {
            sprintf(info, "   [ %d ] Arrow vs %s", sd->indexed_bonus.arrow_addrace[j], get_race_name(j));
            clif_messagecolor(sd, color_table[COLOR_CYAN], info, false, SELF);
        }
    }

    for (j = 0; j < CLASS_MAX; j++) {
        if (sd->indexed_bonus.arrow_addclass[j] != 0) {
            sprintf(info, "   [ %d ] Arrow vs Class %s", sd->indexed_bonus.arrow_addclass[j], get_class_name(j));
            clif_messagecolor(sd, color_table[COLOR_CYAN], info, false, SELF);
        }
    }

    for (j = 0; j < SZ_MAX; j++) {
        if (sd->indexed_bonus.arrow_addsize[j] != 0) {
            sprintf(info, "   [ %d ] Arrow vs %s Size", sd->indexed_bonus.arrow_addsize[j],
                    j == SZ_SMALL ? "Small" : j == SZ_MEDIUM ? "Medium" : "Large");
            clif_messagecolor(sd, color_table[COLOR_CYAN], info, false, SELF);
        }
    }

    // ===== Skill Damage Bonuses =====
    status_calc_pc(sd, SCO_NONE);
    clif_messagecolor(sd, color_table[COLOR_WHITE],
                      "======== Skill Damage Bonuses ========", false, SELF);

    bool found = false;
    if (!sd->skillatk.empty()) {
        for (const auto& entry : sd->skillatk) {
            int skill_id = entry.id;
            int val = entry.val;
            if (val != 0) {
                found = true;
                const char* skill_name = skill_get_desc(skill_id);
                sprintf(info, "   [ %d ]%% Skill %s (ID: %d) Damage Increase",
                        val, skill_name, skill_id);
                clif_messagecolor(sd, color_table[COLOR_YELLOW], info, false, SELF);
            }
        }
    }

    if (!found) {
        clif_messagecolor(sd, color_table[COLOR_WHITE],
                          "   (no skill damage bonuses)", false, SELF);
    }

    return 0;
}