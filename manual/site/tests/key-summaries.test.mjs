import assert from 'node:assert/strict';
import test from 'node:test';
import { keySummaries } from '../src/lib/key-summaries.mjs';

const record = (key, ...routes) => ({ key, scopes: routes.map((route_id) => ({ route_id })) });
const entry = (key, scope, summary) => ({ data: { key, scope, summary } });

const twoMeanings = record('Weeder', 'buildingtype', 'unittype');
const oneMeaning = record('BounceSound', 'animtype', 'voxelanimtype');
const singleScope = record('Salvo', 'aircrafttype');
const undescribed = record('Unknown', 'animtype', 'unittype');
const summaries = keySummaries([
	entry('Weeder', undefined, 'Both.'),
	entry('Weeder', 'buildingtype', 'Building.'),
	entry('Weeder', 'unittype', 'Vehicle.'),
	entry('BounceSound', undefined, 'Sound.'),
	entry('BounceSound', 'animtype', undefined),
	entry('Salvo', 'aircrafttype', 'Shots.'),
	entry('Unknown', 'animtype', 'One of two.'),
]);

test('a scope without a description uses the one of the key', () => {
	assert.equal(summaries.forScope(twoMeanings, twoMeanings.scopes[0]), 'Building.');
	assert.equal(summaries.forScope(twoMeanings, twoMeanings.scopes[1]), 'Vehicle.');
	assert.equal(summaries.forScope(oneMeaning, oneMeaning.scopes[0]), 'Sound.');
});

test('a key uses the description of its only scope, but never one of several', () => {
	assert.equal(summaries.forKey(twoMeanings), 'Both.');
	assert.equal(summaries.forKey(singleScope), 'Shots.');
	assert.equal(summaries.forKey(undescribed), undefined);
});
