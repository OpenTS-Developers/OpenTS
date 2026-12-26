import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import { createSatteriMarkdownProcessor } from '@astrojs/markdown-satteri';
import markdownBaseLinks from '../src/lib/markdown-base-links.mjs';

const source = readFileSync(new URL('../astro.config.mjs', import.meta.url), 'utf8');

test('Astro publication UI consumes consolidated demo configuration', () => {
	assert.match(source, /\.\.\.\(!siteConfig\.demo\s*\?\s*\[\{/);
	assert.doesNotMatch(source, /process\.env\.(?:DOCS_|PUBLIC_)/);
});

test('Astro navigation tolerates optional authored directories being absent', () => {
	assert.match(source, /if \(!existsSync\(directory\)\) \{\s*return \[\];/);
});

test('Markdown links and images use the deployment base exactly once', async () => {
	for (const base of ['', '/manual']) {
		const processor = await createSatteriMarkdownProcessor({
			syntaxHighlight: false,
			hastPlugins: [markdownBaseLinks(base)],
		});
		const { code } = await processor.render([
			'[Key](/keys/aa/#scope) ![Image](/images/aa.png)',
			'[Home](/manual) [Docs](/manual/docs/) [Other](/manuals/)',
			'[Relative](page) [Anchor](#scope) [CDN](//example.org/file)',
		].join('\n'));
		assert.ok(code.includes(`href="${base}/keys/aa/#scope"`));
		assert.ok(code.includes(`src="${base}/images/aa.png"`));
		for (const href of ['/manual', '/manual/docs/', `${base}/manuals/`, 'page', '#scope', '//example.org/file']) {
			assert.ok(code.includes(`href="${href}"`), href);
		}
	}
});
