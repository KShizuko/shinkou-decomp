SET SESSION sql_mode='';
DROP TABLE IF EXISTS `account`;
CREATE TABLE `account` (
  `id` int(4) unsigned zerofill NOT NULL  auto_increment,
  `name` char(32) binary NOT NULL,
  `sex` int(4) unsigned zerofill NOT NULL,
  `age` int(4) unsigned zerofill NOT NULL,
  `phone` char(16) binary NOT NULL,
  `email` char(128) binary NOT NULL,
  `address` char(128) binary NOT NULL,
  `idnumber` char(32) binary NOT NULL,
  `password` char(16) binary NOT NULL,
  `block` int(4) unsigned NOT NULL default '0',
  PRIMARY KEY (`id`),
  KEY `ix_name` (`name`)
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `logon`;
CREATE TABLE `logon` (
  `time_stamp` char(14) binary NOT NULL default '',
  `account` char(15) binary NOT NULL default '',
  `account_id` int(4) unsigned zerofill NOT NULL default '0000',
  `fee_type` int(4) unsigned zerofill NOT NULL default '0000',
  `server` char(15) binary NOT NULL default '',
  `authen` int(4) unsigned zerofill NOT NULL default '0000',
  `client_ip` char(15) binary NOT NULL default '',
  `fee_account` char(15) binary NOT NULL default '',
  `notify` char(15) binary NOT NULL default '',
  `rejoin` tinyint(1) unsigned zerofill NOT NULL default '0000'
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

DROP TABLE IF EXISTS `serial`;
CREATE TABLE `serial` (
  `time_stamp` char(14) binary NOT NULL default '',
  `account_id` int(4) unsigned zerofill NOT NULL default '0000',
  `serial` int(4) unsigned zerofill NOT NULL default '0000',
  `serial_str` varchar(15) binary NOT NULL default ''
) ENGINE=MyISAM DEFAULT CHARSET=latin1;

INSERT INTO `account` SET id=1, name='izanami', password='izanami', sex=0, age=0, phone='', email='', address='', idnumber='';
INSERT INTO `account` SET id=2, name='izanagi', password='izanagi', sex=0, age=0, phone='', email='', address='', idnumber='';
