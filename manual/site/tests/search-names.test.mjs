import assert from 'node:assert/strict';
import test from 'node:test';
import { namedPage } from '../scripts/search-names.mjs';
import {
	containsWord,
	indexNames,
	matchesText,
	matchNames,
	rankPartial,
	searchedName,
	withoutFiller,
	withoutHeading,
} from '../src/lib/search-names.mjs';

const page = (title, route, view, areas = []) => ({ title, route, description: '', views: [view], areas });
const pages = indexNames([
	page('BurstDelay0', '/keys/burstdelay0/', 'Keys', ['Rules']),
	page('BurstDelay1', '/keys/burstdelay1/', 'Keys', ['Rules']),
	page('Burst', '/keys/burst/', 'Keys', ['Rules']),
	page('Burst fire no longer stops', '/changes/burst-fire/', 'Changes'),
	page('Cloakable=yes works on aircraft', '/changes/cloakable-aircraft/', 'Changes'),
	page('CloakStop', '/keys/cloakstop/', 'Keys', ['Art']),
	page('CloakGenerator', '/keys/cloakgenerator/', 'Keys', ['Rules']),
	page('Cloaking and detection', '/systems/cloaking/', 'Systems'),
	page('MinimumRange', '/keys/minimumrange/', 'Keys'),
	page('Ranged', '/keys/ranged/', 'Keys'),
	page('Range', '/keys/range/', 'Keys'),
	page('TiberiumGrows', '/keys/tiberiumgrows/', 'Keys'),
	page('IonStormWarning', '/keys/ionstormwarning/', 'Keys'),
	page('Ion storms', '/systems/ion-storms/', 'Systems'),
	page('Firestorm', '/keys/firestorm/', 'Keys'),
	page('41 — Play Anim At', '/mapping/actions/taction-play-anim/', 'Mapping', ['Trigger actions']),
	page('Aircraft operations', '/systems/aircraft-operations/', 'Systems'),
	page('AI base planning', '/systems/ai-base/', 'Systems'),
	page('87 — Ice growth', '/mapping/actions/taction-ice/', 'Mapping', ['Trigger actions']),
	page('8 — Drop zone flare at a waypoint', '/mapping/actions/taction-dz/', 'Mapping', ['Trigger actions']),
	page('Crates', '/systems/crates/', 'Systems'),
	page('Crates', '/keys/crates/', 'Keys'),
	page('IQ', '/keys/iq/', 'Keys'),
	page('[IQ]', '/reference/rules/iq/', 'Keys'),
	page('Action lines', '/systems/action-lines/', 'Systems'),
	page('Upgrade to 0.2.0', '/changes/0.2.0/', 'Changes'),
	page('Locomotor', '/keys/locomotor/', 'Keys'),
]);
const options = { topicViews: ['Systems'], historyView: 'Changes' };
const titles = (query, extra = {}) => matchNames(pages, query, { ...options, ...extra }).pages.map(({ title }) => title);

test('an exact name comes before longer names', () => {
	assert.deepEqual(titles('Burst'), ['Burst', 'BurstDelay0', 'BurstDelay1']);
	assert.deepEqual(titles('range'), ['Range', 'Ranged', 'MinimumRange']);
});

test('a feature page comes before settings that start the same way', () => {
	assert.deepEqual(titles('cloak'), ['Cloaking and detection', 'CloakStop', 'CloakGenerator']);
	assert.equal(titles('ion storm')[0], 'Ion storms');
	assert.deepEqual(titles('ai').slice(0, 2), ['AI base planning', 'Aircraft operations']);
});

test('spacing, case, punctuation, and pasted values do not change the match', () => {
	for (const query of ['tiberium grows', 'TIBERIUMGROWS', 'TiberiumGrows=yes', '  tiberium-grows ']) {
		assert.equal(titles(query)[0], 'TiberiumGrows', query);
	}
	assert.deepEqual(titles('Cloakable=yes works on aircraft'), ['Cloakable=yes works on aircraft']);
	assert.deepEqual(titles('=/;'), []);
	assert.deepEqual(titles(''), []);
});

test('identifiers, reordered words, topics, and inner text reach a page', () => {
	assert.equal(titles('TACTION_PLAY_ANIM')[0], '41 — Play Anim At');
	assert.equal(titles('play anim')[0], '41 — Play Anim At');
	assert.deepEqual(titles('action 41'), ['41 — Play Anim At']);
	assert.deepEqual(titles('delay burst 1'), ['BurstDelay1']);
	assert.equal(titles('storm').at(-1), 'Firestorm');
});

test('a number selects the entry with exactly that number', () => {
	assert.deepEqual(titles('action 8'), ['8 — Drop zone flare at a waypoint']);
	assert.equal(titles('8')[0], '8 — Drop zone flare at a waypoint');
});

test('a pasted line prefers the setting, and brackets prefer the section', () => {
	const first = (query) => matchNames(pages, query, options).pages[0].route;
	assert.equal(first('Crates=yes'), '/keys/crates/');
	assert.equal(first('crates'), '/systems/crates/');
	assert.equal(first('IQ=5'), '/keys/iq/');
	assert.equal(first('[IQ]'), '/reference/rules/iq/');
});

test('inner text stays within one word of the name', () => {
	assert.deepEqual(titles('online'), []);
});

test('change records need an exact title or the Changes filter', () => {
	assert.ok(!titles('burst').includes('Burst fire no longer stops'));
	assert.deepEqual(titles('Burst fire no longer stops'), ['Burst fire no longer stops']);
	assert.deepEqual(titles('burst', { view: 'Changes' }), ['Burst fire no longer stops']);
});

test('a release page is found by its version', () => {
	assert.deepEqual(titles('0.2.0'), ['Upgrade to 0.2.0']);
	assert.deepEqual(titles('upgrade'), ['Upgrade to 0.2.0']);
});

test('a one-letter word matches only a whole word', () => {
	assert.equal(matchNames(pages, 'x storm', options).close, true);
	assert.deepEqual(titles('C&C'), []);
});

test('a pasted line is searched by its key', () => {
	assert.equal(searchedName(pages, 'Primary = 120mm'), 'Primary');
	assert.equal(searchedName(pages, 'Cloakable=yes works on aircraft'), 'Cloakable=yes works on aircraft');
	assert.equal(searchedName(pages, '=5'), '=5');
});

test('a misspelling offers close names only when nothing matches', () => {
	assert.deepEqual(matchNames(pages, 'locomoter', options), { pages: [pages.at(-1)], close: true });
	assert.equal(titles('brust')[0], 'Burst');
	assert.equal(titles('detecton')[0], 'Cloaking and detection');
	assert.equal(matchNames(pages, 'burst', options).close, false);
	assert.deepEqual(titles('xyz'), []);
});

test('a text match must share the start of a word with the query', () => {
	assert.equal(matchesText('the <mark>zero</mark> slot', 'zzqxv'), false);
	assert.equal(matchesText('it <mark>cloaks</mark> itself', 'cloaking'), true);
	assert.equal(matchesText('sets <mark>CollateralDamageCoefficient.</mark>', 'damage'), true);
	assert.equal(matchesText('no marked words', 'anything'), true);
	assert.equal(containsWord('a <mark>mouse</mark> button', 'mouse'), true);
	assert.equal(containsWord('the <mark>Locomotor</mark> of a unit', 'locomoter'), false);
	assert.equal(containsWord('it <mark>cloaks</mark> itself', 'cloaking'), true);
	assert.equal(containsWord('open <mark>version</mark> information', 'Verses'), false);
	assert.equal(containsWord('each <mark>cell</mark>', 'CellSpread'), false);
});

test('a question is searched by its key words', () => {
	assert.equal(withoutFiller('what does trigger action 41 do'), 'trigger action 41');
	assert.equal(withoutFiller('"move to a cell"'), '"move to a cell"');
	assert.equal(withoutFiller('how to'), 'how to');
	assert.deepEqual(titles('what does action 41 do'), ['41 — Play Anim At']);
});

test('partial matches prefer two words, then rare ones', () => {
	const list = (...ids) => ids.map((id) => ({ id, score: 1 }));
	const lists = [list('both-common', 'all', 'x', 'y', 'shown'), list('both-common', 'all', 'with-rare', 'z', 'shown'), list('all', 'with-rare')];
	assert.deepEqual(rankPartial(lists, [{ id: 'shown' }]).map(({ id }) => id), ['all', 'with-rare', 'both-common']);
	assert.deepEqual(rankPartial([list('common', 'other', 'shown'), list('rare', 'shown')], [{ id: 'shown' }])[0].id, 'rare');
	assert.deepEqual(rankPartial([[], []], []), []);
});

test('an excerpt does not repeat its heading', () => {
	assert.equal(withoutHeading('<mark>CloakStop.</mark> Whether it stops', 'CloakStop'), 'Whether it stops');
	assert.equal(withoutHeading('[&lt;Map ID&gt;]. Its <mark>map</mark>', '[<Map ID>]'), 'Its <mark>map</mark>');
	assert.equal(withoutHeading('Range checks run', 'Range'), 'Range checks run');
});

test('a built page supplies its name, and a redirect supplies nothing', () => {
	const head = '<title>Armor | OpenTS Manual</title>'
		+ '<meta name="description" content="Damage &amp; armor."/>'
		+ '<meta data-pagefind-filter="Part of the manual:INI reference">'
		+ '<meta data-pagefind-filter="Topic:Rules">'
		+ '<meta data-pagefind-meta="setting:No effect in some sections">';
	assert.deepEqual(namedPage(head, '/keys/armor/'), {
		title: 'Armor',
		route: '/keys/armor/',
		description: 'Damage & armor.',
		views: ['INI reference'],
		areas: ['Rules'],
		setting: 'No effect in some sections',
	});
	assert.equal(namedPage(head.replace('Armor |', '[<Map ID>] |'), '/x/')?.title, '[<Map ID>]');
	assert.equal(namedPage('<title>Redirecting</title>', '/mapping/actions/14/'), undefined);
});
