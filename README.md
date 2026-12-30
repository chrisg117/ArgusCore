# ArgusCore

<p align="center">
  <img src="assets/logo/ArgusCore.png" alt="ArgusCore" width="400"/>
</p>

**ArgusCore** is a WoW Legion 7.3.5 server emulator, forked from TrinityCore and maintained as a modern, stable, maintainable framework.

## Build Status

| Platform | Status |
|----------|--------|
| Linux (GCC) | [![Linux Build](../../actions/workflows/build-linux.yml/badge.svg)](../../actions/workflows/build-linux.yml) |
| Windows x64 | [![Windows Build](../../actions/workflows/build-windows.yml/badge.svg)](../../actions/workflows/build-windows.yml) |

## Development Status

What is playable on the `dev` branch. Counts only; details live in the specs.

**Class halls and artifact weapons**

Blizzlike halls and weapons follow recordings of the retail game. The others were built before we had any, and will all be redone.

| Class | Class hall | Artifact weapon | Blizzlike |
|-------|------------|-----------------|-----------|
| Death Knight | Acherus open, campaign through The King Rises | Frost (Blades of the Fallen Prince) | No, to be redone |
| Demon Hunter | Fel Hammer open, campaign slice 1 | Havoc (Twinblades of the Deceiver) | No, to be redone |
| Hunter | Trueshot Lodge open, through The Campaign Begins | Beast Mastery (Titanstrike) | No, to be redone |
| Mage | Hall of the Guardian open, through A Conjuror's Duty | Arcane (Aluneth), in-game pass open | Yes, from retail recordings |
| Paladin | Sanctum of Light open, through A Sound Plan | Retribution (Ashbringer) | No, to be redone |
| Priest | Netherlight Temple entry and mission table | Shadow (Xal'atath) | No, to be redone |
| Rogue | Hall of Shadows open, through Lethal Efficiency | Outlaw (The Dreadblades) | Yes, from retail recordings |
| Warlock | Dreadscar Rift, in progress | Destruction (Scepter of Sargeras), in progress | No, to be redone |
| Warrior | Skyhold open, through Thus Begins the War | Protection (Scale of the Earth-Warder) | No, to be redone |
| All other classes | None | None | - |

**Legion zone quests**

| Zone | Quests playable |
|------|-----------------|
| Stormwind and the Broken Shore (Alliance opening) | 5 |
| Demon Hunter starting zone (Mardum and the Vault of the Wardens) | 31 |
| Azsuna | 31 |
| Dalaran | 0 (city services only) |
| Val'sharah, Highmountain, Stormheim, Suramar | 0 |

**Raid bosses**

| Raid | Bosses playable |
|------|-----------------|
| Emerald Nightmare | 7 of 7 |
| Trial of Valor | 0 of 3 |
| The Nighthold | 0 of 10 |
| Tomb of Sargeras | 0 of 9 |
| Antorus, the Burning Throne | 0 of 11 |

**Dungeon bosses**

| Dungeon | Bosses playable |
|---------|-----------------|
| Eye of Azshara | 5 of 5 (Normal, Heroic, Mythic; trash; lead-in 38286) |
| Other Legion dungeons | 0 |

**Engine systems**

| System | Status |
|--------|--------|
| Legacy scaling (level 110 against Classic to Cataclysm creatures) | Landed, retail 6.0.2 to 7.3.5 level-gap table |
| Headless sessions (server-side test player) | Landed, login/logout and packet capture |
| Personal replacements (a static NPC swaps in place with one player's copy) | Landed, helper and `spell_summon_replace`; a kept-hidden original returns after its respawn time, by the clock |

## About

ArgusCore is a C++ server emulator for World of Warcraft patch 7.3.5 (Legion).

It is derived from the [TrinityCore](https://github.com/TrinityCore/TrinityCore) project, with a focus on:

- Long-term stability over fast iteration
- Incremental modernization of the codebase
- Maintainability and clean architecture
- Fully playable gameplay at every step

## Requirements

### Linux

| Dependency | Minimum Version |
|------------|----------------|
| CMake | 3.28 |
| GCC | 12 |
| OpenSSL | 3.0 |
| Boost | 1.74 |
| MySQL | 8.0.34 |
| MariaDB | 10.6.3 (alternative to MySQL) |

Install on Ubuntu 24.04:

```bash
sudo apt-get install cmake gcc-13 g++-13 ninja-build \
  libboost-all-dev libssl-dev libmysqlclient-dev \
  libreadline-dev zlib1g-dev
```

### Windows

| Dependency | Minimum Version |
|------------|----------------|
| CMake | 3.28 |
| Visual Studio | 2022 (MSVC 14.3+) |
| OpenSSL | 3.0 |
| Boost | 1.83 |
| MySQL | 8.0.34 |

Install via Chocolatey:

```powershell
choco install cmake openssl boost-msvc-14.3
```

MySQL connector: download the Windows ZIP from [dev.mysql.com](https://dev.mysql.com/downloads/mysql/) and set `MYSQL_ROOT_DIR` to the extracted folder.

## Building

**Linux:**

```bash
cmake -S . -B build -G Ninja \
  -DCMAKE_BUILD_TYPE=RelWithDebInfo \
  -DSCRIPTS=static -DTOOLS=ON -DSERVERS=ON

cmake --build build --parallel $(nproc)
```

**Windows:**

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 `
  -DSCRIPTS=static -DTOOLS=ON -DSERVERS=ON `
  -DMYSQL_ROOT_DIR="C:\mysql"

cmake --build build --config RelWithDebInfo --parallel 4
```

## Configuration

After building, copy the sample config files and edit them for your environment:

```
src/server/worldserver/worldserver.conf.dist  ->  worldserver.conf
src/server/bnetserver/bnetserver.conf.dist    ->  bnetserver.conf
```

Default database connection expects a MySQL/MariaDB user named `arguscore` with password `arguscore`.

## Reporting Issues

Open an issue via the [GitHub issue tracker](../../issues).

Before filing, check for existing issues to avoid duplicates. Include server logs, database version, and steps to reproduce.

## Contributing

Pull requests are welcome. Keep changes small and focused, one fix or feature per PR.

## Copyright

License: GPL 2.0, see [COPYING](COPYING).

ArgusCore is based on TrinityCore. Original TrinityCore copyright belongs to the TrinityCore developers (2008-present).

Some of this fork's content comes from other GPL projects, such as LegionCore. See [CREDITS.md](CREDITS.md).
