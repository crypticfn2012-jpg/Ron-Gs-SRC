# Ron
**Universal Gameserver for season 1 to season 14**
<BR>
Ron is a tournament-focused Fortnite server fork for OG hosting, late-game control, and custom playlist work.

## Ron Features

- **Arena solo late game**: tournament mode defaults to solo late-game rules.
- **Custom loot pool**: edit `Erbium/Erbium/Public/Configuration.h` or use the `Tournament` tab.
- **Tournament queue**: opens a queue, auto-starts at your configured player count, or lets the host start manually.
- **Custom zones**: configure zone centers/radius/timing in code or set a zone center from a live player in the GUI.
- **Host controls**: open/close queue, start match, advance rounds, reset tournament, and export scores.

## Configuration

- Main settings live in `Erbium/Erbium/Public/Configuration.h`.
- Build the `Ron` and `RonClient` projects from the solution.
- VS Code build tasks are included under Terminal > Run Build Task.
- Runtime controls are in the `Host` and `Tournament` tabs of the server GUI.

Original Erbium credit belongs to its upstream authors. Credit to Milxnor for parts of `Finders.cpp`.
