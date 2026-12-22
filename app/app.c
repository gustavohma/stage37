/* SPDX-License-Identifier: GPL-3.0-only */
/* PALCO: oito timbres escolhidos no site (um por pad) para o SMK-37, com uma camada opcional de dois deles, e um modo
 * controlador. A leitura das teclas, do pedal e das rodas segue a do Erik37 (Copyright (C) 2026 M. Geisler, MPL-2.0).
 *   pads de cima 1-8             o timbre principal
 *   pads de baixo 1-8            a camada; o mesmo pad de novo: desliga
 *   K1 brilho  K2 ataque  K3 release  K4 efeito: do timbre (KNOB BANK apagado, banco A) ou da camada (aceso, banco B)
 *   K5 sala do reverb  K6 toque  K7 tom  K8 volume geral (a tela mostra estes por 8 s depois de mexidos; FADER BANK deixa fixos)
 *   no banco B: K5 grave  K6 medio  K7 agudo (o equalizador do som todo); sem camada, K1-K4 ficam apagados
 *   faders                       volume do principal, volume do layer, reverb do principal, reverb do layer
 *   KNOB BANK                    banco A/B dos knobs K1-K4; tambem escolhe de quem e a oitava (OCTAVE -/+)
 *   < > juntos por 3 s           o timbre volta ao padrao de fabrica
 *   NOTE REPEAT                  Leslie lento / rapido (a roda de modulacao no alto tambem acelera)
 *   GLOBE                        timbres internos <-> controlador MIDI (pads = notas no canal 10, botoes e faders = CC)
 *   KNOB BANK + FADER BANK       no controlador: os pads viram os 16 canais das teclas (um so, ou segurando um, varios)
 *   FX                           panico: corta o som e manda soltar tudo nos 16 canais
 * O MIDI sai por USB e pela saida MIDI OUT (TRS). */
#include "fastmath.h"
#include "dsp/palco.h"
#include "tela_arte.h"
#include "banco_padrao.h"

/* O mesmo firmware no FM-1, como MODULO DE SOM: as notas chegam pela entrada MIDI IN (TRS) ou pelo USB, de outro
 * teclado; o FM-1 nao toca pelas proprias teclas e nao tem modo controlador.
 *   teclas brancas 1-8           o timbre principal; 9-16: o layer (a mesma de novo desliga); segurar a do timbre 3 s: salva
 *   K1-K4                        4 paginas (SELECT ou EDIT): TIMBRE brilho, ataque, release, efeito (do timbre ou do layer: SEL)
 *                                MISTURA volume e reverb do timbre e do layer; EQ grave, medio, agudo; GERAL sala, velocity, tom
 *   PRESET / ALGORITHM           o timbre / o layer, um a um        MASTER  o volume geral
 *   OCTAVE -/+  a oitava do timbre (ou do layer, SEL)   LFO  Leslie   ARP  segura as notas   FX  panico
 *   SAVE 3 s  salva os ajustes do timbre   ENV 3 s  o timbre volta ao de fabrica   HOME  a carga do processador */
#if defined(BOARD_SMK37) && BOARD_SMK37
#define STAGE_SMK 1
#define fm_hold 0u
#else
#define STAGE_SMK 0
#define SMK_NKEYBED 1
enum { SB_KNOB_BANK, SB_FADER_BANK, SB_LEFT, SB_RIGHT, NSB };
enum { SMK_PADS_OWN = 2 };
static uint64_t plat_keybed(void) { return 0u; }
static uint64_t plat_keybed_hits(void) { return 0u; }
static int plat_keybed_vel(int k) { (void)k; return 0; }
static int plat_battery_raw(void) { return 0; }
static uint32_t plat_smk_buttons(void) { return 0u; }
static void plat_smk_leds(uint32_t lit) { (void)lit; }
static void plat_smk_pads(int layout) { (void)layout; }
static uint32_t plat_pad_hits(void) { return 0u; }
static uint32_t plat_pads_held(void) { return 0u; }
static int plat_fader(int i) { (void)i; return -1; }
static int plat_wheels(int32_t *pitch, int32_t *modw) { (void)pitch; (void)modw; return 0; }
static int plat_pedal_raw(void) { return -1; }
static void plat_pad_rgb(int pad, uint8_t r, uint8_t g, uint8_t b) { (void)pad; (void)r; (void)g; (void)b; }
static void plat_pad_lights(int app) { (void)app; }
static volatile uint32_t fm_hold;            /* o botao ARP segura as notas, como um pedal */
#endif

#define K_FUNDO RGB(6, 9, 8)
#define K_CARTA RGB(18, 25, 22)
#define K_LINHA RGB(38, 52, 45)
#define K_FRACO RGB(96, 112, 104)
#define K_TEXTO RGB(176, 192, 184)
#define K_BRANCO RGB(244, 250, 246)
#define K_VERDE RGB(46, 230, 112)
#define K_VERDE2 RGB(16, 74, 42)

/* --------------------------------------------------------------- ajustes */
#define SET_MAGIC 0x41434C50u                /* "PLCA" */
typedef struct {
    uint32_t magic;
    uint8_t main, layer;                     /* pad do timbre; layer S_OFF: desligada */
    uint8_t lmain, llayer, reverb, curve;
    int8_t octave, loct;
    uint8_t ctrl, fast;                      /* ctrl: modo controlador */
    uint8_t tone[NSLOT], fx[NSLOT];
    uint8_t reverb2, release;                /* reverb2: o do layer; release: o do piano (25 = natural) */
    int8_t moct, transp;                     /* transp: o tom, em semitons (K8) */
    uint8_t rsize, master;                   /* rsize: o tamanho do reverb (K6), 50 = o padrao; master: o volume geral (K1) */
    /* o que foi guardado para cada timbre (segurar o pad dele 3 s): volume, reverb, release, oitava, cutoff e efeito;
     * has: quais tem. Sem isso, o timbre volta ao padrao de fabrica cada vez que e escolhido */
    uint8_t has, s_lvl[NSLOT], s_rev[NSLOT], s_rel[NSLOT], s_tone[NSLOT], s_fx[NSLOT];
    int8_t s_oct[NSLOT];
    uint8_t cur_fab;                         /* 1: estes ajustes ja passaram pelo toque de fabrica novo (CUR_FAB) */
    uint8_t km_lo, km_hi;                    /* os canais das teclas (bit c: canal c + 1); 0: so o canal 1 */
    /* moct: a oitava so do timbre principal (octave: a das teclas, no controlador) */
    /* da 1.1: ataque e release de cada timbre (K2 e K3, nos dois bancos de knobs) e o ataque guardado (s_rel ja existia);
     * release (o campo antigo, so do piano) fica sem uso */
    uint8_t atk[NSLOT], rel[NSLOT], s_atk[NSLOT];
    /* o pedal (GLOBE + K7 ou o site): 0 aprende o repouso ao ligar, 1 solto le alto, 2 solto le baixo, 3 expressao; ped_site: o que o
     * mapa do site pedia da ultima vez (um mapa novo com outro valor vale; mexer no teclado depois vale tambem) */
    uint8_t ped, ped_site, cur_site;         /* cur_site: o toque que o mapa do site pedia (como ped_site) */
    int8_t eq[3];                            /* o equalizador (banco B: K5 grave, K6 medio, K7 agudo), -12..12 dB */
} settings_t;
#define SET_SEM_EQ ((__builtin_offsetof(settings_t, eq) + 3u) & ~3u)   /* os testes da 1.1 de antes do equalizador */
#define CUR_FAB (STAGE_SMK ? 2 : 1)          /* o toque de fabrica: PESADO no SMK-37, NORMAL no FM-1 */
#define SET_V10 __builtin_offsetof(settings_t, atk)   /* o tamanho dos ajustes gravados pela 1.0 */
static settings_t set;
static uint8_t set_dirty;
static uint32_t set_at;

static const char *const FXN[7] = {"EFEITO", "CHORUS", "TREMOLO", "LESLIE", "ABERTURA", "AMBIENTE", "SHIMMER"};
static const uint8_t FXD[7] = {50, 45, 35, 0, 50, 60, 60};   /* Leslie: comeca lento */
static const char *const CURVA[4] = {"LEVE", "NORMAL", "PESADO", "FIXO"};
/* modo controlador: o mapa vem do banco (montado no site); sem ele, estes valores. Botoes: K1..K8 (o K5 e o volume
 * geral do aparelho e nao manda MIDI). Pads: 0..7 em cima, 8..15 embaixo. */
typedef struct { uint8_t mode, num, ch, cor, v1, v2, clen; const uint8_t *cus; } cpad_t;
enum { CP_NOTE, CP_CC, CP_TOGGLE, CP_PC, CP_CUSTOM };
/* as cores dos pads (o site mostra as mesmas): 0 verde, vermelho, laranja, amarelo, azul, ciano, roxo, rosa, branco */
#define NCOR 9
static const uint8_t PK_CORES[NCOR][3] = {{10, 255, 70}, {255, 20, 10}, {255, 90, 0}, {255, 200, 0}, {10, 60, 255},
                                           {0, 220, 255}, {150, 30, 255}, {255, 40, 160}, {220, 255, 220}};
/* o mapa e lido direto do banco, sem copia (a RAM pequena esta no limite): "PKC3" (1.0, um banco so; o banco 2 fica no
 * padrao) ou "PKC4" (dois bancos, faixas min/max, valores dos pads e Custom). Sem mapa, o padrao abaixo. */
static const uint8_t *cmap;
static uint8_t cmap4;
static void ctl_load(void)
{
    cmap = pk_ctlmap();
    cmap4 = cmap && cmap[3] == '4';
}
static void knob_of(int i, uint8_t *o)       /* i: 0..7 banco 1, 8..15 banco 2; o: CC, canal, min, max */
{
    static const uint8_t K[16] = {74, 71, 73, 72, 70, 75, 76, 77, 102, 103, 104, 105, 106, 107, 108, 109};
    const uint8_t *m = cmap, *p;
    int b = i >> 3, j = i & 7;
    o[0] = K[i], o[1] = 0, o[2] = 0, o[3] = 127;
    if (m && (b == 0 || cmap4)) {
        p = m + (b ? 196 : 4) + j * 2;
        o[0] = p[0] & 127, o[1] = p[1] & 15;
        if (cmap4)
            p = m + (b ? 212 : 172) + j * 2, o[2] = p[0] & 127, o[3] = p[1] & 127;
    }
}
static void fader_of(int i, uint8_t *o)      /* i: 0..3 banco 1, 4..7 banco 2 */
{
    static const uint8_t F[8] = {7, 11, 91, 93, 110, 111, 112, 113};
    const uint8_t *m = cmap, *p;
    int b = i >> 2, j = i & 3;
    o[0] = F[i], o[1] = 0, o[2] = 0, o[3] = 127;
    if (m && (b == 0 || cmap4)) {
        p = m + (b ? 228 : 20) + j * 2;
        o[0] = p[0] & 127, o[1] = p[1] & 15;
        if (cmap4)
            p = m + (b ? 236 : 188) + j * 2, o[2] = p[0] & 127, o[3] = p[1] & 127;
    }
}
static void pad_of(int i, cpad_t *p)         /* i: 0..15 banco 1, 16..31 banco 2 (0..7 em cima, 8..15 embaixo) */
{
    const uint8_t *m = cmap, *a, *x;
    int b = i >> 4, j = i & 15;
    p->mode = CP_NOTE, p->num = (uint8_t)((b ? 52 : 36) + (j < 8 ? j + 8 : j - 8)), p->ch = 9, p->cor = (uint8_t)(b ? 4 : 0);
    p->v1 = 0, p->v2 = 127, p->clen = 0, p->cus = 0;
    if (m && (b == 0 || cmap4)) {
        a = m + (b ? 244 : 28) + j * 4;
        x = m + (b ? 308 : 92) + j * 4;
        p->mode = a[0] <= (cmap4 ? CP_CUSTOM : CP_PC) ? a[0] : CP_NOTE;
        p->num = a[1] & 127, p->ch = a[2] & 15, p->cor = a[3] < NCOR ? a[3] : 0;
        if (p->mode == CP_PC)            /* MSB e LSB do banco: 255 = nao manda */
            p->v1 = x[0], p->v2 = x[1];
        else if (cmap4)
            p->v1 = x[0] & 127, p->v2 = x[1] & 127;
        if (p->mode == CP_CUSTOM)
            p->clen = x[2] <= 16u ? x[2] : 0, p->cus = m + 372 + i * 16;
    }
}
static int ctl_ped(void) { return cmap4 && cmap[884] <= 3u ? cmap[884] : 255; }   /* o pedal que o site pediu (255: nada) */
static int ctl_cur(void) { return cmap4 && cmap[888] <= 3u ? cmap[888] : 255; }   /* o toque que o site pediu */
/* as rodas no controlador: o canal do mapa (bit c) ou os das teclas; o CC do modulation */
static uint32_t roda_mask(int w, uint32_t km) { return set.ctrl && cmap4 && cmap[885 + w] < 16u ? 1u << cmap[885 + w] : km; }
static uint32_t mod_cc(void) { return set.ctrl && cmap4 && cmap[887] < 128u ? cmap[887] : 1u; }
/* o pedal de expressao: CC (11), canal (o das teclas), min, max */
static void exp_of(uint8_t *o, uint32_t km, uint32_t *mask)
{
    o[0] = cmap4 && cmap[889] < 128u ? cmap[889] : 11u;
    o[1] = 0, o[2] = cmap4 ? cmap[891] & 127u : 0u, o[3] = cmap4 ? cmap[892] & 127u : 127u;
    *mask = cmap4 && cmap[890] < 16u ? 1u << cmap[890] : km;
}

static int first_slot(void)
{
    int i;
    for (i = 0; i < NSLOT && !pk_slot(i); i++)
        ;
    return i < NSLOT ? i : 0;
}
/* o timbre s entra como principal (part 0) ou camada (1): os seus ajustes guardados, ou os de fabrica */
static void slot_load(int s, int part)
{
    const uint8_t *m = pk_ctlmap();
    const pkb_slot *S = pk_slot(s);
    int h = set.has >> s & 1u;
    int t0 = m && m[156 + 2 * s] <= 100 ? m[156 + 2 * s] : 50, r0 = m && m[157 + 2 * s] <= 100 ? m[157 + 2 * s] : 30;
    set.tone[s] = (uint8_t)(h ? set.s_tone[s] : t0);
    set.fx[s] = h ? set.s_fx[s] : FXD[S && S->fx < 7 ? S->fx : 0];
    set.atk[s] = h ? set.s_atk[s] : 0;
    set.rel[s] = h ? set.s_rel[s] : 25;
    if (part == 0) {
        set.reverb = (uint8_t)(h ? set.s_rev[s] : r0);
        set.moct = h ? set.s_oct[s] : 0;
        if (h)
            set.lmain = set.s_lvl[s];
    } else {
        set.reverb2 = (uint8_t)(h ? set.s_rev[s] : r0);
    }
}
static void settings_defaults(void)
{
    int i;
    memset(&set, 0, sizeof set);
    set.magic = SET_MAGIC;
    set.main = (uint8_t)first_slot();
    set.layer = S_OFF;
    set.lmain = 85;
    set.llayer = 60;
    set.reverb = 30;
    set.reverb2 = 30;
    set.release = 25;
    set.rsize = 50;
    set.master = 80;
    set.curve = CUR_FAB;
    set.cur_fab = 1;
    set.ped_site = set.cur_site = 255;
    for (i = 0; i < NSLOT; i++)
        set.tone[i] = 50, set.fx[i] = FXD[pk_slot(i) && pk_slot(i)->fx < 7 ? pk_slot(i)->fx : 0], set.rel[i] = 25;
    slot_load(set.main, 0);
}
static int settings_ok(void)
{
    int i;
    if (set.magic != SET_MAGIC || !pk_slot(set.main) || (set.layer != S_OFF && !pk_slot(set.layer)) || set.layer == set.main ||
        set.lmain > 100 || set.llayer > 100 || set.reverb > 100 || set.reverb2 > 100 || set.release > 100 || set.curve > 3 || set.octave < -2 || set.octave > 2 ||
        set.loct < -2 || set.loct > 2 || set.moct < -2 || set.moct > 2 || set.transp < -12 || set.transp > 12 || set.rsize > 100 || set.master > 100 || set.ctrl > 1 || set.fast > 1 || set.ped > 3 ||
        set.eq[0] < -12 || set.eq[0] > 12 || set.eq[1] < -12 || set.eq[1] > 12 || set.eq[2] < -12 || set.eq[2] > 12)
        return 0;
    for (i = 0; i < NSLOT; i++)
        if (set.tone[i] > 100 || set.fx[i] > 100 || set.atk[i] > 100 || set.rel[i] > 100 || set.s_atk[i] > 100 || set.s_rel[i] > 100)
            return 0;
    return 1;
}
static uint8_t touch_tab[128];
static volatile float master_g = 0.64f;     /* o volume geral (K1), ja ao quadrado; o botao MASTER do aparelho virou o efeito */
static void apply(void)
{
    static const float EXP[4] = {0.60f, 0.95f, 1.6f, 0.0f};
    int i;
    for (i = 0; i < 128; i++)
        touch_tab[i] = set.curve == 3 ? 100u : (uint8_t)clamp((int32_t)(1.0f + 126.0f * fm_powf((float)(i ? i : 1) / 127.0f, EXP[set.curve]) + 0.5f), 1, 127);
    for (i = 0; i < NSLOT; i++) {
        pk_tone(i, (float)set.tone[i] * 0.01f);
        pk_fx(i, (float)set.fx[i] * 0.01f);
        pk_atk(i, (float)set.atk[i] * 0.01f);
        pk_rel(i, (float)set.rel[i] * 0.01f);
    }
    pk_reverb2(0, (float)set.reverb * 0.01f);
    pk_reverb2(1, (float)set.reverb2 * 0.01f);
    pk_revsize((float)set.rsize * 0.01f);
    pk_eq(0, set.eq[0]), pk_eq(1, set.eq[1]), pk_eq(2, set.eq[2]);
    master_g = (float)(set.master * set.master) * 1e-4f;
    pk_level(0, (float)(set.lmain * set.lmain) * 1e-4f);
    pk_level(1, (float)(set.llayer * set.llayer) * 1e-4f);
}
static void changed(void)
{
    set_dirty = 1;
    set_at = plat_ms();
    apply();
}

/* --------------------------------------- do laco principal para o audio */
enum { EV_MAIN, EV_LAYER, EV_LOCT, EV_OFF, EV_MOCT };
#define EVQ 32u
static volatile uint32_t evq[EVQ], evq_w, evq_r;
static void ev_put(uint32_t type, uint32_t v)
{
    uint32_t w = evq_w;
    if (w - evq_r < EVQ) {
        evq[w % EVQ] = type << 24 | (v & 0xFFFFu);
        evq_w = w + 1u;
    }
}

/* ----------------------------------------------------------------- audio */
static struct {
    uint8_t key_note[SMK_NKEYBED];
    uint16_t key_mask[SMK_NKEYBED];          /* em que canais a nota de cada tecla saiu (o soltar vai para os mesmos) */
    uint32_t km, sus_mask;                   /* os canais na ultima leitura; os que receberam o pedal apertado */
    uint64_t held;
    uint32_t kb_note[4];
    int jack, midi_sus, sus;
    int rest, init, cand, n;
    int bend_sent, mod_sent;
    uint32_t gk;                             /* GLOBE + teclas: os canais que as teclas 1 a 16 estao escolhendo */
    int emin, emax, eavg, esent;             /* o pedal de expressao: a faixa que ele ja mostrou, a media e o ultimo valor (-1: nada) */
} au;
/* GLOBE seguro (a tela escreve, o audio le): as teclas nao tocam; as 16 primeiras escolhem os canais (glob_req, que a
 * tela aplica: bit 31 = tem pedido) */
static volatile uint32_t glob_held, glob_req, exp_new;   /* exp_new: o pedal de expressao mandou (a tela mostra) */
static float gain_now;

/* A saida MIDI OUT (TRS) do SMK-37: quem manda (o laco principal ou o audio) poe os bytes numa fila; o temporizador, a
 * 10 kHz, entrega um de cada vez a UART e nunca espera por ela (o modelo do SMKSYNTH, de Marcus Padrini, GPL-3.0). */
#define TRS_N 512u
static uint8_t trs_q[TRS_N] PLAT_POOL;      /* na area grande: a RAM pequena esta quase cheia */
static volatile uint32_t trs_w, trs_r;
static uint32_t trs_msgs, trs_last;          /* quantas mensagens entraram na fila e a ultima (o simulador confere) */
#ifdef APP_FAST
#include "hal/smk_uart_tx.h"
static uint8_t trs_busy;
void app_fast(void)
{
    if (trs_busy && !smk_uart1_tx_done())
        return;
    if (trs_r == trs_w) {
        trs_busy = 0;
        return;
    }
    smk_uart1_tx_put(trs_q[trs_r % TRS_N]);
    trs_r = trs_r + 1u;
    trs_busy = 1;
}
#endif
static void trs_msg(uint32_t st, uint32_t d1, uint32_t d2)
{
    uint32_t f = plat_lock(), w = trs_w;
    if (w - trs_r <= TRS_N - 3u) {           /* fila cheia (cabo lento demais para o que se pede): a mensagem se perde */
        trs_q[w++ % TRS_N] = (uint8_t)st;
        trs_q[w++ % TRS_N] = (uint8_t)(d1 & 127u);
        if ((st & 0xE0u) != 0xC0u)           /* Program Change tem um byte so */
            trs_q[w++ % TRS_N] = (uint8_t)(d2 & 127u);
#ifdef APP_FAST
        RING_PUBLISH();                      /* os bytes na memoria antes de o temporizador ver o indice novo */
#endif
        trs_w = w;
        trs_msgs++;
        trs_last = st << 16 | (d1 & 127u) << 8 | (d2 & 127u);
    }
#ifndef APP_FAST
    trs_r = trs_w;                           /* sem a UART (simulador): a fila esvazia na hora */
#endif
    plat_unlock(f);
}
#if defined(APP_LOOP) && defined(STAGE_BLE)
/* o Bluetooth MIDI do modo controlador (app/radio/ble_own.c, a pilha propria da fm1-base como no SMKSYNTH) */
int stage_ble_liga(int on);
void stage_ble_poll(void);
int stage_ble_estado(void);
int stage_ble_envia(uint32_t st, uint32_t d1, uint32_t d2);
#define BLE_ENVIA(st, d1, d2) stage_ble_envia(st, d1, d2)
#else
#define BLE_ENVIA(st, d1, d2) ((void)0)
static int stage_ble_estado(void) { return 0; }
#endif
/* a linha K8 BLUETOOTH dos ajustes: so no firmware com Bluetooth (compila.py --ble) e no simulador */
#if defined(STAGE_BLE) || defined(PLAT_HOST)
#define TEM_BLE 1
#else
#define TEM_BLE 0
#endif
#if TEM_BLE
static uint8_t ble_quer;                     /* o Bluetooth no modo controlador (GLOBE + K8). Comeca desligado a cada partida: se o radio
                                             * derrubar o teclado, ele volta sem radio (nada de reiniciar em roda) */
#endif
static void midi_ch(uint32_t st, uint32_t d1, uint32_t d2)
{
    plat_midi_send((st >> 4) | st << 8 | d1 << 16 | d2 << 24, TO_USB);
    trs_msg(st, d1, d2);
    BLE_ENVIA(st, d1, d2);
}
/* pad Custom: os bytes do mapa como estao (SysEx ou mensagens comuns). No USB vao em pacotes de 3 (o SysEx com CIN 4 e o
 * fim com 5, 6 ou 7); no MIDI OUT, um atras do outro */
static void midi_raw(const uint8_t *b, uint32_t n)
{
    uint32_t i = 0, f, w;
    while (i < n) {
        uint32_t s = b[i], x[3] = {0, 0, 0}, c = 0, cin;
        if (s == 0xF0u) {
            while (i < n) {
                c = 0, x[0] = x[1] = x[2] = 0;
                while (c < 3u && i < n)
                    if ((x[c++] = b[i++]) == 0xF7u)
                        break;
                cin = x[c - 1] == 0xF7u || i >= n ? 4u + c : 4u;
                plat_midi_send(cin | x[0] << 8 | x[1] << 16 | x[2] << 24, TO_USB);
                if (cin != 4u)
                    break;
            }
            continue;
        }
        c = s < 0x80u ? 1u : s < 0xF0u ? ((s & 0xE0u) == 0xC0u ? 2u : 3u) : s == 0xF2u ? 3u : s == 0xF1u || s == 0xF3u ? 2u : 1u;
        cin = s < 0x80u ? 0u : s < 0xF0u ? s >> 4 : c == 3u ? 3u : c == 2u ? 2u : s >= 0xF8u ? 15u : 5u;
        for (w = 0; w < c && i < n; w++)
            x[w] = b[i++];
        if (cin) {
            plat_midi_send(cin | x[0] << 8 | x[1] << 16 | x[2] << 24, TO_USB);
            if (x[0] >= 0x80u && x[0] < 0xF0u)
                BLE_ENVIA(x[0], x[1], x[2]);
        }
    }
    f = plat_lock(), w = trs_w;
    if (w - trs_r <= TRS_N - n) {
        for (i = 0; i < n; i++)
            trs_q[w++ % TRS_N] = b[i];
#ifdef APP_FAST
        RING_PUBLISH();
#endif
        trs_w = w;
        trs_msgs++;
    }
#ifndef APP_FAST
    trs_r = trs_w;
#endif
    plat_unlock(f);
}
/* os canais das teclas, das rodas e do pedal (bit c: canal c + 1): um, ou varios empilhados pelos pads de canal */
static volatile uint32_t kmask = 1u;
static uint32_t kmask_get(void)
{
    uint32_t m = (uint32_t)set.km_lo | (uint32_t)set.km_hi << 8;
    return m ? m : 1u;
}
static void midi_many(uint32_t mask, uint32_t st, uint32_t d1, uint32_t d2)   /* a mesma mensagem em cada canal de mask */
{
    uint32_t c;
    for (c = 0; c < 16u; c++)
        if (mask >> c & 1u)
            midi_ch(st | c, d1, d2);
}
static void keybed_poll(void)
{
    uint64_t hits = plat_keybed_hits(), now = plat_keybed(), off = au.held & ~now;
    uint32_t k;
    int32_t pw, mw;
    int snd = !set.ctrl;
    uint32_t km = kmask;
#if !STAGE_SMK
    (void)hits, (void)now, (void)off, (void)k, (void)pw, (void)mw, (void)snd, (void)km;
    pk_leslie(set.fast || au.mod_sent > 76); /* FM-1: as teclas nao tocam; o Leslie pelo LFO ou pela roda do outro teclado */
    return;
#endif
    if (km != au.km) {                       /* os canais mudaram: os que sairam voltam ao repouso, os que entraram recebem as rodas e o pedal de agora */
        uint32_t out = au.km & ~km, in = km & ~au.km;
        if (au.bend_sent && roda_mask(0, km) == km) {
            uint32_t o = (uint32_t)clamp(8192 + au.bend_sent * 8191 / 124, 0, 16383);
            midi_many(out, 0xE0u, 0u, 64u);
            midi_many(in, 0xE0u, o & 127u, o >> 7);
        }
        if (au.mod_sent && roda_mask(1, km) == km) {
            midi_many(out, 0xB0u, mod_cc(), 0u);
            midi_many(in, 0xB0u, mod_cc(), (uint32_t)au.mod_sent);
        }
        if (au.sus) {
            midi_many(in, 0xB0u, 64u, 127u);
            au.sus_mask |= in;
        }
        au.km = km;
    }
    for (k = 0; (hits | off) && k < SMK_NKEYBED; k++) {
        uint64_t b = (uint64_t)1u << k;
        uint32_t nt = au.key_note[k];
        if (((off & b) || ((hits & b) && (au.held & b))) && au.key_mask[k]) {
            au.kb_note[nt >> 5] &= ~(1u << (nt & 31u));
            pk_note_off((int)nt);
            midi_many(au.key_mask[k], 0x80u, nt, 0u);
            au.key_mask[k] = 0;
        }
        if ((hits & b) && glob_held) {       /* GLOBE + tecla: um canal; com outra das 16 segura, soma */
            if (k < 16u) {
                au.gk = (now & 0xFFFFu & ~(uint32_t)b) ? au.gk | 1u << k : 1u << k;
                glob_req = au.gk | 1u << 31;
            }
        } else if (hits & b) {
            uint32_t v = touch_tab[plat_keybed_vel((int)k) & 127];
            nt = (uint32_t)clamp(48 + (int)k + set.transp + (snd ? 0 : 12 * set.octave), 0, 127);   /* nos timbres a oitava e de cada camada */
            au.key_note[k] = (uint8_t)nt;
            au.key_mask[k] = (uint16_t)km;
            if (snd)
                pk_note_on((int)nt, (int)v);
            midi_many(km, 0x90u, nt, v);
            if (now & b) {
                au.kb_note[nt >> 5] |= 1u << (nt & 31u);
            } else {
                pk_note_off((int)nt);
                midi_many(km, 0x80u, nt, 0u);
            }
        }
    }
    au.held = now;
    if (plat_wheels(&pw, &mw)) {
        int32_t b = pw < -3 ? pw + 3 : pw > 3 ? pw - 3 : 0, m = mw < 8 ? 0 : mw > 127 ? 127 : mw;
        pk_bend((float)b * (2.0f / 124.0f));
        pk_mod(m ? (float)(m - 8) * (1.0f / 119.0f) : 0.0f);
        pk_leslie(set.fast || m > 76);
        if (b != au.bend_sent) {
            uint32_t o = (uint32_t)clamp(8192 + b * 8191 / 124, 0, 16383);
            au.bend_sent = b;
            midi_many(roda_mask(0, km), 0xE0u, o & 127u, o >> 7);
        }
        if (m != au.mod_sent) {
            au.mod_sent = m;
            midi_many(roda_mask(1, km), 0xB0u, mod_cc(), (uint32_t)m);
        }
    }
    {                                        /* o pedal: o repouso e aprendido quando a leitura para quieta numa ponta */
        int raw = plat_pedal_raw(), d;
        if (set.ped == 3) {                  /* expressao: a faixa e aprendida pisando ate o fim nos dois lados */
            au.jack = 0;
            if (raw >= 0) {
                au.eavg = au.eavg < 0 ? raw << 2 : (au.eavg * 3 + (raw << 2)) >> 2;
                raw = au.eavg >> 2;
                if (au.emin < 0)
                    au.emin = au.emax = raw;
                au.emin = raw < au.emin ? raw : au.emin;
                au.emax = raw > au.emax ? raw : au.emax;
                if (au.emax - au.emin >= 160) {   /* ja andou o bastante: manda */
                    uint8_t o[4];
                    uint32_t m;
                    int dz = (au.emax - au.emin) >> 5;    /* uma folga em cada ponta: o fim do curso chega a 0 e a 127 */
                    int q = clamp((raw - au.emin - dz) * 127 / (au.emax - au.emin - 2 * dz), 0, 127);
                    exp_of(o, km, &m);
                    q = o[2] + ((int)o[3] - o[2]) * q / 127;
                    if (au.esent < 0 || q - au.esent >= 2 || au.esent - q >= 2 || ((q == o[2] || q == o[3]) && q != au.esent)) {
                        au.esent = q;
                        midi_many(m, 0xB0u, o[0], (uint32_t)q);
                        exp_new = 1;
                    }
                }
            }
            raw = -1;
        } else if (set.ped)                  /* escolhido (GLOBE + K7 ou o site): o repouso e fixo */
            au.rest = set.ped == 1 ? 1023 : 0, au.init = 1;
        if (raw < 0) {
            au.jack = 0;
        } else if (!au.init) {
            d = raw - au.cand;
            if (d < -24 || d > 24) {
                au.cand = raw;
                au.n = 0;
            } else if (++au.n >= 128 && (au.cand < 200 || au.cand > 823)) {
                au.rest = au.cand;
                au.init = 1;
            }
        } else {
            d = raw - au.rest;
            d = d < 0 ? -d : d;
            au.jack = d > (au.jack ? 220 : 320);
        }
    }
}
static void midi_poll(void)
{
    uint32_t pkt;
    int port;
    while (plat_midi_in(&pkt, &port)) {
        uint32_t st = (pkt >> 8) & 0xF0u, d1 = (pkt >> 16) & 0x7Fu, d2 = (pkt >> 24) & 0x7Fu;
        if (set.ctrl)
            continue;                        /* no modo controlador o som interno fica calado */
        if ((st == 0x90u || st == 0x80u) && (au.kb_note[d1 >> 5] >> (d1 & 31u) & 1u))
            continue;                        /* eco do computador */
        if (st == 0x90u && d2)
            pk_note_on((int)d1, touch_tab[d2]);
        else if (st == 0x80u || st == 0x90u)
            pk_note_off((int)d1);
        else if (st == 0xB0u && d1 == 64u)
            au.midi_sus = d2 >= 64u;
        else if (st == 0xB0u && d1 == 1u) {
            pk_mod((float)d2 / 127.0f);
            if (!STAGE_SMK)
                au.mod_sent = (int)d2;       /* FM-1: a roda do outro teclado no alto acelera o Leslie */
        }
        else if (st == 0xB0u && (d1 == 120u || d1 == 123u))
            pk_all_off();
        else if (st == 0xE0u)
            pk_bend((float)((int)(d1 | d2 << 7) - 8192) * (2.0f / 8192.0f));
    }
}
static void events_poll(void)
{
    while (evq_r != evq_w) {
        uint32_t e = evq[evq_r % EVQ];
        int v = (int)(e & 0xFFFFu);
        evq_r = evq_r + 1u;
        switch (e >> 24) {
        case EV_MAIN: pk_part(0, v); break;
        case EV_LAYER: pk_part(1, v); break;
        case EV_LOCT: pk_part_oct(1, (v - 2) * 12); break;
        case EV_MOCT: pk_part_oct(0, (v - 2) * 12); break;
        case EV_OFF: pk_all_off(); break;
        }
    }
}
#include "pen_toca.h"                        /* o pendrive: tocar WAV junto (compila.py --pendrive; no simulador, PALCO_PEN) */
void app_render(int32_t *lr, uint32_t n, uint32_t master_q12)
{
    static float l[PK_BLK], r[PK_BLK];
    uint32_t s, i;
    float g = master_g * 8300000.0f;
    (void)master_q12;
    for (s = 0; s + PK_BLK <= n; s += PK_BLK) {
        int sus;
        if (!(s & 63u)) {
            events_poll();
            keybed_poll();
            midi_poll();
            sus = au.jack | au.midi_sus | (int)fm_hold;
            if (sus != au.sus) {
                au.sus = sus;
                pk_sustain(sus && !set.ctrl);
                if (!STAGE_SMK) {                /* FM-1: modulo, nao manda MIDI */
                } else if (sus) {
                    au.sus_mask = kmask;
                    midi_many(au.sus_mask, 0xB0u, 64u, 127u);
                } else {                     /* solta tambem nos canais que as teclas ja deixaram */
                    midi_many(au.sus_mask | kmask, 0xB0u, 64u, 0u);
                    au.sus_mask = 0;
                }
            }
        }
        pk_render(l, r);
#if PEN
        if (pen.toca)
            pen_mistura(l, r, PK_BLK);       /* a musica do pendrive, antes do volume geral */
#endif
        for (i = 0; i < PK_BLK; i++) {
            gain_now += (g - gain_now) * 0.004f;
            lr[2u * (s + i)] = (int32_t)(l[i] * gain_now);
            lr[2u * (s + i) + 1u] = (int32_t)(r[i] * gain_now);
        }
    }
}
void app_panic(void) { pk_panic(); }
void app_overload(void) { pk_shed(); }
static uint8_t sem_banco;                    /* nenhum timbre no teclado: a tela avisa */
void app_init(void)
{
    const void *bank = BANCO_PADRAO;
    int i, k;
#ifdef PLAT_HOST
    static uint8_t outro[1 << 20];           /* no simulador: PALCO_BANCO=arquivo.plb testa um banco montado pelo site */
    if (getenv("PALCO_BANCO")) {
        FILE *f = fopen(getenv("PALCO_BANCO"), "rb");
        if (f && fread(outro, 1, sizeof outro, f) > 400)
            bank = outro;
        if (f)
            fclose(f);
    }
#endif
    au.emin = au.eavg = au.esent = -1;
    pk_init();
    if (pk_bank_ext())
        bank = pk_bank_ext();
#ifdef PLAT_HOST
    if (getenv("PALCO_SEM_BANCO"))           /* testa um firmware sem banco nenhum */
        bank = "nada";
    if (pk_bank(bank) != 0 && !getenv("PALCO_SEM_BANCO"))
#else
    if (pk_bank(bank) != 0)
#endif
        pk_bank(BANCO_PADRAO);
    ctl_load();
    i = plat_store_load(OBJ_SETTINGS, &set, sizeof set);
    if (i == (int)SET_V10) {                 /* ajustes da 1.0: o release era so do piano principal; o resto comeca no natural */
        for (k = 0; k < NSLOT; k++)
            set.atk[k] = set.s_atk[k] = 0, set.rel[k] = 25;
        if (set.release <= 100)
            set.rel[set.main] = set.release;
        set.ped = 0, set.ped_site = set.cur_site = 255;
        i = (int)SET_SEM_EQ;
    }
    if (i == (int)SET_SEM_EQ && SET_SEM_EQ != sizeof set) {
        set.eq[0] = set.eq[1] = set.eq[2] = 0;
        i = (int)sizeof set;
    }
    if (i != (int)sizeof set || !settings_ok())
        settings_defaults();
    if (ctl_ped() != 255 && ctl_ped() != set.ped_site)   /* um mapa novo do site com outro pedal: vale o do site */
        set.ped = set.ped_site = (uint8_t)ctl_ped();
    if (!set.cur_fab) {                      /* ajustes gravados quando o toque de fabrica era NORMAL: quem estava nele passa
                                              * uma vez para o de agora (LEVE, FIXO e o NORMAL pedido no site ficam) */
        if (set.curve == 1 && set.cur_site != 1)
            set.curve = CUR_FAB;
        set.cur_fab = 1;
    }
    if (ctl_cur() != 255 && ctl_cur() != set.cur_site)   /* o toque, do mesmo jeito */
        set.curve = set.cur_site = (uint8_t)ctl_cur();
    apply();
    kmask = kmask_get();
#ifdef APP_FAST
    smk_uart1_tx_init();                     /* a UART da saida MIDI OUT; aqui o temporizador ainda nao comecou (main_fm1.c) */
#endif
    pk_leslie(set.fast);
    pk_part(0, set.main);
    pk_part(1, set.layer);
    pk_part_oct(0, set.moct * 12);
    pk_part_oct(1, set.loct * 12);
    sem_banco = !pk_slot(first_slot());
}

/* ------------------------------------------------------------------ tela */
static struct {
    char msg[2][24];
    uint32_t msg_until, btn, sbtn;
    int edit;                                /* que parte K1 e K2 ajustam */
    int fad[4], pot;                         /* pot: a ultima leitura do K5 (so age depois de mexido) */
    int hold_k;                              /* pad do timbre que esta sendo segurado (-1: nenhum) */
    uint32_t hold_t, rst_t;                  /* rst_t: desde quando as duas setas estao apertadas (0: nao estao) */
    uint8_t rst_done;
    uint8_t full, knobs, cards, head, page;  /* page: a tela mostra os knobs 1 a 4 (0) ou 5 a 8 (1) */
    uint8_t fix58;                           /* SMK-37, FADER BANK: a tela fica nos knobs 5 a 8 (1) ou nos 1 a 4 (0) */
    int pot_k;                               /* a ultima leitura do K5 que segurou a pagina dele na tela */
    uint32_t page_t;                         /* desde quando a outra fileira esta na tela por um knob (0: e a fileira fixa, fica) */
    int mq[2];
    uint8_t cc[16];                          /* modo controlador: o valor de cada knob (16 = os 2 bancos); 0..127 */
    uint32_t pads, tog;                      /* pads: os seguros (fisicos); tog: os Toggle ligados (bit = pad 1..32 do mapa) */
    uint8_t kb, fb, pb, combo, panic;        /* os bancos de knobs, faders e pads (0 ou 1); combo: KNOB + FADER juntos */
    uint8_t menu, mdraw;                     /* menu: GLOBE seguro (a tela de ajustes); mdraw: redesenhar */
    uint32_t menu_t;
    char last[2][24];
} ui;

static void cat_(char *d, const char *s)
{
    while (*d) d++;
    while ((*d++ = *s++)) ;
}
static void num_(char *d, int v)
{
    char t[8];
    int n = 0;
    uint32_t u = (uint32_t)(v < 0 ? -v : v);
    while (*d) d++;
    if (v < 0) *d++ = '-';
    do t[n++] = (char)('0' + u % 10u); while (u /= 10u);
    while (n) *d++ = t[--n];
    *d = 0;
}
void app_say(const char *a, const char *b)
{
    int i;
    for (i = 0; i < 23 && a[i]; i++) ui.msg[0][i] = a[i];
    ui.msg[0][i] = 0;
    for (i = 0; i < 23 && b[i]; i++) ui.msg[1][i] = b[i];
    ui.msg[1][i] = 0;
    ui.msg_until = plat_ms() + 1400u;
    ui.head = 1;
}
static void say_n(const char *a, int v, int sign)
{
    char t[12] = "";
    if (sign && v > 0) cat_(t, "+");
    num_(t, v);
    app_say(a, t);
}
static uint16_t mix(uint16_t a, uint16_t b, uint32_t t)      /* t 0..15: de a para b */
{
    uint32_t r = ((a >> 11) * (15u - t) + (b >> 11) * t) / 15u, g = (((a >> 5) & 63u) * (15u - t) + ((b >> 5) & 63u) * t) / 15u;
    return (uint16_t)(r << 11 | g << 5 | ((a & 31u) * (15u - t) + (b & 31u) * t) / 15u);
}
static void px_mix(int32_t x, int32_t y, uint16_t c, uint32_t a)
{
    uint16_t *p;
    if (!a || (uint32_t)x >= cv_w || (uint32_t)y >= cv_h)
        return;
    p = &cv_px[(uint32_t)y * cv_w + (uint32_t)x];
    *p = swap16(mix((uint16_t)swap16(*p), c, a));
}
static uint32_t nib(const uint8_t *d, int32_t w, int32_t x, int32_t y) { return d[y * ((w + 1) / 2) + x / 2] >> ((x & 1) ? 0 : 4) & 15u; }
static void arte(int32_t x, int32_t y, const uint8_t *d, int half, uint16_t c)   /* icone de 64, inteiro ou pela metade */
{
    int32_t i, j;
    for (j = 0; j < (half ? 32 : 64); j++)
        for (i = 0; i < (half ? 32 : 64); i++)
            px_mix(x + i, y + j, c, half ? (nib(d, 64, 2 * i, 2 * j) + nib(d, 64, 2 * i + 1, 2 * j) + nib(d, 64, 2 * i, 2 * j + 1) +
                                            nib(d, 64, 2 * i + 1, 2 * j + 1) + 2u) / 4u : nib(d, 64, i, j));
}
static void carta(int32_t x, int32_t y, int32_t w, int32_t h, uint16_t c)        /* cantos arredondados */
{
    static const uint8_t IN[6] = {6, 4, 2, 2, 1, 1};
    int32_t i;
    cv_rect(x, y + 6, w, h - 12, c);
    for (i = 0; i < 6; i++) {
        cv_rect(x + IN[i], y + i, w - 2 * IN[i], 1, c);
        cv_rect(x + IN[i], y + h - 1 - i, w - 2 * IN[i], 1, c);
        px_mix(x + IN[i] - 1, y + i, c, 7);
        px_mix(x + w - IN[i], y + i, c, 7);
        px_mix(x + IN[i] - 1, y + h - 1 - i, c, 7);
        px_mix(x + w - IN[i], y + h - 1 - i, c, 7);
    }
}
static void medidor(int32_t x, int32_t y, int32_t w, int q, uint16_t c)
{
    int32_t i, n = w / 6;
    for (i = 0; i < n; i++)
        cv_rect(x + i * 6, y, 4, 4, i < q ? c : K_LINHA);
}
static const uint8_t *icone(const pkb_slot *s) { return ICONE[s->icon < 6 ? s->icon : 5]; }
void app_splash(void)                        /* ao ligar: a arte de abertura (tools/abertura.png), desenhada em 4 faixas */
{
    const uint8_t *r = AB_RLE, *end = AB_RLE + sizeof AB_RLE;
    uint32_t run = 0, y, i;
    uint16_t c = 0;
    for (y = 0; y < 240u; y += 60u) {
        cv_begin(240, 60, K_FUNDO);
        for (i = 0; i < 240u * 60u; i++) {
            if (!run) {
                if (r >= end)
                    break;
                c = swap16(AB_PAL[*r & 31u]);
                run = (uint32_t)(*r >> 5) + 1u;
                if (run == 8u && r + 1 < end)
                    run += *++r;
                r++;
            }
            cv_px[i] = c;
            run--;
        }
        cv_blit(0, (int32_t)y);
    }
}
/* bateria: 4 faixas da leitura do divisor do SMK-37 (530 / 560 / 602, medidas no firmware original e documentadas no
 * fm1-to-smk37 de genkigenki, secao 6.6); media lenta e 3 leituras iguais antes de mudar. 0 = sem leitura (nao desenha) */
static uint8_t bat_lvl, bat_next, bat_cnt;
static uint32_t bat_ms, bat_avg;
static int bat_poll(void)
{
    uint32_t raw = (uint32_t)plat_battery_raw(), v, n;
    uint8_t old = bat_lvl;
    if (plat_ms() - bat_ms < 1000u)
        return 0;
    bat_ms = plat_ms();
    if (!raw || raw >= 1023u) {
        bat_lvl = bat_next = bat_cnt = 0, bat_avg = 0;
        return old != 0;
    }
    bat_avg = bat_avg ? (bat_avg * 7u + (raw << 3)) / 8u : raw << 3;
    v = bat_avg >> 3;
    n = 1u + (v >= 530u) + (v >= 560u) + (v >= 602u);
    if (n != bat_next)
        bat_next = (uint8_t)n, bat_cnt = 0;
    if (!old)                                /* a primeira leitura ja vale */
        bat_lvl = (uint8_t)n;
    else if (n != old && ++bat_cnt >= 3u)
        bat_lvl = (uint8_t)n;
    return old != bat_lvl;
}
static void draw_bat(int32_t x, int32_t y)   /* 22 x 11: a pilha com 1 a 4 barras; vermelha na ultima */
{
    uint16_t c = bat_lvl == 1 ? RGB(235, 64, 52) : K_TEXTO;
    uint32_t i;
    cv_rect(x, y, 19, 1, c), cv_rect(x, y + 10, 19, 1, c), cv_rect(x, y, 1, 11, c), cv_rect(x + 18, y, 1, 11, c);
    cv_rect(x + 19, y + 3, 3, 5, c);
    for (i = 0; i < bat_lvl; i++)
        cv_rect(x + 2 + (int32_t)i * 4, y + 2, 3, 7, c);
}
static void draw_head(void)
{
    char t[24] = "";
    int32_t fim = bat_lvl ? 206 : 228;    /* com a pilha, o texto da direita anda para a esquerda */
    cv_begin(240, 24, K_FUNDO);
    if (ui.msg_until) {
        int32_t x = cv_text(12, 4, &F_TXT, ui.msg[0], K_TEXTO);
        cv_text(x + 6, 4, &F_TXT, ui.msg[1], K_VERDE);
    } else {
        cv_text(12, 4, &F_TXT, set.ctrl ? (TEM_BLE && stage_ble_estado() == 2 ? "STAGE 37  \xB7  CONTROLADOR  \xB7  BT" : "STAGE 37  \xB7  CONTROLADOR") : sem_banco ? "SEM TIMBRES: INSTALE PELO SITE" :
#if PEN
                pen.atual >= 0 ? "STAGE 37  \xB7  PENDRIVE \xBB" :
#endif
                "STAGE 37", K_VERDE);
        int o = set.ctrl ? set.octave : set.moct;
        if (set.transp) {
            cat_(t, "TOM ");
            if (set.transp > 0) cat_(t, "+");
            num_(t, set.transp);
            if (o) cat_(t, "  ");
        }
        if (o) {
            cat_(t, "OITAVA ");
            if (o > 0) cat_(t, "+");
            num_(t, o);
        }
        cv_text(fim - text_w(&F_TXT, t), 4, &F_TXT, t, K_TEXTO);
        if (bat_lvl)
            draw_bat(214, 7);
    }
    cv_blit(0, 0);
}
static void chan_text(char *t, int max)      /* "canal 3" ou "canais 1+3+6" (com ... se nao couber) */
{
    uint32_t m = kmask_get(), c;
    int n = 0, len, first = 1;
    for (c = 0; c < 16u; c++)
        n += (int)(m >> c & 1u);
    cat_(t, n > 1 ? "canais" : "canal");
    for (c = 0; c < 16u; c++)
        if (m >> c & 1u) {
            for (len = 0; t[len]; len++)
                ;
            if (len > max - 4) {
                cat_(t, "...");
                break;
            }
            cat_(t, first ? " " : "+");
            first = 0;
            num_(t, (int)c + 1);
        }
}
static void draw_main(void)
{
    const pkb_slot *s = pk_slot(set.main);
    cv_begin(240, 92, K_FUNDO);
    carta(6, 0, 228, 90, K_CARTA);
    if (set.ctrl) {
        cv_text(18, 16, &F_CAMADA, "CONTROLADOR", K_BRANCO);
        char t[40] = "USB + MIDI OUT \xB7 ";
        chan_text(t, 34);
        cv_text(19, 50, &F_TXT, t, K_TEXTO);
        {
            char b[40] = "KNOBS ";
            num_(b, ui.kb + 1);
            cat_(b, " \xB7 FADERS ");
            num_(b, ui.fb + 1);
            cat_(b, " \xB7 PADS ");
            num_(b, ui.pb + 1);
            cv_text(19, 68, &F_TXT, b, ui.kb | ui.fb | ui.pb ? K_VERDE : K_FRACO);
        }
    } else if (s) {
        int big = text_w(&F_NOME, s->name) <= 138;       /* o nome grande, se couber ao lado do icone */
        if (ui.edit == 0 && set.layer != S_OFF)
            cv_rect(6, 14, 3, 62, K_VERDE);
        cv_text(18, big ? 7 : 18, big ? &F_NOME : &F_CAMADA, s->name, K_BRANCO);
        cv_text(19, 52, &F_TXT, s->sub, K_TEXTO);
        arte(162, 10, icone(s), 0, K_VERDE);
        medidor(19, 77, 204, ui.mq[0], K_VERDE);
    }
    cv_blit(0, 26);
}
static void draw_layer(void)
{
    const pkb_slot *s = pk_slot(set.layer);
    cv_begin(240, 48, K_FUNDO);
    if (set.ctrl) {
        carta(6, 0, 228, 46, K_CARTA);
        cv_text(19, 6, &F_TXT, ui.last[0][0] ? ui.last[0] : "Mexa em um controle", K_TEXTO);
        cv_text(19, 24, &F_TXT, ui.last[1], K_VERDE);
    } else if (!s) {
        carta(6, 0, 228, 46, K_LINHA);
        carta(7, 1, 226, 44, K_FUNDO);
        cv_text(19, 15, &F_TXT, "+  CAMADA", K_TEXTO);
        {
            const char *dica = STAGE_SMK ? "pads de baixo" : "teclas 9 a 16";
            cv_text(228 - 9 - text_w(&F_TXT, dica), 15, &F_TXT, dica, K_FRACO);
        }
    } else {
        char t[16] = "";
        carta(6, 0, 228, 46, K_CARTA);
        if (ui.edit == 1)
            cv_rect(6, 10, 3, 26, K_VERDE);
        arte(16, 7, icone(s), 1, K_VERDE);
        cv_text(58, 4, &F_CAMADA, s->name, K_BRANCO);
        medidor(59, 35, 162, ui.mq[1], K_VERDE);
        if (set.loct) {
            cat_(t, set.loct > 0 ? "+" : "");
            num_(t, set.loct);
            cat_(t, " oit");
            cv_text(221 - text_w(&F_TXT, t), 12, &F_TXT, t, K_TEXTO);
        }
    }
    cv_blit(0, 120);
}
static int kb_off(void) { return !set.ctrl && ui.edit && set.layer == S_OFF; }   /* banco B sem camada: K1..K4 sem efeito */
static int edit_slot(void) { return ui.edit && set.layer != S_OFF ? set.layer : set.main; }   /* banco A: o timbre; B: a camada */
static int edit_type(void) { const pkb_slot *s = pk_slot(edit_slot()); return s ? s->type : -1; }
static int has_atk(void) { int t = edit_type(); return t >= 0 && t != T_ORGAN && t != T_RHODES; }   /* o orgao e o Rhodes nao tem */
static int has_rel(void) { int t = edit_type(); return t >= 0 && t != T_ORGAN; }
static void draw_knobs(void)
{
    const pkb_slot *s = pk_slot(edit_slot());
    const char *lab[4];
    char cc[4][8];
    int val[4], i, on, fx = s && s->fx < 7 ? s->fx : 0;
    if (set.ctrl) {
        for (i = 0; i < 4; i++) {
            uint8_t o[4];
            knob_of(ui.kb * 8 + i, o);
            cc[i][0] = 0;
            cat_(cc[i], "CC ");
            num_(cc[i], o[0]);
            lab[i] = cc[i];
            val[i] = o[2] + ((int)o[3] - o[2]) * ui.cc[ui.kb * 8 + i] / 127;
        }
    } else if (!STAGE_SMK && ui.page == 1) {   /* FM-1: a mistura (no SMK-37 sao os faders) */
        lab[0] = "VOL 1", lab[1] = "VOL 2", lab[2] = "REV 1", lab[3] = "REV 2";   /* 2: o layer */
        val[0] = set.lmain, val[1] = set.llayer, val[2] = set.reverb, val[3] = set.reverb2;
    } else if (!STAGE_SMK && ui.page == 2) {
        lab[0] = "GRAVE", lab[1] = "M\xC9" "DIO", lab[2] = "AGUDO", lab[3] = "";
        val[0] = set.eq[0], val[1] = set.eq[1], val[2] = set.eq[2], val[3] = 0;
    } else if (!STAGE_SMK && ui.page == 3) {
        lab[0] = "SALA", lab[1] = "VELOCITY", lab[2] = "TOM", lab[3] = "";
        val[0] = set.rsize, val[1] = 0, val[2] = set.transp, val[3] = 0;
    } else if (ui.page && ui.edit) {
        lab[0] = "GRAVE", lab[1] = "M\xC9" "DIO", lab[2] = "AGUDO", lab[3] = "MASTER";
        val[0] = set.eq[0], val[1] = set.eq[1], val[2] = set.eq[2], val[3] = set.master;
    } else if (ui.page) {
        lab[0] = "SALA", lab[1] = "VELOCITY", lab[2] = "TOM", lab[3] = "MASTER";
        val[0] = set.rsize;
        val[1] = set.curve == 3 ? 100 : 25 + 25 * set.curve;
        val[2] = set.transp;
        val[3] = set.master;
    } else {
        lab[0] = "BRILHO", lab[1] = "ATAQUE", lab[2] = "RELEASE", lab[3] = FXN[fx];
        val[0] = set.tone[edit_slot()];
        val[1] = set.atk[edit_slot()];
        val[2] = set.rel[edit_slot()];
        val[3] = set.fx[edit_slot()];
    }
    cv_begin(240, 70, K_FUNDO);
    for (i = 0; i < 4; i++) {
        int32_t x = 8 + i * 58, a, b, pc = set.ctrl ? ui.cc[ui.kb * 8 + i] * 100 / 127 : val[i];
        int p2 = !set.ctrl && ui.page;
        int eqk = !set.ctrl && (STAGE_SMK ? ui.page && ui.edit : ui.page == 2) && i < 3;   /* o equalizador */
        int gk = !set.ctrl && (STAGE_SMK ? ui.page && !ui.edit : ui.page == 3);           /* sala, velocity, tom */
        char t[8] = "";
        if (set.ctrl)
            on = 1;
        else if (!lab[i][0])
            on = 0;
        else if (!STAGE_SMK && ui.page == 1)
            on = !(i & 1) || set.layer != S_OFF;
        else
            on = p2 || (!kb_off() && (i != 1 || has_atk()) && (i != 2 || has_rel()) && (i != 3 || fx));
        if (eqk)
            pc = (set.eq[i] + 12) * 100 / 24;
        else if (gk && i == 2)
            pc = (set.transp + 12) * 100 / 24;
        else if (gk && i == 1)
            pc = set.curve == 3 ? 100 : 25 + 25 * set.curve;
        for (b = 0; b < 44; b++)
            for (a = 0; a < 44; a++) {
                uint32_t al = nib(ANEL_A, 44, a, b);
                if (al)
                    px_mix(x + 3 + a, b, on && ANEL_G[b * 44 + a] <= pc && pc ? K_VERDE : K_LINHA, al);
            }
        if (!lab[i][0]) {
        } else if (eqk) {
            if (val[i] > 0) cat_(t, "+");
            num_(t, val[i]);
        } else if (gk && i == 1) {
            cat_(t, set.curve == 0 ? "LEV" : set.curve == 1 ? "NOR" : set.curve == 2 ? "PES" : "FIX");
        } else {
            if (gk && i == 2 && val[i] > 0) cat_(t, "+");
            num_(t, val[i]);
        }
        cv_text(x + 25 - text_w(&F_VAL, t) / 2, 16, &F_VAL, t, on ? K_BRANCO : K_FRACO);
        cv_text(x + 25 - text_w(&F_TXT, lab[i]) / 2, 47, &F_TXT, lab[i], on ? K_TEXTO : K_FRACO);
    }
    cv_blit(0, 172);
}

static void pads_light(void)
{
    int i;
    plat_pad_lights(1);
    for (i = 0; i < 16; i++) {
        int top = i < 8, s = i & 7, sel;
        if (set.ctrl) {                      /* a cor do mapa: fraca em repouso, cheia apertado ou ligado */
            cpad_t p;
            int v = ui.pb * 16 + i, h = (ui.pads >> i & 1u) | (ui.tog >> v & 1u);
            const uint8_t *c;
            pad_of(v, &p);
            c = PK_CORES[p.cor];
            plat_pad_rgb(i, h ? c[0] : c[0] / 10, h ? c[1] : c[1] / 10, h ? c[2] : c[2] / 10);
        } else if (pk_slot(s)) {             /* a cor do timbre: cheia no escolhido (o layer, clareada), fraca nos outros */
            const uint8_t *c = PK_CORES[pk_slot(s)->cor < NCOR ? pk_slot(s)->cor : 0];
            sel = top ? set.main == s : set.layer == s;
            if (sel && top)
                plat_pad_rgb(i, c[0], c[1], c[2]);
            else if (sel)
                plat_pad_rgb(i, (c[0] + 255) / 2, (c[1] + 255) / 2, (c[2] + 255) / 2);
            else
                plat_pad_rgb(i, c[0] / (top ? 8 : 16), c[1] / (top ? 8 : 16), c[2] / (top ? 8 : 16));
        } else {
            plat_pad_rgb(i, 0, 0, 0);
        }
    }
}
static int is_organ(int s) { return pk_slot(s) && pk_slot(s)->type == T_ORGAN; }
/* a camada mudou de timbre: a oitava dela e a que foi salva nesse timbre, ou a normal (nao herda a do timbre anterior) */
static void layer_oct(void)
{
    set.loct = set.layer != S_OFF && (set.has >> set.layer & 1u) ? set.s_oct[set.layer] : 0;
    ev_put(EV_LOCT, (uint32_t)(set.loct + 2));
}
static void choose(int part, int s)
{
    if (!pk_slot(s))
        return;
    if (part == 0) {
        if (s == set.main)
            return;
        if (s == set.layer) {                /* era a camada: os dois trocam de lugar */
            set.layer = set.main;
            ev_put(EV_LAYER, S_OFF);
            ev_put(EV_MAIN, (uint32_t)s);
            ev_put(EV_LAYER, set.layer);
            layer_oct();
        } else {
            if (is_organ(s) && is_organ(set.layer)) {    /* um orgao so: a camada sai */
                set.layer = S_OFF;
                ev_put(EV_LAYER, S_OFF);
            }
            ev_put(EV_MAIN, (uint32_t)s);
        }
        set.main = (uint8_t)s;
        slot_load(s, 0);
        ev_put(EV_MOCT, (uint32_t)(set.moct + 2));
        if (set.layer != S_OFF)
            slot_load(set.layer, 1);
        ui.head = 1;
    } else {
        if (s == set.main) {
            app_say("CAMADA", "ESCOLHA OUTRO TIMBRE");
            return;
        }
        if (s != set.layer && is_organ(s) && is_organ(set.main)) {
            app_say("CAMADA", "S\xD3 UM \xD3RG\xC3O POR VEZ");
            return;
        }
        set.layer = (uint8_t)(s == set.layer ? S_OFF : s);
        if (set.layer != S_OFF)
            slot_load(s, 1);
        ev_put(EV_LAYER, set.layer);
        layer_oct();
    }
    if (!STAGE_SMK && set.layer == S_OFF)   /* FM-1: sem layer, os knobs voltam ao timbre */
        ui.edit = 0;
    changed();
    ui.cards = ui.knobs = 1;
    pads_light();
}
static void apply_eq(void)                   /* changed() chama apply(), que passa o equalizador ao audio */
{
    changed();
    ui.knobs = 1;
}
/* a tela mostra uma fileira de knobs: a fixa (FADER BANK escolhe: 1 a 4, ou 5 a 8 com o botao aceso) ou, por PG_MS
 * depois do ultimo movimento, a outra, quando um knob dela e mexido */
#define PG_MS 8000u
static void pg(int p)
{
    ui.page = (uint8_t)p;
    ui.page_t = p != ui.fix58 ? plat_ms() | 1u : 0u;
    ui.knobs = 1;
}
static void step(uint8_t *v, int e)
{
    *v = (uint8_t)clamp(*v + 2 * e, 0, 100);
    changed();
    ui.knobs = 1;
}
static void sent(const char *what, int n, int v)            /* modo controlador: mostra o que saiu */
{
    ui.last[0][0] = ui.last[1][0] = 0;
    cat_(ui.last[0], what);
    num_(ui.last[0], n);
    if (v >= 0) {
        cat_(ui.last[1], "valor ");
        num_(ui.last[1], v);
    }
    ui.cards = 1;
}
/* os pads do mapa que estao apertados sao soltos (a nota termina, o Momentary volta ao solto): ao trocar de banco ou sair */
static void pads_release(void)
{
    uint32_t k;
    cpad_t p;
    for (k = 0; k < 16u; k++)
        if (ui.pads >> k & 1u) {
            pad_of(ui.pb * 16 + (int)k, &p);
            if (p.mode == CP_NOTE)
                midi_ch(0x80u | p.ch, p.num, 0u);
            else if (p.mode == CP_CC)
                midi_ch(0xB0u | p.ch, p.num, p.v1);
        }
    ui.pads = 0;
}
static int scale(const uint8_t *o, int v) { return o[2] + ((int)o[3] - o[2]) * v / 127; }   /* 0..127 na faixa min..max */
static void input_ctrl(uint32_t pads)
{
    static const int ENC[7] = {EN_K1, EN_K2, EN_K3, EN_K4, EN_SELECT, EN_ALGO, EN_PRESET};
    static const uint8_t KN[7] = {0, 1, 2, 3, 5, 6, 7};      /* qual botao do aparelho cada leitura e (o K5 vem do pot) */
    uint32_t held = plat_pads_held() | pads, k;
    uint32_t tog0 = ui.tog;
    uint8_t o[4];
    int i, e;
    cpad_t p;
    for (k = 0; k < 16u; k++) {              /* pads: o tipo de cada um no mapa, do banco de pads de agora */
        uint32_t b = 1u << k, v = ui.pb * 16u + k;
        int hit = (pads & b) != 0, up = !hit && (ui.pads & b) && !(held & b);
        if (!hit && !up)
            continue;
        pad_of((int)v, &p);
        if (p.mode == CP_NOTE) {
            if (hit && (ui.pads & b))
                midi_ch(0x80u | p.ch, p.num, 0u);
            if (hit)
                midi_ch(0x90u | p.ch, p.num, 100u);
            else
                midi_ch(0x80u | p.ch, p.num, 0u);
        } else if (p.mode == CP_CC) {        /* Momentary: apertado / solto */
            midi_ch(0xB0u | p.ch, p.num, hit ? p.v2 : p.v1);
        } else if (p.mode == CP_PC) {        /* banco (MSB = CC 0, LSB = CC 32, se o mapa pedir) e o programa */
            if (hit) {
                if (p.v1 < 128u)
                    midi_ch(0xB0u | p.ch, 0u, p.v1);
                if (p.v2 < 128u)
                    midi_ch(0xB0u | p.ch, 32u, p.v2);
                midi_ch(0xC0u | p.ch, p.num, 0u);
            }
        } else if (p.mode == CP_TOGGLE) {    /* um toque liga (valor 2), o outro desliga (valor 1) */
            if (hit) {
                ui.tog ^= 1u << v;
                midi_ch(0xB0u | p.ch, p.num, ui.tog >> v & 1u ? p.v2 : p.v1);
            }
        } else if (hit && p.clen) {          /* Custom: os bytes do mapa */
            midi_raw(p.cus, p.clen);
        }
        if (hit) {
            ui.last[0][0] = ui.last[1][0] = 0;
            cat_(ui.last[0], "PAD ");
            num_(ui.last[0], (int)v + 1);
            cat_(ui.last[0], p.mode == CP_NOTE ? " \xB7 NOTE " : p.mode == CP_PC ? " \xB7 PROGRAM " : p.mode == CP_CUSTOM ? " \xB7 CUSTOM" : " \xB7 CC ");
            if (p.mode != CP_CUSTOM)
                num_(ui.last[0], (int)p.num + (p.mode == CP_PC));
            cat_(ui.last[1], "canal ");
            num_(ui.last[1], (int)p.ch + 1);
            if (p.mode == CP_TOGGLE)
                cat_(ui.last[1], ui.tog >> v & 1u ? "  ON" : "  OFF");
            ui.cards = 1;
        }
    }
    if (exp_new) {                           /* o pedal de expressao (mandado pelo audio) */
        uint32_t m;
        exp_new = 0;
        exp_of(o, kmask, &m);
        sent("PEDAL CC ", o[0], au.esent);
    }
    if (tog0 != ui.tog)
        pads_light();
    if (held != ui.pads) {
        ui.pads = held;
        pads_light();
    }
    for (i = 0; i < 7; i++)
        if ((e = plat_enc(ENC[i]))) {
            int n = ui.kb * 8 + KN[i];
            knob_of(n, o);
            ui.cc[n] = (uint8_t)clamp(ui.cc[n] + 2 * e, 0, 127);
            midi_ch(0xB0u | o[1], o[0], (uint32_t)scale(o, ui.cc[n]));
            sent("KNOB CC ", o[0], scale(o, ui.cc[n]));
            ui.knobs = 1;
        }
    {                                        /* K5: o pot virtual (comeco e fim); so manda depois de mexido */
        int v = (int)plat_master() * 127 / 4096, n = ui.kb * 8 + 4;
        if (ui.pot < 0)
            ui.pot = v;
        if (v != ui.pot) {
            ui.pot = v;
            ui.cc[n] = (uint8_t)clamp(v, 0, 127);
            knob_of(n, o);
            midi_ch(0xB0u | o[1], o[0], (uint32_t)scale(o, ui.cc[n]));
            sent("KNOB CC ", o[0], scale(o, ui.cc[n]));
        }
    }
    for (i = 0; i < 4; i++) {
        int v = plat_fader(i), d;
        if (v < 0)
            continue;
        if (ui.fad[i] < 0)
            ui.fad[i] = v;
        d = v - ui.fad[i];
        if (d > -2 && d < 2)
            continue;
        ui.fad[i] = v;
        fader_of(ui.fb * 4 + i, o);
        midi_ch(0xB0u | o[1], o[0], (uint32_t)scale(o, clamp(v, 0, 127)));
        sent("FADER CC ", o[0], scale(o, clamp(v, 0, 127)));
    }
}
/* GLOBE seguro: a tela de ajustes. K2 o canal das teclas, K4 o toque, K7 o pedal; as teclas 1 a 16, os canais */
static const char *const PEDN[4] = {"AUTO", "NORMAL", "INVERTIDO", "EXPRESS\xC3O"};
static void menu_row(int32_t y, const char *k, const char *nome, const char *val)
{
    cv_text(19, y, &F_TXT, k, K_VERDE);
    cv_text(47, y, &F_TXT, nome, K_TEXTO);
    cv_text(221 - text_w(&F_TXT, val), y, &F_TXT, val, K_BRANCO);
}
static void draw_menu(void)
{
    char t[40] = "";
#if TEM_BLE                                  /* (com a linha do Bluetooth, o cartao de cima encolhe) */
    cv_begin(240, 78, K_FUNDO);
    carta(6, 0, 228, 76, K_CARTA);
    cv_text(18, 10, &F_CAMADA, "AJUSTES", K_BRANCO);
    cv_text(19, 40, &F_TXT, "solte o GLOBE para sair", K_FRACO);
#else
    cv_begin(240, 92, K_FUNDO);
    carta(6, 0, 228, 90, K_CARTA);
    cv_text(18, 10, &F_CAMADA, "AJUSTES", K_BRANCO);
    cv_text(19, 46, &F_TXT, "solte o GLOBE para sair", K_FRACO);
#endif
    num_(t, (int)plat_cpu_pct());
    cat_(t, "% CPU \xB7 ");
    num_(t, pk_voices());
    cat_(t, " notas \xB7 ");
    num_(t, (int)plat_xruns());
    cat_(t, " falhas");
#if TEM_BLE
    cv_text(19, 58, &F_TXT, t, K_FRACO);
    cv_blit(0, 26);
    cv_begin(240, 72, K_FUNDO);
    carta(6, 0, 228, 70, K_CARTA);
#else
    cv_text(19, 66, &F_TXT, t, K_FRACO);
    cv_blit(0, 26);
    cv_begin(240, 54, K_FUNDO);
    carta(6, 0, 228, 52, K_CARTA);
#endif
    t[0] = 0;
    chan_text(t, 14);
    menu_row(8, "K2", "TECLAS", t);
    menu_row(28, "K4", "VELOCITY", CURVA[set.curve]);
#if TEM_BLE
    {
        int e = stage_ble_estado();
        menu_row(48, "K8", "BLUETOOTH", !ble_quer ? "DESLIGADO" : !set.ctrl ? "NO CONTROLADOR" :
                 e == 2 ? "CONECTADO" : e == 1 ? "PROCURANDO" : e == 3 ? "SEM R\xC1" "DIO" : "LIGANDO");
    }
    cv_blit(0, 104);
#else
    cv_blit(0, 120);
#endif
    cv_begin(240, 66, K_FUNDO);
    carta(6, 0, 228, 64, K_CARTA);
    menu_row(8, "K7", "PEDAL", PEDN[set.ped]);
    cv_text(19, 30, &F_TXT, "GLOBE + teclas 1 a 16: canais", K_TEXTO);
    cv_text(19, 46, &F_TXT, "segure uma e toque outras: somam", K_FRACO);
    cv_blit(0, 174);
}
static void set_kmask(uint32_t m)
{
    char t[24] = "";
    if (!m || m == kmask_get())
        return;
    set.km_lo = (uint8_t)m;
    set.km_hi = (uint8_t)(m >> 8);
    kmask = m;
    changed();
    chan_text(t, 22);
    app_say("TECLAS", t);
    ui.mdraw = 1;
}
static void input_menu(void)
{
    int e, c;
    uint32_t r = glob_req;
    if (r) {
        glob_req = 0;
        set_kmask(r & 0xFFFFu);
    }
    if ((e = plat_enc(EN_K2))) {             /* um canal so: o primeiro dos de agora, mais ou menos um */
        uint32_t m = kmask_get();
        for (c = 0; !(m >> c & 1u); c++)
            ;
        set_kmask(1u << clamp(c + (e > 0 ? 1 : -1), 0, 15));
    }
    if ((e = plat_enc(EN_K4))) {
        set.curve = (uint8_t)clamp(set.curve + (e > 0 ? 1 : -1), 0, 3);
        changed();
        ui.mdraw = 1;
    }
    if ((e = plat_enc(EN_ALGO))) {
        int v = clamp(set.ped + (e > 0 ? 1 : -1), 0, 3);
        if (v != set.ped) {
            set.ped = (uint8_t)v;
            if (!v)
                au.init = 0, au.n = 0;       /* AUTO: aprende de novo com o pedal solto */
            au.emin = au.eavg = au.esent = -1;   /* expressao: aprende a faixa de novo */
            changed();
            ui.mdraw = 1;
        }
    }
#if TEM_BLE
    if ((e = plat_enc(EN_PRESET)) && (e > 0) != ble_quer) {   /* K8: Bluetooth (so age no modo controlador) */
        ble_quer = e > 0;
        ui.mdraw = 1;
    }
    plat_enc(EN_K1), plat_enc(EN_K3), plat_enc(EN_SELECT);   /* os outros nao fazem nada aqui */
#else
    plat_enc(EN_K1), plat_enc(EN_K3), plat_enc(EN_SELECT), plat_enc(EN_PRESET);   /* os outros nao fazem nada aqui */
#endif
    ui.pot = set.ctrl ? (int)plat_master() * 127 / 4096 : (int)plat_master();     /* o K5 nao pula ao sair */
    if (plat_ms() - ui.menu_t >= 500u)       /* a CPU e as notas */
        ui.mdraw = 1;
}
#include "pen_tela.h"                        /* a tela e os botoes do pendrive (SEQ) */
/* o botao de oitava fica aceso enquanto a oitava (da camada que as setas escolheram) estiver fora do lugar */
static uint32_t oct_leds(int o) { return o < 0 ? 1u << B_OCTDN : o > 0 ? 1u << B_OCTUP : 0u; }
static void slot_save(int s)                 /* guarda os ajustes do timbre (segurar o pad, ou a tecla, 3 s) */
{
    set.s_lvl[s] = set.lmain;
    set.s_rev[s] = set.reverb;
    set.s_rel[s] = set.rel[s];
    set.s_atk[s] = set.atk[s];
    set.s_oct[s] = set.moct;
    set.s_tone[s] = set.tone[s];
    set.s_fx[s] = set.fx[s];
    set.has |= (uint8_t)(1u << s);
    changed();
    app_say("TIMBRE", "AJUSTES SALVOS");
}
static void slot_reset(void)                 /* o timbre principal volta ao de fabrica */
{
    set.has &= (uint8_t)~(1u << set.main);
    slot_load(set.main, 0);
    ev_put(EV_MOCT, (uint32_t)(set.moct + 2));
    changed();
    ui.head = ui.cards = ui.knobs = 1;
    app_say("TIMBRE", "PADR\xC3O DE F\xC1" "BRICA");
}
static void octave_step(int d)               /* OCTAVE -/+ nos timbres: a oitava do timbre ou a do layer */
{
    if (ui.edit && set.layer != S_OFF) {
        set.loct = (int8_t)clamp(set.loct + d, -2, 2);
        ev_put(EV_LOCT, (uint32_t)(set.loct + 2));
        say_n("OITAVA DA CAMADA", set.loct, 1);
    } else {
        set.moct = (int8_t)clamp(set.moct + d, -2, 2);
        ev_put(EV_MOCT, (uint32_t)(set.moct + 2));
        if (set.layer != S_OFF)
            say_n("OITAVA DO TIMBRE", set.moct, 1);
    }
    changed();
    ui.head = ui.cards = 1;
}
#if !STAGE_SMK
/* FM-1, o modulo de som: as teclas brancas escolhem os timbres; as notas vem pela entrada MIDI (midi_poll) */
static int held_3s(uint32_t down, uint32_t *t, uint8_t *done)   /* 1 uma vez, quando chega a 3 s seguro */
{
    if (!down) {
        *t = 0;
        return 0;
    }
    if (!*t) {
        *t = plat_ms() | 1u, *done = 0;
        return 0;
    }
    if (!*done && plat_ms() - *t >= 3000u) {
        *done = 1;
        return 1;
    }
    return 0;
}
static void input_fm1(void)
{
    static const uint8_t WK[16] = PLAT_WHITE_KEYS;
    static const char *const PG[4] = {"TIMBRE", "MISTURA", "EQUALIZADOR", "GERAL"};
    static uint32_t keys0, sv_t, rs_t;
    static uint8_t sv_done, rs_done;
    uint32_t btn = plat_buttons(), hit = btn & ~ui.btn, keys = plat_keys(), kh = keys & ~keys0, b, db, lit, dim = 0;
    int k1 = plat_enc(EN_K1), k2 = plat_enc(EN_K2), k3 = plat_enc(EN_K3), k4 = plat_enc(EN_K4);
    int e, s, i, pg0 = ui.page;
    keys0 = keys;
    ui.btn = btn;
    if (hit & (1u << B_OCTDN | 1u << B_OCTUP))
        octave_step(hit >> B_OCTUP & 1u ? 1 : -1);
    if (hit >> B_FX & 1u) {                  /* FX: panico */
        ev_put(EV_OFF, 0);
        app_say("P\xC2NICO", "NOTAS SOLTAS");
    }
    if (hit >> B_LFO & 1u) {                 /* LFO: Leslie */
        set.fast ^= 1u;
        changed();
        app_say("LESLIE", set.fast ? "R\xC1PIDO" : "LENTO");
    }
    if (hit >> B_ARP & 1u) {                 /* ARP: segura as notas, como o pedal */
        fm_hold ^= 1u;
        app_say("SEGURAR NOTAS", fm_hold ? "LIGADO" : "DESLIGADO");
    }
    if (hit >> B_HOME & 1u) {                /* HOME: a carga do processador */
        char a[24] = "CPU ", c[24] = "";
        num_(a, (int)plat_cpu_pct());
        cat_(a, "%");
        num_(c, pk_voices());
        cat_(c, " notas ");
        num_(c, (int)plat_xruns());
        cat_(c, " falhas");
        app_say(a, c);
    }
    if (hit >> B_SEL & 1u) {                 /* SEL: os knobs da pagina TIMBRE e a oitava ajustam o timbre ou o layer */
        if (set.layer == S_OFF) {
            app_say("SEM LAYER", "TECLAS 9 A 16");
        } else {
            ui.edit ^= 1;
            ui.cards = ui.knobs = 1;
            app_say("AJUSTAR", ui.edit ? "O LAYER" : "O TIMBRE");
        }
    }
    if (hit >> B_EDIT & 1u)                  /* EDIT ou SELECT: a pagina dos knobs */
        ui.page = (uint8_t)((ui.page + 1) & 3);
    if ((e = plat_enc(EN_SELECT)))
        ui.page = (uint8_t)clamp(ui.page + (e > 0 ? 1 : -1), 0, 3);
    if (ui.page != pg0) {
        ui.knobs = 1;
        app_say("KNOBS", PG[ui.page]);
    }
    for (i = 0; i < 16; i++)                 /* teclas brancas: 1-8 o timbre, 9-16 o layer */
        if (kh >> WK[i] & 1u) {
            if (!pk_slot(i & 7)) {
                app_say("TECLA SEM TIMBRE", "ESCOLHA NO SITE");
                continue;
            }
            choose(i >= 8, i & 7);
            ui.hold_k = i < 8 && i == set.main ? i : -1;
            ui.hold_t = plat_ms();
        }
    if (ui.hold_k >= 0) {                    /* segurar a tecla do timbre 3 s: salva os ajustes dele */
        if (!(keys >> WK[ui.hold_k] & 1u) || ui.hold_k != set.main) {
            ui.hold_k = -1;
        } else if (plat_ms() - ui.hold_t >= 3000u) {
            s = ui.hold_k;
            ui.hold_k = -1;
            slot_save(s);
        }
    }
    if (held_3s(btn >> B_SAVE & 1u, &sv_t, &sv_done))
        slot_save(set.main);
    if (held_3s(btn >> B_ENV & 1u, &rs_t, &rs_done))
        slot_reset();
    if ((e = plat_enc(EN_PRESET))) {         /* PRESET: o proximo timbre (pula os vazios e o do layer) */
        for (s = set.main, i = 0; i < NSLOT; i++) {
            s = (s + (e > 0 ? 1 : NSLOT - 1)) % NSLOT;
            if (pk_slot(s) && s != set.layer)
                break;
        }
        if (i < NSLOT && s != set.main)
            choose(0, s);
    }
    if ((e = plat_enc(EN_ALGO))) {           /* ALGORITHM: o layer; antes do primeiro, desligado */
        for (s = set.layer == S_OFF ? -1 : set.layer, i = 0; i <= NSLOT; i++) {
            s += e > 0 ? 1 : -1;
            if (s < -1) s = NSLOT - 1;
            if (s >= NSLOT) s = -1;
            if (s < 0 || (pk_slot(s) && s != set.main && !(is_organ(s) && is_organ(set.main))))
                break;
        }
        if (s < 0) {
            if (set.layer != S_OFF)
                choose(1, set.layer);
        } else if (s != set.layer) {
            choose(1, s);
        }
    }
    if (ui.page == 0) {                      /* TIMBRE */
        if (k1) step(&set.tone[edit_slot()], k1);
        if (k2 && has_atk()) step(&set.atk[edit_slot()], k2);
        if (k3 && has_rel()) step(&set.rel[edit_slot()], k3);
        if (k4) step(&set.fx[edit_slot()], k4);
    } else if (ui.page == 1) {               /* MISTURA */
        if (k1) step(&set.lmain, k1);
        if (k2 && set.layer != S_OFF) step(&set.llayer, k2);
        if (k3) step(&set.reverb, k3);
        if (k4 && set.layer != S_OFF) step(&set.reverb2, k4);
    } else if (ui.page == 2) {               /* EQUALIZADOR */
        int *kk[3] = {&k1, &k2, &k3};
        for (i = 0; i < 3; i++)
            if (*kk[i]) {
                set.eq[i] = (int8_t)clamp(set.eq[i] + (*kk[i] > 0 ? 1 : -1), -12, 12);
                apply_eq();
            }
    } else {                                 /* GERAL */
        if (k1) step(&set.rsize, k1);
        if (k2) {
            set.curve = (uint8_t)clamp(set.curve + (k2 > 0 ? 1 : -1), 0, 3);
            changed();
            ui.knobs = 1;
        }
        if (k3) {
            set.transp = (int8_t)clamp(set.transp + (k3 > 0 ? 1 : -1), -12, 12);
            changed();
            ui.head = ui.knobs = 1;
        }
    }
    {                                        /* MASTER: o volume geral, onde o botao estiver */
        int v = (int)plat_master(), d = v - ui.pot;
        if (ui.pot < 0 || d <= -24 || d >= 24) {
            ui.pot = v;
            set.master = (uint8_t)(v >= 4000 ? 100 : v <= 96 ? 0 : v * 100 / 4096);
            apply();
        }
    }
    b = btn | (set.fast ? 1u << B_LFO : 0u) | (fm_hold ? 1u << B_ARP : 0u) | (ui.edit && set.layer != S_OFF ? 1u << B_SEL : 0u)
        | oct_leds(ui.edit && set.layer != S_OFF ? set.loct : set.moct);
    db = ((1u << NB) - 1u) & ~b & ~(1u << B_PLAY);
    lit = 1u << WK[set.main] | (set.layer != S_OFF ? 1u << WK[8 + set.layer] : 0u);
    for (i = 0; i < 16; i++)                 /* as teclas com timbre ficam fracas; a do timbre e a do layer, acesas */
        if (pk_slot(i & 7))
            dim |= 1u << WK[i];
    plat_lights(b, lit, db, dim & ~lit, 2);
}
#endif
static void input(void)
{
#if !STAGE_SMK
    input_fm1();
    return;
#endif
    uint32_t btn = plat_buttons(), sb = plat_smk_buttons(), hit = btn & ~ui.btn, sh = sb & ~ui.sbtn, sr = ui.sbtn & ~sb;
    uint32_t pads = plat_pad_hits(), k;
    int e, i, pv = 0;
    if ((btn >> B_GLO & 1u) != ui.menu) {    /* GLOBE: segurar abre os ajustes; soltar volta */
        ui.menu = (uint8_t)(btn >> B_GLO & 1u);
        glob_held = ui.menu;
        au.gk = kmask_get();
        if (ui.menu)
            ui.mdraw = 1;
        else
            ui.full = 1;
    }
    if (hit & (1u << B_OCTDN | 1u << B_OCTUP)) {
        int d = hit >> B_OCTUP & 1u ? 1 : -1;
        if (set.ctrl) {                      /* controlador: a oitava das teclas */
            set.octave = (int8_t)clamp(set.octave + d, -2, 2);
            changed();
            ui.head = ui.cards = 1;
        } else {                             /* KNOB BANK escolheu: a do timbre ou a da camada */
            octave_step(d);
        }
    }
    if ((hit >> B_HOME & 1u) && !ui.menu) {  /* PATCH: timbres internos <-> controlador (como no original) */
        if (set.ctrl)
            pads_release();
#if PEN
        else {                               /* o controlador fala com o computador: a musica para e a porta USB volta */
            pen_para();
            pt.aberta = 0;
            pen_liga(0);
        }
#endif
        set.ctrl ^= 1u;
        ev_put(EV_OFF, 0);
        ui.edit = 0;
        ui.pads = 0;
        ui.pot = -1;
        changed();
        ui.full = 1;
        pads_light();
    }
    if (hit >> B_FX & 1u) {                  /* FX: panico. Corta o som de dentro e manda soltar tudo nos 16 canais */
        ev_put(EV_OFF, 0);
        ui.panic = 16;
        app_say("P\xC2NICO", "NOTAS SOLTAS");
    }
    for (i = 0; i < 2 && ui.panic; i++) {    /* dois canais por quadro, para nao encher as filas */
        uint32_t c = 16u - ui.panic--;
        midi_ch(0xB0u | c, 64u, 0u);
        midi_ch(0xB0u | c, 123u, 0u);
        midi_ch(0xB0u | c, 120u, 0u);
    }
    ui.btn = btn;
    ui.sbtn = sb;
    if (ui.menu) {
        input_menu();
        plat_leds(btn | (set.ctrl ? 1u << B_HOME : 0u), 0);
        return;
    }
    if (set.ctrl) {
        uint32_t KB = 1u << SB_KNOB_BANK, FB = 1u << SB_FADER_BANK;
        if ((sb & (KB | FB)) == (KB | FB) && !ui.combo) {   /* KNOB BANK + FADER BANK juntos: o banco dos pads */
            ui.combo = 1;
            pads_release();
            ui.pb ^= 1u;
            ui.pads = plat_pads_held();
            pads = 0;
            app_say("PADS", ui.pb ? "BANCO 2 (17 A 32)" : "BANCO 1 (1 A 16)");
            ui.cards = 1;
            pads_light();
        }
        if ((sr & KB) && !ui.combo) {        /* sozinhos (ao soltar): os knobs ou os faders */
            ui.kb ^= 1u;
            app_say("KNOBS", ui.kb ? "BANCO 2" : "BANCO 1");
            ui.cards = ui.knobs = 1;
        }
        if ((sr & FB) && !ui.combo) {
            ui.fb ^= 1u;
            app_say("FADERS", ui.fb ? "BANCO 2" : "BANCO 1");
            ui.cards = 1;
        }
        if (!(sb & (KB | FB)))
            ui.combo = 0;
        input_ctrl(pads);
        plat_smk_leds((ui.kb ? KB : 0u) | (ui.fb ? FB : 0u));
        plat_leds(btn | 1u << B_HOME | oct_leds(set.octave), 0);
        return;
    }
#if PEN
    pv = pen_botoes(hit, sh);                /* SEQ: a tela do pendrive (com ela aberta, < > e K1 a K4 sao dela) */
#endif
    if (hit >> B_LFO & 1u) {                 /* NOTE REPEAT: Leslie */
        set.fast ^= 1u;
        changed();
        app_say("LESLIE", set.fast ? "R\xC1PIDO" : "LENTO");
    }
    for (k = 0; k < 16u; k++)
        if (pads >> k & 1u) {
            choose(k >= 8u, (int)(k & 7u));
            ui.hold_k = k < 8u && (int)k == set.main ? (int)k : -1;
            ui.hold_t = plat_ms();
        }
    if (!pv && (sb & (1u << SB_LEFT | 1u << SB_RIGHT)) == (1u << SB_LEFT | 1u << SB_RIGHT)) {   /* as duas setas 3 s: o timbre volta ao de fabrica */
        if (!ui.rst_t)
            ui.rst_t = plat_ms() | 1u, ui.rst_done = 0;
        else if (!ui.rst_done && plat_ms() - ui.rst_t >= 3000u) {
            ui.rst_done = 1;
            slot_reset();
        }
    } else {
        ui.rst_t = 0;
    }
    if (ui.hold_k >= 0) {                    /* segurar o pad do timbre 3 s: guarda os ajustes dele */
        if (!(plat_pads_held() >> ui.hold_k & 1u) || ui.hold_k != set.main) {
            ui.hold_k = -1;
        } else if (plat_ms() - ui.hold_t >= 3000u) {
            int s = ui.hold_k;
            ui.hold_k = -1;
            slot_save(s);
        }
    }
    if (!pv && (sh >> SB_KNOB_BANK & 1u)) {  /* KNOB BANK: K1..K4 no timbre (banco A) ou na camada (banco B) */
        ui.edit ^= 1;
        app_say(ui.edit ? "KNOBS: BANCO B" : "KNOBS: BANCO A",
                !ui.edit ? "O TIMBRE" : set.layer == S_OFF ? "EQUALIZADOR" : "CAMADA + EQUALIZADOR");
        ui.pot = -1;                         /* o K5 so age depois de mexido no banco novo */
        pg(ui.fix58);
        ui.cards = 1;
    }
    if (!pv && (sh >> SB_FADER_BANK & 1u)) { /* FADER BANK: que fileira de knobs fica na tela */
        ui.fix58 ^= 1u;
        pg(ui.fix58);
        app_say("KNOBS NA TELA", ui.fix58 ? "5 A 8" : "1 A 4");
    }
    if (ui.page_t && plat_ms() - ui.page_t >= PG_MS)
        pg(ui.fix58);
    {
        int kd = kb_off() || pv;             /* banco B sem camada (ou a tela do pendrive): le e joga fora */
        if ((e = plat_enc(EN_K1)) && !kd) step(&set.tone[edit_slot()], e), pg(0);
        if ((e = plat_enc(EN_K2)) && !kd && has_atk()) step(&set.atk[edit_slot()], e), pg(0);
        if ((e = plat_enc(EN_K3)) && !kd && has_rel()) step(&set.rel[edit_slot()], e), pg(0);
        if ((e = plat_enc(EN_K4)) && !kd) step(&set.fx[edit_slot()], e), pg(0);
    }
    {                                        /* K5 (o unico com comeco e fim): o tamanho da sala; so age depois de mexido */
        int v = (int)plat_master(), d;
        if (ui.pot < 0)
            ui.pot = ui.pot_k = v;
        d = v - ui.pot_k;                    /* um ajuste fino, que ainda nao muda o valor, ja segura a pagina na tela */
        if (d <= -24 || d >= 24) {
            ui.pot_k = v;
            if (ui.page && ui.page_t)
                ui.page_t = plat_ms() | 1u;
        }
        d = v - ui.pot;
        if (d <= -48 || d >= 48) {
            ui.pot = v;
            if (ui.edit) {                   /* banco B: o grave */
                set.eq[0] = (int8_t)(v >= 4000 ? 12 : v <= 96 ? -12 : clamp(v * 25 / 4096 - 12, -12, 12));
                apply_eq();
                pg(1);
            } else {
                set.rsize = (uint8_t)(v >= 4000 ? 100 : v <= 96 ? 0 : v * 100 / 4096);
                changed();
                pg(1);
                if (!ui.page) say_n("SALA DO REVERB", set.rsize, 0);
            }
        }
    }
    if (ui.edit && (e = plat_enc(EN_SELECT))) {   /* banco B: K6 o medio */
        set.eq[1] = (int8_t)clamp(set.eq[1] + (e > 0 ? 1 : -1), -12, 12);
        apply_eq();
        pg(1);
    }
    if (ui.edit && (e = plat_enc(EN_ALGO))) {     /* banco B: K7 o agudo */
        set.eq[2] = (int8_t)clamp(set.eq[2] + (e > 0 ? 1 : -1), -12, 12);
        apply_eq();
        pg(1);
    }
    if ((e = plat_enc(EN_SELECT))) {         /* K6: o toque */
        set.curve = (uint8_t)clamp(set.curve + (e > 0 ? 1 : -1), 0, 3);
        changed();
        pg(1);
        if (!ui.page) app_say("VELOCITY", CURVA[set.curve]);
    }
    if ((e = plat_enc(EN_ALGO))) {           /* K7: o tom, em semitons (vale para as proximas notas) */
        set.transp = (int8_t)clamp(set.transp + (e > 0 ? 1 : -1), -12, 12);
        changed();
        ui.head = 1;
        pg(1);
        if (!ui.page) say_n("TOM", set.transp, 1);
    }
    if ((e = plat_enc(EN_PRESET))) {         /* K8: o volume geral */
        step(&set.master, e);
        pg(1);
    }
    for (i = 0; i < 4; i++) {                /* um fader so age depois de mexido: ligar o teclado nao muda nada */
        int v = plat_fader(i), d, p;
        if (v < 0)
            continue;
        if (ui.fad[i] < 0)
            ui.fad[i] = v;
        d = v - ui.fad[i];
        if (d > -3 && d < 3)
            continue;
        ui.fad[i] = v;
        p = v >= 125 ? 100 : v <= 2 ? 0 : v * 100 / 127;
        if (i == 0) set.lmain = (uint8_t)p;
        else if (i == 1) set.llayer = (uint8_t)p;
        else if (i == 2) set.reverb = (uint8_t)p;
        else set.reverb2 = (uint8_t)p;
        changed();
        ui.knobs = 1;
        say_n(i == 0 ? "VOLUME 1" : i == 1 ? "VOLUME LAYER" : i == 2 ? "REVERB 1" : "REVERB LAYER", p, 0);
    }
    plat_smk_leds((ui.edit ? 1u << SB_KNOB_BANK : 0u)   /* KNOB BANK aceso: banco B (a camada e o equalizador) */
                  | (ui.fix58 ? 1u << SB_FADER_BANK : 0u));   /* FADER BANK aceso: a tela fica nos knobs 5 a 8 */
#if PEN
    btn |= (pt.aberta ? 1u << B_SEQ : 0u) | (pen.atual >= 0 ? 1u << B_PLAY : 0u);   /* SEQ: a tela; PLAY: tocando */
#endif
    plat_leds(btn | (set.fast ? 1u << B_LFO : 0u) | oct_leds(ui.edit && set.layer != S_OFF ? set.loct : set.moct), 0);
}
void app_input_only(void) { input(); }
void app_ui_init(void)
{
    int i;
    for (i = 0; i < 4; i++)
        ui.fad[i] = -1, ui.pot = -1, ui.hold_k = -1;
    for (i = 0; i < 16; i++)
        ui.cc[i] = 64;
    plat_smk_pads(SMK_PADS_OWN);
    plat_glow(1);
    pads_light();
    lcd_fill(0, 0, 240, 240, K_FUNDO);
    ui.full = 1;
}
static int quant(float m, int n)             /* medidor em dB: 48 dB na barra */
{
    float d = m > 0.003f ? (20.0f * 0.30103f * fm_log2f(m) + 50.0f) / 48.0f * (float)n : 0.0f;
    return clamp((int32_t)d, 0, n);
}
#ifdef APP_LOOP
/* o laco principal (fora do audio), a cada volta: o Bluetooth (so no modo controlador, com o K8 em ligado; sair do
 * controlador desliga antes de o som dos timbres voltar a valer) e o pendrive (a musica lida para o anel) */
void app_loop(void)
{
#ifdef STAGE_BLE
    static int antes = -1;
    int e;
    stage_ble_liga(set.ctrl && ble_quer);
    stage_ble_poll();
    if ((e = stage_ble_estado()) != antes) {
        antes = e;
        ui.head = 1;
        ui.mdraw = 1;
    }
#endif
#if PEN
    pen_fundo();
#endif
}
#endif
void app_frame(void)
{
    uint32_t now = plat_ms();
    int a, b;
#ifdef PLAT_HOST
    if (getenv("PALCO_ABERTURA")) {          /* no simulador: ver a tela de abertura */
        app_splash();
        return;
    }
#endif
    input();
#if PEN && !defined(APP_LOOP)
    pen_fundo();                             /* (no simulador, sem o laco do aparelho) */
#endif
    if (ui.msg_until && (int32_t)(now - ui.msg_until) >= 0) {
        ui.msg_until = 0;
        ui.head = 1;
    }
    a = set.ctrl ? 0 : quant(pk_meter(0), 34);
    b = set.ctrl || set.layer == S_OFF ? 0 : quant(pk_meter(1), 27);
    if (ui.full)
        ui.head = ui.cards = ui.knobs = 1, ui.full = 0;
    if (bat_poll()) ui.head = 1;
    if (ui.head) ui.head = 0, draw_head();
    if (ui.menu) {                           /* GLOBE seguro: so a tela de ajustes */
        if (ui.mdraw)
            ui.mdraw = 0, ui.menu_t = now, draw_menu();
        ui.cards = ui.knobs = 0;
        return;
    }
#if PEN
    if (pt.aberta) {                         /* a tela do pendrive no lugar dos cartoes e dos knobs */
        if (ui.cards || ui.knobs)
            pt.desenha = 1;
        ui.cards = ui.knobs = 0;
        pen_desenha();
    } else
#endif
    if (ui.cards) {
        ui.cards = 0;
        ui.mq[0] = a, ui.mq[1] = b;
        draw_main();
        draw_layer();
    } else if (!set.ctrl) {
        if (a != ui.mq[0]) {                 /* so a barrinha */
            ui.mq[0] = a;
            cv_begin(204, 4, K_CARTA);
            medidor(0, 0, 204, a, K_VERDE);
            cv_blit(19, 26 + 77);
        }
        if (b != ui.mq[1] && set.layer != S_OFF) {
            ui.mq[1] = b;
            cv_begin(162, 4, K_CARTA);
            medidor(0, 0, 162, b, K_VERDE);
            cv_blit(59, 120 + 35);
        }
    }
    if (ui.knobs) ui.knobs = 0, draw_knobs();
    pk_load((int)plat_cpu_pct());
    if (set_dirty && now - set_at > 3000u && pk_voices() == 0) {   /* guarda sozinho, com o teclado em silencio */
        set_dirty = 0;
        if (plat_store_save(OBJ_SETTINGS, &set, sizeof set) != 0)
            app_say("N\xC3O SALVOU", "");
    }
}
#ifdef PLAT_HOST
int app_expect(const char *what, int *got)
{
    if (!strcmp(what, "main")) *got = set.main;
    else if (!strcmp(what, "page")) *got = ui.page;
#if PEN && PEN_MEDE
    else if (!strcmp(what, "mede")) *got = pm.on;
    else if (!strcmp(what, "medefase")) *got = pm.fase;
    else if (!strcmp(what, "medekbs")) *got = pm.r[0].kbs;
    else if (!strcmp(what, "medetem")) *got = pm.tem;
#endif
    else if (!strcmp(what, "llayer")) *got = set.llayer;
    else if (!strcmp(what, "reverb2")) *got = set.reverb2;
    else if (!strcmp(what, "fast")) *got = set.fast;
    else if (!strcmp(what, "layer")) *got = set.layer;
    else if (!strcmp(what, "voices")) *got = pk_voices();
    else if (!strcmp(what, "ctrl")) *got = set.ctrl;
    else if (!strcmp(what, "octave")) *got = set.octave;
    else if (!strcmp(what, "moct")) *got = set.moct;
    else if (!strcmp(what, "transp")) *got = set.transp;
    else if (!strcmp(what, "master")) *got = set.master;
    else if (!strcmp(what, "reverb")) *got = set.reverb;
    else if (!strcmp(what, "tone")) *got = set.tone[set.main];
    else if (!strcmp(what, "fx")) *got = set.fx[set.main];
    else if (!strcmp(what, "has")) *got = set.has;
    else if (!strcmp(what, "lmain")) *got = set.lmain;
    else if (!strcmp(what, "rsize")) *got = set.rsize;
    else if (!strcmp(what, "loct")) *got = set.loct;
    else if (!strcmp(what, "curve")) *got = set.curve;
    else if (!strcmp(what, "kmask")) *got = (int)kmask_get();
    else if (!strcmp(what, "pbank")) *got = ui.pb;
    else if (!strcmp(what, "kbank")) *got = ui.kb;
    else if (!strcmp(what, "fbank")) *got = ui.fb;
    else if (!strcmp(what, "ped")) *got = set.ped;
    else if (!strcmp(what, "emin")) *got = au.emin;
    else if (!strcmp(what, "emax")) *got = au.emax;
    else if (!strcmp(what, "esent")) *got = au.esent;
    else if (!strcmp(what, "cmap4")) *got = cmap4 * 1000 + (cmap4 ? cmap[889] : 0);
    else if (!strcmp(what, "menu")) *got = ui.menu;
    else if (!strcmp(what, "atk")) *got = set.atk[set.main];
    else if (!strcmp(what, "rel")) *got = set.rel[set.main];
    else if (!strcmp(what, "latk")) *got = set.layer != S_OFF ? set.atk[set.layer] : -1;
    else if (!strcmp(what, "lrel")) *got = set.layer != S_OFF ? set.rel[set.layer] : -1;
    else if (!strcmp(what, "ltone")) *got = set.layer != S_OFF ? set.tone[set.layer] : -1;
    else if (!strcmp(what, "edit")) *got = ui.edit;
    else if (!strcmp(what, "eq0")) *got = set.eq[0];
    else if (!strcmp(what, "eq1")) *got = set.eq[1];
    else if (!strcmp(what, "eq2")) *got = set.eq[2];
    else if (!strcmp(what, "trs")) *got = (int)trs_msgs;
    else if (!strcmp(what, "trs_last")) *got = (int)trs_last;
    else if (!strcmp(what, "voices")) *got = pk_voices();
    else return 0;
    return 1;
}
#endif
