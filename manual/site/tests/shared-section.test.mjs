import assert from 'node:assert/strict';
import test from 'node:test';
import { sectionReferences, sharedSection } from '../src/lib/shared-section.mjs';

const heading = (level, id, title) =>
	`<div class="sl-heading-wrapper level-h${level}"><h${level} id="${id}">${title}</h${level}>`
	+ `<a class="sl-anchor-link" href="#${id}"><span>Section titled “${title}”</span></a></div>\n`;
const line = (name, value) =>
	`<div class="ec-line"><div class="code"><span>${name}</span><span>=${value}</span></div></div>`;
const block = (lines, assets = '') =>
	`<div class="expressive-code">${assets}<figure><pre><code>${lines.join('')}</code></pre></figure></div>\n`;
const assets = '<link rel="stylesheet" href="/b/ec.css"><script type="module" src="/b/ec.js"></script>';

const html = [
	'<p>Lead.</p>\n',
	heading(2, 'gates', 'Gates'),
	block([line('Gate', 'no'), line('GateUp', '0')], assets),
	heading(3, 'closing', 'Closing <code>Gate</code>s'),
	'<p><a href="/b/keys/gateup/#x"><code>GateUp=5</code></a>, <a href="/b/keys/gate/"><code>Gate</code></a>, '
		+ '<a href="#gates">gates</a></p>\n',
	block([line('GateUp', '0'), line('GateUpSound', '')]),
	heading(2, 'walls', 'Walls'),
	'<p>End.</p>',
].join('');
const read = (anchor, key = 'GateUp') => sharedSection({
	html, anchor, key, keyHref: `/b/keys/${key.toLowerCase()}/`, pageHref: '/b/systems/gates/',
});

test('a section ends at the next heading of any level', () => {
	assert.equal(read('gates').title, 'Gates');
	assert.doesNotMatch(read('gates').html, /Closing|Lead/);
	assert.equal(read('closing').title, 'Closing Gates');
	assert.doesNotMatch(read('closing').html, /Walls|End|sl-heading-wrapper/);
});

test('only the lines and names of the key are marked', () => {
	const section = read('closing').html;
	assert.equal(section.match(/class="ec-line ots-this-key"/g).length, 1);
	assert.match(section, /<div class="ec-line"><div class="code"><span>GateUpSound/);
	assert.match(section, /<p><code class="ots-this-key">GateUp=5<\/code>, <a href="\/b\/keys\/gate\/"><code>Gate</);
});

test('links inside the page still lead to it', () => {
	assert.match(read('closing').html, /<a href="\/b\/systems\/gates\/#gates">/);
});

test('a section without the first code block loads its styles too', () => {
	assert.equal(read('gates').html.split(assets).length, 2);
	assert.equal(read('closing').html.split(assets).length, 2);
});

test('a wrong heading or a missing key is an error', () => {
	assert.throws(() => read('doors'), /no heading #doors/);
	assert.throws(() => read('closing', 'Gate'), /no line sets Gate/);
});

test('a key file names one section or two', () => {
	assert.deepEqual(sectionReferences(undefined), []);
	assert.deepEqual(sectionReferences('gates#closing'), [
		{ reference: 'gates#closing', system: 'gates', anchor: 'closing' },
	]);
	assert.deepEqual(sectionReferences(['a#b', 'c#d']).map(({ system }) => system), ['a', 'c']);
});
