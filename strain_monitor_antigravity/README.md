# Strain Monitor — Antigravity Project

## Start here
1. Open this folder as the workspace in Google Antigravity.
2. Keep `AGENTS.md` and `PROJECT_SPEC.md` in the project root.
3. Ask Antigravity to read both files and begin with the "First task for Antigravity" in `PROJECT_SPEC.md`.
4. Do not upload firmware or power/re-wire hardware based on guessed pinouts.

## Files
- `AGENTS.md`: persistent workspace rules automatically discovered by Antigravity.
- `PROJECT_SPEC.md`: complete product requirements, known hardware, unresolved electrical questions, API contract, calibration, and acceptance criteria.
- `web/index.html`: add the previously generated dashboard HTML here when you copy it into this project.

## Important hardware note
The L05-05 label visible in the user's photo says differential input and +5V DC supply. Its IN+ and IN− are not established as outputs. Antigravity must identify a genuine output interface before connecting the L05-05 to ADS1115 or writing live acquisition firmware.

## Suggested first prompt for Antigravity
"Read `AGENTS.md` and `PROJECT_SPEC.md` completely. Inspect the workspace. Do not write final sensor-acquisition firmware yet. First create `docs/hardware-interface-decision.md` listing confirmed hardware facts, unresolved L05-05 output/interface questions, safe verification steps, and the minimum viable signal path. Ask me for any missing photos or measurements. Do not invent hardware details."
