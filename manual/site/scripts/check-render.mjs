import { checkRetiredCopy } from './check-selector-render.mjs';

import { existsSync, readFileSync, readdirSync } from 'node:fs';
import { resolve } from 'node:path';
import { UI } from '../src/i18n/en.mjs';
import { readCollection, readDataYaml } from './lib/content-sources.mjs';
import {
	developmentRelease,
	escapeHtml,
	formatNavigation,
	proseNavigation,
	releaseExpectations,
	systemHubAnchors,
	systemNavigation,
	taxonomyContracts,
} from './lib/expectations.mjs';

const configuredBase = process.env.DOCS_BASE ?? '/OpenTS-Prepub-Scratch';
const base = configuredBase === '/' ? '' : '/' + configuredBase.replace(/^\/+|\/+$/g, '');
const isDemoPublication = base.toLowerCase() === '/docs-demo' || process.env.DOCS_DEMO === '1';
const fixturesEnabled = process.env.MANUAL_TEST_FIXTURES === '1';
const fixturePage = resolve('dist/keys/oldexample/index.html');
const inDevelopment = developmentRelease(base);
const releaseNavHref = 'href="' + base + '/changes/#' + inDevelopment.anchor + '"';

if (existsSync(fixturePage) !== fixturesEnabled) {
	throw new Error(fixturesEnabled
		? 'Fixture build is missing keys/oldexample/index.html'
		: 'Production build unexpectedly contains keys/oldexample/index.html');
}
for (const relative of ['systems/old-system/index.html', 'commands/old-command/index.html']) {
	const exists = existsSync(resolve('dist', relative));
	if (exists !== fixturesEnabled) {
		throw new Error(fixturesEnabled
			? `Fixture build is missing ${relative}`
			: `Production build unexpectedly contains ${relative}`);
	}
}

const cases = [
	['keys/aa/index.html', ['<dt>Section</dt>', '[&lt;ObjectType ID&gt;]']],
	['keys/strength/index.html', ['<h2 id="scope-aircrafttype"', 'scope-overlaytype']],
	['keys/aaratio/index.html', ['The game does not use this setting', 'plan its base by ratios.', '.14']],
	['keys/armor/index.html', ['ArmorType', 'reference/enums/armor/']],
	['keys/image/index.html', ['scope-aircrafttype', 'scope-animtype', 'scope-tiberium', 'scope-buildingtype']],
	['keys/storage/index.html', ['class="ots-shared"', '<h2 id="harvesters">', '<h2 id="silos">', 'ec-line ots-this-key']],
	['keys/harvester/index.html', ['<h2 id="scope-unittype"', '<h3 id="harvesters">']],
	['reference/rules/buildingtype/index.html', ['data-reference-table', 'Filter keys', 'The settings in']],
	['reference/art/buildingtype/index.html', ['Only keys in the section that Image names', 'data-via-image="yes"', 'data-via-image="no"']],
	['reference/other/options/index.html', ['[Options] in SUN.INI', '<code>SUN.INI</code>']],
	['reference/other/campaign/index.html', ['Campaign sections in BATTLE*.INI', '[&lt;Campaign ID&gt;]']],
	['reference/other/sounds/index.html', ['Sound sections in SOUND.INI / SOUND01.INI', '[&lt;Sound ID&gt;]']],
	['reference/other/themes/index.html', ['Theme sections in THEME.INI + THEME01.INI', '[&lt;Theme ID&gt;]']],
	['mapping/scenario/basic/index.html', ['Scenario format', 'data-reference-table']],
	['mapping/actions/taction-change-house/index.html', ['Change House', 'Gives the units and buildings with the tag of the trigger to another house']],
	['mapping/actions/taction-play-anim/index.html', ['<dt>Parameters</dt> <dd>Animation, Waypoint</dd>', '[Actions]', '01000004=1,41,0,7,0,0,0,0,M', 'TACTION_PLAY_ANIM</code>']],
	['mapping/missions/tmission-play-anim/index.html', ['Animation, Loop count (integer)']],
	['mapping/events/tevent-near-waypoint/index.html', ['Comes near waypoint', 'The infantry or vehicle with the tag comes near a waypoint', '<dt>Attachment</dt> <dd>object</dd>', '01000004=1,34,0,12']],
	['mapping/missions/tmission-loop/index.html', ['Jump to line', 'counted from']],
	['internals/class-hierarchy/index.html', ['Object and type system', 'Runtime objects', 'New classes', 'AbstractTypeClass', 'code/abstype.h']],
	['internals/radio/index.html', ['Radio contact protocol', 'Contact state', 'Messages and responses', 'Compute_CRC', 'code/radio.cpp']],
	['internals/locomotion/index.html', ['Locomotion and piggybacking', 'FootClass::Locomotion', 'IPiggyback', 'End_Piggyback']],
	['reference/enums/mission/index.html', ['data-enum-table', 'MISSION_HUNT', 'Engine constant', 'Used by', 'TMISSION_DO']],
	['reference/enums/armor/index.html', ['data-enum-table', 'Stored value']],
	['systems/drop-pods/index.html', ['ots-page-subtitle', 'Drop pod superweapon', 'Flight', 'Landing']],
	['systems/base-adjacency/index.html', ['ots-page-subtitle', 'Building placement', 'Build area', 'Adjacent']],
	['reference/map-seeds/index.html', ['[RandomMap]', '<strong data-visible-count>', 'The number of players that a random map is made for']],
	['reference/theater-controls/index.html', ['[General]', '[&lt;TileSet ID&gt;]', '<strong data-visible-count>']],
	['using/project-status/index.html', ['Project status', 'Requirements', 'Downloads', 'Reporting a problem']],
	['commands/follow/index.html', ['Name in KEYBOARD.INI', '<code>Follow</code>', '<dt>Category</dt> <dd>Interface</dd>']],
	['using/command-line/index.html', ['Command line options', 'Adding options', 'Command-line help', '<var>&lt;path&gt;</var>', 'ots-breadcrumb']],
	['commands/fixed-options-menu/index.html', ['Options menu', '<dt>Where</dt> <dd>In-game</dd>', 'Fixed controls', 'ots-breadcrumb']],
	['formats/mix/index.html', ['MIX archives', 'Binary format', '<dt>Role</dt>', 'code/ccfile.cpp', 'Source files', 'code/mixfile.h']],
	['changes/opents-manual/index.html', ['The first release of the OpenTS manual', 'Released in', '0.1.0', 'It has a page for every']],
	['changes/fastmath-runtime/index.html', ['New math functions change some calculations', 'instead of its own tables', 'network games']],
	['changes/cd-search-path/index.html', ['The game no longer needs a CD', 'now adds a folder', 'PlayIntro']],
	['changes/modem-play/index.html', ['Games over a modem or null-modem cable are removed', 'phone book are gone too', 'are ignored']],
];

const renderedMain = (relative) => {
	const html = readFileSync(resolve('dist', relative), 'utf8');
	const main = html.match(/<main\b[\s\S]*<\/main>/)?.[0];
	if (!main) throw new Error(`Rendered page has no main content: ${relative}`);
	return main;
};

const assertOrdered = (source, needles, label) => {
	let cursor = -1;
	for (const needle of needles) {
		const next = source.indexOf(needle, cursor + 1);
		if (next < 0) throw new Error(`${label} is missing ${JSON.stringify(needle)}`);
		cursor = next;
	}
};
const renderedSearchScopes = (relative) => {
	const html = readFileSync(resolve('dist', relative), 'utf8');
	return [...html.matchAll(/data-pagefind-filter="([^"]+)"/g)].map((match) => match[1]).sort();
};

/* Every page whose search taxonomy comes from its own frontmatter is checked,
   because a page reaching the head without its record loses its Topic filter
   with nothing else to show for it. Routes whose scopes follow from the path
   alone are settled dist-free in tests/search-scopes.test.mjs; repeating them
   here would only compare searchScopesForPath against itself, so one page
   stands as proof that the head emits the markers at all. The rows below it
   are samples of the taxonomies that live in generated data. */
const searchScopeContracts = [
	['index.html', ['Part of the manual:Start']],
	...taxonomyContracts('systems', 'systems', UI.systemCategories, UI.navigation.systems),
	...taxonomyContracts('internals', 'internals', UI.internalCategories, UI.navigation.internals),
	...taxonomyContracts('using', 'using', UI.usingCategories, UI.navigation.using),
	['formats/mix/index.html', ['Topic:Binary format', 'Part of the manual:Formats']],
	['commands/follow/index.html', ['Topic:Player commands', 'Topic:Hotkey commands', 'Part of the manual:Commands']],
	['keys/bounceanim/index.html', ['Topic:Art', 'Topic:Rules', 'Part of the manual:INI reference']],
	['keys/action/index.html', ['Topic:Rules', 'Topic:Scenario format', 'Part of the manual:INI reference', 'Part of the manual:Mapping']],
	['mapping/actions/taction-change-house/index.html', ['Topic:Trigger actions', 'Part of the manual:Mapping']],
	['mapping/team-types/index.html', ['Topic:Registry', 'Topic:Team types', 'Part of the manual:Formats', 'Part of the manual:Mapping']],
];
if (fixturesEnabled) {
	searchScopeContracts.push(['keys/oldexample/index.html', ['Part of the manual:INI reference']]);
}
for (const [relative, expected] of searchScopeContracts) {
	const actual = renderedSearchScopes(relative);
	const sortedExpected = [...expected].sort();
	if (JSON.stringify(actual) !== JSON.stringify(sortedExpected)) {
		throw new Error(`${relative} search scopes are ${actual.join(', ')}; expected ${sortedExpected.join(', ')}`);
	}
}

const indexContracts = [
	['index.html',
		['How to play, mod and map with OpenTS.', 'Using OpenTS', 'Features & systems', 'All INI keys', 'Commands', 'Formats', '>Modding</h2>', '>Engine development</h2>', 'Engine internals', 'sl-link-card'],
		['INI files, map data, scripting, engine systems, and versioned changes.', 'Browse the manual', 'Choose your route', 'Why the reference is trustworthy', '>Documentation</h2>', 'INI key reference']],
	/* Which categories and pages appear is asserted below, against the content
	   tree, so that filling an empty category is not mistaken for a regression.
	   This entry is a sample proving the lede and group headings render. */
	['systems/index.html',
		['How each part of the game works, with all settings that belong to it.', '>Combat &amp; weapons</h2>', '>Units, buildings &amp; economy</h2>', '>Scenarios &amp; AI</h2>', '>Interface &amp; runtime</h2>', 'ots-category-grid'],
		['Engine behavior grouped by subsystem', 'Engine mechanics, traced from behavior', 'No authored overview yet']],
	['guides/index.html',
		['Step-by-step instructions for modding.'],
		['Practical walkthroughs', 'No guides are available.', 'Building placement']],
	['using/index.html',
		['Installing the game, its files and options, and moving a mod to OpenTS.', 'Getting started', 'Configuration', 'Compatibility &amp; migration', 'Troubleshooting', 'Project status', 'Command line options', 'sl-link-card'],
		['compatibility boundaries']],
	['commands/index.html',
		['The hotkeys that players can change', 'KEYBOARD.INI', 'data-command-index', 'Filter commands', 'Player commands'],
		['invented default', 'Rebindable command', 'Launch option', 'Command line option', 'command line options accepted', 'Fixed control']],
	['commands/fixed-controls/index.html',
		['Keys and mouse controls that', 'data-command-index', 'Filter controls', 'ots-breadcrumb', 'Options menu', 'Debug only'],
		['All types', 'Filter commands', 'Hotkey command', 'Command line option', 'fixed:']],
	['using/command-line/index.html',
		['Adding options', 'data-launch-reference', 'Filter options', 'ots-breadcrumb', 'Command-line help', 'Windowed mode', 'Debug build only', 'Removed options'],
		['data-command-index', 'Developer commands', 'Debug only', 'Hotkey command', 'launch:']],
	['formats/index.html',
		['What each file contains, and how to add new units, sounds and other types.', 'Syntax', 'Configuration file', 'Registry', 'Record', 'Binary format', 'MIX archives', 'Map seed files', 'sl-link-card'],
		['byte layout', 'compatibility boundaries', 'Map seed file format', 'Theater control file format']],
	['reference/index.html',
		['All INI settings, sorted by file and section.', 'All INI keys', 'sl-link-button', '>Files</h2>', 'Other INI files', 'Map seed files', 'Theater controls', 'Enums'],
		['Find a setting by name', 'Browse by file', 'distinct settings', 'documented scopes', '100%', 'Maps and AI', 'Search by key name']],
	['reference/all/index.html',
		['All INI settings. You can filter them by name, description, type, section or file.', 'ots-breadcrumb', 'data-reference-table'],
		['Search by key, behavior', 'The complete active key surface.']],
	['reference/rules/index.html',
		['Object types', 'Behavior settings', 'Difficulty settings', 'Named sections', '[General]', '[AI]', '[CombatDamage]', 'data-compact-index'],
		['Object and entry types', 'Global settings', 'Global sections', 'Search all INI keys', 'By effective type', 'global rules</a>', 'difficulty settings</a>', 'mission behavior</a>']],
	['reference/art/index.html',
		['Object types', 'data-compact-index'],
		['Object and entry types', 'Search all INI keys', 'By effective type', 'Global sections']],
	['reference/other/index.html',
		['SUN.INI', 'Options file', 'Loading:', 'data-compact-index'],
		['Load behavior:', 'Search all INI keys']],
	['internals/index.html',
		['How the code of OpenTS works, for people who change it.', 'Architecture', 'How the code is organized.', 'Object and type system', 'Simulation systems', 'Locomotion and piggybacking', 'Radio contact protocol', 'sl-link-card'],
		['Source-oriented guides', 'Class hierarchy', 'Radio system']],
	['reference/enums/index.html',
		['Lists of the possible values of settings and trigger parameters.', 'Mission', 'Armor', 'Runtime object type', 'data-compact-index'],
		['houses', 'themes', 'sounds', 'movies', 'Side slot', 'Superweapon slot', 'Voxel animation type']],
	['mapping/index.html',
		['The sections of a map, triggers, scripts and AI teams.', 'Map files', 'Trigger lines', 'Triggers', 'AI teams', 'Team script missions', 'sl-link-card'],
		['Map files, trigger logic', 'generated section views', 'conditions</span>', 'effects</span>', 'orders</span>', 'Team missions</']],
	['mapping/scenario/index.html',
		['The sections of a map file and their settings.', '[Basic]', '[&lt;House ID&gt;]', 'data-compact-index'],
		['Named sections and settings', 'Named and positional formats differ', 'Cross-referenced structures', 'Extracted named sections', 'sl-link-card', '[]</', 'Base owner House ID']],
	['mapping/actions/index.html',
		['What a trigger does when it fires.', 'data-scripting-table'],
		['Effects a trigger executes', 'Select an entry for parameters']],
	['mapping/team-types/index.html',
		['How to define teams for AI triggers and trigger actions.', 'Registration sections', '[TeamTypes]', 'data-reference-table'],
		['A TeamType links a TaskForce and Script', 'A TeamType joins one TaskForce']],
	['changes/index.html',
		['>Changes</h1>', 'What is different in each version, with the newest first.', 'ots-release-badge', 'sl-badge', '0.1.0', 'Upgrade to 0.1.0', 'data-change-list'],
		["What's new", 'A permanent, versioned record of deliberate OpenTS changes.']],
	['changes/0.1.0/index.html',
		['Upgrade to 0.1.0', 'Released', 'Review these steps if you use the affected content or settings.', 'Saved games of Tiberian Sun and of other OpenTS versions', 'View all changes for 0.1.0'],
		['no recorded migration steps']],
];

for (const [relative, expected, retired] of indexContracts) {
	const main = renderedMain(relative);
	for (const text of expected) {
		if (!main.includes(text)) throw new Error(`${relative} does not contain ${JSON.stringify(text)}`);
	}
	for (const text of retired) {
		if (main.includes(text)) throw new Error(`${relative} still contains retired copy ${JSON.stringify(text)}`);
	}
}

/* A system category appears on the hub exactly when it holds a page. Asserting
   that against the content tree rather than against a written-out list means a
   category filling up is not reported as a regression, which is what a list of
   absent headings used to do. */
const authoredSystemCategories = new Set(
	readdirSync(resolve('../content/systems'))
		.filter((name) => name.endsWith('.md'))
		.map((name) => readFileSync(resolve('../content/systems', name), 'utf8'))
		.map((text) => text.match(/^category:\s*(\S+)\s*$/m)?.[1])
		.filter(Boolean));
const renderedSystemCategories = new Set(
	[...renderedMain('systems/index.html').matchAll(/id="category-([a-z0-9-]+)"/g)].map((match) => match[1]));
const missingCategories = [...authoredSystemCategories].filter((id) => !renderedSystemCategories.has(id)).sort();
const strayCategories = [...renderedSystemCategories].filter((id) => !authoredSystemCategories.has(id)).sort();
if (missingCategories.length || strayCategories.length) {
	throw new Error('systems/index.html categories disagree with content/systems: '
		+ `${missingCategories.length ? `authored but not rendered: ${missingCategories.join(', ')}. ` : ''}`
		+ `${strayCategories.length ? `rendered but holding no page: ${strayCategories.join(', ')}. ` : ''}`
		+ 'Adding the first page to a category is expected to change this; a category '
		+ 'losing its last page is not.');
}
if (!authoredSystemCategories.size) throw new Error('No system categories were read from content/systems');

/* The hub says either that there are no guides or what they are, and which one
   it should say follows from the collection rather than from this list. */
const guides = readCollection('guides');
const guidesHub = renderedMain('guides/index.html');
const emptyGuides = 'There are no guides yet.';
if (guides.length === 0) {
	if (!guidesHub.includes(emptyGuides)) throw new Error('Guides hub does not explain that it is empty');
} else {
	if (guidesHub.includes(emptyGuides)) {
		throw new Error('Guides hub still says it is empty while guides are authored');
	}
	for (const guide of guides) {
		if (!guidesHub.includes(`href="${base}/guides/${guide.id}/"`)) {
			throw new Error(`Guides hub does not link ${guide.id}`);
		}
	}
}

for (const relative of [
	'reference/rules/index.html',
	'reference/art/index.html',
	'reference/other/index.html',
	'mapping/index.html',
	'mapping/scenario/index.html',
]) {
	const main = renderedMain(relative);
	if (/\b\d+\s+(?:groups|settings|conditions|effects|orders)\b/i.test(main)) {
		throw new Error(`${relative} still contains a navigation count`);
	}
}

/* The count beside a table states how many rows it is showing, and both pages
   already refuse to build if the extraction stops producing them. What is worth
   holding is that the two agree, which a written-out number cannot say. */
for (const relative of ['reference/map-seeds/index.html', 'reference/theater-controls/index.html']) {
	const frames = renderedMain(relative)
		.split('ots-filter-table')
		.slice(1)
		.filter((frame) => frame.includes('<strong data-visible-count>'));
	if (!frames.length) throw new Error(`${relative} renders no counted table`);
	for (const frame of frames) {
		const stated = Number(frame.match(/<strong data-visible-count>(\d+)<\/strong>/)?.[1]);
		const rendered = frame.split('<tr role="row" data-row').length - 1;
		if (!Number.isInteger(stated) || stated !== rendered) {
			throw new Error(`${relative} states ${stated} rows but renders ${rendered}`);
		}
	}
}

const artGroupMain = renderedMain('reference/art/buildingtype/index.html');
if (artGroupMain.includes('One effective type view')) {
	throw new Error('Art group still renders the retired effective-type callout');
}
const abstractRulesMain = renderedMain('reference/rules/abstracttype/index.html');
if (abstractRulesMain.includes('AITriggerType, AircraftType, AnimType')) {
	throw new Error('Rules group still renders the long generated applicability list');
}
const armorMain = renderedMain('keys/armor/index.html');
if (!armorMain.includes('ObjectType and derived types') || !armorMain.includes('<details class="ots-type-coverage">')) {
	throw new Error('Key detail does not expose condensed and expandable applicability');
}
const strengthMain = renderedMain('keys/strength/index.html');
if (strengthMain.includes('meanings') || strengthMain.includes('ots-scope-jump')) {
	throw new Error('Strength still renders the retired multi-meaning jump box');
}

const superweaponsHtml = readFileSync(resolve('dist/systems/superweapons/index.html'), 'utf8');
const superweaponsMain = renderedMain('systems/superweapons/index.html');
const expectedSuperweaponHeadings = [
	['2', 'hunter-seekers', 'Hunter-seekers'],
	['3', 'hunter-seeker-vehicles', 'Hunter-seeker vehicles'],
];
const expectedSuperweaponIds = new Set(expectedSuperweaponHeadings.map(([, id]) => id));
const renderedSuperweaponHeadings = [
	...superweaponsMain.matchAll(
		/<div class="sl-heading-wrapper level-h([23])"><h\1 id="([^"]+)">([^<]+)<\/h\1>/g,
	),
]
	.map((match) => match.slice(1, 4))
	.filter(([, id]) => expectedSuperweaponIds.has(id));
if (JSON.stringify(renderedSuperweaponHeadings) !== JSON.stringify(expectedSuperweaponHeadings)) {
	throw new Error(
		'Superweapons heading hierarchy is ' + JSON.stringify(renderedSuperweaponHeadings)
		+ '; expected ' + JSON.stringify(expectedSuperweaponHeadings),
	);
}
for (const [rank, id] of expectedSuperweaponHeadings) {
	const expectedDepth = rank === '2' ? '0' : '1';
	const tocLink = new RegExp(
		`<a\\b(?=[^>]*\\bhref="#${id}")(?=[^>]*\\bstyle="[^"]*--depth:\\s*([01]);)[^>]*>`,
		'g',
	);
	const depths = [
		...superweaponsHtml.matchAll(tocLink),
	].map((match) => match[1]);
	if (depths.length === 0 || depths.some((depth) => depth !== expectedDepth)) {
		throw new Error(`Superweapons TOC depth for #${id} is ${depths.join(',')}; expected ${expectedDepth}`);
	}
}

const locomotionMain = renderedMain('internals/locomotion/index.html');
if (!locomotionMain.includes('<h2 id="piggybacking">Piggybacking</h2>')
	|| !locomotionMain.includes('Begin_Piggyback')
	|| !locomotionMain.includes('End_Piggyback')) {
	throw new Error('Locomotion internal is missing the canonical piggyback anchor or operations');
}

const imageHtml = readFileSync(resolve('dist/keys/image/index.html'), 'utf8');
const imageMain = renderedMain('keys/image/index.html');
const imageScopes = [
	['aircrafttype', 'Units, buildings and other objects'],
	['animtype', 'Animations'],
	['tiberium', 'Tiberium types'],
	['buildingtype', 'Buildings in art.ini'],
];
assertOrdered(
	imageMain,
	imageScopes.map(([scope, label]) => `<h2 id="scope-${scope}">${label}</h2>`),
	'Image scope fragments',
);
for (const [scope] of imageScopes) {
	if (!imageHtml.includes(`href="#scope-${scope}"`)) {
		throw new Error(`Image TOC is missing the stable #scope-${scope} fragment`);
	}
}

function renderedReferenceRow(relative, keyRoute) {
	const main = renderedMain(relative);
	const href = `href="${base}/keys/${keyRoute}/"`;
	const row = [...main.matchAll(/<tr\b[^>]*>[\s\S]*?<\/tr>/g)]
		.map((match) => match[0])
		.find((candidate) => candidate.includes(href));
	if (!row) throw new Error(`${relative} has no row for ${href}`);
	return row;
}

const rulesImageRow = renderedReferenceRow('reference/rules/objecttype/index.html', 'image');
if (!rulesImageRow.includes('buildingtype') || rulesImageRow.includes('Except BuildingType')) {
	throw new Error('Rules ObjectType Image row does not include BuildingType directly');
}
const animImageRow = renderedReferenceRow('reference/art/animtype/index.html', 'image');
if (!animImageRow.includes('data-via-image="no"')
	|| !animImageRow.toLowerCase().includes('[<objecttype id>]')) {
	throw new Error('AnimType Image row is not the direct Art ObjectType-ID scope');
}
const buildingImageRow = renderedReferenceRow('reference/art/buildingtype/index.html', 'image');
if (!buildingImageRow.includes('data-via-image="yes"')
	|| !buildingImageRow.toLowerCase().includes('[<image id>]')) {
	throw new Error('BuildingType Image row is not the additive Image-ID main-shape scope');
}

/* A row is badged from what it stands for. A row for one scope answers
   definitely; a row for a whole spelling keeps the partly inert case distinct,
   so Armor is never presented as a setting that does nothing. */
const noEffectBadge = '<span class="ots-badge ots-badge-noeffect">' + UI.noEffect.badge + '</span>';
const partlyNoEffectBadge = '<span class="ots-badge ots-badge-noeffect">' + UI.noEffect.badgePartial + '</span>';
for (const [relative, keyRoute, state, badge] of [
	['reference/all/index.html', 'aaratio', 'none', noEffectBadge],
	['reference/all/index.html', 'armor', 'partial', partlyNoEffectBadge],
	['reference/art/animtype/index.html', 'armor', 'none', noEffectBadge],
	['reference/rules/objecttype/index.html', 'armor', 'used', ''],
	['reference/rules/housetype/index.html', 'armor', 'used', ''],
	['reference/rules/difficulty-settings/index.html', 'armor', 'used', ''],
]) {
	const row = renderedReferenceRow(relative, keyRoute);
	if (!row.includes(`data-effect-value="${state}"`)) {
		throw new Error(`${relative} row for ${keyRoute} is not marked ${state}`);
	}
	if (badge ? !row.includes(badge) : row.includes('ots-badge-noeffect')) {
		throw new Error(`${relative} row for ${keyRoute} carries the wrong no-effect badge`);
	}
}

const allKeysMain = renderedMain('reference/all/index.html');
for (const control of ['<select data-effect>', `>${UI.noEffect.filterLabel}<`, '>Used by the game<', '>No effect</option>']) {
	if (!allKeysMain.includes(control)) {
		throw new Error(`All INI keys is missing the runtime-effect filter fragment ${JSON.stringify(control)}`);
	}
}

/* Key pages carry the same marker into search results. */
for (const [relative, marker] of [
	['keys/aaratio/index.html', '<meta data-pagefind-meta="setting:No effect">'],
	['keys/armor/index.html', '<meta data-pagefind-meta="setting:No effect in some sections">'],
]) {
	if (!readFileSync(resolve('dist', relative), 'utf8').includes(marker)) {
		throw new Error(`${relative} does not publish ${JSON.stringify(marker)} to search`);
	}
}
for (const relative of ['keys/aa/index.html', 'keys/basenormal/index.html']) {
	if (readFileSync(resolve('dist', relative), 'utf8').includes('data-pagefind-meta="setting:')) {
		throw new Error(`${relative} marks a live setting as having no effect`);
	}
}

// RC notes belong only in the release candidates' GitHub notes; the manual validation
// keeps their IDs apart from change record IDs, so a page at a note's ID is a leaked note.
const rcNoteFolder = resolve('../changes/rc');
if (existsSync(rcNoteFolder)) {
	for (const name of readdirSync(rcNoteFolder).filter((file) => file.endsWith('.md'))) {
		if (existsSync(resolve('dist/changes', name.slice(0, -3)))) {
			throw new Error(`The site publishes the RC note changes/rc/${name}`);
		}
	}
}

const mappingMain = renderedMain('mapping/index.html');
for (const route of ['scenario', 'events', 'actions', 'team-types', 'task-forces', 'scripts', 'missions', 'ai-triggers']) {
	const href = `href="${base}/mapping/${route}/"`;
	if (mappingMain.split(href).length !== 2) throw new Error(`Mapping hub must link ${route} exactly once`);
}
const keysRedirect = readFileSync(resolve('dist/keys/index.html'), 'utf8');
if (!/<html\b[^>]*\bdata-pagefind-ignore\b/i.test(keysRedirect)) {
	throw new Error('/keys/ redirect is not excluded from Pagefind');
}
if (!/<meta\b[^>]*\bname=["']robots["'][^>]*\bcontent=["']noindex["']/i.test(keysRedirect)) {
	throw new Error('/keys/ redirect is not marked noindex');
}
for (const marker of [
	`http-equiv="refresh" content="0; url=${base}/reference/all/"`,
	`rel="canonical" href="${base}/reference/all/"`,
]) {
	if (!keysRedirect.includes(marker)) throw new Error(`/keys/ redirect is missing ${JSON.stringify(marker)}`);
}

const otherIndex = readFileSync(resolve('dist/reference/other/index.html'), 'utf8');
if (!otherIndex.includes('data-manual-view-selector') || !otherIndex.includes('data-active-view="reference"')) {
	throw new Error('Reference page does not render the reference view selector state');
}
if (!otherIndex.includes('data-manual-view-nav="reference"')) {
	throw new Error('Reference page does not render its local view navigation');
}

const selectorStart = otherIndex.indexOf('data-manual-view-selector');
const localNavStart = otherIndex.indexOf('data-manual-view-nav');
assertOrdered(
	otherIndex.slice(selectorStart, localNavStart),
	[`href="${base}/"`, '>Modding</p>', '/using/', '/systems/', '/reference/', '/guides/', '/mapping/', '/commands/', '/formats/', '>Engine development</p>', '/internals/', '/changes/'],
	'Manual view selector',
);
assertOrdered(
	otherIndex.slice(localNavStart),
	['/reference/rules/', '/reference/art/', '/reference/other/', '/reference/map-seeds/', '/reference/theater-controls/', '/reference/enums/'],
	'INI Reference navigation',
);

/* The root page is a splash template without a sidebar; the Start highlight
   is asserted on the first regular Start-view page instead. */
for (const relative of ['how-to-read/index.html']) {
	const startPage = readFileSync(resolve('dist', relative), 'utf8');
	if (!startPage.includes('data-active-view="start"')) {
		throw new Error(`${relative} does not mark the Start view as active`);
	}
	const startSelector = startPage.slice(
		startPage.indexOf('data-manual-view-selector'),
		startPage.indexOf('data-manual-view-nav'),
	);
	if (!/<a[^>]*href="[^"]*\/"[^>]*class="[^"]*active[^"]*"[^>]*aria-current="true"/.test(startSelector)
		&& !/<a[^>]*class="[^"]*active[^"]*"[^>]*aria-current="true"[^>]*href="[^"]*\/"/.test(startSelector)) {
		throw new Error(`${relative} does not highlight the Start selector entry`);
	}
}

function renderedSystemNavigation(relative) {
	const html = readFileSync(resolve('dist', relative), 'utf8');
	const marker = 'data-manual-view-nav="systems"';
	const start = html.indexOf(marker);
	const end = html.indexOf('</nav>', start);
	if (start < 0 || end < 0) {
		throw new Error(`${relative} does not contain the Features & systems local navigation`);
	}
	return html.slice(start, end);
}

function systemNavigationLinks(navigation) {
	return [...navigation.matchAll(/<a\b[^>]*\bdata-system-nav-kind="[^"]+"[^>]*>/g)].map(([tag]) => {
		const attribute = (name) => tag.match(new RegExp(`\\b${name}="([^"]*)"`))?.[1];
		return {
			kind: attribute('data-system-nav-kind'),
			id: attribute('data-system-nav-id'),
			href: attribute('href'),
			current: attribute('aria-current') === 'page',
		};
	});
}

const systemsIndexNavigation = renderedSystemNavigation('systems/index.html');
const dropPodsNavigation = renderedSystemNavigation('systems/drop-pods/index.html');
const expectedSystemNavigation = systemNavigation(base);

for (const [relative, navigation, currentId] of [
	['systems/index.html', systemsIndexNavigation, 'overview'],
	['systems/drop-pods/index.html', dropPodsNavigation, 'drop-pods'],
]) {
	if (!navigation.includes('data-system-navigation')) {
		throw new Error(`${relative} does not use the dedicated Features & systems navigation tree`);
	}
	if (navigation.includes('<details')) {
		throw new Error(`${relative} collapses the Features & systems navigation tree`);
	}
	if (navigation.includes('old-system')) {
		throw new Error(`${relative} includes a system tombstone in active navigation`);
	}

	const links = systemNavigationLinks(navigation);
	const actual = links.map(({ kind, id, href }) => `${kind}:${id}:${href}`).join('|');
	const expected = expectedSystemNavigation
		.map(([kind, id, href]) => `${kind}:${id}:${href}`)
		.join('|');
	if (actual !== expected) {
		throw new Error(`${relative} systems navigation is ${actual}; expected ${expected}`);
	}

	const current = links.filter((link) => link.current);
	if (current.length !== 1 || current[0].id !== currentId) {
		throw new Error(`${relative} current systems navigation item is not ${currentId}`);
	}
}

if (!/data-system-nav-kind="group" data-system-nav-id="combat"[^>]*>[\s\S]*?data-system-nav-kind="category" data-system-nav-id="superweapons-special"[^>]*>[\s\S]*?<\/a><ul\b[^>]*><li\b[^>]*><a\b[^>]*data-system-nav-kind="system" data-system-nav-id="drop-pods"/.test(dropPodsNavigation)) {
	throw new Error('Drop pods is not nested under its populated category and group');
}

const systemsHubMain = renderedMain('systems/index.html');
for (const target of systemHubAnchors(base)) {
	if (!systemsHubMain.includes(target)) {
		throw new Error(`Features & systems navigation target ${target} is missing`);
	}
}
for (const entry of readCollection('systems')) {
	const href = `href="${base}/systems/${entry.id}/"`;
	if (systemsHubMain.split(href).length !== 2) {
		throw new Error(`systems/index.html must link ${entry.id} exactly once`);
	}
}

function renderedLocalNavigation(relative, view) {
	const html = readFileSync(resolve('dist', relative), 'utf8');
	const marker = `data-manual-view-nav="${view}"`;
	const start = html.indexOf(marker);
	const end = html.indexOf('</nav>', start);
	if (start < 0 || end < 0) {
		throw new Error(`${relative} does not contain the ${view} local navigation`);
	}
	return html.slice(start, end);
}

const expectedInternalNavigation = proseNavigation('internals', '/internals', base)
	.map((href) => `href="${href}"`);
for (const relative of [
	'internals/locomotion/index.html',
	'internals/radio/index.html',
]) {
	const navigation = renderedLocalNavigation(relative, 'internals');
	assertOrdered(navigation, expectedInternalNavigation, `${relative} Internals navigation`);
	for (const href of expectedInternalNavigation.slice(1)) {
		if (navigation.split(href).length !== 2) {
			throw new Error(`${relative} must contain ${href} exactly once in the Internals navigation`);
		}
	}
}
const expectedFormatNavigation = formatNavigation(base);
for (const relative of [
	'formats/mix/index.html',
	'formats/ini-syntax/index.html',
]) {
	const navigation = renderedLocalNavigation(relative, 'formats');
	assertOrdered(navigation, expectedFormatNavigation, `${relative} Formats navigation`);
	for (const needle of expectedFormatNavigation) {
		if (navigation.split(needle).length !== 2) {
			throw new Error(`${relative} must contain ${needle} exactly once in the Formats navigation`);
		}
	}
}

const locomotionNavigation = renderedLocalNavigation(
	'internals/locomotion/index.html',
	'internals',
);
const locomotionNavigationLink = [...locomotionNavigation.matchAll(/<a\b[^>]*>[\s\S]*?<\/a>/g)]
	.map((match) => match[0])
	.find((link) => link.includes(`href="${base}/internals/locomotion/"`));
if (!locomotionNavigationLink?.includes('aria-current="page"')) {
	throw new Error('Locomotion is not the current Internals navigation entry on its own page');
}

const notFound = renderedMain('404.html');
if (!notFound.includes('Page not found') || !notFound.includes(`href="${base}/"`) || notFound.includes('data-pagefind-body')) {
	throw new Error('404.html must link back to the manual and stay out of search');
}

const otherMain = renderedMain('reference/other/index.html');
const otherNav = renderedLocalNavigation('reference/other/index.html', 'reference');
for (const [slug, sibling, key] of [
	['general', 'sound-general', 'crossfade'],
	['sound-general', 'general', 'channels'],
]) {
	const relative = `reference/other/${slug}/index.html`;
	const link = `href="${base}/reference/other/${slug}/"`;
	if (!otherMain.includes(link) || !otherNav.includes(link)) {
		throw new Error(`Other INI files must link to ${slug} from the index and sidebar`);
	}
	renderedReferenceRow(relative, key);
	if (!renderedMain(relative).includes(`href="${base}/reference/other/${sibling}/"`)) {
		throw new Error(`${relative} must link to the other [General] section`);
	}
}
for (const text of [
	'SUN.INI', 'Options file', 'BATTLE*.INI', 'Campaign definitions',
	'SOUND.INI / SOUND01.INI', 'Sound effects', 'THEME.INI + THEME01.INI', 'Music tracks',
]) {
	if (!otherMain.includes(text)) throw new Error(`Other INI landing does not contain ${JSON.stringify(text)}`);
}
if (otherMain.includes('Global sections') || otherMain.includes('By effective type')) {
	throw new Error('Other INI landing still uses the retired generic grouping labels');
}

if (fixturesEnabled) {
	cases.push(
		['keys/oldexample/index.html', ['OldExample', 'Removed setting']],
		['systems/old-system/index.html', ['OldSystem', 'Removed page', 'drop-pods']],
		['commands/old-command/index.html', ['OldCommand', 'Removed hotkey', 'Follow']],
	);
}

const baselineAction = readFileSync(
	resolve('dist/mapping/actions/taction-play-anim/index.html'),
	'utf8',
);
if (baselineAction.includes('Added in') || baselineAction.includes('<h2 id="entity-history">History</h2>')) {
	throw new Error('Vanilla-baseline action received invented lifecycle history');
}

for (const [relative, href, label] of [
	['mapping/missions/tmission-attack/index.html', '/mapping/scripts/', 'Scripts'],
]) {
	const main = renderedMain(relative);
	if (!main.includes('<h2 id="related-resources">Related resources</h2>')
		|| !main.includes(`href="${base}${href}"`)
		|| !main.includes(`>${label}</a>`)) {
		throw new Error(`${relative} is missing the reverse link to ${label}`);
	}
}

// The description of a key runs on into its text, unless it has to cover several scopes.
for (const [relative, order] of [
	['keys/aa/index.html', ['class="ots-keyspec"', 'class="ots-lede"']],
	// Each scope of a key has its own description, below its strip.
	['keys/strength/index.html', ['id="scope-aircrafttype"', 'class="ots-keyspec"', 'class="ots-lede"', 'id="scope-animtype"', 'class="ots-lede"']],
	['keys/weeder/index.html', ['id="scope-buildingtype"', 'class="ots-keyspec"', 'Lets vein harvesters unload at the building.', 'id="scope-unittype"', 'Makes the vehicle collect veins.']],
]) {
	const main = renderedMain(relative);
	assertOrdered(main, order, `${relative} description`);
}
for (const [relative, summary] of [
	['reference/rules/buildingtype/index.html', 'Lets vein harvesters unload at the building.'],
	['reference/rules/unittype/index.html', 'Makes the vehicle collect veins.'],
	['reference/rules/aircrafttype/index.html', 'Number of shots that an aircraft can fire with one round of ammo.'],
	['keys/salvo/index.html', 'Number of shots that an aircraft can fire with one round of ammo.'],
]) {
	if (!renderedMain(relative).includes(summary)) {
		throw new Error(`${relative} must show the description of the scope: ${summary}`);
	}
}
if (renderedMain('keys/weeder/index.html').includes('Makes a vehicle collect veins, or lets')) {
	throw new Error('Weeder must not repeat the joined description above its scopes');
}

for (const [relative, href, label] of [
	['keys/droppodheight/index.html', '/systems/drop-pods/', 'Drop pods'],
	['keys/basenormal/index.html', '/systems/base-adjacency/', 'Building placement'],
]) {
	const main = renderedMain(relative);
	const breadcrumb = main.match(/<p class="ots-breadcrumb"[^>]*>([\s\S]*?)<\/p>/)?.[1] ?? '';
	if (!breadcrumb.includes(`<a href="${base}${href}">${label}</a>`)) {
		throw new Error(`${relative} must link to ${label} at the top`);
	}
	const lists = [...main.matchAll(/<(section|div) class="ots-(?:related-resources|seealso)"[\s\S]*?<\/\1>/g)];
	if (lists.some(([list]) => list.includes(`href="${base}${href}"`))) {
		throw new Error(`${relative} must not repeat the link to ${label} below the text`);
	}
}

const relatedMain = renderedMain('mapping/missions/tmission-attack/index.html');
if (!/<section class="ots-related-resources"[^>]*><h2 id="related-resources">Related resources<\/h2><ul>/.test(relatedMain)) {
	throw new Error('Related resources must keep its heading and grid as direct siblings for shared spacing');
}

const systemsMain = renderedMain('systems/index.html');
const categoryCards = [...systemsMain.matchAll(/<section class="ots-category-card"[^>]*>([\s\S]*?)<\/section>/g)];
if (categoryCards.length === 0 || categoryCards.some(([, content]) => !/^<h3\b[^>]*>[\s\S]*?<\/h3><p>/.test(content))) {
	throw new Error('System category cards must keep each title directly adjacent to its description');
}

const referenceMain = renderedMain('reference/index.html');
if (!/<div class="not-content ots-reference-primary-action"><a\b[^>]*class="[^"]*\bsl-link-button\b[^"]*"[\s\S]*?<\/a><\/div><h2>Files<\/h2>/.test(referenceMain)) {
	throw new Error('Reference landing must keep its primary action in the dedicated spacing wrapper before Files');
}

for (const [relative, rootMarker] of [
	['reference/rules/buildingtype/index.html', 'data-reference-table'],
	['commands/index.html', 'data-command-index'],
	['mapping/actions/index.html', 'data-scripting-table'],
	['reference/enums/mission/index.html', 'data-enum-table'],
]) {
	const main = renderedMain(relative);
	const root = main.match(new RegExp(`<div class="[^"]*\\bots-filter-table\\b[^"]*" ${rootMarker}\\b[^>]*>[\\s\\S]*?<p class="ots-empty"`))?.[0];
	if (!root || !/<div class="ots-reference-controls">[\s\S]*?<\/div><div class="ots-tablewrap">/.test(root)) {
		throw new Error(`${relative} must keep controls and results as direct children of the filter-table frame`);
	}
}

/* Counts, titles and credits come from the change records themselves, so a
   record added or withdrawn does not need an edit here; the count still has to
   agree with what the page rendered, including its plural. */
const changesIndex = readFileSync(resolve('dist/changes/index.html'), 'utf8');
for (const release of releaseExpectations(base)) {
	const upgrade = renderedMain(`changes/${release.version}/index.html`);
	for (const change of release.breaking) {
		const hasMigration = Boolean(change.migration?.length);
		const href = `href="${base}/changes/${change.id}/"`;
		if (upgrade.includes(href) !== hasMigration) {
			throw new Error(`Upgrade guide ${release.version} has incorrect migration inclusion for ${change.id}`);
		}
		const detail = renderedMain(`changes/${change.id}/index.html`);
		if (!detail.includes('ots-badge-breaking')) {
			throw new Error(`Breaking badge is missing from ${change.id}`);
		}
		if (detail.includes('id="migration"') !== hasMigration) {
			throw new Error(`Change ${change.id} has an incorrect migration section`);
		}
	}
	const required = [
		release.version,
		release.anchor,
		release.upgradeHref,
		`Upgrade to ${release.version}`,
		'data-change-list',
		...release.titles.map(escapeHtml),
		...release.credits.map(escapeHtml),
	];
	if (release.status === 'development') required.push('In development');
	if (release.status === 'candidate') required.push('Release candidate');
	for (const text of required) {
		if (!changesIndex.includes(text)) {
			throw new Error(`Changes index does not contain ${JSON.stringify(text)}`);
		}
	}
	// Compared as the whole element: a count reads as present inside the next
	// number up, and "1 change" sits inside "1 changes".
	const section = changesIndex.slice(changesIndex.indexOf(`id="${release.anchor}"`));
	const rendered = section.match(/<small class="ots-release-count">([^<]*)<\/small>/)?.[1];
	if (rendered !== release.count) {
		throw new Error(`Changes index counts ${release.version} as ${JSON.stringify(rendered)}; expected ${JSON.stringify(release.count)}`);
	}
}
const changesNav = changesIndex.slice(
	changesIndex.indexOf('data-manual-view-nav="changes"'),
	changesIndex.indexOf('</nav>', changesIndex.indexOf('data-manual-view-nav="changes"')),
);
for (const text of ['Changes index', 'Upgrade guide', inDevelopment.upgradeHref, releaseNavHref]) {
	if (!changesNav.includes(text)) {
		throw new Error(`Changes local navigation does not contain ${JSON.stringify(text)}`);
	}
}

const commandsNav = renderedLocalNavigation('commands/index.html', 'commands');
for (const text of ['Command index', 'Fixed controls']) {
	if (!commandsNav.includes(text)) {
		throw new Error(`Commands local navigation does not contain ${JSON.stringify(text)}`);
	}
}
if (commandsNav.includes('?audience=')) {
	throw new Error('Commands local navigation still carries audience filter deep links');
}
const usingNav = renderedLocalNavigation('using/index.html', 'using');
if (!usingNav.includes(`href="${base}/using/command-line/"`)) {
	throw new Error('Using local navigation does not link Command line options');
}

for (const [alias, destination] of [
	['mapping/actions/41/index.html', '/mapping/actions/taction-play-anim/'],
	['mapping/events/34/index.html', '/mapping/events/tevent-near-waypoint/'],
	['mapping/missions/6/index.html', '/mapping/missions/tmission-loop/'],
	['systems/route-search/index.html', '/systems/movement-and-terrain/'],
	['systems/ai-team-execution/index.html', '/systems/ai-team-production/'],
]) {
	const html = readFileSync(resolve('dist', alias), 'utf8');
	if (!html.includes('Redirecting to:') || !html.includes(destination)) {
		throw new Error(`${alias} is not a compatibility redirect to ${destination}`);
	}
}

/* Every launch option is an entry on the command line page. Its established
   route redirects to that entry, and a link into the page has to name an id the
   page carries, because the link check ignores fragments. */
const commandLineMain = renderedMain('using/command-line/index.html');
const commandLineIds = [...commandLineMain.matchAll(/\bid="([^"]+)"/g)].map((match) => match[1]);
const repeatedIds = [...new Set(commandLineIds.filter((id, index) => commandLineIds.indexOf(id) !== index))];
if (repeatedIds.length) throw new Error(`using/command-line/ repeats element ids: ${repeatedIds.join(', ')}`);
for (const option of readDataYaml('commands.yaml').launch_options) {
	if (!commandLineIds.includes(option.route_id)) {
		throw new Error(`using/command-line/ has no entry #${option.route_id} for ${option.id}`);
	}
	const redirect = readFileSync(resolve('dist/using/command-line', option.route_id, 'index.html'), 'utf8');
	if (!redirect.includes('Redirecting to:') || !redirect.includes(`${base}/using/command-line/#${option.route_id}"`)) {
		throw new Error(`using/command-line/${option.route_id}/ is not a redirect to its entry`);
	}
}
for (const [, fragment] of commandLineMain.matchAll(/href="#([^"]+)"/g)) {
	if (!commandLineIds.includes(fragment)) throw new Error(`using/command-line/ links to its own missing #${fragment}`);
}
const escapedBase = base.replace(/[.*+?^${}()|[\]\\]/g, '\\$&');
const commandLineLink = new RegExp(`href="${escapedBase}/using/command-line/#([^"]+)"`, 'g');

const aiAssistanceNotice = UI.site.aiNotice;
const filterTableRoot = /<div class="[^"]*\bots-filter-table\b[^"]*" data-reference-table\b[^>]*>[\s\S]*?<p class="ots-empty"/g;
const aiNoticePages = [];
let discordPage;
for (const relative of readdirSync(resolve('dist'), { recursive: true })) {
	const path = relative.replaceAll('\\', '/');
	if (!path.endsWith('.html')) continue;
	const html = readFileSync(resolve('dist', relative), 'utf8');
	checkRetiredCopy(html, path);
	if (/<td\b[^>]*>\s*:{3,}\s*<\/td>/.test(html)) {
		throw new Error(`${path} renders an aside marker in a table. Add a blank line before the closing :::`);
	}
	if (html.includes(aiAssistanceNotice)) aiNoticePages.push(path);
	if (html.includes('https://opents.net/discord')) discordPage ??= path;
	for (const [table] of html.matchAll(filterTableRoot)) {
		const inert = table.includes('data-effect-value="none"') || table.includes('data-effect-value="partial"');
		if (inert !== table.includes('<select data-effect>')) {
			throw new Error(inert
				? `${path} hides the runtime-effect filter from a table that lists an inert setting`
				: `${path} offers the runtime-effect filter on a table with nothing to filter`);
		}
	}
	for (const [, fragment] of html.matchAll(commandLineLink)) {
		if (!commandLineIds.includes(fragment)) {
			throw new Error(`${relative} links to using/command-line/#${fragment}, which the page does not have`);
		}
	}
}
if (aiNoticePages.length !== 1 || aiNoticePages[0] !== 'index.html') {
	throw new Error(`The AI-assistance notice must appear on the landing page alone; found on ${aiNoticePages.join(', ') || 'no page'}`);
}
if (isDemoPublication && discordPage) {
	throw new Error('Demo publication includes the Discord link in ' + discordPage);
}
if (!isDemoPublication && !discordPage) {
	throw new Error('Normal publication is missing the Discord link');
}

/* Both primary entry points carry the same button affordance the reference
   landing already uses, and neither falls back to a bare link. */
const landingHtml = readFileSync(resolve('dist/index.html'), 'utf8');
const landingActions = landingHtml.slice(
	landingHtml.indexOf('sl-flex actions'),
	landingHtml.indexOf('sl-markdown-content'),
);
const heroActions = [...landingActions.matchAll(/<a class="sl-link-button ([^"]*)" href="([^"]*)"/g)]
	.map(([, classes, href]) => ({
		href,
		variant: ['primary', 'secondary', 'minimal'].find((name) => classes.split(' ').includes(name)),
	}));
for (const [href, variant] of [
	[`${base}/using/`, 'primary'],
	[`${base}/reference/all/`, 'secondary'],
	[`${base}/how-to-read/`, 'secondary'],
]) {
	const action = heroActions.find((candidate) => candidate.href === href);
	if (!action) throw new Error(`Landing page does not offer ${href} as an entry point`);
	if (action.variant !== variant) {
		throw new Error(`Landing entry point ${href} renders as ${action.variant}; expected ${variant}`);
	}
}
if (heroActions.some((action) => action.variant === 'minimal')) {
	throw new Error('A landing entry point still renders without a button affordance');
}

/* The AI-assistance notice keeps its quiet wrapper at the foot of the page and
   is never promoted into the entry points above it. */
if (landingHtml.split('<p class="ots-site-note">').length !== 2) {
	throw new Error('The landing page must carry the AI-assistance notice exactly once, in .ots-site-note');
}
if (landingHtml.indexOf('<p class="ots-site-note">') < landingHtml.lastIndexOf('sl-link-card')) {
	throw new Error('The AI-assistance notice no longer sits below the landing page content');
}
if (landingActions.includes('ots-site-note')) {
	throw new Error('The AI-assistance notice was promoted into the landing entry points');
}

/* How to read the manual describes the whole manual, not the INI reference
   alone, while keeping the fragments other pages can link to. */
const howToReadMain = renderedMain('how-to-read/index.html');
for (const text of [
	'>Finding a page</h2>', '>Pages of settings</h2>', '>INI blocks</h2>',
	'>Triggers and teams</h2>', '>Releases and history</h2>',
]) {
	if (!howToReadMain.includes(text)) {
		throw new Error(`How to read the manual does not contain ${JSON.stringify(text)}`);
	}
}
if (howToReadMain.includes('Key and scripting pages combine a compact specification')) {
	throw new Error('How to read the manual still opens as a reference-only page');
}
for (const id of ['sections', 'defaults', 'settings-with-several-parts', 'releases-and-history']) {
	if (!howToReadMain.includes(`id="${id}"`)) {
		throw new Error(`How to read the manual dropped the stable #${id} fragment`);
	}
}

/* A reader can see where they are: the sidebar marks the open page when it
   lists it, and the entry that contains it when it does not. */
const sidebarPlaceMarks = (relative, view) =>
	[...renderedLocalNavigation(relative, view).matchAll(
		/<a\b[^>]*\baria-current="(page|location)"[^>]*>\s*<span[^>]*>([^<]*)<\/span>/g,
	)].map((match) => `${match[1]}:${match[2]}`);
for (const [relative, view, expected] of [
	['keys/aa/index.html', 'reference', [`location:${UI.navigation.allKeys}`]],
	['commands/follow/index.html', 'commands', [`location:${UI.navigation.browseCommands}`]],
	['mapping/actions/taction-play-anim/index.html', 'mapping', [`location:${UI.navigation.actions}`]],
	['using/command-line/index.html', 'using', [`page:${UI.navigation.commandLine}`]],
	['reference/rules/buildingtype/index.html', 'reference', ['page:BuildingType']],
	['internals/locomotion/index.html', 'internals', ['page:Locomotion and piggybacking']],
]) {
	const actual = sidebarPlaceMarks(relative, view);
	if (JSON.stringify(actual) !== JSON.stringify(expected)) {
		throw new Error(`${relative} sidebar marks ${actual.join(', ') || 'nothing'}; expected ${expected.join(', ')}`);
	}
}

// Trigger, command and format pages open with the strip and the description, like key pages.
for (const relative of [
	'mapping/actions/taction-all-hunt/index.html', 'mapping/events/tevent-near-waypoint/index.html',
	'mapping/missions/tmission-loop/index.html', 'mapping/ai-triggers/index.html',
	'commands/follow/index.html', 'commands/fixed-options-menu/index.html',
	'formats/mix/index.html', 'formats/map-seed/index.html',
]) {
	const main = renderedMain(relative);
	assertOrdered(main, ['<dl class="ots-keyspec">', 'class="ots-lede"'], `${relative} strip and description`);
	if (main.includes('class="ots-spec"')) throw new Error(`${relative} must not use the specification box`);
}
if (renderedMain('commands/follow/index.html').includes('Availability')) {
	throw new Error('A command that every build has must not state its availability');
}

// A page with an example of its own must not show the generated syntax line.
for (const relative of ['mapping/actions/taction-play-anim/index.html', 'mapping/actions/taction-reveal-some/index.html']) {
	if (renderedMain(relative).includes('TriggerID')) throw new Error(`${relative} must only show its own example`);
}

// Frontmatter texts with links and code must not show their Markdown.
for (const [relative, link] of [
	['mapping/actions/taction-all-hunt/index.html', />spawn house<\/a>/],
	['keys/actslike/index.html', /<small>[^]*?<a [^>]*><code[^>]*>MultiplayPassive=yes<\/code><\/a>/],
]) {
	const main = renderedMain(relative);
	if (!link.test(main) || main.includes('](/')) throw new Error(`${relative} must render the links in its frontmatter texts`);
}

// The contents list the headings of the text, and the history names the parts of a key.
for (const [relative, expected] of [
	['keys/allies/index.html', ['<a href="#skirmish-and-multiplayer"']],
	['keys/weeder/index.html', [' — Vehicles']],
	['keys/fireangle/index.html', ['This setting is read more than once: the art.ini value']],
]) {
	const html = readFileSync(resolve('dist', relative), 'utf8');
	for (const text of expected) {
		if (!html.includes(text)) throw new Error(`${relative} must contain ${JSON.stringify(text)}`);
	}
}

for (const [relative, expected] of cases) {
	const path = resolve('dist', relative);
	if (!existsSync(path)) throw new Error(`Rendered contract is missing: ${relative}`);
	const html = readFileSync(path, 'utf8');
	for (const text of expected) {
		if (!html.includes(text)) {
			throw new Error(`${relative} does not contain ${JSON.stringify(text)}. `
				+ 'These are samples of rendered output, not invariants: if the page changed '
				+ 'deliberately, update the sample rather than the page.');
		}
	}
	if (!html.includes('template=documentation_feedback.md')) {
		throw new Error(`${relative} does not include its prefilled documentation-feedback link`);
	}
}

console.log(`OK       ${cases.length} representative rendered page contracts`);
