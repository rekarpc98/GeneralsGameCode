# Campaign generals: design

Target: Zero Hour only, offline, built from this fork. Status: on hold, not yet
approved; no implementation plan written.

## Intent

Let the player play the USA, China and GLA campaigns as any general of that faction, without
losing the missions' pacing. The player asked for missions that do not break.

## Goals

- Options screen has `[ ] Unlock campaign` and one general picker per faction.
- USA: USA, Air Force, Laser, Superweapon. China: China, Tank, Infantry, Nuke.
  GLA: GLA, Demolition, Toxin, Stealth.
- Unchecked: the campaign plays exactly as today. Default is unchecked.
- **Mission's own pace** (decided): whatever a mission locks or unlocks for a normal unit,
  building or power, it locks or unlocks for the general's version at the same moment.
- A general's own extra units and powers, which have no normal counterpart, follow the
  general's normal tech tree.
- Picking the vanilla faction is the unchanged campaign. Under mission pace nothing extra is
  unlocked for vanilla (this replaces the earlier "everything for vanilla too" request).

## Campaign+ (requested)

A second checkbox, `[ ] Campaign+`, under "Unlock campaign" and only usable while that is
checked. Default unchecked. It replaces mission pace with everything unlocked, for the chosen
faction or general, vanilla included.

Author's calls (check these):

- Every unit and building of the chosen faction or general can be built from mission start,
  ignoring the mission's locks. Normal build order still applies (a unit needs its factory).
- Every general power is already granted at mission start; nothing to earn or buy.
- Missions that give no base or forbid construction stay that way. Campaign+ unlocks what
  you can build, it does not hand out a base.
- Missions get much easier, and some may skip or trigger steps early. Only play-testing
  finds that; restarting with Campaign+ unchecked is the way out.
- It doubles the combinations to play (60 to 120).

## Rules settled by the author (check these)

- The general is read from the settings each time a mission starts or is restarted, so
  unchecking the box and restarting a broken mission plays it as normal. No need to restart
  the campaign. A loaded save is the exception: it keeps its general.
- If a mission cannot be finished without a unit, building or power the general lacks, the
  player gets the normal version of it in that mission only. Otherwise the general goes
  without.
- All generals ship together, labelled untested until played. USA is built and checked first.
- GLA mission 2: decided after checking whose the `GC_Slth_` units are; the player is asked
  if they turn out to be the player's.

## Non-goals

- Playing a campaign as a different faction.
- Changes to skirmish, Generals Challenge, training or multiplayer.
- New voice lines, cutscenes or briefings for generals.
- The base game (non Zero Hour) campaign.

## Anti-goals

- A mission that cannot be finished with a general and gives no way out.
- Any change in behaviour while the box is unchecked.
- EA game data files committed to the repository.

## Approaches

Choosing the general:

1. **Checkbox and pickers on the Options screen, added from code (chosen).** No game data
   files in the repo. Less pretty.
2. A popup when a campaign starts. Nicer, needs new window layouts.
3. `Options.ini` line only (the prototype). Least work, not what was asked.

Making missions work:

1. **Translate in the engine (chosen).** One rule: a general's version counts as, and is
   limited like, the normal object. Covers all missions with little per-mission work.
2. Edited copies of every mission map per general. Precise, but up to 45 maps to edit, and
   they are EA files.

## What the prototype proved

Branch `campaign-general-prototype` (uncommitted): swaps the player's faction template and
object names by prefix, and treats both as the same in script checks. The player finished USA
mission 1 as Air Force. Mission limits are not translated yet.

## Parts to build

1. **Settings.** Checkbox and three pickers, stored in `Options.ini`, replacing the
   prototype's `CampaignGeneral` line.
2. **Swap.** Extend the prototype to China (`Tank_`, `Infa_`, `Nuke_`) and GLA (`Demo_`,
   `Chem_`, `Slth_`). Objects with no general version stay normal.
3. **Limits.** Four kinds found in the mission files:
   - `Buildable = No/Yes` on objects in `map.ini`.
   - Script actions that change buildability or add/remove build buttons.
   - `map.ini` changes to a normal object's command set or modules (for example the capture
     ability or a mission-specific menu). Reviewed per mission; applied to the general's
     version where the player needs it.
   - Script limits and grants of promotion powers (sciences).
4. **Saves.** A saved mission keeps the general it was started with, whatever the settings
   say when it is loaded.

## Known risks

- GLA mission 2 already uses `GC_Slth_` GLA units. Whose they are is not yet checked; if they
  are the player's, this mission needs its own rule.
- Some missions may rely on a unit the general does not have or has in a weaker form.
- Some missions give little or no base, so a general changes little there.

## Verification

- A script checks every campaign mission against every general and lists restricted or
  granted names that have no general version.
- There are no automated game tests. Only the player's play-through proves a mission
  finishes. 1 of 60 mission/general combinations played so far.
- If a mission breaks, unchecking the box and restarting the mission plays it as normal.

## Left to the builder

Layout of the Options controls, where translation code lives, order of work.
