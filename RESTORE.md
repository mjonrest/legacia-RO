# Rebuilding Legacia RO from this repository

Legacia closed in December 2026. Player data was not kept, so a rebuild starts
with an empty database. This file lists everything needed to bring the server
back from GitHub, and the few things that live outside it.

## What is in GitHub, and what is not

| Piece | Where |
|-------|-------|
| Server source (rAthena + Legacia changes, Gepard server code, voice chat, autohunt, WoE stats, runes) | `src/` (incl. `src/custom/`, committed at shutdown) |
| Game data (item/mob/skill db, custom items 30xxx/60xxx/300xxx) | `db/` (incl. `db/import/`) |
| Scripts (Legacia NPCs are in `npc/miracle/`, loaded by `npc/scripts_custom.conf`) | `npc/` |
| Settings (rates, autohunt, auras, WoE, voice) | `conf/` (not `conf/import/`, see below) |
| All SQL, including the custom tables | `sql-files/main.sql`, `logs.sql`, `legacia_custom.sql` |
| Voice relay server | `tools/voice-server/` (Go) |
| Client plugin `legacia.dll` source | `tools/legacia-client/` |
| Classic Aura pack tools | `tools/legacia_aura/` |
| Ready-made client files (itemInfo, lubs, plugin, aura and weapon data) | `client/` |
| Player wiki | separate repo `mjonrest/legacia-wiki` |

**Not in GitHub** (keep your own copy if you want them):

- `conf/import/` on the old server: database passwords, server IPs, the real
  `voice_secret`, and any local overrides. It is gitignored on purpose; never
  commit it. The section "Settings in conf/import" below says what goes there.
- The Gepard-protected client exe (`LegaciaRO.exe`) and the Gepard licence.
  Gepard is a paid service tied to your server; a reopened server needs Gepard
  to issue or re-activate it.
- The base RO client and GRFs (the 2026-01-07 Ragexe, WARP-patched, that
  Gepard protected).
- The Blood Moon / Nature Spirit / Seraph costume client patch (sprites,
  textures, lubs, about 770 MB) in
  `D:\a.Hendrick Game\Costume Sets v2 - Blood Moon, Nature Spirit, Seraph\legacia\`.
  Too large for GitHub; only the Blood Moon STR effect is in `client/`.
- The original "Custom aura.7z" (163 aura packs). The finished pack pictures
  are in `client/auras/`, so you only need the 7z to regenerate them.
- The FluxCP website files (https://legacia-mmo.ragnarok-online.net).

## 1. Build the server (Linux)

Pre-renewal is already set in the source (`RENEWAL` is commented out in
`src/config/renewal.hpp`) and the client version is set in
`src/custom/defines_pre.hpp` (`PACKETVER 20260107`).

```sh
sudo apt install git make gcc g++ zlib1g-dev libmariadb-dev libmariadb-dev-compat libpcre3-dev mariadb-server
git clone https://github.com/mjonrest/legacia-RO.git
cd legacia-RO
./configure
make clean && make server
```

`src/custom/` is still listed in `.gitignore`. Its files are tracked now, but a
new file there needs `git add -f`.

## 2. Database

```sh
sudo mysql -e "CREATE DATABASE ragnarok;
  CREATE USER 'ragnarok'@'localhost' IDENTIFIED BY 'choose_a_password';
  GRANT ALL ON ragnarok.* TO 'ragnarok'@'localhost';"
mysql -u ragnarok -p ragnarok < sql-files/main.sql
mysql -u ragnarok -p ragnarok < sql-files/logs.sql
mysql -u ragnarok -p ragnarok < sql-files/web.sql          # only if you run web-server
mysql -u ragnarok -p ragnarok < sql-files/legacia_custom.sql
```

- `main.sql` already holds the WoE Stats tables (`woe_char_stats`,
  `woe_guild_stats`, `woe_kill_log`, `woe_ranking`), so the
  `upgrades/upgrade_20261104_*` files are not needed on a new database.
- `legacia_custom.sql` adds every table that main.sql lacks: VIP storages
  `storage2`-`storage7` (storage2 was made by hand on the old server), the rune
  tables, promo codes, Daily Quest, Gacha, Gepard per-device variables, World
  Boss, PvP ladder, Battle Pass, MVP List, Christmas Tree donors and the MVP
  ranking logs. It is safe to run twice. Tested on MariaDB with main.sql,
  logs.sql and web.sql on 2026-12-23.
- The logs live in the same `ragnarok` database (`log_db_db` in
  `conf/inter_athena.conf`).
- Gepard's own tables (`gepard_block`, `gepard_block_log`,
  `gepard_report_log`) and the `login.last_unique_id` /
  `blocked_unique_id` columns are created by the servers at start.

Make the first GM account after the login-server has run once:

```sql
INSERT INTO `login` (`account_id`, `userid`, `user_pass`, `sex`, `email`, `group_id`)
VALUES (2000000, 'admin', 'choose_a_password', 'M', 'a@a.com', 99);
```

(Use an MD5 hash for `user_pass` if `use_MD5_passwords: yes` in your login conf.)

## 3. Settings in conf/import

Copy the templates and fill them in:

```sh
cp conf/import-tmpl/* conf/import/
```

| File | What to set |
|------|-------------|
| `inter_conf.txt` | `login_server_id/pw`, `char_server_id/pw`, `map_server_id/pw`, `web_server_id/pw`, `log_db_id/pw` (the MariaDB user above) |
| `login_conf.txt` | anything local, e.g. `use_MD5_passwords` |
| `char_conf.txt` | `server_name: Legacia`, `userid`/`passwd` (the s1 account in `login`, sex S), `login_ip`, `char_ip` (public IP) |
| `map_conf.txt` | `userid`/`passwd`, `char_ip`, `map_ip` (public IP), `voice_secret` (same as the voice server's `VOICE_SECRET`) |
| `battle_conf.txt` | leave empty unless you want to override. It loads after `conf/battle/*.conf`, so anything here wins (an old override here once hid the EXP change) |

The server-to-server account is row 1 of `login` from main.sql (`s1`/`p1`).
Change its password and put the same values in `char_conf.txt` and
`map_conf.txt`.

### Legacia settings already in conf/ (for reference)

- Rates: base/job EXP 100x (`conf/battle/exp.conf` 10000), normal card 0.5%,
  boss/MVP card 0.1% (`conf/battle/drops.conf`), `castrate_dex_scale 150`
  (`skill.conf`).
- Autohunt: `autohunt_*` at the end of `conf/battle/feature.conf`
  (180 min free per day, tickets 300022-300024 in the Cash Shop).
- Auras: `aura_hateffect: yes`, `gepard_aura_packet: no` (`feature.conf`),
  official lv99 aura hidden with `aura_lv 255` and `client_limit_unit_lv 1`
  (`client.conf`); `area_size 20`.
- WoE stats and ranking: `woe_stats_*` / `woe_rank_*` at the end of
  `conf/battle/guild.conf`. WoE schedule is in `npc/custom/woe_controller.txt`
  OnInit (Wed 20:00-21:00).
- Homunculus: `homunculus_growth_rate`, `hom_block_pvp_woe` (`homunc.conf`).
- VIP storages: `conf/inter_server.yml` IDs 1-6 (`storage2`-`storage7`).
- Random options for magic weapons: `conf/random_option_magic.conf`.
- Voice: `voice_enable`, `voice_ip`, `voice_port` in `conf/map_athena.conf`.
- Gepard: `conf/gepard_shield.conf` (`gepard_shield_enabled: yes`).

## 4. Start the servers

```sh
./athena-start start     # login, char, map (and web) servers
./athena-start stop
```

Open TCP 6900 (login), 6121 (char), 5121 (map) and UDP 6951 (voice).

## 5. Voice server

Voice chat, Graymap/LGP cells, Player Statistics and the aura sync all go
through it. Full details: `doc/voice_chat.md`.

```sh
sudo apt install golang
cd tools/voice-server
go build -o voice-server .
sudo cp voice-server /usr/local/bin/
sudo cp voice-server.service /etc/systemd/system/
sudo systemctl edit voice-server      # add: [Service]  Environment=VOICE_SECRET=<same as voice_secret>
sudo systemctl enable --now voice-server
```

It listens on UDP 6951 for players and TCP 6950 on 127.0.0.1 for the
map-server. Keep 6950 closed to the internet.

## 6. Client

Base: the 2026-01-07 Ragexe (pre-renewal text, WARP-patched), protected by
Gepard. Gepard also has to approve and merge `legacia.dll` (it checks the
`LegaciaVersion` export), so send them the new build if you change the plugin.

Copy from `client/` into the game folder:

| From | To | What |
|------|----|------|
| `client/System/itemInfo.lua` | `System/itemInfo.lua` | all item texts incl. Legacia items (2026-12-11, official MVP card texts). Latin-1, CRLF; edit as bytes |
| `client/System/PetEvolutionCln.lub` | `System/` | pet autofeed for all 57 pre-re pets |
| `client/data/luafiles514/lua files/skillinfoz/*.lub` | same path (or into the GRF) | pre-renewal skill texts and trees (llchrisll/ROenglishRE) |
| `client/plugin/legacia.dll`, `legacia.ini`, `plugins/legacia_plugin.dll` | next to the exe | voice chat, Graymap, LGP, stats, Classic Auras (plugin build 2026-11-20). Set `host=` in `legacia.ini` to the voice server's address |
| `client/auras/legacia_classic_auras_data.zip` | unzip into the game folder | 163 Classic Aura packs (`data/texture/effect/legacia_aura_pack/NNN/`) |
| `client/weapon-sprites/legacia_weapon_sprites_data.zip` | unzip into the game folder | sprites for custom weapons 60001-60037 |
| `client/weapon-sprites/weapontable_legacia_append.lua` | paste at the end of `data/luafiles514/lua files/datainfo/weapontable.lua` | maps weapon views 200-232 to those sprites |
| `client/costume-sets/data/...` | same path | Blood Moon garment effect (STR). The rest of the costume patch is on your PC (see above) |

Client facts worth knowing:

- Custom item IDs: 30xxx in `db/import/item_db_ex.yml`, weapons 60001-60058 in
  `db/import/item_db_other.yml`, 300xxx story headgears and costume sets in
  `db/import/item_db_legacia.yml` (autohunt tickets 300022-300024 are in
  `db/pre-re/item_db_usable.yml`). Next free: 30064, 300051.
- Older aura-STR lub edits (`efst_legacia_aura`, edited HatEffectInfo) must not
  be on clients; the plugin draws auras now.
- Rebuild the plugin on Linux: `tools/legacia-client/build.sh` (needs
  `g++-mingw-w64-i686 cmake curl`). Output goes to `build/package/`. Its
  memory addresses only fit the 2026-01-07 exe.
- Regenerate aura packs: `tools/legacia_aura/genpacks.py` from the original
  "Custom aura.7z".

## 7. Website and wiki

- Wiki: repo `mjonrest/legacia-wiki` (one `index.html`, GitHub Pages or FTP
  deploy in its workflow).
- FluxCP: not in GitHub. Theme was hurtFreeV1; reinstall FluxCP and point it at
  the `ragnarok` database.

## 8. Things to remember

- GitHub Actions in this repo only run by hand (`workflow_dispatch`).
- `src/map/pc.cpp` is Latin-1; open it as Latin-1, not UTF-8.
- Script quirks on this server: `&&`/`||` don't short-circuit, `rand(x,x)`
  stops the script, `min()/max()` on an array element walks the whole array.
- `npc/miracle/mapflag_allow_teleport.txt` must stay last in
  `npc/scripts_custom.conf`.
