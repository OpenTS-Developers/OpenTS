import { cachedCollection } from './collections';
import type { KeyRecord } from './data';
import { withBase } from './paths';
import { sectionReferences, sharedSection } from './shared-section.mjs';

export interface SharedSection {
	anchor: string;
	href: string;
	page: string;
	title: string;
	html: string;
	/** The section is already shown in full further up the page. */
	repeated?: boolean;
}

/** The sections of system pages that a key file names, in their order. */
export async function sharedSections(
	record: KeyRecord,
	section: string | string[] | undefined,
): Promise<SharedSection[]> {
	const references = sectionReferences(section);
	if (!references.length) return [];
	const systems = await cachedCollection('systems');
	return references.map(({ reference, system, anchor }) => {
		const context = `${record.key}: section ${reference}`;
		const entry = systems.find((candidate) => candidate.id === system);
		if (!entry) throw new Error(`${context}: no such system page`);
		if (!entry.data.keys.includes(record.key)) throw new Error(`${context}: the page doesn't list the key`);
		const pageHref = withBase(`/systems/${system}/`);
		try {
			const { title, html } = sharedSection({
				html: entry.rendered?.html ?? '',
				anchor,
				key: record.key,
				keyHref: withBase(`/keys/${record.route_id}/`),
				pageHref,
			});
			return { anchor, href: `${pageHref}#${anchor}`, page: entry.data.title, title, html };
		} catch (error) {
			throw new Error(`${context}: ${(error as Error).message}`);
		}
	});
}

/** Marks every section after its first use, going through the lists in page order. */
export function markRepeated(lists: SharedSection[][]): void {
	const shown = new Set<string>();
	for (const section of lists.flat()) {
		section.repeated = shown.has(section.href);
		shown.add(section.href);
	}
}
