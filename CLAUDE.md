# Claude Code instructions

The rules for all agents are in the `AGENTS.md` files. Claude Code loads them here, so don't repeat them in this file.

@AGENTS.md
@code/AGENTS.md
@manual/AGENTS.md

## Writing-rule hook

`.claude/settings.json` runs `.agents/hooks/style-rules.py`, which reminds you of the rules for text and comments. It never blocks anything:

- After you edit a Markdown file, it shows "Writing prose" from `AGENTS.md`. For manual pages and change notes, it points to `manual/STYLE.md` instead. Nothing is shown for `docs/legacy/`.
- After you edit comments in C or C++ files under `code/`, it shows "Comments" from `code/AGENTS.md`, and lists mistakes that a script can find.
- Subagents get both when they start. You get them again after the conversation was compacted.
- At the end of a turn, or when a subagent stops, it compares the worktree with its state at the start of the session. It tells the user about new mistakes in comments and, once per session, which Markdown files and source comments changed. This includes changes made by scripts or shell commands, but also those of other sessions or an editor in the same folder.

Codex uses the same script with `.codex/hooks.json`, but without the comparison at the end of a turn.

## Skills

The skills are in `.agents/skills/`, where Codex reads them. Claude Code only reads `.claude/skills/`, so each skill has a short file there with the same `name` and `description` that points to the real one. If you change one of these two fields, change it in both files.
