// @ts-check
/**
 * @param {string} base
 * @returns {import('@astrojs/markdown-satteri').SatteriResolvedOptions['hastPlugins'][number]}
 */
export default function markdownBaseLinks(base) {
	return {
		name: 'manual-base-links',
		element: {
			filter: ['a', 'img'],
			visit(node, context) {
				const property = node.tagName === 'a' ? 'href' : 'src';
				const value = node.properties[property];
				if (!base || typeof value !== 'string' || !value.startsWith('/') || value.startsWith('//')) return;
				if (value === base || value.startsWith(`${base}/`)) return;
				context.setProperty(node, property, `${base}${value}`);
			},
		},
	};
}
