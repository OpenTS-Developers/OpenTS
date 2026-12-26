// @ts-check

/**
 * One page the search dialog can match by name.
 *
 * @typedef {{
 *   title: string,
 *   route: string,
 *   description: string,
 *   views: string[],
 *   areas: string[],
 *   setting?: string,
 * }} NamedPage
 */

/** @typedef {NamedPage & { titleKey: string, words: string[], wordKeys: string[], slugKey: string, labelKeys: string[] }} IndexedPage */
/** @typedef {{ page: IndexedPage, tier: number, order: number, setting: boolean, literal: boolean, wholeWord: boolean }} Match */

/** Written into the build output beside the pages it lists. */
export const SEARCH_NAMES_FILE = 'search-names.json';

/** Shared by the dialog and the artifact check, so both see the same order. */
export const TEXT_RANKING = Object.freeze({
	pageLength: 0.1,
	termFrequency: 0.1,
	termSaturation: 2,
	termSimilarity: 9,
	metaWeights: { title: 5 },
});

const TIER = Object.freeze({
	exact: 0,
	identifier: 1,
	start: 2,
	word: 3,
	tokens: 4,
	inside: 5,
});

/** @param {string} text */
const fold = (text) => text.normalize('NFKD').replace(/\p{M}/gu, '').toLowerCase();

/** @param {string} text */
const compact = (text) => fold(text).replace(/[^\p{L}\p{N}]+/gu, '');

/** Splits BurstDelay0 into Burst, Delay and 0. @param {string} text */
const nameWords = (text) => text
	.replace(/([\p{Ll}\p{N}])(\p{Lu})/gu, '$1 $2')
	.replace(/(\p{Lu})(\p{Lu}\p{Ll})/gu, '$1 $2')
	.replace(/(\p{L})(\p{N})/gu, '$1 $2')
	.split(/[^\p{L}\p{N}]+/u)
	.map(compact)
	.filter(Boolean);

/** @param {string} text */
const queryWords = (text) => text.split(/[^\p{L}\p{N}]+/u).map(compact).filter(Boolean);

/** @param {string} excerpt */
const markedWords = (excerpt) => [...excerpt.matchAll(/<mark>(.*?)<\/mark>/gs)]
	.flatMap((match) => [...suffixes(nameWords(match[1])), compact(match[1])]);

/** Each entry is the rest of the name from one word on. @param {string[]} words */
const suffixes = (words) => words.map((_, index) => words.slice(index).join(''));

/** Drops a common English ending, so cloaking and cloaks compare equal. @param {string} word */
export const stem = (word) => word.replace(/^(.{3,}?)(?:ings?|ers?|e[ds]|s|e)$/u, '$1');

const FILLER = new Set(`a an and any are as at be by can cant could did do does doesnt dont for from had has have how i
	if in into is isnt it its me my of on or our should so some than that the their them then there these they this those
	to too was we what when where which who why will with wont would you your`.split(/\s+/));

/**
 * Removes words such as "how do I" that every page contains. A quoted phrase,
 * or text made only of such words, stays as it is.
 *
 * @param {string} text
 */
export function withoutFiller(text) {
	if (/^\s*".+"\s*$/.test(text)) return text;
	return text.split(/\s+/).filter((word) => !FILLER.has(compact(word))).join(' ') || text;
}

/** @param {NamedPage[]} pages @returns {IndexedPage[]} */
export function indexNames(pages) {
	return pages.map((page) => {
		const words = nameWords(page.title);
		return {
			...page,
			titleKey: compact(page.title),
			words,
			wordKeys: suffixes(words),
			slugKey: compact(page.route.split('/').filter(Boolean).at(-1) ?? ''),
			labelKeys: [...page.views, ...page.areas].flatMap(nameWords),
		};
	});
}

/** @param {IndexedPage} page @param {string} query @param {string[]} tokens */
function tierOf(page, query, tokens) {
	if (page.titleKey === query) return TIER.exact;
	if (page.slugKey === query || page.titleKey === `${query}s`) return TIER.identifier;
	if (page.titleKey.startsWith(query)) return TIER.start;
	if (page.wordKeys.some((key) => key.startsWith(query))) return TIER.word;
	if (tokens.length > 1) {
		let named = 0;
		const every = tokens.every((token) => {
			// Action 8 must not reach action 87, nor one letter every name with such a word.
			const whole = token.length === 1 || /^\d+$/.test(token);
			const found = whole
				? page.words.includes(token)
				: page.wordKeys.some((key) => key.startsWith(token));
			if (found) {
				named += 1;
				return true;
			}
			return page.labelKeys.some((key) => (whole ? key === token : key.startsWith(token)));
		});
		if (every && named > 0) return TIER.tokens;
	}
	if (query.length >= 3 && page.words.some((word) => word.includes(query))) return TIER.inside;
	return undefined;
}

/** Edit distance with adjacent swaps, or limit + 1 once it is exceeded. @param {string} left @param {string} right @param {number} limit */
function distance(left, right, limit) {
	if (Math.abs(left.length - right.length) > limit) return limit + 1;
	/** @type {number[]} */
	let before = [];
	let previous = Array.from({ length: right.length + 1 }, (_, index) => index);
	for (let row = 1; row <= left.length; row += 1) {
		const current = [row];
		for (let column = 1; column <= right.length; column += 1) {
			const same = left[row - 1] === right[column - 1];
			let cost = Math.min(previous[column] + 1, current[column - 1] + 1, previous[column - 1] + (same ? 0 : 1));
			if (row > 1 && column > 1 && left[row - 1] === right[column - 2] && left[row - 2] === right[column - 1]) {
				cost = Math.min(cost, before[column - 2] + 1);
			}
			current.push(cost);
		}
		if (Math.min(...current) > limit) return limit + 1;
		before = previous;
		previous = current;
	}
	return previous[right.length];
}

/**
 * Tells a single change record from the change index and the release pages.
 *
 * @param {string} route
 */
export const isChangeRecord = (route) => /^\/changes\/(?!(?:[\d.]+\/)?$)/.test(route);

/**
 * Returns the key of a pasted line such as Burst=2, or the text itself when a
 * page title contains the equals sign.
 *
 * @param {IndexedPage[]} pages
 * @param {string} text
 */
export function searchedName(pages, text) {
	const whole = compact(text);
	if (pages.some((page) => page.titleKey === whole)) return text;
	return text.replace(/=.*$/s, '').trim() || text;
}

/**
 * Finds pages whose name matches the query, best first. A reader looking for a
 * topic sees its feature page before the settings that share its name. Change
 * records appear only for an exact title or when the filter selects them. A
 * pasted assignment such as Burst=2 prefers the setting over other pages.
 *
 * `close` is set when nothing matched and the pages are near misspellings.
 *
 * @param {IndexedPage[]} pages
 * @param {string} text
 * @param {{ view?: string, topicViews?: readonly string[], historyView?: string }} [options]
 * @returns {{ pages: IndexedPage[], close: boolean }}
 */
export function matchNames(pages, text, options = {}) {
	const name = searchedName(pages, text);
	const assignment = text.includes('=') && name !== text;
	const found = matchName(pages, name, assignment, options);
	const words = withoutFiller(name);
	return words === name || (found.pages.length > 0 && !found.close) ? found : matchName(pages, words, assignment, options);
}

/**
 * @param {IndexedPage[]} pages
 * @param {string} name
 * @param {boolean} assignment
 * @param {{ view?: string, topicViews?: readonly string[], historyView?: string }} options
 * @returns {{ pages: IndexedPage[], close: boolean }}
 */
function matchName(pages, name, assignment, { view, topicViews = [], historyView }) {
	const typed = fold(name.trim());
	const query = compact(name);
	if (!query) return { pages: [], close: false };
	const tokens = queryWords(name);
	const candidates = view ? pages.filter((page) => page.views.includes(view)) : pages;

	/** @type {Match[]} */
	const matches = [];
	for (const page of candidates) {
		const tier = tierOf(page, query, tokens);
		if (tier === undefined) continue;
		const history = isChangeRecord(page.route);
		if (history && tier !== TIER.exact && view !== historyView) continue;
		const topic = page.views.some((candidate) => topicViews.includes(candidate));
		matches.push({
			page,
			tier,
			order: history ? 2 : topic ? 0 : 1,
			setting: assignment && page.route.startsWith('/keys/'),
			literal: fold(page.title) === typed,
			wholeWord: page.wordKeys.some((key, index) => page.wordKeys[0] === query + key && index > 0),
		});
	}
	if (matches.length > 0) {
		matches.sort((left, right) => left.tier - right.tier
			|| Number(right.setting) - Number(left.setting)
			|| Number(right.literal) - Number(left.literal)
			|| left.order - right.order
			|| Number(right.wholeWord) - Number(left.wholeWord)
			|| left.page.titleKey.length - right.page.titleKey.length
			|| left.page.title.localeCompare(right.page.title, 'en', { numeric: true }));
		return { pages: matches.map((match) => match.page), close: false };
	}

	if (query.length < 4) return { pages: [], close: false };
	const limit = query.length < 8 ? 1 : 2;
	const near = candidates
		.filter((page) => view === historyView || !isChangeRecord(page.route))
		.map((page) => {
			const title = distance(query, page.titleKey, limit);
			const word = Math.min(...page.words.map((candidate) => distance(query, candidate, limit)));
			return { page, title, cost: Math.min(title, word), topic: page.views.some((candidate) => topicViews.includes(candidate)) };
		})
		.filter(({ cost }) => cost <= limit)
		.sort((left, right) => left.cost - right.cost
			|| left.title - right.title
			|| Number(right.topic) - Number(left.topic)
			|| left.page.titleKey.length - right.page.titleKey.length)
		.slice(0, 3);
	return { pages: near.map(({ page }) => page), close: near.length > 0 };
}

/**
 * Pagefind falls back to ever shorter prefixes, down to one letter, when a word
 * is not in the manual. Returns false when an excerpt marks only such matches.
 *
 * @param {string} excerpt
 * @param {string} text
 */
export function matchesText(excerpt, text) {
	const marked = markedWords(excerpt);
	return marked.length === 0
		|| queryWords(text).some((token) => marked.some((word) => word.startsWith(token.slice(0, 3))));
}

/**
 * Tells a page that contains a word of the query from one that only holds a
 * similar word, so a spelling suggestion never displaces a real answer.
 *
 * @param {string} excerpt
 * @param {string} text
 */
export function containsWord(excerpt, text) {
	const marked = markedWords(excerpt);
	return queryWords(text).some((token) => token.length >= 2
		&& marked.some((word) => word.startsWith(token) || stem(word) === stem(token)));
}

/**
 * Orders the pages that contain at least two of the query's words, or one when
 * no page has two. Each list holds the results for one word; a rare word counts
 * more than a common one.
 *
 * @template {{ id: string, score: number }} Result
 * @param {Result[][]} lists
 * @param {{ id: string }[]} listed pages that are already shown
 * @returns {Result[]}
 */
export function rankPartial(lists, listed) {
	const skip = new Set(listed.map(({ id }) => id));
	const total = new Set(lists.flat().map(({ id }) => id)).size;
	/** @type {Map<string, { result: Result, best: number, sum: number, words: number }>} */
	const pages = new Map();
	for (const list of lists) {
		const top = Math.max(...list.map(({ score }) => score));
		for (const result of list) {
			if (skip.has(result.id)) continue;
			const value = Math.log(1 + total / list.length) * (0.4 + (top > 0 ? 0.6 * result.score / top : 0));
			const entry = pages.get(result.id) ?? { result, best: 0, sum: 0, words: 0 };
			if (value > entry.best) Object.assign(entry, { result, best: value });
			entry.sum += value;
			entry.words += 1;
			pages.set(result.id, entry);
		}
	}
	const ranked = [...pages.values()];
	const several = ranked.filter(({ words }) => words > 1);
	return (several.length > 0 ? several : ranked)
		.sort((left, right) => right.sum - left.sum)
		.map(({ result }) => result);
}

/**
 * Removes the heading that Pagefind puts at the start of an excerpt, because
 * the result row already shows it.
 *
 * @param {string} excerpt
 * @param {string} heading
 */
export function withoutHeading(excerpt, heading) {
	const tag = '(?:</?mark>)*';
	const letters = [...heading.replace(/</g, '&lt;').replace(/>/g, '&gt;')]
		.map((letter) => letter.replace(/[\\^$.*+?()[\]{}|/]/g, '\\$&'));
	return excerpt.replace(new RegExp(`^${tag}${letters.join(tag)}${tag}\\.${tag}\\s+(?=\\S)`, 'u'), '');
}
