import { readFileSync } from 'node:fs';
import { resolve } from 'node:path';

const html = (relative) => readFileSync(resolve('dist', relative), 'utf8');
const requireText = (source, text, context) => {
	if (!source.includes(text)) throw new Error(`${context} is missing ${JSON.stringify(text)}`);
};
const rejectText = (source, text, context) => {
	if (source.includes(text)) throw new Error(`${context} still contains ${JSON.stringify(text)}`);
};

const direct = html('keys/aa/index.html');
requireText(direct, '<dt>Section</dt> <dd><code>[&lt;ObjectType ID&gt;]</code></dd>', 'Direct key specification');
rejectText(direct, 'Loaded through', 'Direct key specification');
rejectText(direct, 'Image ID: Image= value; ObjectType ID when omitted', 'Direct key specification');

const image = html('keys/activeanim/index.html');
requireText(image, '<dt>Section</dt> <dd><code>[&lt;Image ID&gt;]</code> <small>Image ID: Image= value; ObjectType ID when omitted</small></dd>', 'Image key specification');

const twoReads = html('keys/fireangle/index.html');
requireText(twoReads, '<dt>File</dt> <dd><code>rules.ini</code>, <code>art.ini</code></dd>', 'Files of a key with two reads');
requireText(twoReads, '<dt>Section</dt> <dd><code>[&lt;ObjectType ID&gt;]</code>, <code>[&lt;Image ID&gt;]</code></dd>', 'Sections of a key with two reads');
requireText(twoReads, '<th>Order</th><th>File</th><th>Section</th>', 'Secondary read table');
requireText(twoReads, '<small>Image ID: Image= value; ObjectType ID when omitted</small>', 'Secondary read table');

const art = html('reference/art/buildingtype/index.html');
requireText(art, 'Only settings in the section that Image names', 'Art reference filter');
requireText(art, '>Image section</th>', 'Art reference table');
requireText(art, 'data-via-image="yes"', 'Art reference table');
requireText(art, 'data-via-image="no"', 'Art reference table');

for (const [relative, title, selector] of [
	['reference/other/campaign/index.html', 'Campaign sections in BATTLE*.INI', '[&lt;Campaign ID&gt;]'],
	['reference/other/sounds/index.html', 'Sound sections in SOUND.INI / SOUND01.INI', '[&lt;Sound ID&gt;]'],
	['reference/other/themes/index.html', 'Theme sections in THEME.INI + THEME01.INI', '[&lt;Theme ID&gt;]'],
]) {
	const source = html(relative);
	requireText(source, title, relative);
	requireText(source, selector, relative);
}

const map = html('mapping/scenario/map/index.html');
requireText(map, '[Map]', 'Merged map section');
requireText(map, '<code>Fill</code>', 'Merged map section');
requireText(map, '<code>Theater</code>', 'Merged map section');

const pilot = html('systems/base-adjacency/index.html');
requireText(pilot, '<figure class="frame has-title not-content"><figcaption class="header"><span class="title">rules.ini</span></figcaption>', 'Pilot INI frame');
requireText(pilot, 'BaseNormal=yes', 'Pilot INI frame');
requireText(pilot, 'Adjacent=3', 'Pilot INI frame');

const aside = html('keys/powersuptolevel/index.html');
requireText(aside, '<aside aria-label="Danger" class="starlight-aside starlight-aside--danger">', 'Aside');
rejectText(aside, ':::danger', 'Aside');

const rejected = [
	'Loaded through',
	'Behavioral explanation wanted',
	'traced, reviewed explanation',
	'Generated specification',
	'Authored behavior',
	'extracted specification',
	'the generated fields',
	"the object's own entry",
	"the entry named by this object's Image=",
	"the campaign's own entry",
	"the sound's own entry",
	"the theme's own entry",
	'Help improve this page',
	'Browse the manual',
	"What's new",
	'Explanation wanted',
	'aria-label="Documentation status"',
	'Except BuildingType',
	'Evidence boundary',
	'source-traced; not runtime-tested',
	'illustrative, not recommended',
	'default or recommendation',
	'One action record. Replace values in angle brackets.',
	'There are no focused automated tests',
];

export function checkRetiredCopy(source, relative) {
	for (const phrase of rejected) rejectText(source, phrase, relative);
}

console.log('OK       selector presentation and processed Markdown render contracts');
