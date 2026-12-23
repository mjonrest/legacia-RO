-- ============================================================================
-- Legacia RO: custom tables that are NOT in main.sql / logs.sql
-- ============================================================================
-- Run order on an empty database (see RESTORE.md):
--   1. sql-files/main.sql        (rAthena + Legacia woe_* tables)
--   2. sql-files/logs.sql        (log tables; conf/inter_athena.conf puts the
--                                 log db in the same `ragnarok` database)
--   3. sql-files/web.sql         (only if you run the web-server)
--   4. this file
--
-- Every statement is CREATE TABLE IF NOT EXISTS, so it is safe to run again.
-- Tables that the servers create on their own (no need to run anything):
--   gepard_block, gepard_block_log, gepard_report_log, and the login columns
--   last_unique_id / blocked_unique_id (src/login/account.cpp, src/char/char_mapif.cpp)
-- Tables that scripts also create at OnInit (listed here anyway):
--   mvp_monitor (convex.txt), xmas_tree_donor (xmas_tree.txt),
--   sader_MvP_* / sader_variables_log (mvp_rank.txt, gacha_costume.txt)
-- ============================================================================

-- ----------------------------------------------------------------------------
-- VIP storages (conf/inter_server.yml IDs 1-6; Kafra in npc/miracle/kafra_pront.txt)
-- storage2 was made by hand on the old server; storage3-7 come from
-- upgrades/upgrade_20261026_vip_storages.sql. All copy `storage`.
-- ----------------------------------------------------------------------------
CREATE TABLE IF NOT EXISTS `storage2` LIKE `storage`;
CREATE TABLE IF NOT EXISTS `storage3` LIKE `storage`;
CREATE TABLE IF NOT EXISTS `storage4` LIKE `storage`;
CREATE TABLE IF NOT EXISTS `storage5` LIKE `storage`;
CREATE TABLE IF NOT EXISTS `storage6` LIKE `storage`;
CREATE TABLE IF NOT EXISTS `storage7` LIKE `storage`;

-- ----------------------------------------------------------------------------
-- Rune system (src/map/rune.cpp, loaded at every login, saved on every save).
-- No SQL was ever shipped for it; rebuilt from the queries in rune.cpp.
-- ----------------------------------------------------------------------------
CREATE TABLE IF NOT EXISTS `runes` (
  `char_id` INT UNSIGNED NOT NULL,
  `rune_id` INT UNSIGNED NOT NULL,
  `set_id` INT UNSIGNED NOT NULL,
  `selected` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  `upgrade` SMALLINT UNSIGNED NOT NULL DEFAULT 0,
  `failcount` SMALLINT UNSIGNED NOT NULL DEFAULT 0,
  `reward` TINYINT UNSIGNED NOT NULL DEFAULT 0,
  PRIMARY KEY (`char_id`, `rune_id`, `set_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS `runes_book` (
  `char_id` INT UNSIGNED NOT NULL,
  `rune_id` INT UNSIGNED NOT NULL,
  `book_id` INT UNSIGNED NOT NULL,
  PRIMARY KEY (`char_id`, `rune_id`, `book_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- ----------------------------------------------------------------------------
-- Promo codes (Kafra in npc/miracle/kafra_pront.txt; table SQL was only in the
-- unloaded npc/miracle/promo_code.txt)
-- ----------------------------------------------------------------------------
CREATE TABLE IF NOT EXISTS `promo_codes` (
  `code` VARCHAR(32) NOT NULL,               -- unique code (lowercase)
  `created_by` INT UNSIGNED NOT NULL,        -- GM account ID who created it
  `expire_time` INT UNSIGNED NOT NULL,       -- Unix timestamp when it expires
  `created_at` TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`code`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS `promo_code_items` (
  `id` INT UNSIGNED NOT NULL AUTO_INCREMENT,
  `code` VARCHAR(32) NOT NULL,               -- FK to promo_codes.code
  `item_id` INT UNSIGNED NOT NULL,
  `amount` INT UNSIGNED NOT NULL,
  PRIMARY KEY (`id`),
  KEY `code_idx` (`code`),
  CONSTRAINT `fk_promo_items_code`
    FOREIGN KEY (`code`) REFERENCES `promo_codes` (`code`)
    ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS `promo_code_claims` (
  `id` INT UNSIGNED NOT NULL AUTO_INCREMENT,
  `code` VARCHAR(32) NOT NULL,               -- FK to promo_codes.code
  `account_id` INT UNSIGNED NOT NULL,
  `claim_time` TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
  `last_ip` VARCHAR(45) DEFAULT NULL,        -- last used IP
  `last_unique_id` VARCHAR(64) DEFAULT NULL, -- gepard UID or similar
  PRIMARY KEY (`id`),
  KEY `code_idx` (`code`),
  KEY `account_idx` (`account_id`),
  CONSTRAINT `fk_promo_claims_code`
    FOREIGN KEY (`code`) REFERENCES `promo_codes` (`code`)
    ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- ----------------------------------------------------------------------------
-- Daily Quest / Daily Point Shop (npc/miracle/daily_classic.txt,
-- npc/merchants/shops.txt, npc/merchants/refine.txt)
-- ----------------------------------------------------------------------------
CREATE TABLE IF NOT EXISTS `daily_quest` (
  `account_id` INT UNSIGNED NOT NULL,
  `unique_id` VARCHAR(32) NOT NULL DEFAULT '',
  `play_date` DATE NOT NULL,
  `points` INT NOT NULL DEFAULT 0,
  `buy_target` INT NOT NULL DEFAULT 0,
  `daily_shop_item` INT NOT NULL DEFAULT 0,
  PRIMARY KEY (`account_id`, `play_date`),
  INDEX `idx_uid_date` (`unique_id`, `play_date`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- ----------------------------------------------------------------------------
-- Gacha Machine daily plays (npc/miracle/gacha_costume.txt)
-- ----------------------------------------------------------------------------
CREATE TABLE IF NOT EXISTS `gacha_daily` (
  `account_id` INT NOT NULL,
  `play_date` DATE NOT NULL,
  `play_count` INT DEFAULT 0,
  PRIMARY KEY (`account_id`, `play_date`)
);

-- ----------------------------------------------------------------------------
-- Gepard per-device variables (gepard_int_get/... in npc/other/Global_Functions.txt
-- and npc/miracle/gepard_get.txt)
-- ----------------------------------------------------------------------------
CREATE TABLE IF NOT EXISTS `gepard_reg_num` (
  `unique_id` int(11) unsigned NOT NULL default '0',
  `account_id` int(11) unsigned NOT NULL default '0',
  `key` varchar(32) binary NOT NULL default '',
  `index` int(11) unsigned NOT NULL default '0',
  `value` int(11) NOT NULL default '0',
  PRIMARY KEY (`unique_id`,`key`,`index`),
  KEY `unique_id` (`unique_id`),
  KEY `account_id` (`account_id`)
) ENGINE=MyISAM;

CREATE TABLE IF NOT EXISTS `gepard_reg_str` (
  `unique_id` int(11) unsigned NOT NULL default '0',
  `account_id` int(11) unsigned NOT NULL default '0',
  `key` varchar(32) binary NOT NULL default '',
  `index` int(11) unsigned NOT NULL default '0',
  `value` varchar(254) NOT NULL default '',
  PRIMARY KEY (`unique_id`,`key`,`index`),
  KEY `unique_id` (`unique_id`),
  KEY `account_id` (`account_id`)
) ENGINE=MyISAM;

-- ----------------------------------------------------------------------------
-- World Boss (npc/miracle/wb_new(non-regen).txt)
-- ----------------------------------------------------------------------------
CREATE TABLE IF NOT EXISTS `world_boss` (
  `id` INT UNSIGNED NOT NULL AUTO_INCREMENT,
  `set` VARCHAR(50) NOT NULL DEFAULT 'wb',
  `kill_count` BIGINT UNSIGNED NOT NULL DEFAULT 0,
  PRIMARY KEY (`id`),
  UNIQUE KEY `set_unique` (`set`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- Table to store total damage per player per boss instance
CREATE TABLE IF NOT EXISTS `world_boss_participants` (
  `instance_id` INT NOT NULL,
  `char_id` INT NOT NULL,
  `account_id` INT NOT NULL,
  `map_name` VARCHAR(30) NOT NULL,
  `total_damage` BIGINT NOT NULL DEFAULT 0,
  `last_attack` DATETIME NOT NULL,
  PRIMARY KEY (`instance_id`, `char_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- Table to log every single attack (for abuse checking)
CREATE TABLE IF NOT EXISTS `world_boss_attack_log` (
  `log_id` INT NOT NULL AUTO_INCREMENT,
  `instance_id` INT NOT NULL,
  `char_id` INT NOT NULL,
  `account_id` INT NOT NULL,
  `damage` INT NOT NULL,
  `attack_time` DATETIME NOT NULL,
  PRIMARY KEY (`log_id`),
  KEY `instance_id` (`instance_id`),
  KEY `char_id` (`char_id`),
  KEY `account_id` (`account_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS `world_boss_state` (
  `id` INT NOT NULL DEFAULT 1,
  `last_instance_id` INT NOT NULL DEFAULT 0,
  PRIMARY KEY (`id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- Insert initial row if missing
INSERT INTO `world_boss_state` (`id`, `last_instance_id`) VALUES (1, 0)
ON DUPLICATE KEY UPDATE `id` = `id`;

CREATE TABLE IF NOT EXISTS `world_boss_rewards` (
  `id` BIGINT UNSIGNED NOT NULL AUTO_INCREMENT,

  -- Core reference
  `instance_id` INT NOT NULL,
  `char_id` INT NOT NULL,
  `account_id` INT NOT NULL,

  -- Reward info
  `item_id` INT NOT NULL,
  `amount` INT NOT NULL DEFAULT 1,

  -- Flags
  `is_killer` TINYINT(1) NOT NULL DEFAULT 0,   -- 1 = killing blow bonus
  `is_bonus` TINYINT(1) NOT NULL DEFAULT 0,    -- future use (event bonus, etc.)

  -- Context info (VERY useful for debugging & analytics)
  `map_name` VARCHAR(30) NOT NULL,
  `boss_id` INT NOT NULL,
  `damage` BIGINT NOT NULL DEFAULT 0,          -- player's total damage
  `reward_type` ENUM('default','random','killer') NOT NULL,

  -- Timestamp
  `created_at` DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,

  PRIMARY KEY (`id`),

  -- Performance indexes
  KEY `idx_instance` (`instance_id`),
  KEY `idx_char` (`char_id`),
  KEY `idx_account` (`account_id`),
  KEY `idx_item` (`item_id`),
  KEY `idx_killer` (`is_killer`),
  KEY `idx_created` (`created_at`)

) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- ----------------------------------------------------------------------------
-- PvP ladder (npc/miracle/dota_sound.txt)
-- ----------------------------------------------------------------------------
CREATE TABLE IF NOT EXISTS `pvpladder` (
        char_id int(11) not null default '0' primary key,
        name varchar(30) not null default '',
        streaks smallint(6) unsigned not null default '0',
        kills smallint(6) unsigned not null default '0',
        deaths smallint(6) unsigned not null default '0',
        streaktime datetime
) engine = myisam;

CREATE TABLE IF NOT EXISTS `ownladder` (
        guild_id int(11) not null default '0' primary key,
        name varchar(24) not null default '',
        currentown smallint(6) unsigned not null default '0',
        highestown smallint(6) unsigned not null default '0',
        owntime datetime
) engine = myisam;

-- ----------------------------------------------------------------------------
-- Battle Pass (npc/miracle/bp.txt)
-- ----------------------------------------------------------------------------
CREATE TABLE IF NOT EXISTS `battlepass_season` (
    `season_id` INT UNSIGNED NOT NULL AUTO_INCREMENT,
    `start_at` DATETIME NOT NULL,
    `end_at` DATETIME NOT NULL,
    `status` ENUM('ACTIVE','ENDED') NOT NULL DEFAULT 'ACTIVE',
    `created_by` INT UNSIGNED NOT NULL DEFAULT 0,
    `created_at` DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    `ended_at` DATETIME DEFAULT NULL,
    PRIMARY KEY (`season_id`),
    KEY `idx_bp_season_status` (`status`),
    KEY `idx_bp_season_end` (`end_at`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS `battlepass_progress` (
    `char_id` INT UNSIGNED NOT NULL,
    `account_id` INT UNSIGNED NOT NULL,
    `season` INT UNSIGNED NOT NULL,
    `level` INT UNSIGNED NOT NULL DEFAULT 0,
    `points` INT UNSIGNED NOT NULL DEFAULT 0,
    `updated_at` DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP
        ON UPDATE CURRENT_TIMESTAMP,
    PRIMARY KEY (`char_id`, `season`),
    KEY `idx_bp_progress_account` (`account_id`),
    KEY `idx_bp_progress_season` (`season`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

CREATE TABLE IF NOT EXISTS `battlepass_log` (
    `id` BIGINT UNSIGNED NOT NULL AUTO_INCREMENT,
    `account_id` INT UNSIGNED NOT NULL,
    `char_id` INT UNSIGNED NOT NULL,
    `season` INT UNSIGNED NOT NULL,
    `action` VARCHAR(50) NOT NULL,
    `item_id` INT UNSIGNED NOT NULL DEFAULT 0,
    `amount` INT NOT NULL DEFAULT 0,
    `points` INT NOT NULL DEFAULT 0,
    `created_at` DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
    PRIMARY KEY (`id`),
    KEY `idx_bp_log_season` (`season`),
    KEY `idx_bp_log_char` (`char_id`),
    KEY `idx_bp_log_account` (`account_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- ----------------------------------------------------------------------------
-- MVP List NPC (npc/miracle/convex.txt; also created at OnInit)
-- ----------------------------------------------------------------------------
CREATE TABLE IF NOT EXISTS `mvp_monitor` (
  `map` VARCHAR(32) NOT NULL,
  `mvp_id` INT NOT NULL DEFAULT 0,
  `mvp_name` VARCHAR(50) NOT NULL DEFAULT '',
  `alive` TINYINT(1) NOT NULL DEFAULT 0,
  `pos_x` SMALLINT NOT NULL DEFAULT 0,
  `pos_y` SMALLINT NOT NULL DEFAULT 0,
  `respawn_time` BIGINT NOT NULL DEFAULT 0,
  `last_update` BIGINT NOT NULL DEFAULT 0,
  PRIMARY KEY (`map`)
) ENGINE=InnoDB;

-- ----------------------------------------------------------------------------
-- Christmas Tree event donors (npc/miracle/xmas_tree.txt; also created at OnInit)
-- ----------------------------------------------------------------------------
CREATE TABLE IF NOT EXISTS `xmas_tree_donor` (
  `account_id` INT UNSIGNED NOT NULL,
  `char_name` VARCHAR(30) NOT NULL,
  `total` INT UNSIGNED NOT NULL DEFAULT 0,
  `last_time` DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`account_id`),
  KEY `total` (`total`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4;

-- ----------------------------------------------------------------------------
-- Log database tables made by scripts (query_logsql; also created at OnInit)
-- ----------------------------------------------------------------------------
CREATE TABLE IF NOT EXISTS `sader_MvP_log` (
  `char_id` INT NOT NULL,
  `char_name` VARCHAR(30) NOT NULL,
  `kills` INT NOT NULL,
  PRIMARY KEY (`char_id`)
) ENGINE=MyISAM;

CREATE TABLE IF NOT EXISTS `sader_MvP_monthly_baseline` (
  `char_id` INT NOT NULL,
  `kills` INT NOT NULL,
  PRIMARY KEY (`char_id`)
) ENGINE=MyISAM;

CREATE TABLE IF NOT EXISTS `sader_MvP_reward_log` (
  `period` INT NOT NULL,
  `place` INT NOT NULL,
  `char_id` INT NOT NULL,
  `char_name` VARCHAR(30) NOT NULL,
  `kills` INT NOT NULL,
  PRIMARY KEY (`period`, `place`)
) ENGINE=MyISAM;

CREATE TABLE IF NOT EXISTS `sader_variables_log` (
  `unique_id` INT(11) UNSIGNED NOT NULL DEFAULT '0',
  `ip` VARCHAR(100) NOT NULL,
  `variable` VARCHAR(32) NOT NULL,
  `index` INT NOT NULL,
  `value` INT NOT NULL,
  `account_id` INT NOT NULL,
  `char_id` INT NOT NULL,
  `char_name` VARCHAR(30) NOT NULL
) ENGINE=MyISAM;
