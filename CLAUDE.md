@AGENTS.md

## Branch rule

Commit and push every change directly to the default branch of each repository: `main` for
AzerothCore_FTA, FTA-Build and COA-classes-FTA, `master` for mod-playerbots-FTA,
`coa` for mod-playerbots-COAFTA. Do not create
feature branches or pull requests.

## The From The Ashes repositories

- [AzerothCore_FTA](https://github.com/Brytenwally/AzerothCore_FTA) (`main`): the core (AzerothCore + NPCbots + Eluna + AIO + custom modules).
- [mod-playerbots-COAFTA](https://github.com/Brytenwally/mod-playerbots-COAFTA) (`coa`): SquidBots, playerbots for the CoA classes, built in `modules/mod-playerbots` of the core.
- [mod-playerbots-FTA](https://github.com/Brytenwally/mod-playerbots-FTA) (`master`): the first playerbots port (stock classes only), replaced by SquidBots in the builds.
- [COA-classes-FTA](https://github.com/Brytenwally/COA-classes-FTA) (`main`): the Conquest of Azeroth classes 12 to 32, built in `modules/mod-coa-classes`.
- [FTA-Build](https://github.com/Brytenwally/FTA-Build) (`main`): GitHub Actions that build all three together and publish releases.
- [azerothcore-wotlk-coa](https://github.com/Brytenwally/azerothcore-wotlk-coa): the CoA source, read-only (never push).

The full project notes (rules, class IDs, data pipeline, CI, the user's PC) are in COA-classes-FTA's
[CLAUDE.md](https://github.com/Brytenwally/COA-classes-FTA/blob/main/CLAUDE.md).

## Shared rules

- Never write secrets (DB passwords, tokens) into files, commits or output; `.bat` tools never store passwords.
- Never commit client files or game data; they stay on the user's PC.
- After starting a CI build, always keep checking it until it finishes, for up to 3 hours. If it fails, fix the
  errors, push the fixes and start a new build without asking first, unless the user says otherwise. Then report
  what happened: the result, the errors and the fixes.
- Keep `CLAUDE.md` up to date as a toolbox: after each successful step add what a future session needs (working
  commands, findings, pitfalls), without being asked, and correct what turned out wrong or old. The shared toolbox
  is the `CLAUDE.md` of COA-classes-FTA; keep here only what concerns this repository.

## This repository

- Adapted to the FTA core (cooldowns, playerbots database, startup crash in random bot creation fixed).
- Random bots stay on the stock classes (1 to 11); the CoA classes come later with mod-playerbots-COAFTA.

This rule replaces the `test-staging` / pull request rules in AGENTS.md for this fork.
