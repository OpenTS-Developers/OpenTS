// @ts-check
import { open, readdir, writeFile } from 'node:fs/promises';
import { join, relative, sep } from 'node:path';
import { fileURLToPath } from 'node:url';
import { SEARCH_NAMES_FILE } from '../src/lib/search-names.mjs';
import { SEARCH_FILTERS } from '../src/lib/search-scopes.mjs';
import { UI } from '../src/i18n/en.mjs';

/** @typedef {import('../src/lib/search-names.mjs').NamedPage} NamedPage */

const HEAD_CHUNK = 16 * 1024;

/** @type {Record<string, string>} */
const ENTITIES = { amp: '&', lt: '<', gt: '>', quot: '"', apos: "'" };

/** @param {string} text */
const decode = (text) => text.replace(/&(?:#x([\da-f]+)|#(\d+)|([a-z]+));/gi, (whole, hex, decimal, name) => {
	if (hex) return String.fromCodePoint(Number.parseInt(hex, 16));
	if (decimal) return String.fromCodePoint(Number.parseInt(decimal, 10));
	return ENTITIES[name] ?? whole;
});

/** @param {string} path */
async function readHead(path) {
	const file = await open(path);
	try {
		let text = '';
		const buffer = Buffer.alloc(HEAD_CHUNK);
		const decoder = new TextDecoder();
		while (!text.includes('</head>')) {
			const { bytesRead } = await file.read(buffer, 0, HEAD_CHUNK);
			if (bytesRead === 0) break;
			text += decoder.decode(buffer.subarray(0, bytesRead), { stream: true });
		}
		return text.split('</head>', 1)[0];
	} finally {
		await file.close();
	}
}

/**
 * Leaves out what the title already says: the end of a change record's
 * description, and the stand-in for a setting without a summary.
 *
 * @param {string} description
 * @param {string} title
 */
function usefulDescription(description, title) {
	if (description === UI.key.pageDescription(title)) return '';
	return description.endsWith(`: ${title}`) ? description.slice(0, -title.length - 2) : description;
}

/**
 * Describes one built page, or returns undefined for a page that search leaves
 * out: a redirect carries no search scopes.
 *
 * @param {string} head
 * @param {string} route
 * @returns {NamedPage | undefined}
 */
export function namedPage(head, route) {
	/** @param {string} name */
	const filters = (name) => [...head.matchAll(/data-pagefind-filter="([^"]*)"/g)]
		.map((match) => decode(match[1]))
		.filter((value) => value.startsWith(`${name}:`))
		.map((value) => value.slice(name.length + 1));
	const views = filters(SEARCH_FILTERS.view);
	const rendered = head.match(/<title>(.*?)<\/title>/s)?.[1];
	if (views.length === 0 || rendered === undefined) return undefined;

	const title = decode(rendered).replace(/ \| [^|]*$/, '').trim();
	const settingPrefix = `${UI.noEffect.searchMeta}:`;
	const setting = [...head.matchAll(/data-pagefind-meta="([^"]*)"/g)]
		.map((match) => decode(match[1]))
		.find((value) => value.startsWith(settingPrefix))
		?.slice(settingPrefix.length);
	const description = decode(head.match(/<meta name="description" content="([^"]*)"/)?.[1] ?? '');
	return {
		title,
		route,
		description: usefulDescription(description, title),
		views,
		areas: filters(SEARCH_FILTERS.area),
		...(setting ? { setting } : {}),
	};
}

/** @param {string} directory @returns {Promise<NamedPage[]>} */
export async function collectNames(directory) {
	const entries = await readdir(directory, { recursive: true, withFileTypes: true });
	const files = entries
		.filter((entry) => entry.isFile() && entry.name === 'index.html')
		.map((entry) => join(entry.parentPath, entry.name))
		.sort();
	/** @type {NamedPage[]} */
	const pages = [];
	const batch = 64;
	for (let start = 0; start < files.length; start += batch) {
		const found = await Promise.all(files.slice(start, start + batch).map(async (file) => {
			const folder = relative(directory, file).split(sep).slice(0, -1).join('/');
			return namedPage(await readHead(file), folder ? `/${folder}/` : '/');
		}));
		pages.push(...found.filter((page) => page !== undefined));
	}
	return pages;
}

/** Writes the page names that the search dialog matches before full text. @returns {import('astro').AstroIntegration} */
export function searchNames() {
	return {
		name: 'manual-search-names',
		hooks: {
			async 'astro:build:done'({ dir, logger }) {
				const directory = fileURLToPath(dir);
				const pages = await collectNames(directory);
				await writeFile(join(directory, SEARCH_NAMES_FILE), JSON.stringify(pages));
				logger.info(`${pages.length} page names written to ${SEARCH_NAMES_FILE}`);
			},
		},
	};
}
