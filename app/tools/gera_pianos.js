// SPDX-License-Identifier: GPL-3.0-only
// os outros pianos da biblioteca do site (medidos por medir_pianos.py) -> pianos.js. O splendid e o kawai foram
// reprovados de ouvido em 22/12/2026: so o upright ficou. Uso: gera_pianos.js pasta-do-site
const fs = require('fs'), path = require('path'), R = path.resolve(__dirname, '../..');
const L = [['UPRIGHT', 'Piano de armário', 'upright']];
const out = L.map(([name, sub, f]) => ({ name, sub, b64: fs.readFileSync(path.join(R, 'sim/piano_' + f + '.bin')).toString('base64') }));
fs.writeFileSync(path.join(process.argv[2], 'pianos.js'), 'window.PALCO_PIANOS=' + JSON.stringify(out) + ';\n');
