import assert from 'node:assert/strict';
import test from 'node:test';
import { inlineParts } from '../src/lib/inline-text.mjs';

test('plain text stays one part', () => {
	assert.deepEqual(inlineParts('No markup (at all) in [here].'), [
		{ kind: 'text', text: 'No markup (at all) in [here].' },
	]);
	assert.deepEqual(inlineParts(''), []);
});

test('inline code keeps the brackets of an INI section', () => {
	assert.deepEqual(inlineParts('Each `[Powerups]` entry'), [
		{ kind: 'text', text: 'Each ' },
		{ kind: 'code', text: '[Powerups]' },
		{ kind: 'text', text: ' entry' },
	]);
});

test('a link keeps its address and the code in its text', () => {
	assert.deepEqual(inlineParts('See [`GateDown`](/keys/gatedown/), then [frames](/glossary/#frame).'), [
		{ kind: 'text', text: 'See ' },
		{ kind: 'link', text: '`GateDown`', href: '/keys/gatedown/' },
		{ kind: 'text', text: ', then ' },
		{ kind: 'link', text: 'frames', href: '/glossary/#frame' },
		{ kind: 'text', text: '.' },
	]);
});
