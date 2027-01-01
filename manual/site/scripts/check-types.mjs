// @ts-check
import { spawn } from 'node:child_process';

/** @returns {import('astro').AstroIntegration} */
export function checkTypes(start = () => spawn('astro-check', { shell: true, stdio: 'inherit' })) {
	/** @type {Promise<number> | undefined} */
	let result;
	return {
		name: 'manual-type-check',
		hooks: {
			'astro:build:start'() {
				// Astro has written the types by this point, so only diagnostics need to run.
				result = new Promise((resolve) => {
					const child = start();
					child.on('error', (error) => {
						console.error(error);
						resolve(1);
					});
					child.on('close', (code) => resolve(code ?? 1));
				});
			},
			async 'astro:build:done'() {
				if (await result !== 0) throw new Error('Astro type check failed');
			},
		},
	};
}
