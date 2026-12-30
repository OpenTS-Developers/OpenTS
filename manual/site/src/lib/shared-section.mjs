const HEADING = /<div class="sl-heading-wrapper level-h[23]"><h[23] id="([^"]+)">([\s\S]*?)<\/h[23]>[\s\S]*?<\/div>/g;
const CODE_LINE = /<div class="ec-line([^"]*)">(<div class="code">[\s\S]*?<\/div>)<\/div>/g;
const CODE_ASSETS = /<div class="expressive-code">((?:<link\b[^>]*>|<script\b[^>]*><\/script>)+)/;
const CODE_BLOCK = '<div class="expressive-code">';

// Numbered copies of an animation of a building, such as ActiveAnimTwoX.
const NUMBERED = /^((?:Active|Special)Anim)(?:Two|Three|Four)/;

const plain = (html) => html.replace(/<[^>]*>/g, '');
const literal = (text) => text.replace(/[.*+?^${}()|[\]\\]/g, '\\$&');

/** `section:` of a key file as a list of system pages and headings. */
export function sectionReferences(section) {
	return [section ?? []].flat().map((reference) => {
		const [system, anchor] = reference.split('#');
		return { reference, system, anchor };
	});
}

/**
 * The part of a rendered system page from one heading to the next, for the page
 * of a key that is set there. The key is marked, and links to its own page are
 * removed. On the page of a numbered copy, the line of the first animation is
 * marked if the copy has none. Throws if the heading doesn't exist or its text
 * has no such line.
 */
export function sharedSection({ html, anchor, key, keyHref, pageHref }) {
	const headings = [...html.matchAll(HEADING)];
	const index = headings.findIndex((heading) => heading[1] === anchor);
	if (index < 0) throw new Error(`no heading #${anchor}`);
	let body = html.slice(headings[index].index + headings[index][0].length, headings[index + 1]?.index);

	const sets = (code, name) => plain(code).trimStart().startsWith(`${name}=`);
	const own = [...body.matchAll(CODE_LINE)].some((line) => sets(line[2], key));
	const marked = own ? key : key.replace(NUMBERED, '$1');
	let lines = 0;
	body = body.replace(CODE_LINE, (line, classes, code) => {
		if (!sets(code, marked)) return line;
		lines += 1;
		return `<div class="ec-line${classes} ots-this-key">${code}</div>`;
	});
	if (!lines) throw new Error(`no line sets ${key} under #${anchor}`);

	const name = literal(key);
	body = body
		.replace(new RegExp(`<a href="${literal(keyHref)}(?:#[^"]*)?">(<code>[^<]*</code>)</a>`, 'g'), '$1')
		.replace(new RegExp(`<code>(${name}(?:=[^<]*)?)</code>`, 'g'), '<code class="ots-this-key">$1</code>')
		.replace(/href="#/g, `href="${pageHref}#`);

	// Only the first code block of a page loads the styles of all of them.
	const assets = CODE_ASSETS.exec(html)?.[1];
	if (assets && !CODE_ASSETS.test(body)) body = body.replace(CODE_BLOCK, CODE_BLOCK + assets);

	return { title: plain(headings[index][2]), html: body.trim() };
}
