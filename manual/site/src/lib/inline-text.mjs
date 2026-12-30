const INLINE = /`([^`]+)`|\[((?:`[^`]+`|[^\]`])+)\]\(([^()\s]+)\)/g;

/** Splits a frontmatter text into plain text, inline code and links. */
export function inlineParts(text) {
	const parts = [];
	let end = 0;
	for (const match of text.matchAll(INLINE)) {
		if (match.index > end) parts.push({ kind: 'text', text: text.slice(end, match.index) });
		parts.push(match[1] !== undefined
			? { kind: 'code', text: match[1] }
			: { kind: 'link', text: match[2], href: match[3] });
		end = match.index + match[0].length;
	}
	if (end < text.length) parts.push({ kind: 'text', text: text.slice(end) });
	return parts;
}
