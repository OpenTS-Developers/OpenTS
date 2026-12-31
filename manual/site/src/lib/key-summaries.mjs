/**
 * Descriptions of INI keys. A key with several scopes has one for each of them;
 * the one of the whole key serves the lists and the search, and stands in for a
 * scope without its own.
 */
export function keySummaries(prose) {
	const id = (key, scope = '') => `${key}\u0000${scope}`;
	const texts = new Map(
		prose.filter(({ data }) => data.summary).map(({ data }) => [id(data.key, data.scope), data.summary]),
	);
	const ofScope = (record, scope) => texts.get(id(record.key, scope.route_id));
	return {
		forKey: (record) => texts.get(id(record.key))
			?? (record.scopes.length === 1 ? ofScope(record, record.scopes[0]) : undefined),
		forScope: (record, scope) => ofScope(record, scope) ?? texts.get(id(record.key)),
	};
}
