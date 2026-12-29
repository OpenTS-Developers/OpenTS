/*
 * Public reference taxonomy. Generated evidence is grouped into useful views,
 * while every setting retains one canonical /keys/<route-id>/ page.
 */

import {
	isImageSection,
	isLiteralSection,
	requireSectionSelector,
	sectionSelectorKey,
	sectionSelectorLabel,
	sectionSelectorSlug,
} from './section-selector.mjs';

export const REFERENCE_PAGES = {
	rules: {
		title: 'Rules',
		files: ['rules.ini'],
		blurb: 'The settings in rules.ini and firestrm.ini, sorted by type and section.',
	},
	art: {
		title: 'Art',
		files: ['art.ini'],
		blurb: 'The settings in art.ini, sorted by type.',
	},
	other: {
		title: 'Other INI files',
		files: ['sun.ini', 'theme01.ini', 'battle.ini', 'sound01.ini', 'ion.ini'],
		blurb: 'The settings in the files for options, campaigns, sounds, music, and ion storms on random maps.',
	},
};

export const OTHER_INI_FILES = [
	{
		id: 'sun',
		label: 'SUN.INI',
		title: 'Options file',
		sourceFiles: ['sun.ini'],
		purpose: 'Options of the player, such as graphics, sound and multiplayer.',
		loadBehavior: 'The game reads this file when it starts, and saves the options of the player in it.',
		groupOrder: ['options', 'video', 'audio', 'network', 'multiplayer', 'serialdefaults'],
	},
	{
		id: 'campaigns',
		label: 'BATTLE*.INI',
		title: 'Campaign definitions',
		sourceFiles: ['battle.ini'],
		purpose: 'The campaigns, with their first mission and last movie.',
		loadBehavior: 'The game reads all files whose names start with BATTLE, and BATTLEFS.INI last.',
		sectionGroup: { slug: 'campaign', title: 'Campaign sections' },
	},
	{
		id: 'sounds',
		label: 'SOUND.INI / SOUND01.INI',
		title: 'Sound effects',
		sourceFiles: ['sound01.ini'],
		literalSlugs: { general: 'sound-general' },
		purpose: 'How loud each sound is and when it is played.',
		loadBehavior: 'The game reads SOUND.INI and then SOUND01.INI, even without Firestorm. If both have the same setting, the one in SOUND01.INI is used.',
		sectionGroup: { slug: 'sounds', title: 'Sound sections' },
	},
	{
		id: 'themes',
		label: 'THEME.INI + THEME01.INI',
		title: 'Music tracks',
		sourceFiles: ['theme01.ini'],
		purpose: 'The music tracks, with their titles and the sides that can hear them.',
		loadBehavior: 'The game reads THEME.INI and then THEME01.INI, even without Firestorm. If both have the same setting, the one in THEME01.INI is used.',
		sectionGroup: { slug: 'themes', title: 'Theme sections' },
	},
	{
		id: 'ion',
		label: 'ION.INI',
		title: 'Ion storms on random maps',
		sourceFiles: ['ion.ini'],
		purpose: 'Light and colors during an ion storm on a random map.',
		loadBehavior: 'The random map generator loads this file for maps with UseIonStorms=yes.',
	},
];

export function otherIniFile(sourceFile) {
	return OTHER_INI_FILES.find((file) => file.sourceFiles.includes(sourceFile));
}

export function referenceFileLabel(sourceFile) {
	return otherIniFile(sourceFile)?.label ?? sourceFile;
}

export const MAPPING_FILES = ['map file', 'map file (.mpr)', 'scenario packet (.pkt)'];

export const LEVEL_NAMES = {
	AbstractTypeClass: 'AbstractType',
	ObjectTypeClass: 'ObjectType',
	TechnoTypeClass: 'TechnoType',
};

/* Rules scopes that describe engine-wide behavior rather than an object type. */
const RULES_BEHAVIOR_SCOPES = new Set(['global rules', 'difficulty settings', 'mission behavior']);

export function applicabilitySummary(appliesTo = [], level = '') {
	const exact = [...new Set(appliesTo)];
	if (exact.length <= 4) return exact.join(', ');
	const root = LEVEL_NAMES[level];
	return root ? `${root} and derived types` : `${exact.length} applicable types`;
}

export function exceptionSummary(exceptions = []) {
	return exceptions.length <= 4
		? `Except ${exceptions.join(', ')}`
		: `Except ${exceptions.length} derived types`;
}

export function slugify(text) {
	return String(text)
		.toLowerCase()
		.replace(/[^a-z0-9]+/g, '-')
		.replace(/^-|-$/g, '');
}

/** Stable once published: a spelling change is a new key plus a tombstone. */
export function keySlug(name, entry) {
	let slug = name.toLowerCase();
	if (entry.case_collides_with?.length) {
		slug += `-${slugify(entry.scopes[0].applies_to[0] ?? 'global')}`;
	}
	return slug;
}

function finishGroup(group) {
	group.rows.sort((a, b) => a.key.localeCompare(b.key));
	return group;
}

function effectiveArtGroups(raw) {
	const groups = new Map();
	for (const [key, entry] of Object.entries(raw)) {
		for (const [scopeIndex, scope] of entry.scopes.entries()) {
			if (scope.file !== 'art.ini') continue;
			const selector = requireSectionSelector(scope.section, `INI key "${key}" scope ${scopeIndex + 1}`);
			const literal = isLiteralSection(selector);
			const applies = scope.applies_to?.length ? scope.applies_to : ['Global sections'];
			for (const type of applies) {
				const title = literal ? sectionSelectorLabel(selector) : type;
				const groupId = literal ? sectionSelectorKey(selector) : `type:${type}`;
				let group = groups.get(groupId);
				if (!group) {
					group = {
						title,
						slug: literal ? sectionSelectorSlug(selector) : slugify(title),
						literal,
						shared: 0,
						rows: [],
					};
					groups.set(groupId, group);
				}
				group.rows.push({
					key,
					keySlug: keySlug(key, entry),
					scopeIndex,
					scope,
					viaImage: isImageSection(selector),
				});
			}
		}
	}
	return [...groups.values()]
		.map(finishGroup)
		.sort((a, b) => {
			if (a.literal !== b.literal) return a.literal ? 1 : -1;
			return a.title.localeCompare(b.title);
		});
}

function hierarchyGroups(raw, page) {
	const files = REFERENCE_PAGES[page].files;
	const groups = new Map();

	for (const [key, entry] of Object.entries(raw)) {
		for (const [scopeIndex, scope] of entry.scopes.entries()) {
			if (!files.includes(scope.file)) continue;
			const selector = requireSectionSelector(scope.section, `INI key "${key}" scope ${scopeIndex + 1}`);
			const literal = isLiteralSection(selector);
			if (!scope.level) {
				throw new Error(`INI key "${key}" has no public level; run manual/tools/manage.py update`);
			}
			const level = LEVEL_NAMES[scope.level];
			const title = literal ? sectionSelectorLabel(selector) : (level ?? scope.applies_to.join(', '));
			const groupId = literal ? `${scope.file}:${sectionSelectorKey(selector)}` : `${scope.file}:${title}`;
			let group = groups.get(groupId);
			if (!group) {
				group = {
					title,
					slug: literal ? sectionSelectorSlug(selector) : slugify(title),
					file: scope.file,
					literal,
					shared: literal ? 0 : level ? 100 : scope.applies_to.length,
					subtitle: undefined,
					rows: [],
				};
				groups.set(groupId, group);
			}
			group.rows.push({
				key,
				keySlug: keySlug(key, entry),
				scopeIndex,
				scope,
				viaImage: isImageSection(selector),
			});
		}
	}

	const list = [...groups.values()];
	for (const group of list) {
		finishGroup(group);
		if (group.literal) continue;
		if (page === 'rules' && RULES_BEHAVIOR_SCOPES.has(group.title)) {
			group.behavior = true;
			const sentence = group.title.charAt(0).toUpperCase() + group.title.slice(1);
			group.navTitle = sentence;
			group.displayTitle = sentence;
		}
		const union = [...new Set(group.rows.flatMap((row) => row.scope.applies_to))].sort();
		if (group.shared === 100) {
			group.shared = union.length;
			for (const row of group.rows) {
				const missing = union.filter((type) => !row.scope.applies_to.includes(type));
				if (missing.length) row.except = missing;
			}
		}
	}

	return list.sort((a, b) => {
		if (a.literal !== b.literal) return a.literal ? 1 : -1;
		if (a.shared !== b.shared) return b.shared - a.shared;
		return a.title.localeCompare(b.title);
	});
}

function contextualizeOtherGroups(groups) {
	for (const group of groups) {
		const file = otherIniFile(group.file);
		if (!file) continue;
		group.fileId = file.id;
		group.fileLabel = file.label;
		if (!group.literal && file.sectionGroup) {
			group.slug = file.sectionGroup.slug;
			group.navTitle = file.sectionGroup.title;
			group.displayTitle = `${file.sectionGroup.title} in ${file.label}`;
		} else {
			if (group.literal && file.literalSlugs && Object.hasOwn(file.literalSlugs, group.slug)) {
				group.slug = file.literalSlugs[group.slug];
			}
			group.navTitle = group.title;
			group.displayTitle = `${group.title} in ${file.label}`;
		}
	}

	return groups.sort((a, b) => {
		const fileA = OTHER_INI_FILES.findIndex((file) => file.id === a.fileId);
		const fileB = OTHER_INI_FILES.findIndex((file) => file.id === b.fileId);
		if (fileA !== fileB) return fileA - fileB;
		const meta = OTHER_INI_FILES[fileA];
		const orderA = meta?.groupOrder?.indexOf(a.slug) ?? -1;
		const orderB = meta?.groupOrder?.indexOf(b.slug) ?? -1;
		if (orderA !== orderB) return orderA - orderB;
		return a.title.localeCompare(b.title);
	});
}

export function referenceGroups(raw, page) {
	if (!(page in REFERENCE_PAGES)) throw new Error(`Unknown reference family: ${page}`);
	const groups = page === 'art' ? effectiveArtGroups(raw) : hierarchyGroups(raw, page);
	if (page === 'other') contextualizeOtherGroups(groups);
	const routes = new Map();
	for (const group of groups) {
		const title = group.displayTitle ?? group.title;
		if (routes.has(group.slug)) {
			throw new Error(`Duplicate /reference/${page}/${group.slug}/ for ${routes.get(group.slug)} and ${title}`);
		}
		routes.set(group.slug, title);
	}
	return groups;
}

export function scenarioGroups(raw) {
	const groups = new Map();
	for (const [key, entry] of Object.entries(raw)) {
		for (const [scopeIndex, scope] of entry.scopes.entries()) {
			if (!MAPPING_FILES.includes(scope.file)) continue;
			const selector = requireSectionSelector(scope.section, `INI key "${key}" scope ${scopeIndex + 1}`);
			const groupId = sectionSelectorKey(selector);
			let group = groups.get(groupId);
			if (!group) {
				group = {
					title: sectionSelectorLabel(selector),
					slug: sectionSelectorSlug(selector),
					file: scope.file,
					literal: isLiteralSection(selector),
					rows: [],
				};
				groups.set(groupId, group);
			}
			group.rows.push({
				key,
				keySlug: keySlug(key, entry),
				scopeIndex,
				scope,
				viaImage: isImageSection(selector),
			});
		}
	}
	return [...groups.values()].map(finishGroup).sort((a, b) => a.title.localeCompare(b.title));
}
