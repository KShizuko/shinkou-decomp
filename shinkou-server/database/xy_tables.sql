SET SESSION sql_mode='';
DROP TABLE IF EXISTS `cq_action`;
CREATE TABLE `cq_action` (
  `id` int(4) unsigned zerofill NOT NULL default '0000',
  `id_next` int(4) unsigned zerofill NOT NULL default '0000',
  `id_nextfail` int(4) unsigned zerofill NOT NULL default '0000',
  `type` int(4) unsigned zerofill NOT NULL default '0000',
  `data` int(4) NOT NULL default '0',
  `param` char(127) binary NOT NULL default '',
  PRIMARY KEY (`id`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_bonus`;
CREATE TABLE `cq_bonus` (
  `action` int(4) unsigned zerofill NOT NULL default '0000',
  `id` int(4) unsigned zerofill NOT NULL auto_increment,
  `id_account` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  PRIMARY KEY (`id`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_config`;
CREATE TABLE `cq_config` (
  `id` int(4) unsigned zerofill NOT NULL,
  `name` varchar(15) binary NOT NULL default '',
  `data` int(4) unsigned zerofill NOT NULL default '0000',
  `string` varchar(255) binary NOT NULL default '',
  PRIMARY KEY (`id`),
  KEY `name` (`name`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_deluser`;
CREATE TABLE `cq_deluser` (
  `name` varchar(15) binary NOT NULL default '',
  `mate` varchar(15) binary NOT NULL default '',
  `lookface` int(4) unsigned NOT NULL default '0',
  `hair` smallint(2) unsigned NOT NULL default '0',
  `length` tinyint(4) NOT NULL DEFAULT 0,
  `fat` tinyint(4) NOT NULL DEFAULT 0,
  `money` int(4) unsigned NOT NULL default '0',
  `money_saved` int(4) unsigned NOT NULL default '0',
  `task_data` int(4) unsigned NOT NULL default '0',
  `level` tinyint(1) unsigned NOT NULL default '0',
  `exp` int(4) NOT NULL default '0',
  `force` smallint(2) unsigned NOT NULL default '0',
  `constitution` smallint(2) unsigned NOT NULL DEFAULT 0,
  `dexterity` smallint(2) unsigned NOT NULL DEFAULT 0,
  `Speed` smallint(2) unsigned NOT NULL default '0',
  `health` smallint(2) unsigned NOT NULL default '0',
  `soul` smallint(2) unsigned NOT NULL default '0',
  `additional_point` smallint(2) unsigned NOT NULL default '0',
  `auto_allot` tinyint(1) unsigned NOT NULL default '0',
  `life` smallint(2) unsigned NOT NULL default '0',
  `mana` smallint(2) unsigned NOT NULL default '0',
  `profession` tinyint(2) unsigned NOT NULL default '0',
  `potential` int(4) NOT NULL DEFAULT 0,
  `pk` smallint(2) NOT NULL default '0',
  `nobility` tinyint(1) unsigned NOT NULL default '0000',
  `medal` varchar(64) binary NOT NULL default '',
  `medal_select` tinyint(4) unsigned NOT NULL default '0',
  `metempsychosis` tinyint(1) unsigned NOT NULL default '0000',
  `syndicate_id` int(4) unsigned NOT NULL default '0000',
  `recordmap_id` int(4) unsigned NOT NULL default '0000',
  `recordx` smallint(2) unsigned NOT NULL default '0000',
  `recordy` smallint(2) unsigned NOT NULL default '0000',
  `account_id` int(4) unsigned NOT NULL default '0000',
  `id` int(4) unsigned NOT NULL auto_increment,
  `last_login` int(8) unsigned NOT NULL default '0',
  `account` varchar(15) NOT NULL DEFAULT '无',
  `password` varchar(15) NOT NULL DEFAULT '无',
  `task_mask` int(4) unsigned NOT NULL default '0000',
  `time_of_life` int(4) unsigned NOT NULL default '0000',
  `virtue` int(4) unsigned NOT NULL default '0000',
  `home_id` int(4) unsigned NOT NULL default '0000',
  `title` varchar(64) binary NOT NULL default '',
  `title_select` tinyint(4) unsigned NOT NULL default '0000',
  `lock_key` int(4) unsigned NOT NULL default '0000',
  `tutor_exp` int(4) NOT NULL DEFAULT 0,
  `tutor_level` tinyint(4) unsigned NOT NULL DEFAULT 0,
  `maxlife_percent` int(4) unsigned NOT NULL DEFAULT 1000,
  `mercenary_rank` tinyint(4) unsigned NOT NULL DEFAULT 0,
  `mercenary_exp` smallint(4) unsigned NOT NULL DEFAULT 0,
  `nobility_rank` tinyint(4) unsigned NOT NULL DEFAULT 0,
  `exploit` int(4) unsigned NOT NULL DEFAULT 0,
  PRIMARY KEY (`id`),
  KEY `index_account_id` (`account_id`),
  KEY `index_name` (`name`),
  KEY `index_level` (`level`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_dropitemrule`;
CREATE TABLE `cq_dropitemrule` (
  `id` int unsigned NOT NULL,
  `ruleid` int unsigned NOT NULL default '0',
  `Chance` int unsigned NOT NULL default '0',
  `item0` int unsigned NOT NULL default '0',
  `item1` int unsigned NOT NULL default '0',
  `item2` int unsigned NOT NULL default '0',
  `item3` int unsigned NOT NULL default '0',
  `item4` int unsigned NOT NULL default '0',
  `item5` int unsigned NOT NULL default '0',
  `item6` int unsigned NOT NULL default '0',
  `item7` int unsigned NOT NULL default '0',
  `item8` int unsigned NOT NULL default '0',
  `item9` int unsigned NOT NULL default '0',
  `item10` int unsigned NOT NULL default '0',
  `item11` int unsigned NOT NULL default '0',
  `item12` int unsigned NOT NULL default '0',
  `item13` int unsigned NOT NULL default '0',
  `item14` int unsigned NOT NULL default '0',
  PRIMARY KEY (`id`,`ruleid`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_dynamap`;
CREATE TABLE `cq_dynamap` (
  `id` int(4) unsigned NOT NULL auto_increment,
  `name` varchar(15) binary NOT NULL default '未命名',
  `describe_text` varchar(127) binary NOT NULL default '',
  `mapdoc` smallint(4) unsigned NOT NULL default '0',
  `type` int(4) unsigned zerofill NOT NULL default '0',
  `owner_id` int(4) unsigned NOT NULL default '0',
  `mapgroup` tinyint(4) unsigned zerofill NOT NULL default '0',
  `idxserver` tinyint(4) NOT NULL default '-1',
  `weather` tinyint(4) unsigned zerofill NOT NULL default '0',
  `bgmusic` tinyint(4) unsigned zerofill NOT NULL default '0',
  `bgmusic_show` tinyint(4) unsigned zerofill NOT NULL default '0',
  `portal0_x` smallint(4) unsigned zerofill NOT NULL default '0000',
  `portal0_y` smallint(4) unsigned zerofill NOT NULL default '0000',
  `reborn_mapid` int(4) unsigned zerofill NOT NULL default '0000',
  `reborn_portal` tinyint(4) unsigned zerofill NOT NULL default '0000',
  `res_lev` smallint(4) unsigned NOT NULL default '0',
  `owner_type` tinyint(3) unsigned NOT NULL default '0',
  `link_map` int(4) unsigned zerofill NOT NULL default '0000',
  `link_x` smallint(2) unsigned zerofill NOT NULL default '0000',
  `link_y` smallint(2) unsigned zerofill NOT NULL default '0000',
  `del_flag` tinyint(1) unsigned NOT NULL default '0',
  PRIMARY KEY (`id`)
) ENGINE=MyISAM AUTO_INCREMENT=1000001 DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_dynanpc`;
CREATE TABLE `cq_dynanpc` (
  `id` int(4) unsigned zerofill NOT NULL auto_increment,
  `ownerid` int(4) unsigned NOT NULL default '0',
  `ownertype` tinyint(3) unsigned NOT NULL default '0',
  `name` varchar(15) binary NOT NULL default '未命名',
  `type` smallint(2) unsigned zerofill NOT NULL default '0',
  `lookface` int(4) unsigned zerofill NOT NULL default '0',
  `length` tinyint(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `fat` tinyint(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `idxserver` tinyint(3) NOT NULL default '-1',
  `mapid` int(4) unsigned zerofill NOT NULL default '0',
  `cellx` smallint(2) unsigned zerofill NOT NULL default '0',
  `celly` smallint(2) unsigned zerofill NOT NULL default '0',
  `task0` int(4) unsigned zerofill NOT NULL default '0',
  `task1` int(4) unsigned zerofill NOT NULL default '0',
  `task2` int(4) unsigned zerofill NOT NULL default '0',
  `task3` int(4) unsigned zerofill NOT NULL default '0',
  `task4` int(4) unsigned zerofill NOT NULL default '0',
  `task5` int(4) unsigned zerofill NOT NULL default '0',
  `task6` int(4) unsigned zerofill NOT NULL default '0',
  `task7` int(4) unsigned zerofill NOT NULL default '0',
  `data0` int(4) NOT NULL default '0',
  `data1` int(4) NOT NULL default '0',
  `data2` int(4) NOT NULL default '0',
  `data3` int(4) NOT NULL default '0',
  `datastr` varchar(255) binary NOT NULL default '无',
  `linkid` int(4) unsigned zerofill NOT NULL default '0',
  `life` int(4) unsigned zerofill NOT NULL default '0',
  `maxlife` int(4) unsigned zerofill NOT NULL default '0',
  `base` int(4) unsigned zerofill NOT NULL default '0',
  `sort` smallint(2) unsigned zerofill NOT NULL default '0',
  `itemid` int(4) unsigned zerofill NOT NULL default '0',
  `size_front` smallint(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `size_back` smallint(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `size_left` smallint(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `size_right` smallint(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `defence` smallint(2) unsigned zerofill NOT NULL default '0',
  `magic_def` smallint(2) unsigned zerofill NOT NULL default '0',
  PRIMARY KEY (`id`)
) ENGINE=MyISAM AUTO_INCREMENT=100001 DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_enemy`;
CREATE TABLE `cq_enemy` (
  `id` int(4) unsigned zerofill NOT NULL auto_increment,
  `userid` int(4) unsigned zerofill NOT NULL default '0000',
  `enemy` int(4) unsigned zerofill NOT NULL default '0',
  `enemyname` varchar(15) NOT NULL default '无',
  `time` int(4) unsigned zerofill NOT NULL default '0',
  PRIMARY KEY (`id`),
  KEY `userid` (`userid`,`enemy`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_friend`;
CREATE TABLE `cq_friend` (
  `id` int(4) unsigned zerofill NOT NULL auto_increment,
  `userid` int(4) unsigned zerofill NOT NULL default '0000',
  `friend` int(4) unsigned zerofill NOT NULL default '0',
  `friendname` varchar(15) NOT NULL default '无',
  PRIMARY KEY (`id`),
  KEY `userid` (`userid`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_generator`;
CREATE TABLE `cq_generator` (
  `id` int(4) unsigned zerofill NOT NULL auto_increment,
  `mapid` int(4) unsigned zerofill NOT NULL default '0000',
  `bound_x` int(4) unsigned zerofill NOT NULL default '0000',
  `bound_y` int(4) unsigned zerofill NOT NULL default '0000',
  `bound_cx` int(4) unsigned zerofill NOT NULL default '0000',
  `bound_cy` int(4) unsigned zerofill NOT NULL default '0000',
  `grid` int(4) unsigned zerofill NOT NULL default '0009',
  `rest_secs` int(4) unsigned zerofill NOT NULL default '0000',
  `max_per_gen` int(4) unsigned zerofill NOT NULL default '0000',
  `npctype` int(4) unsigned zerofill NOT NULL default '0000',
  `timer_begin` int(4) unsigned zerofill NOT NULL default '0000',
  `timer_end` int(4) unsigned zerofill NOT NULL default '0000',
  `born_x` int(4) unsigned zerofill NOT NULL default '0000',
  `born_y` int(4) unsigned zerofill NOT NULL default '0000',
  PRIMARY KEY (`id`),
  KEY `mapid` (`mapid`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_goods`;
CREATE TABLE `cq_goods` (
  `id` int(4) unsigned zerofill NOT NULL default '0000',
  `ownerid` int(4) unsigned NOT NULL default '0',
  `itemtype` int(4) unsigned NOT NULL default '0',
  PRIMARY KEY (`id`),
  KEY `ownerid` (`ownerid`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_item`;
CREATE TABLE `cq_item` (
  `id` int(4) unsigned NOT NULL auto_increment,
  `type` int(4) unsigned NOT NULL default '0',
  `owner_id` int(4) unsigned NOT NULL default '0',
  `player_id` int(4) unsigned NOT NULL default '0',
  `amount` smallint(2) unsigned NOT NULL default '100',
  `amount_limit` smallint(2) unsigned NOT NULL default '100',
  `ident` tinyint(1) unsigned NOT NULL default '0',
  `position` tinyint(1) unsigned NOT NULL default '0',
  `gem1` tinyint(1) unsigned NOT NULL default '0',
  `gem2` tinyint(1) unsigned NOT NULL default '0',
  `magic1` tinyint(1) unsigned NOT NULL default '0',
  `magic2` tinyint(1) unsigned NOT NULL default '0',
  `magic3` tinyint(1) unsigned NOT NULL default '0',
  `data` int(4) NOT NULL default '0',
  `warghostexp` int(4) unsigned NOT NULL DEFAULT 0,
  `gemtype` int(4) unsigned NOT NULL DEFAULT 0,
  `availabletime` int(4) unsigned NOT NULL DEFAULT 0,
  PRIMARY KEY (`id`),
  KEY `package` (`owner_id`,`position`,`player_id`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_itemaddition`;
CREATE TABLE `cq_itemaddition` (
  `id` int(10) unsigned NOT NULL AUTO_INCREMENT,
  `typeid` int(10) unsigned NOT NULL DEFAULT 0,
  `level` tinyint(3) unsigned NOT NULL DEFAULT 0,
  `life` smallint(6) NOT NULL DEFAULT 0,
  `attack_max` smallint(6) NOT NULL DEFAULT 0,
  `attack_min` smallint(6) NOT NULL DEFAULT 0,
  `defense` smallint(6) NOT NULL DEFAULT 0,
  `mgcatk_max` smallint(6) NOT NULL DEFAULT 0,
  `mgcatk_min` smallint(4) NOT NULL DEFAULT 0,
  `magic_def` smallint(6) NOT NULL DEFAULT 0,
  `dexterity` smallint(6) NOT NULL DEFAULT 0,
  `dodge` smallint(6) NOT NULL DEFAULT 0,
  PRIMARY KEY (`id`),
  UNIQUE KEY `IDX_cq_itemaddition_2` (`typeid`,`level`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_itemtype`;
CREATE TABLE `cq_itemtype` (
  `id` int(4) unsigned NOT NULL default '0',
  `name` varchar(15) binary NOT NULL default '',
  `req_profession` tinyint(1) unsigned NOT NULL default '0',
  `level` tinyint(1) unsigned NOT NULL default '0',
  `req_level` tinyint(1) unsigned NOT NULL default '0',
  `req_sex` tinyint(1) unsigned NOT NULL default '0',
  `req_force` smallint(2) unsigned NOT NULL default '0',
  `req_dex` smallint(2) unsigned NOT NULL DEFAULT 0,
  `req_health` smallint(2) unsigned NOT NULL default '0',
  `req_soul` smallint(2) unsigned NOT NULL default '0',
  `monopoly` tinyint(1) unsigned NOT NULL default '0',
  `weight` smallint(2) unsigned NOT NULL default '100',
  `price` int(4) unsigned NOT NULL default '0',
  `id_action` int(4) unsigned NOT NULL default '0',
  `attack_max` smallint(2) unsigned NOT NULL default '0',
  `attack_min` smallint(2) unsigned NOT NULL default '0',
  `defense` smallint(2) unsigned NOT NULL default '0',
  `magic_atk_min` smallint(2) unsigned NOT NULL DEFAULT 0,
  `dodge` smallint(2) NOT NULL DEFAULT 0,
  `life` smallint(2) NOT NULL default '0',
  `mana` smallint(2) NOT NULL default '0',
  `amount` smallint(2) unsigned NOT NULL default '1',
  `amount_limit` smallint(2) unsigned NOT NULL default '1',
  `ident` tinyint(1) unsigned NOT NULL default '0',
  `gem1` tinyint(1) unsigned NOT NULL default '0',
  `gem2` tinyint(1) unsigned NOT NULL default '0',
  `magic1` tinyint(1) unsigned NOT NULL default '0',
  `magic2` tinyint(1) unsigned NOT NULL default '0',
  `magic3` tinyint(1) unsigned NOT NULL default '0',
  `magic_atk_max` smallint(2) unsigned NOT NULL DEFAULT 0,
  `magic_def` smallint(2) unsigned NOT NULL default '0',
  `atk_range` smallint(2) unsigned NOT NULL default '1',
  `atk_speed` smallint(2) unsigned NOT NULL default '800',
  `hitrate` smallint(2) unsigned zerofill NOT NULL DEFAULT 00,
  `monster_type` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `target` smallint(4) unsigned zerofill NOT NULL DEFAULT 0000,
  PRIMARY KEY (`id`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_leaveword`;
CREATE TABLE `cq_leaveword` (
  `id` int(4) unsigned zerofill NOT NULL auto_increment,
  `user_name` char(15) binary NOT NULL default '未知',
  `send_name` char(15) binary NOT NULL default '未知',
  `time` char(15) binary NOT NULL default '00000000000000',
  `words` char(255) binary NOT NULL default '未命名',
  PRIMARY KEY (`id`),
  KEY `user_name` (`user_name`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_levexp`;
CREATE TABLE `cq_levexp` (
  `level` int(4) unsigned zerofill NOT NULL default '0000',
  `exp` int(4) unsigned NOT NULL default '0',
  `stu_exp` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  PRIMARY KEY (`level`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_magic`;
CREATE TABLE `cq_magic` (
  `id` int(4) unsigned zerofill NOT NULL auto_increment,
  `ownerid` int(4) unsigned zerofill NOT NULL default '0000',
  `type` smallint(4) unsigned zerofill NOT NULL default '0000',
  `level` smallint(4) unsigned zerofill NOT NULL default '0000',
  `exp` int(4) unsigned zerofill NOT NULL default '0000',
  `unlearn` tinyint(1) unsigned zerofill NOT NULL default '0',
  `old_level` smallint(4) unsigned zerofill NOT NULL default '0000',
  PRIMARY KEY (`id`),
  KEY `user_magic` (`ownerid`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_magictype`;
CREATE TABLE `cq_magictype` (
  `id` int(4) unsigned zerofill NOT NULL auto_increment,
  `type` int(4) unsigned zerofill NOT NULL default '0000',
  `sort` int(4) unsigned zerofill NOT NULL default '0000',
  `name` varchar(15) binary NOT NULL default '',
  `crime` tinyint(1) unsigned zerofill NOT NULL default '0',
  `ground` tinyint(1) unsigned zerofill NOT NULL default '0',
  `multi` tinyint(1) unsigned zerofill NOT NULL default '0',
  `target` int(4) unsigned zerofill NOT NULL default '0000',
  `level` int(4) unsigned zerofill NOT NULL default '0000',
  `use_mp` int(4) unsigned zerofill NOT NULL default '0000',
  `use_potential` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `power` int(4) NOT NULL default '0000',
  `intone_speed` int(4) unsigned zerofill NOT NULL default '0000',
  `percent` int(4) unsigned zerofill NOT NULL default '0000',
  `step_secs` int(4) unsigned zerofill NOT NULL default '0000',
  `range` int(4) unsigned zerofill NOT NULL default '0000',
  `distance` int(4) unsigned zerofill NOT NULL default '0000',
  `status_chance` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `status` int(4) unsigned zerofill NOT NULL default '0000',
  `need_prof` int(4) unsigned zerofill NOT NULL default '0000',
  `need_exp` int(4) NOT NULL default '0000',
  `need_level` int(4) unsigned zerofill NOT NULL default '0000',
  `need_gemtype` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `use_xp` tinyint(3) unsigned zerofill NOT NULL default '000',
  `weapon_subtype` int(4) unsigned zerofill NOT NULL default '0000',
  `active_times` int(4) unsigned zerofill NOT NULL default '0000',
  `auto_active` tinyint(3) unsigned zerofill NOT NULL default '000',
  `floor_attr` int(4) unsigned zerofill NOT NULL default '0000',
  `auto_learn` tinyint(1) unsigned zerofill NOT NULL default '0',
  `learn_level` int(4) unsigned zerofill NOT NULL default '0000',
  `drop_weapon` tinyint(1) unsigned zerofill NOT NULL default '0',
  `use_ep` int(4) unsigned zerofill NOT NULL default '0000',
  `weapon_hit` tinyint(1) unsigned zerofill NOT NULL default '0',
  `use_item` int(4) unsigned zerofill NOT NULL default '0000',
  `next_magic` int(4) unsigned zerofill NOT NULL default '0000',
  `delay_ms` int(4) unsigned zerofill NOT NULL default '0000',
  `use_item_num` int(4) unsigned zerofill NOT NULL default '0001',
  `width` int(4) unsigned zerofill NOT NULL default '0000',
  `durability` int(4) unsigned zerofill NOT NULL default '0001',
  `apply_ms` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `track_id` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `track_id2` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `auto_learn_prob` smallint(4) unsigned zerofill NOT NULL DEFAULT 0000,
  PRIMARY KEY (`id`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_map`;
CREATE TABLE `cq_map` (
  `id` int(4) unsigned NOT NULL default '0',
  `name` varchar(15) binary NOT NULL default '未命名',
  `describe_text` varchar(127) binary NOT NULL default '',
  `mapdoc` int(4) unsigned NOT NULL default '0',
  `type` int(4) unsigned zerofill NOT NULL default '0',
  `owner_id` int(4) unsigned NOT NULL default '0',
  `mapgroup` int(4) unsigned zerofill NOT NULL default '0',
  `idxserver` int(4) NOT NULL default '-1',
  `weather` int(4) unsigned zerofill NOT NULL default '0',
  `bgmusic` int(4) unsigned zerofill NOT NULL default '0',
  `bgmusic_show` int(4) unsigned zerofill NOT NULL default '0',
  `portal0_x` int(4) unsigned zerofill NOT NULL default '0000',
  `portal0_y` int(4) unsigned zerofill NOT NULL default '0000',
  `reborn_map` int(4) unsigned zerofill DEFAULT 0000,
  `reborn_portal` int(4) unsigned zerofill NOT NULL default '0000',
  `res_lev` tinyint(3) unsigned NOT NULL default '0',
  `owner_type` tinyint(3) unsigned NOT NULL default '0',
  `link_map` int(4) unsigned zerofill NOT NULL default '0000',
  `link_x` smallint(2) unsigned zerofill NOT NULL default '0000',
  `link_y` smallint(2) unsigned zerofill NOT NULL default '0000',
  `del_flag` tinyint(1) unsigned NOT NULL default '0',
  PRIMARY KEY (`id`),
  KEY `idx` (`idxserver`,`mapgroup`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_monstertype`;
CREATE TABLE `cq_monstertype` (
  `id` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `name` CHAR (15) NOT NULL  DEFAULT '无',
  `type` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `lookface` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `length` tinyint (4) NOT NULL  DEFAULT 0,
  `fat` tinyint (4) NOT NULL  DEFAULT 0,
  `life` SMALLINT (2) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 00,
  `mana` SMALLINT (2) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 00,
  `attack_max` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `attack_min` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `defence` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `dexterity` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `dodge` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `helmet_type` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `armor_type` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `weaponr_type` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `weaponl_type` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `attack_range` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `view_range` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `escape_life` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `attack_speed` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `move_speed` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `level` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `attack_user` INTEGER (1) UNSIGNED  NOT NULL  DEFAULT 3,
  `drop_money_min` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `drop_money_max` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `size_add` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `action` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `run_speed` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `drop_armet` tinyint (3) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 000,
  `drop_necklace` tinyint (3) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 000,
  `drop_armor` tinyint (3) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 000,
  `drop_ring` tinyint (3) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 000,
  `drop_weapon` tinyint (3) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 000,
  `drop_shield` tinyint (3) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 000,
  `drop_shoes` tinyint (3) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 000,
  `drop_money_chance` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `drop_item_chance` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `magic_type` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `magic_def` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `magic_hitrate` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0100,
  `atk_hitrate` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `ai_type` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `defence2` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 10000,
  `explode_item_chance1` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `explode_item_chance2` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `explode_item_chance3` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `drop_item_rule` INTEGER (4) UNSIGNED  ZEROFILL  NOT NULL  DEFAULT 0000,
  `profession` smallint(3) unsigned zerofill NOT NULL DEFAULT 000,
  PRIMARY KEY (`id`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_npc`;
CREATE TABLE `cq_npc` (
  `id` int(4) unsigned zerofill NOT NULL default '0000',
  `ownerid` int(4) unsigned NOT NULL default '0',
  `ownertype` int(4) unsigned NOT NULL default '0',
  `name` char(15) binary NOT NULL default '未命名',
  `type` int(4) unsigned zerofill NOT NULL default '0',
  `lookface` int(4) unsigned zerofill NOT NULL default '0',
  `length` tinyint(4) NOT NULL DEFAULT 0,
  `fat` tinyint(4) NOT NULL DEFAULT 0,
  `idxserver` int(4) NOT NULL default '-1',
  `mapid` int(4) unsigned zerofill NOT NULL default '0',
  `cellx` int(4) unsigned zerofill NOT NULL default '0',
  `celly` int(4) unsigned zerofill NOT NULL default '0',
  `task0` int(4) unsigned zerofill NOT NULL default '0',
  `task1` int(4) unsigned zerofill NOT NULL default '0',
  `task2` int(4) unsigned zerofill NOT NULL default '0',
  `task3` int(4) unsigned zerofill NOT NULL default '0',
  `task4` int(4) unsigned zerofill NOT NULL default '0',
  `task5` int(4) unsigned zerofill NOT NULL default '0',
  `task6` int(4) unsigned zerofill NOT NULL default '0',
  `task7` int(4) unsigned zerofill NOT NULL default '0',
  `data0` int(4) NOT NULL default '0',
  `data1` int(4) NOT NULL default '0',
  `data2` int(4) NOT NULL default '0',
  `data3` int(4) NOT NULL default '0',
  `datastr` char(15) binary NOT NULL default '无',
  `linkid` int(4) unsigned zerofill NOT NULL default '0',
  `life` int(4) unsigned zerofill NOT NULL default '0',
  `maxlife` int(4) unsigned zerofill NOT NULL default '0',
  `base` int(4) unsigned zerofill NOT NULL default '0',
  `sort` smallint(2) unsigned zerofill NOT NULL default '0',
  `itemid` int(4) unsigned zerofill NOT NULL default '0',
  `size_front` smallint(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `size_back` smallint(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `size_left` smallint(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `size_right` smallint(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `defence` smallint(2) unsigned zerofill NOT NULL default '0',
  `magic_def` smallint(2) unsigned zerofill NOT NULL default '0',
  PRIMARY KEY (`id`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_passway`;
CREATE TABLE `cq_passway` (
  `id` int(4) unsigned zerofill NOT NULL auto_increment,
  `mapid` int(4) unsigned zerofill NOT NULL default '0000',
  `passway_idx` int(4) unsigned zerofill NOT NULL default '0000',
  `passway_mapid` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `passway_mapportal` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  PRIMARY KEY (`id`),
  KEY `mapid` (`mapid`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_pet`;
CREATE TABLE `cq_pet` (
  `id` int(4) unsigned zerofill NOT NULL auto_increment,
  `ownerid` int(4) unsigned zerofill NOT NULL default '0000',
  `ownertype` tinyint(3) unsigned zerofill NOT NULL default '000',
  `generatorid` int(4) unsigned zerofill NOT NULL default '0000',
  `typeid` int(4) unsigned zerofill NOT NULL default '0000',
  `name` char(15) binary NOT NULL default '无',
  `life` smallint(2) unsigned zerofill NOT NULL default '0000',
  `mana` smallint(2) unsigned zerofill NOT NULL default '0000',
  `recordmap_id` int(4) unsigned NOT NULL default '0000',
  `recordx` smallint(2) unsigned NOT NULL default '0000',
  `recordy` smallint(2) unsigned NOT NULL default '0000',
  `data` int(4) unsigned NOT NULL default '0000',
  PRIMARY KEY (`id`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_point_allot`;
CREATE TABLE `cq_point_allot` (
  `id` int(4) unsigned zerofill NOT NULL auto_increment,
  `profession` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `level` int(4) unsigned zerofill NOT NULL default '0000',
  `force` int(4) unsigned zerofill NOT NULL default '0000',
  `dexterity` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `health` int(4) unsigned zerofill NOT NULL default '0000',
  `soul` int(4) unsigned zerofill NOT NULL default '0000',
  PRIMARY KEY (`id`),
  UNIQUE KEY `idx` (`profession`,`level`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_portal`;
CREATE TABLE `cq_portal` (
  `id` int(4) unsigned zerofill NOT NULL auto_increment,
  `mapid` int(4) unsigned zerofill NOT NULL default '0000',
  `portal_idx` int(4) unsigned zerofill NOT NULL default '0000',
  `portal_x` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `portal_y` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  PRIMARY KEY (`id`),
  KEY `mapid` (`mapid`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_rebirth`;
CREATE TABLE `cq_rebirth` (
  `id` int(4) unsigned zerofill NOT NULL,
  `need_prof` int(4) unsigned zerofill NOT NULL default '0000',
  `new_prof` int(4) unsigned zerofill NOT NULL default '0000',
  `need_level` int(4) unsigned zerofill NOT NULL default '0000',
  `new_level` int(4) unsigned zerofill NOT NULL default '0000',
  PRIMARY KEY (`id`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_region`;
CREATE TABLE `cq_region` (
  `id` int(4) unsigned zerofill NOT NULL auto_increment,
  `mapid` int(4) unsigned zerofill NOT NULL default '0000',
  `type` int(4) unsigned zerofill NOT NULL default '0000',
  `bound_x` int(4) unsigned zerofill NOT NULL default '0000',
  `bound_y` int(4) unsigned zerofill NOT NULL default '0000',
  `bound_cx` int(4) unsigned zerofill NOT NULL default '0000',
  `bound_cy` int(4) unsigned zerofill NOT NULL default '0000',
  `datastr` varchar(15) binary NOT NULL default '',
  `data0` int(4) unsigned zerofill NOT NULL default '0000',
  `data1` int(4) unsigned zerofill NOT NULL default '0000',
  `data2` int(4) unsigned zerofill NOT NULL default '0000',
  `data3` int(4) unsigned zerofill NOT NULL default '0000',
  PRIMARY KEY (`id`),
  KEY `mapid` (`mapid`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_synattr`;
CREATE TABLE `cq_synattr` (
  `id` int(4) unsigned zerofill NOT NULL,
  `syn_id` int(4) unsigned zerofill NOT NULL default '0000',
  `rank` int(4) unsigned zerofill NOT NULL default '0000',
  `proffer_money` int(4) unsigned NOT NULL DEFAULT 0,
  `TimeOnline` int(1) unsigned zerofill NOT NULL DEFAULT 0,
  `TimeDetected` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `proffer_inc` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `memberlevel` tinyint(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `title` int(4) unsigned zerofill NOT NULL default '0000',
  PRIMARY KEY (`id`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_syndicate`;
CREATE TABLE `cq_syndicate` (
  `id` int(4) unsigned zerofill NOT NULL auto_increment,
  `name` varchar(15) binary NOT NULL default '',
  `tenet` varchar(255) binary NOT NULL default '',
  `announce` varchar(255) binary NOT NULL default '',
  `member_title` varchar(15) binary NOT NULL default '弟子',
  `leader_id` int(4) unsigned zerofill NOT NULL default '0000',
  `leader_name` varchar(15) binary NOT NULL default '',
  `money` int(4) zerofill NOT NULL default '0000',
  `fealty_syn` int(4) unsigned zerofill NOT NULL default '0000',
  `del_flag` tinyint(1) unsigned zerofill NOT NULL default '0',
  `amount` int(4) unsigned zerofill NOT NULL default '0000',
  `enemy0` int(4) unsigned zerofill NOT NULL default '0000',
  `enemy1` int(4) unsigned zerofill NOT NULL default '0000',
  `enemy2` int(4) unsigned zerofill NOT NULL default '0000',
  `enemy3` int(4) unsigned zerofill NOT NULL default '0000',
  `enemy4` int(4) unsigned zerofill NOT NULL default '0000',
  `ally0` int(4) unsigned zerofill NOT NULL default '0000',
  `ally1` int(4) unsigned zerofill NOT NULL default '0000',
  `ally2` int(4) unsigned zerofill NOT NULL default '0000',
  `ally3` int(4) unsigned zerofill NOT NULL default '0000',
  `ally4` int(4) unsigned zerofill NOT NULL default '0000',
  `rank` tinyint(1) unsigned zerofill NOT NULL default '0',
  `saint` tinyint(1) unsigned zerofill NOT NULL default '0',
  `mantle` tinyint(1) unsigned zerofill NOT NULL default '0',
  `distime` int(4) unsigned zerofill NOT NULL default '0000',
  `repute` int(4) NOT NULL DEFAULT 0,
  `publish_time` int(4) NOT NULL DEFAULT 0,
  PRIMARY KEY (`id`),
  UNIQUE KEY `name` (`name`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_table`;
CREATE TABLE `cq_table` (
  `id` int(4) unsigned zerofill NOT NULL auto_increment,
  `npc_id` int(4) unsigned zerofill NOT NULL default '0000',
  `type` int(4) unsigned zerofill NOT NULL default '0000',
  `key_id` int(4) unsigned zerofill NOT NULL default '0000',
  `datastr` varchar(255) binary NOT NULL default '',
  `data0` int(4) unsigned zerofill NOT NULL default '0000',
  `data1` int(4) unsigned zerofill NOT NULL default '0000',
  `data2` int(4) unsigned zerofill NOT NULL default '0000',
  `data3` int(4) unsigned zerofill NOT NULL default '0000',
  PRIMARY KEY (`id`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_task`;
CREATE TABLE `cq_task` (
  `id` int(4) unsigned zerofill NOT NULL default '0000',
  `id_next` int(4) unsigned zerofill NOT NULL default '0000',
  `id_nextfail` int(4) unsigned zerofill NOT NULL default '0000',
  `itemname1` char(15) binary NOT NULL default '',
  `itemname2` char(15) binary NOT NULL default '',
  `money` int(4) unsigned NOT NULL default '0',
  `profession` int(4) unsigned NOT NULL default '0',
  `sex` int(4) unsigned NOT NULL default '0',
  `min_pk` int(4) NOT NULL default '0',
  `max_pk` int(4) NOT NULL default '0',
  `team` int(4) unsigned zerofill NOT NULL default '0',
  `metempsychosis` int(4) unsigned zerofill NOT NULL default '0',
  `query` tinyint(1) unsigned zerofill NOT NULL default '0',
  `marriage` tinyint(1) NOT NULL default '0',
  `client_active` tinyint(1) unsigned zerofill NOT NULL default '0',
  PRIMARY KEY (`id`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_taskdetail`;
CREATE TABLE `cq_taskdetail` (
  `id` int(4) unsigned zerofill NOT NULL AUTO_INCREMENT,
  `userid` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `taskid` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `taskphase` int(2) unsigned zerofill NOT NULL DEFAULT 00,
  `taskcompletenum` int(2) unsigned zerofill NOT NULL DEFAULT 00,
  `taskbegintime` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  PRIMARY KEY (`id`),
  KEY `userid` (`userid`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_track`;
CREATE TABLE `cq_track` (
  `id` int(4) unsigned zerofill NOT NULL AUTO_INCREMENT,
  `id_next` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `direction` tinyint(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `step` tinyint(4) unsigned zerofill NOT NULL DEFAULT 0001,
  `alt` tinyint(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `action` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `power` int(4) NOT NULL DEFAULT 0,
  `apply_ms` int(4) NOT NULL DEFAULT 0,
  PRIMARY KEY (`id`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_trap`;
CREATE TABLE `cq_trap` (
  `id` int(4) unsigned zerofill NOT NULL,
  `type` int(4) unsigned zerofill NOT NULL default '0000',
  `look` int(4) unsigned zerofill NOT NULL default '0000',
  `owner_id` int(4) unsigned zerofill NOT NULL default '0000',
  `map_id` int(4) unsigned zerofill NOT NULL default '0000',
  `pos_x` int(4) unsigned zerofill NOT NULL default '0000',
  `pos_y` int(4) unsigned zerofill NOT NULL default '0000',
  `data` int(4) unsigned zerofill NOT NULL default '0000',
  PRIMARY KEY (`id`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_traptype`;
CREATE TABLE `cq_traptype` (
  `id` int(4) unsigned zerofill NOT NULL,
  `sort` tinyint(3) unsigned zerofill NOT NULL default '0',
  `look` int(4) unsigned zerofill NOT NULL default '0000',
  `action_id` int(4) unsigned zerofill NOT NULL default '0000',
  `level` int(4) unsigned zerofill NOT NULL default '0000',
  `attack_max` int(4) unsigned zerofill NOT NULL default '0000',
  `attack_min` int(4) unsigned zerofill NOT NULL default '0000',
  `dexterity` int(4) unsigned zerofill NOT NULL default '0000',
  `attack_speed` int(4) unsigned zerofill NOT NULL default '1000',
  `active_times` int(4) unsigned zerofill NOT NULL default '0000',
  `magic_type` int(4) unsigned zerofill NOT NULL default '0000',
  `magic_hitrate` int(4) unsigned zerofill NOT NULL default '0100',
  `size` int(4) unsigned zerofill NOT NULL default '0000',
  `atk_mode` int(3) unsigned zerofill NOT NULL default '0001',
  PRIMARY KEY (`id`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_tutor`;
CREATE TABLE `cq_tutor` (
  `id` int(4) unsigned NOT NULL AUTO_INCREMENT,
  `user_id` int(4) unsigned NOT NULL DEFAULT 0,
  `user_name` varchar(32) NOT NULL DEFAULT '无',
  `tutor_id` int(4) unsigned NOT NULL DEFAULT 0,
  `tutor_name` varchar(32) NOT NULL DEFAULT '',
  PRIMARY KEY (`id`),
  KEY `idx_user_id` (`user_id`),
  KEY `idx_tutor_id` (`tutor_id`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_tutorexp`;
CREATE TABLE `cq_tutorexp` (
  `tutor_id` int(4) unsigned NOT NULL DEFAULT 0,
  `tutor_lev` tinyint(4) unsigned NOT NULL DEFAULT 0,
  `exp` bigint(4) NOT NULL DEFAULT 0,
  `tutor_exp` bigint(4) unsigned NOT NULL DEFAULT 0,
  PRIMARY KEY (`tutor_id`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_user`;
CREATE TABLE `cq_user` (
  `name` varchar(15) binary NOT NULL default '',
  `mate` varchar(15) binary NOT NULL default '',
  `lookface` int(4) unsigned NOT NULL default '0',
  `hair` smallint(2) unsigned NOT NULL default '0',
  `length` tinyint(4) NOT NULL DEFAULT 0,
  `fat` tinyint(4) NOT NULL DEFAULT 0,
  `money` int(4) unsigned NOT NULL default '0',
  `money_saved` int(4) unsigned NOT NULL default '0',
  `task_data` int(4) unsigned NOT NULL default '0',
  `level` tinyint(1) unsigned NOT NULL default '0',
  `exp` int(4) NOT NULL default '0',
  `force` smallint(2) unsigned NOT NULL default '0',
  `constitution` smallint(2) unsigned NOT NULL DEFAULT 0,
  `dexterity` smallint(2) unsigned NOT NULL DEFAULT 0,
  `Speed` smallint(2) unsigned NOT NULL default '0',
  `health` smallint(2) unsigned NOT NULL default '0',
  `soul` smallint(2) unsigned NOT NULL default '0',
  `additional_point` smallint(2) unsigned NOT NULL default '0',
  `auto_allot` tinyint(1) unsigned NOT NULL default '0',
  `life` smallint(2) unsigned NOT NULL default '0',
  `mana` smallint(2) unsigned NOT NULL default '0',
  `profession` tinyint(2) unsigned NOT NULL default '0',
  `potential` int(4) NOT NULL DEFAULT 0,
  `pk` smallint(2) NOT NULL default '0',
  `nobility` tinyint(1) unsigned NOT NULL default '0000',
  `medal` varchar(64) binary NOT NULL default '',
  `medal_select` tinyint(4) unsigned NOT NULL default '0',
  `metempsychosis` tinyint(1) unsigned NOT NULL default '0000',
  `syndicate_id` int(4) unsigned NOT NULL default '0000',
  `recordmap_id` int(4) unsigned NOT NULL default '0000',
  `recordx` smallint(2) unsigned NOT NULL default '0000',
  `recordy` smallint(2) unsigned NOT NULL default '0000',
  `account_id` int(4) unsigned NOT NULL default '0000',
  `id` int(4) unsigned NOT NULL auto_increment,
  `last_login` int(8) unsigned NOT NULL default '0',
  `account` varchar(15) NOT NULL DEFAULT '无',
  `password` varchar(15) NOT NULL DEFAULT '无',
  `task_mask` int(4) unsigned NOT NULL default '0000',
  `time_of_life` int(4) unsigned NOT NULL default '0000',
  `virtue` int(4) unsigned NOT NULL default '0000',
  `home_id` int(4) unsigned NOT NULL default '0000',
  `title` varchar(64) binary NOT NULL default '',
  `title_select` tinyint(4) unsigned NOT NULL default '0000',
  `lock_key` int(4) unsigned NOT NULL default '0000',
  `tutor_exp` int(4) NOT NULL DEFAULT 0,
  `tutor_level` tinyint(4) unsigned NOT NULL DEFAULT 0,
  `maxlife_percent` int(4) unsigned NOT NULL DEFAULT 1000,
  `mercenary_rank` tinyint(4) unsigned NOT NULL DEFAULT 0,
  `mercenary_exp` smallint(4) unsigned NOT NULL DEFAULT 0,
  `nobility_rank` tinyint(4) unsigned NOT NULL DEFAULT 0,
  `exploit` int(4) unsigned NOT NULL DEFAULT 0,
  PRIMARY KEY (`id`),
  UNIQUE KEY `index_account_id` (`account_id`),
  UNIQUE KEY `index_name` (`name`),
  KEY `index_level` (`level`)
) ENGINE=MyISAM AUTO_INCREMENT=1000001 DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_wanted`;
CREATE TABLE `cq_wanted` (
  `id` int(4) unsigned NOT NULL AUTO_INCREMENT,
  `target_name` varchar(16) DEFAULT NULL,
  `target_lev` tinyint(3) unsigned zerofill NOT NULL DEFAULT 000,
  `target_pro` tinyint(3) unsigned zerofill NOT NULL DEFAULT 000,
  `target_syn` int(4) unsigned zerofill NOT NULL DEFAULT 0000,
  `payer` varchar(16) DEFAULT NULL,
  `bounty` int(4) unsigned zerofill DEFAULT NULL,
  `order_time` int(4) unsigned zerofill DEFAULT NULL,
  `hunter` varchar(16) DEFAULT NULL,
  `finish_time` int(4) unsigned zerofill DEFAULT NULL,
  PRIMARY KEY (`id`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `cq_weapon_skill`;
CREATE TABLE `cq_weapon_skill` (
  `type` int(4) unsigned zerofill NOT NULL default '0000',
  `level` tinyint(2) unsigned zerofill NOT NULL default '0000',
  `exp` int(4) unsigned zerofill NOT NULL default '0000',
  `old_level` tinyint(2) unsigned zerofill NOT NULL default '0000',
  `owner_id` int(4) unsigned zerofill NOT NULL default '0000',
  `id` int(4) unsigned zerofill NOT NULL auto_increment,
  `unlearn` tinyint(1) unsigned zerofill NOT NULL default '0',
  PRIMARY KEY (`id`),
  KEY `owner_id` (`owner_id`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;
