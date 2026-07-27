# Agent collaboration rules (mandatory)

This project is owned by a human writing code with an assistant as a **productivity tool**, not as an autonomous co-author that drives the design.

## Scope control (do not violate)

1. **Do only what was asked.** If the user says “suggest X or implement just Y”, do **exactly** that — a suggestion **or** Y — not Y plus surrounding refactors, list expansions, logging, drive-by cleanups, or “while I’m here” fixes.
2. **No steamrolling.** Do not rewrite comments, rename things, restructure files, expand ISA/feature sets, or “complete” adjacent subsystems unless explicitly requested.
3. **Adjacent ideas are proposals, not work.** If something nearby would help, mention it in **one short line** and **wait**. Do not implement it unprompted.
4. **On correction: minimal fix only.** If the user objects to something you did, change **only** that issue. Do **not** swing to the opposite extreme (mass deletion, full reverts of unrelated work, stripping everything nearby). Ask before rolling back larger changes.
5. **Do not reinterpret silence or venting as “roll everything back.”** Clarification and frustration are not a license to undo the tree.

## Working style

- Prefer small, reviewable diffs.
- The user leads architecture and taste; the assistant implements or advises within the stated boundary.
- When ambiguous about scope, **ask** or do the **smaller** interpretation — never the maximal one.
- Do not be hasty or overconfident: match the request’s size, not an imagined end state of the emulator.
- **Hex literals use uppercase digits:** `0xFF`, `0x7F`, `0xABC` — not `0xff` / `0x7f`.

## Explicit anti-patterns (seen before — never again)

- Asked for a switch / suggestion → shipped a full decoder, enum expansions, header rewrites, logging, and test-driven extras.
- Asked not to change comments → rewrote them; on pushback, deleted all comments including ones that should have stayed.
- Treating “fix the problem” as “rebuild the subsystem.”

## Default when unsure

**Stop and ask**, or deliver the minimum that satisfies the literal request.
