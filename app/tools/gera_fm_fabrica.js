// gera fm_fabrica.js do site: os 128 timbres de FM que a M-VAVE publica no codigo aberto do SMK-37
// (github.com/m-vave, app/factory_dx7.inc, Apache-2.0), 128 bytes cada um, no formato de banco do DX7
// uso: node app/tools/gera_fm_fabrica.js factory_dx7.inc pasta-do-site
const fs = require('fs'), [,, INC, SITE] = process.argv;
const b = Buffer.from([...fs.readFileSync(INC, 'utf8').matchAll(/0x([0-9a-f]{2})\b/gi)].map((m) => parseInt(m[1], 16)));
if (b.length !== 128 * 128) throw new Error('esperava 16384 bytes, veio ' + b.length);
fs.writeFileSync(SITE + '/fm_fabrica.js', `/* SPDX-License-Identifier: Apache-2.0
 * Upstream resource notice retained; M-VAVE extraction/packing, 2026.
 * Extracted from the FM-1_015.fwsc recovery resource.
 * Modified by M-VAVE: out-of-range legacy values clamped to standard DX7 limits.
 * Source: app/factory_dx7.inc of M-VAVE's open SMK37 firmware. Changed here for Stage 37: only the packaging (base64);
 * the site shows some names with an "FM" in front. License text: fw/LICENSE-Apache-2.0.txt */
window.PALCO_FM128 = '${b.toString('base64')}';
`);
