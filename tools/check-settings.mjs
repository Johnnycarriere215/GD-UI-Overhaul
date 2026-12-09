// Fails if any setting read from C++ is missing from mod.json, or vice versa
// for keys that look like they are only used at runtime. Catches the classic
// "getSettingValue on a key I forgot to add" crash before shipping.
import fs from 'node:fs';
import path from 'node:path';

const root = path.resolve(import.meta.dirname, '..');
const mod = JSON.parse(fs.readFileSync(path.join(root, 'mod.json'), 'utf8'));
const declared = new Set(Object.keys(mod.settings ?? {}));
const used = new Map();

function walk(dir) {
    for (const entry of fs.readdirSync(dir, { withFileTypes: true })) {
        const full = path.join(dir, entry.name);
        if (entry.isDirectory()) walk(full);
        else if (/\.(cpp|hpp)$/.test(entry.name)) {
            const text = fs.readFileSync(full, 'utf8');
            // Ours only: Mod::get()-> and the `mod` alias used throughout. Other
            // mods' settings (Ventilla's volume, for example) are not declared here.
            for (const m of text.matchAll(/(?:Mod::get\(\)|\bmod)->getSettingValue<[^>]+>\(\s*"([^"]+)"/g)) {
                if (!used.has(m[1])) used.set(m[1], path.relative(root, full));
            }
        }
    }
}
walk(path.join(root, 'src'));

let failed = false;
for (const [key, file] of [...used].sort()) {
    if (!declared.has(key)) {
        console.error(`MISSING in mod.json: "${key}" (read in ${file})`);
        failed = true;
    }
}
for (const key of [...declared].sort()) {
    if (!used.has(key)) console.log(`note: declared but not read: "${key}"`);
}
console.log(`${used.size} settings read, ${declared.size} declared`);
process.exit(failed ? 1 : 0);
