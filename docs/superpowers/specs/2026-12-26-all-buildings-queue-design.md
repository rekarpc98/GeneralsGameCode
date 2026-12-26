# Queue and cancel on every building of a type (approved)

## Why
Command all war factories (or barracks, and so on) without selecting them all.

## Behaviour
With one of your production buildings selected:

| Input | Result |
|---|---|
| Unit hotkey or click | One unit in the selected building (unchanged) |
| Shift + hotkey or click | Fills the selected building (unchanged) |
| Alt + hotkey or click | One unit in every building of that type |
| Alt + Shift + hotkey or click | Fills every building of that type |
| Delete | Cancels queued units in every building of that type, refunded |
| Alt + click on the ground | Sets the rally point of every building of that type |

- "That type": your finished buildings of the same kind as the selected one.
- Full buildings are skipped. Money, unit limits and power rules still apply.
- When money is short, buildings get one unit each in turn.
- Delete leaves upgrades alone. With no production building selected it does what
  it did before (remove beacon).
- No multi-selection, no settings screen. Single player only.

## Approaches
- Real multi-select: most complete; touches selection, command bar, production.
- All-buildings shortcut (chosen): small; you cannot pick a subset.
- Control groups only: still needs the production changes.

## Testing
Build and try in game; the project has no harness for this.
