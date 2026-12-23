-- ==== Legacia custom weapons (paste at the very END of weapontable.lua) ====
-- Key = the weapon's ClassNum in itemInfo.lua (the client turns the item ID into
-- this view ID, then looks up the sprite name and the base weapon type here).
-- Sprite name "_60003" means data\sprite\<human>\<job>\<job>_<sex>_60003.spr/.act
-- (and the optional _60003_<trail>.spr/.act sword-trail files).
-- nil name = no sprite yet, so it borrows the normal look of its base type.
local LegaciaWeapons = {
	[200] = { 11, "_60001" },  -- 60001 Skyfire_Hawk_Bow (Bow)
	[201] = { 11, "_60002" },  -- 60002 Bow_Of_Betrayer (Bow)
	[202] = {  6, "_60003" },  -- 60003 Blazeguard (1hAxe)
	[203] = {  2, "_60004" },  -- 60004 Vengeful_Gladiator (1hSword)
	[204] = {  1, "_60005" },  -- 60005 Blinkstrike (Dagger)
	[205] = {  2, "_60006" },  -- 60006 White_Rabbit_Sword (1hSword)
	[206] = { 23, "_60008" },  -- 60008 Strike_Eagle (2hStaff)
	[207] = { 23, "_60009" },  -- 60009 Highness_Staff (2hStaff)
	[208] = { 12, "_60010" },  -- 60010 Dorcus (Knuckle)
	[209] = { 16, "_60011" },  -- 60011 Cat_Paw (Katar)
	[210] = { 17, "_60012" },  -- 60012 Vash_Revolver (Revolver)
	[211] = { 13, "_60013" },  -- 60013 Devil_Guitar (Musical)
	[212] = { 23, "_60014" },  -- 60014 Gentleman_Staff (2hStaff)
	[213] = {  3, "_60015" },  -- 60015 Chaos_Sword (2hSword)
	[214] = {  4, "_60016" },  -- 60016 Black_Halberd (1hSpear)
	[215] = { 15, nil      },  -- 60017 Book_Of_Battle (Book)
	[216] = {  8, "_60018" },  -- 60018 Chemical_Sword (Mace)
	[217] = { 14, "_60019" },  -- 60019 Siren_Whip (Whip)
	[218] = {  4, "_60020" },  -- 60020 Black_Devil_Spear (1hSpear)
	[219] = { 11, "_60022" },  -- 60022 Dragon_Bow (Bow)
	[220] = {  6, "_60023" },  -- 60023 Dragon_Axe (1hAxe)
	[221] = {  8, "_60024" },  -- 60024 Dragon_Chemical (Mace)
	[222] = {  2, "_60025" },  -- 60025 Dragon_Banryu (1hSword)
	[223] = {  4, "_60026" },  -- 60026 Dragon_Spear (1hSpear)
	[224] = {  4, "_60027" },  -- 60027 Dragon_Lance (1hSpear)
	[225] = {  1, "_60028" },  -- 60028 Dragon_Dagger (Dagger)
	[226] = {  2, "_60029" },  -- 60029 Dragon_Sword (1hSword)
	[227] = { 16, "_60030" },  -- 60030 Dragon_Katar (Katar)
	[228] = { 12, "_60031" },  -- 60031 Dragon_Claw (Knuckle)
	[229] = { 13, "_60032" },  -- 60032 Dragon_Guitar (Musical)
	[230] = { 14, "_60033" },  -- 60033 Dragon_Whip (Whip)
	[231] = { 17, "_60035" },  -- 60035 Dragon_Revolver (Revolver)
	[232] = { 23, "_60037" },  -- 60037 Dragon_Staff (2hStaff)
}
for view, w in pairs(LegaciaWeapons) do
	Expansion_Weapon_IDs[view] = w[1]
	WeaponNameTable[view] = w[2] or WeaponNameTable[w[1]]
end
