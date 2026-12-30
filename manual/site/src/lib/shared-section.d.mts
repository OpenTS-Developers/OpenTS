export function sectionReferences(
	section: string | string[] | undefined,
): Array<{ reference: string; system: string; anchor: string }>;

export function sharedSection(options: {
	html: string;
	anchor: string;
	key: string;
	keyHref: string;
	pageHref: string;
}): { title: string; html: string };
