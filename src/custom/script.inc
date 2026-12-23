// Copyright (c) rAthena Dev Teams - Licensed under GNU GPL
// For more information, see LICENCE in the main folder

/**
 * Custom Script Commands
 * Place the body of custom script commands in this file.
 * Format:
 *	BUILDIN_FUNC(command_name)
 *	{
 *		<code>;
 *	}
 **/

//BUILDIN_FUNC(example)
//{
//	ShowInfo("buildin_example: It works!\n");
//	script_pushint(st,1);
//	return 0;
//}

BUILDIN_FUNC(mobremove)
{

        struct block_list *bl = NULL;

 

        bl = map_id2bl( script_getnum(st,2) );

 

        if ( bl && bl->type == BL_MOB )

                unit_free(bl,CLR_OUTSIGHT);

 

        return SCRIPT_CMD_SUCCESS;
}

/// Returns the skill's name [Easycore]
///
/// getskillname(<skill id>)
/// getskillname("<skill name>")
BUILDIN_FUNC(getskillname)
{
	uint16 skill_id = (script_isstring(st,2) ? skill_name2id(script_getstr(st,2)) : script_getnum(st,2));
	if (!skill_get_index(skill_id))
		script_pushconststr(st, "Unknown Skill");
	else
		script_pushstrcopy(st,skill_get_desc(skill_id));
	return SCRIPT_CMD_SUCCESS;
}

BUILDIN_FUNC(unitisforcewalk)
{
	block_list *bl = nullptr;
	bool force_walk = false;

	if (script_getnum(st, 2))
		bl = map_id2bl(script_getnum(st,2));
	else
		bl = map_id2bl(st->rid);

	if (bl != nullptr) {
		struct unit_data *ud = unit_bl2ud(bl);

		if (ud != nullptr)
			force_walk = (ud->walktimer == INVALID_TIMER && ud->state.force_walk);
	}
	script_pushint(st, force_walk);

	return SCRIPT_CMD_SUCCESS;
}

/*
 * skilldamage "<map name>", <caster_mask>, <target_type>, <rate>;
 * 
 * caster_mask  : one of CASTER_PC, CASTER_MOB, CASTER_BOSS, CASTER_OTHER, CASTER_ALL (or combination via |)
 * target_type  : one of SKILLDMG_PC, SKILLDMG_MOB, SKILLDMG_BOSS, SKILLDMG_OTHER
 * rate         : damage modifier in percent (-100 to +100000); negative reduces, positive increases.
 *
 * Example: skilldamage "guild_vs3", CASTER_ALL, SKILLDMG_PC, -99;
 */
BUILDIN_FUNC(skilldamage)
{
    const char* mapname = script_getstr(st, 2);
    int caster_mask = script_getnum(st, 3);
    int target_type = script_getnum(st, 4);
    int rate = script_getnum(st, 5);

    // Build args structure (global adjustment)
    union u_mapflag_args args;
    memset(&args, 0, sizeof(args));

    if (rate == 0) {
        // If rate is 0, we need to remove the adjustment from target maps
        // But if it's a special keyword, we must remove from all matching maps.
        // We'll handle removal after we know the list of maps.
        // For now, we'll just set status=false for each map.
    }

    // Helper function to apply (or remove) to a single map
    auto apply_to_map = [&](int16 map_id) -> void {
        if (rate == 0) {
            map_setmapflag_sub(map_id, MF_SKILL_DAMAGE, false, nullptr);
        } else {
            args.flag_val = 0; // global adjustment
            args.skill_damage.caster = caster_mask;
            args.skill_damage.rate[target_type] = cap_value(rate, -100, 100000);
            map_setmapflag_sub(map_id, MF_SKILL_DAMAGE, true, &args);
        }
    };

    // Check if mapname is a special keyword
    if (strcmpi(mapname, "pvp") == 0) {
        for (int16 i = 0; i < map_num; i++) {
            if (map_getmapflag_sub(i, MF_PVP, nullptr)) {
                apply_to_map(i);
            }
        }
        return SCRIPT_CMD_SUCCESS;
    }
    else if (strcmpi(mapname, "gvg") == 0) {
        for (int16 i = 0; i < map_num; i++) {
            if (map_getmapflag_sub(i, MF_GVG, nullptr) ||
                map_getmapflag_sub(i, MF_GVG_CASTLE, nullptr) ||
                map_getmapflag_sub(i, MF_GVG_DUNGEON, nullptr) ||
                map_getmapflag_sub(i, MF_GVG_TE, nullptr) ||
                map_getmapflag_sub(i, MF_GVG_TE_CASTLE, nullptr)) {
                apply_to_map(i);
            }
        }
        return SCRIPT_CMD_SUCCESS;
    }
    // Add other keywords: battleground, noloot, etc. if needed
    else {
        // Normal map name lookup
        int16 map_id = map_mapname2mapid(mapname);
        if (map_id < 0) {
            ShowWarning("skilldamage: map '%s' not found.\n", mapname);
            return SCRIPT_CMD_FAILURE;
        }
        apply_to_map(map_id);
        return SCRIPT_CMD_SUCCESS;
    }
}

/* -------------------------------------------------------------
 * getmvpinfo("<map name>");
 * getmvpinfo("this"); // current map of the attached player
 *
 * Looks up the MVP monster registered on a map (the same lookup
 * used internally by SC_BOSSMAPINFO / Convex Mirror) and fills
 * these scope variables on success:
 *
 *   .@mvp_name$   - Monster name
 *   .@mvp_id      - Monster ID (mob_db ID)
 *   .@mvp_gid     - Game ID of the mob unit (unique per spawn)
 *   .@mvp_alive   - 1 = alive, 0 = dead
 *   .@mvp_respawn - Seconds left until respawn (0 while alive)
 *   .@mvp_map$    - Map name the MVP belongs to
 *   .@mvp_x       - Current/last known X coordinate
 *   .@mvp_y       - Current/last known Y coordinate
 *
 * Returns 1 on success, 0 if the map is invalid or no MVP is
 * currently registered on it.
 * ------------------------------------------------------------- */
BUILDIN_FUNC(getmvpinfo)
{
	const char *mapname = script_getstr(st, 2);
	int16 m;
 
	if (strcmp(mapname, "this") == 0) {
		map_session_data *sd;
 
		if (!script_rid2sd(sd)) {
			script_pushint(st, 0);
			return SCRIPT_CMD_SUCCESS;
		}
 
		m = sd->m;
	}
	else if ((m = map_mapname2mapid(mapname)) < 0) {
		ShowError("buildin_getmvpinfo: Unknown map '%s'.\n", mapname);
		script_pushint(st, 0);
		return SCRIPT_CMD_FAILURE;
	}
 
	mob_data *boss_md = map_getmob_boss(m);
 
	// No MVP registered on this map
	if (boss_md == nullptr) {
		script_pushint(st, 0);
		return SCRIPT_CMD_SUCCESS;
	}
 
	bool alive = (boss_md->prev != nullptr);
	int32 respawn = 0;
 
	if (!alive && boss_md->spawn_timer != INVALID_TIMER) {
		const struct TimerData *timer_data = get_timer(boss_md->spawn_timer);
 
		if (timer_data != nullptr) {
			respawn = (int32)(DIFF_TICK(timer_data->tick, gettick()) / 1000);
 
			if (respawn < 0)
				respawn = 0;
		}
	}
 
	setd_sub_str(st, nullptr, ".@mvp_name$", 0, boss_md->db->jname.c_str(), nullptr);
	setd_sub_num(st, nullptr, ".@mvp_id", 0, boss_md->mob_id, nullptr);
	setd_sub_num(st, nullptr, ".@mvp_gid", 0, boss_md->id, nullptr);
	setd_sub_num(st, nullptr, ".@mvp_alive", 0, alive ? 1 : 0, nullptr);
	setd_sub_num(st, nullptr, ".@mvp_respawn", 0, respawn, nullptr);
	setd_sub_str(st, nullptr, ".@mvp_map$", 0, map_getmapdata(boss_md->m)->name, nullptr);
	setd_sub_num(st, nullptr, ".@mvp_x", 0, boss_md->x, nullptr);
	setd_sub_num(st, nullptr, ".@mvp_y", 0, boss_md->y, nullptr);
 
	script_pushint(st, 1);
	return SCRIPT_CMD_SUCCESS;
}
 
 
/* -------------------------------------------------------------
 * forcemapspawn("<map name>");
 *
 * Forces a map's (Dynamic Mobs) mob spawn list to be created in
 * memory right now, regardless of whether any player is currently
 * on it. Bypasses battle_config "dynamic_mobs", which normally only
 * spawns a map's monsters once the first real player steps onto it
 * (see map_spawnmobs / clif_parse_LoadEndAck).
 *
 * Returns 1 on success (spawn triggered, or the map was already
 * active), 0 if the map name is invalid.
 *
 * NOTE: to stop a real player's first visit afterwards from
 * triggering a SECOND spawn pass on top of this one (which could
 * duplicate monsters, including MVPs), this permanently bumps the
 * map's internal user counter by 1 the first time it's used on that
 * map - so map_spawnmobs's own "users hits 0->1" trigger will never
 * fire again for it. Side effect: getmapusers() and anything else
 * reading that counter will report one extra "user" on this map
 * from then on. Only use this on maps you intend to keep
 * permanently active/monitored.
 * ------------------------------------------------------------- */
BUILDIN_FUNC(forcemapspawn)
{
	const char *mapname = script_getstr(st, 2);
	int16 m = map_mapname2mapid(mapname);
 
	if (m < 0) {
		ShowError("buildin_forcemapspawn: Unknown map '%s'.\n", mapname);
		script_pushint(st, 0);
		return SCRIPT_CMD_FAILURE;
	}
 
	struct map_data *mapdata = map_getmapdata(m);
 
	if (mapdata->users == 0) {
		mapdata->users++; // keep this map permanently "active" so dynamic_mobs never re-triggers/despawns it
		map_spawnmobs(m);
	}
 
	script_pushint(st, 1);
	return SCRIPT_CMD_SUCCESS;
}