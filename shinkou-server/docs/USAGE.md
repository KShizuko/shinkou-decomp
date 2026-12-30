# Using the three servers

How to read the servers' windows and how to operate them, once they are set up.

## 1. Game masters

The **character's name** decides; there is no flag in the database.

- **GM**: the name contains `[GM]` or `[PM]`. **PM**, the higher rank: the name contains `[PM]`.
- To make one: create the character, leave the game, then `UPDATE cq_user SET name='Somebody[PM]' WHERE name='Somebody';`. The whole name has at most 15 characters.
- Everything a game master says, commands included, is written to the `gmlog` folder. The folder must be there: the server does not make it.
- A PM also sees the scripts' steps as lines in the chat.

## 2. The windows

**MsgServer.** The state of its threads and of the players online, and messages. The line at the bottom with **Talk** is the console (section 3), not chat.
**Close** stops the server; it does not warn the players.

**NpcServer.** Its monsters and its messages. **Do not press "no use", nor Enter in this window:** that button ends the program at once.

**AccountServer.** The game servers' state, logins, players online, and messages. In the window menu, "About" has the button **Allow login**: it ends a login
wait early (`ENABLELOGINDELAY`; it is 0 here, so there is none).

Logs are written to `syslog` in each server's folder.

## 3. The MsgServer console

| command | what it does |
|---|---|
| `broadcast <text>` | a message to every player |
| `shutdown` | only **announces** the shutdown to the players; it stops nothing |
| `kickoutall` | disconnects every player and closes the server for players until it is started again; it does not ask |
| `restartserver` | after `kickoutall`: the server starts again |
| `restartwindows` | after `kickoutall`: **restarts the computer** |
| `setmaxplayer <n>` | the most players, until the next start |
| `kickoutcheat <n>` | which kinds of cheating disconnect a player (a bit mask), until the next start |

## 4. In-game commands

Typed in the chat, starting with `/`. Upper and lower case do not matter. With missing numbers most commands do nothing and say nothing. A dash means everyone.

| command | rank | does |
|---|---|---|
| `/chgmap <map> <x> <y>` | GM | go to a map, e.g. `/chgmap 1000 580 816` (Aldica) |
| `/fly <x> <y>` | GM | go to a place on this map |
| `/find <name>` | GM | go to a player |
| `/pos` | - | your coordinates |
| `/mapdata <x> <y>` | GM | the data of a map cell |
| `/player all`, `/player map` | accounts 1 to 100 | players online; players on this map |
| `/awarditem <item>` | PM | one item, by its number in `cq_itemtype` |
| `/awarditem <item> <plus> [luck] [bonus] [magic]` | PM | a piece of equipment with extras, below |
| `/awarditem <item> <amount>` | PM | 1 to 40 of anything else |
| `/awardmoney <n>` | PM | gold |
| `/uplev <n>` | PM | add levels |
| `/pro <n>` | PM | change the profession (a wrong number breaks the character) |
| `/superman` | PM | 500 more of each attribute |
| `/life [n]`, `/mana` | GM | life (full, or n); full mana |
| `/sp <n>` | PM | stamina |
| `/xp [n]`, `/fullxp` | PM, GM | the XP bar, up to 100 |
| `/awardmagic <skill> <level>` | PM | learn a skill, by its type in `cq_magictype` |
| `/awardwskill <type> <level>` | PM | a weapon skill |
| `/attach <state> <power> <seconds> <times>` | PM | put a state on yourself |
| `/statuslist` | PM | your active states |
| `/kickout <name>` | GM | disconnect a player |
| `/kickoutall` | GM | **stops the server for everyone**, as the console's |
| `/setmaxplayer <n>`, `/kickoutcheat <n>` | PM | as the console's |
| `/千里传音 <word>` | GM | one word to everyone |
| `/查询 <name>` | - | the contribution of a member of your legion |
| `/奖品` | - | claim a waiting bonus of your account |
| `/showaction` | GM | show the scripts' steps, or stop showing them |
| `/reloadaction <id>` | GM | read one script (`cq_action`) again |
| `/reloadaction 0`, `/reloadmagictype` | PM | read all scripts, or the skill table, again |

To find numbers: `SELECT id, name FROM cq_itemtype WHERE name LIKE '%Helmet%';`

**`/awarditem` with extras.** Values from the left; leave off what you do not need, write 0 to skip one. A wrong value is answered with what is allowed.

| value | allowed | meaning |
|---|---|---|
| item | any grade's number | the plus chooses the grade, whatever the last digit |
| plus | 0 to 8 | +0 to +8 |
| luck | 0 to 5 | the luck |
| bonus | 0 to 60 | added to the greatest attack of a weapon, ring or boots, to the defense of the rest |
| magic | 0 or 1 | 1: the bonus counts for magic attack or magic defense |

Example: `/awarditem 410011 8 5 60` gives a Scimitar +8 with luck 5 and a bonus of 60.

## 5. Starting and stopping

Start MariaDB, then `AccountServer.exe`, `MsgServer.exe` and `NpcServer.exe`, each from its own folder. The monsters fill their fields within some five minutes.
Stop them in the reverse order. With players online:

1. Console: `broadcast` a warning, and wait.
2. Console: `kickoutall`.
3. Close NpcServer, then MsgServer (let it finish), then AccountServer.

## 6. Take care

- `/reloadaction 0` and `/reloadmagictype` can crash a running server: only without players.
- Item, money and level commands change the database at once, and nothing undoes them.
- A game master's name is all it takes: give `[PM]` only to people you trust with the server.
- Port 9865, between the servers, and the database must stay closed to the outside.

## 7. Accounts

There is no registration: an account is a row in the AccountServer's database (`DATABASENAME` in its `config.ini`), a name and a password of 1 to 15 plain
characters. The password stands in the table as it is typed: use none that is used anywhere else. An account has one character.

```sql
INSERT INTO account SET name='somebody', password='secret', sex=0, age=0, phone='', email='', address='', idnumber='';
```

To shut an account out: `UPDATE account SET block=1 WHERE name='somebody';`, and 0 to let it in again.
