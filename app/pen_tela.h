/* SPDX-License-Identifier: GPL-3.0-only */
/* Stage 37: a tela e os botoes do pendrive (modo dos timbres). Incluido pelo app.c depois da tela de ajustes.
 *   SEQ          abre e fecha a tela do pendrive (abrir faz a porta USB procurar o pendrive; o computador deixa de ver o
 *                teclado ate fechar a tela com nada tocando)
 *   < >          a musica anterior / a proxima        SEQ PLAY  toca a escolhida / para
 *   K1           o volume da musica (so nesta tela; os outros knobs seguem como sempre)
 * Fora da tela, SEQ PLAY para a musica. Ir para o controlador (PATCH) para a musica e devolve a porta ao computador. */
#if PEN
static struct {
    uint8_t aberta, desenha, estado;
    uint32_t t;
    const char *aviso;                       /* o ultimo problema (WAV recusado...), ate a proxima acao */
} pt;

static void pen_corta(char *t, int32_t max)  /* encurta com ... ate caber */
{
    uint32_t n = 0;
    if (text_w(&F_TXT, t) <= max)
        return;
    while (t[n]) n++;
    while (n > 3u && text_w(&F_TXT, t) > max) {
        t[--n] = 0;
        if (n >= 3u) t[n - 1] = t[n - 2] = t[n - 3] = '.';
    }
}
static void pen_tempo(char *t, uint32_t s)
{
    num_(t, (int)(s / 60u));
    cat_(t, s % 60u < 10u ? ":0" : ":");
    num_(t, (int)(s % 60u));
}
static void draw_pen(void)
{
    char t[48] = "";
    int st = pen_estado(), i, top;
    cv_begin(240, 92, K_FUNDO);
    carta(6, 0, 228, 90, K_CARTA);
    cv_text(18, 10, &F_CAMADA, "PENDRIVE", K_BRANCO);
    if (pt.aviso) {
        cv_text(19, 46, &F_TXT, pt.aviso, RGB(235, 120, 90));
        cv_text(19, 64, &F_TXT, "converta no site (MP3 para WAV)", K_FRACO);
    } else if (st == PEN_ESPERA) {
        cv_text(19, 46, &F_TXT, "CONECTE O PENDRIVE", K_TEXTO);
        cv_text(19, 64, &F_TXT, "cabo Y com ponta USB-A", K_FRACO);
    } else if (st == PEN_LENDO) {
        cv_text(19, 46, &F_TXT, "LENDO O PENDRIVE...", K_TEXTO);
    } else if (st == PEN_SEM_FAT) {
        cv_text(19, 46, &F_TXT, "PENDRIVE SEM FAT32", RGB(235, 120, 90));
        cv_text(19, 64, &F_TXT, "formate em FAT32 no computador", K_FRACO);
    } else if (st == PEN_ERRO) {
        cv_text(19, 46, &F_TXT, "N\xC3O CONSEGUI LER O PENDRIVE", RGB(235, 120, 90));
    } else if (pen.atual >= 0) {
        cat_(t, "\xBB ");
        cat_(t, pen_nomes[pen.atual]);
        pen_corta(t, 196);
        cv_text(19, 46, &F_TXT, t, K_VERDE);
        t[0] = 0;
        pen_tempo(t, pen_seg(pen.total - pen.resta - (pa_w - pa_r)));
        cat_(t, " / ");
        pen_tempo(t, pen_seg(pen.total));
        cv_text(19, 64, &F_TXT, t, K_TEXTO);
    } else {
        num_(t, pen.n);
        cat_(t, pen.n == 1 ? " m\xFAsica" : " m\xFAsicas");
        if (pen.n >= PEN_N) cat_(t, " (as primeiras)");
        cv_text(19, 46, &F_TXT, pen.n ? t : "NENHUM .WAV NO PENDRIVE", pen.n ? K_TEXTO : K_FRACO);
        if (!pen.n) cv_text(19, 64, &F_TXT, "ponha os .wav fora de pastas", K_FRACO);
    }
    cv_blit(0, 26);
    cv_begin(240, 92, K_FUNDO);
    carta(6, 0, 228, 90, K_CARTA);
    top = pen.sel < 2 ? 0 : pen.sel - 2;
    if (top > (int)pen.n - 5) top = (int)pen.n - 5 < 0 ? 0 : (int)pen.n - 5;
    for (i = 0; i < 5 && top + i < (int)pen.n; i++) {
        int k = top + i, y = 6 + i * 16;
        t[0] = 0;
        cat_(t, pen_nomes[k]);
        pen_corta(t, 190);
        if (k == pen.sel)
            cv_rect(12, y - 1, 216, 15, K_VERDE2);
        if (k == pen.atual)
            cv_text(17, y, &F_TXT, "\xBB", K_VERDE);
        cv_text(29, y, &F_TXT, t, k == pen.sel ? K_BRANCO : K_TEXTO);
    }
    cv_blit(0, 120);
    cv_begin(240, 28, K_FUNDO);
    t[0] = 0;
    cat_(t, "< > escolhe  \xB7  PLAY toca  \xB7  K1 vol ");
    num_(t, pen.vol);
    cv_text(12, 6, &F_TXT, t, K_FRACO);
    cv_blit(0, 212);
}
static void pen_fecha_tela(void)
{
    pt.aberta = 0;
    pt.aviso = 0;
    ui.full = 1;
    if (pen.atual < 0)
        pen_liga(0);                         /* nada tocando: a porta USB volta ao computador */
}
/* laco principal, a cada volta (app_loop; no simulador, a cada quadro): o pendrive e a musica */
static void pen_fundo(void)
{
    int st;
    pen_tarefa();
    st = pen_estado();
    if (st != pt.estado) {
        pt.estado = (uint8_t)st;
        if (st != PEN_PRONTO) {
            pen.lido = 0;
            if (pen.atual >= 0) pen_para(), ui.head = 1;
        }
        pt.desenha = 1;
    }
    if (st == PEN_PRONTO && !pen.lido) {
        pen.lido = 1;
        pen_lista();
        if (pen.sel >= pen.n) pen.sel = 0;
        pt.desenha = 1;
    }
    if (pen.atual >= 0) {
        pen_enche();
        if (pen_acabou()) {                  /* chegou ao fim */
            pen_para();
            pt.desenha = ui.head = 1;
            if (!pt.aberta)
                pen_liga(0);
        }
    }
}
/* app_frame: a tela, quando aberta (a cada meio segundo enquanto toca, pelo tempo) */
static void pen_desenha(void)
{
    if (pt.desenha || (pen.atual >= 0 && plat_ms() - pt.t >= 500u)) {
        pt.desenha = 0;
        pt.t = plat_ms();
        draw_pen();
    }
}
/* os botoes; devolve 1 se a tela do pendrive esta aberta (os outros controles do modo dos timbres ficam de fora,
 * menos as teclas, os pads, os faders e os knobs K5 a K8) */
static int pen_botoes(uint32_t hit, uint32_t sh)
{
    int e;
    if (hit >> B_SEQ & 1u) {
        if (pt.aberta) {
            pen_fecha_tela();
            return 0;
        }
        pt.aberta = pt.desenha = 1;
        pt.aviso = 0;
        pen_liga(1);
        return 1;
    }
    if (!pt.aberta) {
        if ((hit >> B_PLAY & 1u) && pen.atual >= 0) {   /* fora da tela: PLAY so para */
            pen_para();
            ui.head = 1;
            pen_liga(0);
        }
        return 0;
    }
    if ((sh >> SB_LEFT & 1u) && pen.n)
        pen.sel = (uint8_t)(pen.sel ? pen.sel - 1 : pen.n - 1), pt.desenha = 1, pt.aviso = 0;
    if ((sh >> SB_RIGHT & 1u) && pen.n)
        pen.sel = (uint8_t)(pen.sel + 1 < pen.n ? pen.sel + 1 : 0), pt.desenha = 1, pt.aviso = 0;
    if (hit >> B_PLAY & 1u) {
        if (pen.atual >= 0 && pen.atual == pen.sel)
            pen_para();
        else if (pen.n && pen_estado() == PEN_PRONTO)
            pt.aviso = pen_toca(pen.sel);
        pt.desenha = ui.head = 1;
    }
    if ((e = plat_enc(EN_K1))) {
        pen.vol = (uint8_t)clamp(pen.vol + (e > 0 ? 2 : -2), 0, 100);
        pt.desenha = 1;
    }
    plat_enc(EN_K2), plat_enc(EN_K3), plat_enc(EN_K4);
    return 1;
}
#endif
