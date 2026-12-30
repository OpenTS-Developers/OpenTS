# Manual agent instructions

These rules add to [`../AGENTS.md`](../AGENTS.md).

## Read first

- [README.md](README.md) for the folders and commands
- [AUTHORING.md](AUTHORING.md), [STYLE.md](STYLE.md), [WORDS.md](WORDS.md) and the section for your type of page in [PAGE-TYPES.md](PAGE-TYPES.md) before you change a page or a change note
- [MAINTAINING.md](MAINTAINING.md) before you change the tools, schemas, generated data, addresses or publishing

## Rules

- Check every statement about the game in the source code. Other pages aren't evidence, because the manual only describes the code. If you can't check something, write less or leave it out. If you tested something in the game, say so in your report.
- Follow the style guide in the text of the frontmatter too.
- Write each fact on one page. Don't repeat in the text what the site shows from the data.
- Don't mention the generated data, the tools or how a page was made on the pages themselves.
- Never edit `data/ini-keys.yaml`, `data/scripting.yaml` or `data/commands.yaml` by hand, and don't write scripts of your own for what `python manual/tools/manage.py` does.
- Change schemas, the other files in `data/` and the checks only if the task needs it, such as for a new command line option or a removed key. Never do it only to get rid of an error.
- Addresses of pages must keep working. If you move or remove a page, follow [Public routes](MAINTAINING.md#public-routes). Never change an address just because you changed a title or a file name.
- Write change notes as [Lifecycle records](AUTHORING.md#lifecycle-records) says, and keep them short. Details belong on the pages.

[Workflow](AUTHORING.md#workflow) has the steps. At the end, look through your changes for generated files that changed without a reason, changed addresses, temporary files and anything that doesn't belong to the task. Report what you ran and what you didn't.
