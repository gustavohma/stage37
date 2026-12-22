#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Outros pianos para a biblioteca do site, no mesmo motor do PIANO: mede cada gravacao com medir_piano.py e grava o
timbre pronto (o mesmo formato de sim/piano.bin). As gravacoes ficam em ref/ (fora do git):
  splendid  Splendid Grand Piano (Akai), dominio publico segundo quem distribui: github sfzinstruments/SplendidGrandPiano
  kawai     VCSL, Grand Piano Kawai, CC0: github sgossner/VCSL
  upright   VCSL, Upright Piano Yamaha, CC0
As gravacoes destes pianos vem com o volume igualado; a dinamica (fraco, medio, forte) e o equilibrio entre graves e
agudos sao postos pela regua do piano que ja esta no teclado (Salamander), para o toque responder igual.
Uso: medir_pianos.py fonte saida.bin"""
import re, struct, sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path
import numpy as np, soundfile as sf
from scipy.signal import resample_poly
sys.path.insert(0, str(Path(__file__).parent))
import medir_piano as mp

REF = mp.ROOT / "ref"
N = {"C": 0, "C#": 1, "D": 2, "D#": 3, "E": 4, "F": 5, "F#": 6, "G": 7, "G#": 8, "A": 9, "A#": 10, "B": 11}
FS = mp.FS


def arquivos(fonte):
    """{midi: [fraco, medio, forte]}"""
    d = {}
    if fonte == "splendid":                       # B-1 = 23
        for p in (REF / "splendid-grand/Samples").glob("*.flac"):
            m = re.match(r"(PP|MP|MF|FF) ([A-G]#?)(-?\d)", p.name, re.I)
            if m:
                d.setdefault(N[m[2]] + 12 * (int(m[3]) + 2), {})[m[1].upper()] = p
        d = {k: [v.get("PP") or v.get("MP"), v.get("MP") or v.get("MF"), v.get("FF") or v.get("MF")] for k, v in d.items()}
    elif fonte == "kawai":
        for p in (REF / "vcsl-pianos/kawai").glob("*.wav"):
            m = re.match(r"GPiano_sus_([A-G]#?)(-?\d)_v(\d)", p.name)
            k = N[m[1]] + 12 * (int(m[2]) + 2)
            d.setdefault(21 if k == 22 else k, {})[int(m[3])] = p     # o "A#-1" deles soa la (27,3 Hz)
        d = {k: [v.get(2) or v.get(3), v.get(3) or v.get(4), v.get(4) or v.get(3)] for k, v in d.items()}
    else:
        for p in (REF / "vcsl-pianos/upright").glob("*.wav"):
            m = re.match(r"Upright1_Sus_([A-G]#?)(-?\d)_vl(\d)", p.name)
            d.setdefault(N[m[1]] + 12 * (int(m[2]) + 2), {})[int(m[3])] = p
        d = {k: [v.get(1) or v.get(2), v.get(2) or v.get(3), v.get(3) or v.get(2)] for k, v in d.items()}
    return {k: v for k, v in sorted(d.items()) if all(v)}


def grade(disp, passo):
    """as notas mais perto de uma grade de 'passo' semitons"""
    if not passo:
        return sorted(disp)
    out = []
    for g in range(21, 109, passo):
        k = min(disp, key=lambda x: (abs(x - g), x))
        if abs(k - g) <= 2 and k not in out:
            out.append(k)
    return out


def rms(x):
    o = mp.onset(x)
    return float(np.sqrt(np.mean(x[o:o + FS // 2] ** 2)))


def regua_nota(a):
    return rms(mp.load(*a))


def uma(a):
    m, arq, alvo = a

    def load(_, v):
        k = mp.LAYERS.index(v)
        x, fs = sf.read(arq[k], always_2d=True)
        if x.shape[1] == 1:
            x = np.repeat(x, 2, 1)
        x = resample_poly(x[:fs * 10], 1, 2, axis=0) if fs == 44100 else resample_poly(x[:fs * 10], 147, 320, axis=0) if fs == 48000 else resample_poly(x[:fs * 10], 147, 640, axis=0)
        x = x[:-int(0.06 * FS)]                    # o corte do fim do arquivo nao e som da corda
        return x[:FS * 9] * (alvo[k] / rms(x))
    mp.load, mp.midi = load, lambda _: m

    z = mp.note(str(m))
    if m >= 69 and z["res"] / z["tot"] > 0.5:      # agudos em que quase tudo e ataque gravado: o do medio e o do forte sao
        arq[1] = arq[2]                            # gravacoes diferentes e se anulam no meio do caminho; uma so resolve
        z = mp.note(str(m))
        z["igual"] = "  medio = forte"
    return z


def main():
    fonte, saida = sys.argv[1:3]
    disp = arquivos(fonte)
    for m in {"kawai": [80], "upright": [91]}.get(fonte, []):    # medidas ruins (saem fracas): as vizinhas cobrem
        disp.pop(m, None)
    notas = grade(disp, {"splendid": 3, "kawai": 3, "upright": 0}[fonte])
    nomes = sorted({p.name.split("v")[0] for p in (mp.ROOT / "amostras").glob("*.flac")} - {"C8"}, key=mp.midi)
    ms = [mp.midi(n) for n in nomes]
    with ProcessPoolExecutor(8) as ex:
        R = np.array(list(ex.map(regua_nota, [(n, v) for n in nomes for v in mp.LAYERS]))).reshape(-1, 3)
        db = 20 * np.log10(R)
        # a regua e suave: uma reta por partes nota a nota traria os altos e baixos do outro piano
        cur = [np.polyfit(ms, db[:, k], 4) for k in range(3)]
        Z = list(ex.map(uma, [(m, disp[m], [10 ** (np.polyval(c, m) / 20) for c in cur]) for m in notas]))
    modos, atk, zonas, first = b"", b"", b"", 0
    for z in Z:
        tune = 440 * 2 ** ((z["midi"] - 69) / 12) / (z["f0"] * np.sqrt(1 + z["B"]))
        st = np.log2(tune) * 1200
        w = 2 * np.pi * z["fr"] / FS * tune * 2 ** (np.interp(z["midi"], [21, 48, 72, 108], [-8, -1, 1, 14]) / 1200)
        for i in range(len(w)):
            modos += struct.pack("<8fI", w[i], z["dc"][i], *z["cc"][:, i].real, *z["cc"][:, i].imag, int(z["bus"][i]))
        zonas += struct.pack("<hhiii4f", z["midi"], len(w), first, len(atk), z["alen"], 2.2, z["k0"], *z["sc"])
        first += len(w)
        atk += z["codes"]
        t60 = 6.9 / z["dc"][0] / FS
        print(f"{z['midi']:4d} f0 {z['f0']:8.2f} ({st:+6.1f}c) B {z['B']:.6f} modos {len(w):3d}  corpo {z['snr']:5.1f} dB  "
              f"ataque/total {z['res'] / z['tot']:.2f}  dura {t60:5.1f} s  picos {' '.join('%.3f' % p for p in z['peak'])}{z.get('igual', '')}")
    out = struct.pack("<4I", len(Z), first, len(atk), 0) + zonas + modos + atk
    out += b"\0" * (-len(out) % 4)
    open(saida, "wb").write(out)
    print(f"{fonte}: {len(Z)} zonas, {first} modos, {len(out)} B")


if __name__ == "__main__":
    main()
