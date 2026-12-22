/* Stage 37: idioma do site (português / inglês).
 * Gerado por "Site Firmware SMK37 - idioma/gerar.py": não editar no site; editar base.js e en.json lá e gerar de novo.
 * Como funciona: a página é escrita em português. Com o inglês ligado, cada texto é procurado no dicionário (EN)
 * pela chave = texto sem tags, espaços juntados, nome do modelo (.nm/.nm0) trocado por §. Mensagens que o app.js
 * escreve depois (instalação, avisos) passam pelo mesmo dicionário e pelas regras com números e nomes (REGRAS).
 * O que não estiver no dicionário fica em português. Escolha guardada em localStorage; ?lang=en ou ?lang=pt na URL. */
(function () {
  'use strict';
  const EN = {
"(ou já está com o Stage 37). Com versão mais antiga, V013 ou V015, a instalação trava no meio.": "(or it already has Stage 37). With an older version, V013 or V015, the install stops halfway.",
"(ou já está com o Stage 37). O firmware Open da M-VAVE não aceita esta instalação.": "(or it already has Stage 37). M-VAVE's Open firmware doesn't accept this installation.",
"1 é o modulation normal": "1 is the normal modulation",
"11 é o de expressão": "11 is expression",
"1Confira o firmware do teclado": "<i>1</i>Check the keyboard's firmware",
"1Converta as músicas": "<i>1</i>Convert the songs",
"2Copie para o pendrive": "<i>2</i>Copy to the flash drive",
"2Prepare o computador": "<i>2</i>Get the computer ready",
"3Instale": "<i>3</i>Install",
"3Ligue no teclado": "<i>3</i>Plug it into the keyboard",
"4Toque": "<i>4</i>Play",
"8 timbres nos pads": "8 sounds on the pads",
": o teclado precisa estar com o firmware original V016 da M-VAVE.": " tab: the keyboard needs M-VAVE's original V016 firmware.",
"A gravação terminou, mas o teclado não voltou sozinho. Desligue e ligue o teclado.": "Writing finished, but the keyboard didn't restart by itself. Turn the keyboard off and on.",
"A instalação está em andamento.": "Installation in progress.",
"A instalação parou": "The installation stopped",
"A primeira instalação precisa do firmware original V016 da M-VAVE. A aba Instalar confere isso para você.": "The first install needs M-VAVE's original V016 firmware. The Install tab checks it for you.",
"Abafado, para balada": "Mellow, for ballads",
"Aberto e gratuito": "Open and free",
"Abertura": "Width",
"Abertura do estéreo": "Stereo width",
"Abre e fecha a tela do pendrive.": "Opens and closes the flash drive screen.",
"Abre e fecha a tela do pendrive. A música continua tocando com a tela fechada.": "Opens and closes the flash drive screen. The song keeps playing with the screen closed.",
"Abrir configuração": "Open setup",
"Abrir mapa": "Open map",
"Abrir meu arquivo .stage37": "Open my .stage37 file",
"Achou um problema ou tem uma ideia? Fale com o William pelos canais @williamteclado ou abra um relato no GitHub do projeto.": "Found a problem or have an idea? Talk to William on the @williamteclado channels or open an issue on the <a href=\"https://github.com/williamteclado/stage37/issues\" target=\"_blank\" rel=\"noopener\">project's GitHub</a>.",
"Acontece em alguns computadores com Windows quando o firmware da M-VAVE reinicia para o modo de atualização. Feche o navegador pelo Gerenciador de Tarefas, abra o site de novo e clique em Instalar outra vez: o teclado fica esperando e a instalação segue. A página de ajuda do genkigenki indica, para evitar isso no Chrome, abrir chrome://flags/#use-winrt-midi-api, pôr em Enabled e reiniciar o navegador.": "This happens on some Windows computers when the M-VAVE firmware restarts into update mode. Close the browser from Task Manager, open the site again and click Install once more: the keyboard keeps waiting and the install continues. To avoid this in Chrome, genkigenki's help page suggests opening <b>chrome://flags/#use-winrt-midi-api</b>, setting it to <b>Enabled</b> and restarting the browser.",
"Acontece em alguns computadores com Windows quando o firmware da M-VAVE reinicia para o modo de atualização. Não desconecte o cabo e não desligue o seu §. Aperte Ctrl + Alt + Del, abra o Gerenciador de Tarefas, finalize a tarefa do Google Chrome, abra o site de novo e clique em Instalar outra vez: o teclado fica esperando e a instalação continua. A página de ajuda do genkigenki indica, para evitar isso no Chrome, abrir chrome://flags/#use-winrt-midi-api, pôr em Enabled e reiniciar o navegador.": "This happens on some Windows computers when the M-VAVE firmware restarts into update mode. <b>Don't unplug the cable and don't turn off your <span class=\"nm0\">§</span>.</b> Press Ctrl + Alt + Del, open Task Manager, end the Google Chrome task, open the site again and click Install once more: the keyboard keeps waiting and the install continues. To avoid this in Chrome, genkigenki's help page suggests opening <b>chrome://flags/#use-winrt-midi-api</b>, setting it to <b>Enabled</b> and restarting the browser.",
"Agudo": "Treble",
"Agudo do equalizador, de −12 a +12 dB.": "EQ treble, from −12 to +12 dB.",
"Ainda não tem: MIDI por Bluetooth, edição do synth no próprio teclado e vários mapas de controlador no teclado. Ficam para as próximas versões.": "Not yet available: Bluetooth MIDI, editing the synth on the keyboard itself, and several controller maps on the keyboard. These are planned for future versions.",
"Ainda não tinha: MIDI por Bluetooth (chegou na 1.1), edição do synth no próprio teclado e vários mapas de controlador no teclado.": "Not there yet: Bluetooth MIDI (arrived in 1.1), synth editing on the keyboard itself and several controller maps on the keyboard.",
"Ajustes: K2 canal das teclas (ou as teclas 1 a 16), K4 sensibilidade das teclas (velocity), K7 pedal (sustain automático, normal ou invertido, ou pedal de expressão), K8 Bluetooth. A tela mostra também a carga do processador.": "Settings: K2 keys' channel (or keys 1 to 16), K4 key sensitivity (velocity), K7 pedal (sustain auto, normal or inverted, or expression pedal), K8 Bluetooth. The screen also shows the processor load.",
"Ajustes: K2 canal das teclas (ou as teclas 1 a 16), K4 sensibilidade das teclas (velocity), K7 pedal (sustain automático, normal ou invertido, ou pedal de expressão). A tela mostra também a carga do processador.": "Settings: K2 keys' channel (or keys 1 to 16), K4 key sensitivity (velocity), K7 pedal (sustain auto, normal or inverted, or expression pedal). The screen also shows the processor load.",
"Amarelo": "Yellow",
"Ambiência": "Ambience",
"Amostra": "Sample",
"Antes de instalar, confirme": "Before installing, confirm",
"Apaga o que foi salvo no timbre atual e ele volta ao padrão de fábrica.": "Erases what was saved for the current sound, and it goes back to the factory default.",
"Apertado": "Pressed",
"As teclas vêm de fábrica no modo pesado (o knob 6 muda). Os valores dos knobs 5 a 8 ficam 8 segundos na tela, e o FADER BANK deixa eles fixos.": "The keys come set to heavy from the factory (knob 6 changes it). The values of knobs 5 to 8 stay on the screen for 8 seconds, and FADER BANK keeps them there.",
"Ataque": "Attack",
"Ataque: de imediato a uma entrada lenta (não vale para o órgão e o Rhodes).": "Attack: from instant to a slow fade-in (not on the organ or the Rhodes).",
"Atualizar com os meus timbres": "Update with my sounds",
"Automático": "Auto",
"Automático, Normal e Invertido são para pedal de sustain: o automático aprende o pedal ao ligar (deixe o pé fora dele); se o sustain funcionar ao contrário, escolha Normal ou Invertido. Expressão é para pedal de volume/expressão. No teclado: segure GLOBE e gire o K7.": "Auto, Normal and Inverted are for a sustain pedal: Auto learns the pedal at power-on (keep your foot off it); if sustain works backwards, choose Normal or Inverted. Expression is for a volume/expression pedal. On the keyboard: hold GLOBE and turn K7.",
"Azul": "Blue",
"Baixar o firmware com os seus timbres (.fwsc)": "Download the firmware with your sounds (.fwsc)",
"Baixe o arquivo .fwsc no botão acima.": "Download the <b>.fwsc</b> file with the button above.",
"Baixe o arquivo oficial V016 do seu teclado, direto da M-VAVE: SMK-37 Pro · SMK-37 Elite · MKE-P37: página de downloads da M-VAVE.": "Download the official V016 file for your keyboard, straight from M-VAVE: <a href=\"https://yms-file-store.oss-cn-hongkong.aliyuncs.com/software/firmware/SMK-37Pro/SMK-37%20Pro_016.fwsc\" rel=\"noopener\">SMK-37 Pro</a> · <a href=\"https://yms-file-store.oss-cn-hongkong.aliyuncs.com/software/firmware/SMK-37Elite/SMK-37%20Elite_016.fwsc\" rel=\"noopener\">SMK-37 Elite</a> · MKE-P37: <a href=\"https://www.m-vave.com/download\" target=\"_blank\" rel=\"noopener\">M-VAVE's download page</a>.",
"Banco A (o timbre) ou banco B (o layer nos knobs 1 a 4 e o equalizador nos knobs 5 a 7).": "Bank A (the sound) or bank B (the layer on knobs 1 to 4 and the EQ on knobs 5 to 7).",
"Banco A: knobs 1 a 4 no timbre; 5 a 8 sala, velocity, tom e master.": "Bank A: knobs 1 to 4 on the sound; 5 to 8 room, velocity, transpose and master.",
"Banco B: knobs 1 a 4 na camada; 5, 6 e 7 são o equalizador (grave, médio e agudo).": "Bank B: knobs 1 to 4 on the layer; 5, 6 and 7 are the EQ (bass, mid and treble).",
"Bancos de 32 timbres do Yamaha DX7. Cada timbre ocupa menos de 1 KB.": "Banks of 32 Yamaha DX7 sounds. Each sound takes less than 1 KB.",
"Barras todas abertas": "All drawbars out",
"Bateria na tela, botão FX para soltar notas presas, e no site o fim do som dos timbres de SF2 e de áudio (curto, médio ou como no arquivo). O site agora tem versão em inglês.": "Battery on the screen, the FX button to release stuck notes, and on this site the end of the sound for SF2 and audio sounds (short, medium or as in the file). The site is now in English too.",
"Biblioteca": "Library",
"Bluetooth MIDI": "Bluetooth MIDI",
"Botões": "Buttons",
"Branco": "White",
"Brilho": "Brightness",
"Brilho do layer": "Layer brightness",
"Brilho do timbre.": "Sound brightness.",
"Brilho, ataque, release e efeito do layer. Sem layer ligado, ficam apagados.": "Layer brightness, attack, release and effect. With no layer on, they are dimmed.",
"Brilho, ataque, release e efeito. Com o botão SEL aceso, valem para o layer.": "Brightness, attack, release and effect. With the SEL button lit, they apply to the layer.",
"Cabo": "Cable",
"Cabo, energia ou aba fechada. Ligue o cabo de novo e clique em Instalar outra vez: ela continua de onde parou.": "Cable, power or a closed tab. Plug the cable back in and click Install again: it continues from where it stopped.",
"Canal": "Channel",
"Canal das teclas: no teclado, segure GLOBE e toque uma das 16 primeiras teclas (canal 1 a 16). Segurando uma, toque outras para mandar em vários canais juntos.": "Keys' channel: on the keyboard, hold <b>GLOBE</b> and press one of the first 16 keys (channel 1 to 16). While holding one, press others to send on several channels at once.",
"Cancelar": "Cancel",
"Ciano": "Cyan",
"Clique em BACKUP FULL FLASH e espere terminar. Guarde esse backup: é ele que traz o seu teclado de volta.": "Click <b>BACKUP FULL FLASH</b> and wait for it to finish. Keep this backup: it is what brings your keyboard back.",
"Clique em DOWNLOAD MODE. O teclado reinicia no modo de gravação; nada é gravado ainda.": "Click <b>DOWNLOAD MODE</b>. The keyboard restarts in flash mode; nothing is written yet.",
"Clique em FLASH FIRMWARE, escolha o arquivo .fwsc e depois em REVIEW & FLASH. Não mexa no cabo até terminar.": "Click <b>FLASH FIRMWARE</b>, choose the <b>.fwsc</b> file and then <b>REVIEW &amp; FLASH</b>. Don't touch the cable until it finishes.",
"Clique em um pad, knob, fader ou nas rodas de pitch e modulation no desenho e ajuste aqui, como no Midi Suite. No teclado, o botão PATCH entra e sai deste modo; o som interno fica mudo e o teclado manda MIDI pelo USB e pelo MIDI OUT.": "Click a pad, knob, fader or the pitch and modulation wheels in the drawing and adjust it here, as in Midi Suite. On the keyboard, the <b>PATCH</b> button enters and leaves this mode; the internal sound goes quiet and the keyboard sends MIDI over USB and MIDI OUT.",
"Clique numa categoria e depois num timbre para tocá-lo nas teclas. “Pôr no pad” coloca o timbre no pad marcado em verde.": "Click a category and then a sound to play it on the keys. “Put on pad” places the sound on the pad marked in green.",
"Clique para editar este pad": "Click to edit this pad",
"Clique para escolher o arquivo .fwsc, ou solte ele aqui": "Click to choose the .fwsc file, or drop it here",
"Clique para escolher o canal desta roda": "Click to choose this wheel's channel",
"Clique para tocar este timbre nas teclas, antes de pôr num pad": "Click to play this sound on the keys before putting it on a pad",
"Como no SF2": "As in the SF2",
"Como tocar e mexer neste teclado da tela": "How to play and use this on-screen keyboard",
"Conectar teclado": "Connect keyboard",
"Conferindo o arquivo…": "Checking the file…",
"Conferência do V016 e instalação pelo navegador": "V016 check and browser install",
"Confira o teclado": "Check the keyboard",
"Controlador": "Controller",
"Converter": "Convert",
"Converter músicas para WAV": "Convert songs to WAV",
"Cor da luz": "Light color",
"Cordas": "Strings",
"Cordas vivas": "Live strings",
"Criado por William Teclado (@williamteclado), músico e criador de conteúdo sobre teclados, para ter no SMK-37 os timbres que um tecladista usa no palco.": "Created by <b>William Teclado</b> (@williamteclado), a musician and keyboard content creator, to have on the SMK-37 the sounds a keyboard player uses on stage.",
"Curto": "Short",
"Custom: manda a mensagem que você escrever em hexadecimal, até 16 bytes (por exemplo um SysEx: F0 7F 7F 06 02 F7).": "<b>Custom:</b> sends the message you write in hexadecimal, up to 16 bytes (for example a SysEx: F0 7F 7F 06 02 F7).",
"DX7, SoundFont ou uma nota gravada por você.": "DX7, SoundFont or a note you recorded.",
"Da camada (banco B)": "Layer (bank B)",
"De quem é cada parte": "Who made each part",
"Defina o que cada pad, knob e fader manda por MIDI no modo controlador (botão PATCH). O mapa vai junto na instalação.": "Set what each pad, knob and fader sends over MIDI in controller mode (PATCH button). The map is installed along with the firmware.",
"Deixe esta aba aberta até aparecer “Pronto”. Leva alguns minutos.": "Leave this tab open until it says “Done”. It takes a few minutes.",
"Depois de ligar o teclado, pise até o fim e solte até o fim uma vez: ele aprende até onde o seu pedal vai. Se funcionar ao contrário, troque o mínimo pelo máximo.": "After turning on the keyboard, press the pedal all the way down and release it all the way once: it learns your pedal's range. If it works backwards, swap the minimum and the maximum.",
"Desligado": "Off",
"Diversos": "Misc",
"Do seu jeito": "Your way",
"Do timbre (banco A)": "Main sound (bank A)",
"Durante a gravação, não mexa no cabo e não desligue o seu": "While it installs, don't touch the cable and don't turn off your",
"Dyno, sino bem na frente": "Dyno, bell up front",
"ENV seguro por 3 segundos": "Hold ENV for 3 seconds",
"Efeito": "Effect",
"Efeito do timbre: Chorus, Tremolo, Leslie ou Abertura, conforme o timbre.": "Sound effect: Chorus, Tremolo, Leslie or Stereo width, depending on the sound.",
"Elétrico FM anos 80": "80s FM electric piano",
"Elétricos": "Electric pianos",
"Enquanto a tela do pendrive está aberta, o computador não enxerga o teclado. Feche a tela (SEQ) para usar o USB de novo.": "While the flash drive screen is open, the computer can't see the keyboard. Close the screen (SEQ) to use USB again.",
"Entra e sai do modo controlador.": "Enters and leaves controller mode.",
"Entrando no modo de atualização…": "Entering update mode…",
"Entre no modo de gravação (com o m-bootloader, segure SEQ REC ao ligar) e restaure o backup pelo M-Flasher.": "Enter flash mode (with m-bootloader, hold SEQ REC while turning it on) and restore the backup with M-Flasher.",
"Enviando para o teclado": "Sending to the keyboard",
"Enviar para o teclado": "Send to keyboard",
"Equalizador": "Equalizer",
"Escolha aqui o arquivo que você baixou, sem mexer nele:": "Choose the file you downloaded here, without changing it:",
"Escolha o arquivo V016 no passo 2.": "Choose the V016 file in step 2.",
"Escolha um ou mais arquivos (MP3, WAV, M4A...). O site converte no seu computador, sem enviar nada para a internet, e baixa os arquivos prontos para copiar no pendrive.": "Pick one or more files (MP3, WAV, M4A...). The site converts them on your computer, without sending anything to the internet, and downloads files ready to copy to the flash drive.",
"Escolha um timbre da lista.": "Choose a sound from the list.",
"Escolhe quais knobs ficam na tela: 1 a 4 (apagado) ou 5 a 8 (aceso).": "Chooses which knobs stay on the screen: 1 to 4 (unlit) or 5 to 8 (lit).",
"Escolhem a música.": "Pick the song.",
"Escolhem o timbre (o mesmo dos pads de 1 a 8 do site). A tecla do timbre fica acesa; as que têm timbre ficam fracas.": "Choose the sound (the same as pads 1 to 8 on the site). The current sound's key is lit; keys that have a sound are dimly lit.",
"Escolhem o timbre.": "Choose the sound.",
"Escreva os bytes em hexadecimal.": "Write the bytes in hexadecimal.",
"Essa é a lista do banco A. O botão KNOB BANK passa para o banco B (o botão fica aceso) e de volta:": "That is bank A. The <b>KNOB BANK</b> button switches to bank B (the button lights up) and back:",
"Este aparelho está com um firmware que não aceita esta instalação (no FM-1, o firmware Open da M-VAVE). Volte antes ao firmware original da M-VAVE e instale de novo.": "This device has a firmware that doesn't accept this installation (on the FM-1, M-VAVE's Open firmware). Go back to M-VAVE's original firmware first and install again.",
"Este botão ainda não tem função no firmware.": "This button has no function in the firmware yet.",
"Este navegador não fala com o teclado. Use o Chrome ou o Edge, no computador ou no Android. No iPhone, use a opção B em um computador.": "This browser can't talk to the keyboard. Use Chrome or Edge, on a computer or Android. On iPhone, use option B on a computer.",
"Este navegador não fala com teclados MIDI: use o Chrome ou o Edge. Dá para tocar com o mouse.": "This browser can't talk to MIDI keyboards: use Chrome or Edge. You can still play with the mouse.",
"Expressão": "Expression",
"FM cheio, sino forte": "Full FM, strong bell",
"FM de vidro, bem agudo": "Glassy FM, very bright",
"FM largo e vidrado": "Wide, glassy FM",
"FM macio, sustenta mais": "Soft FM, longer sustain",
"FM-1 (módulo de som)": "FM-1 (sound module)",
"FM-1: um módulo de som": "FM-1: a sound module",
"FMini-1, de Guilherme Ruppert.": "FMini-1 by Guilherme Ruppert.",
"FMini-1, uma nota por vez": "FMini-1, one note at a time",
"FX solta todas as notas presas, nos 16 canais (pânico).": "FX releases all stuck notes on all 16 channels (panic).",
"Fechar": "Close",
"Felucca-Engines, de Leo Kuroshita (Hügelton Instruments).": "Felucca-Engines by Leo Kuroshita (Hügelton Instruments).",
"Fim do som ao soltar a tecla:": "End of the sound when you let go of the key:",
"Firmware não oficial, sem ligação com a M-VAVE. As versões do SMK-37 Elite e do MKE-P37 são novas e ainda estão em teste. Esta é a versão 1.1: em layer, as combinações mais pesadas (como órgão com piano) ainda podem dar pequenos estalos.": "Unofficial firmware, not affiliated with M-VAVE. The SMK-37 Elite and MKE-P37 versions are new and still in testing. This is version 1.1: in layer mode, the heaviest combinations (like organ with piano) may still cause small clicks.",
"Firmware não oficial, sem ligação com a M-VAVE. As versões do SMK-37 Elite, do MKE-P37 e do FM-1 são novas e ainda estão em teste. Esta é a versão 1.0: em layer, as combinações mais pesadas (como órgão com piano) ainda podem dar pequenos estalos.": "Unofficial firmware, not affiliated with M-VAVE. The SMK-37 Elite, MKE-P37 and FM-1 versions are new and still in testing. This is version 1.0: in layer mode, the heaviest combinations (like organ with piano) may still cause small clicks.",
"Firmware não oficial, sem ligação com a M-VAVE. As versões do SMK-37 Elite, do MKE-P37 e do FM-1 são novas e ainda estão em teste. Esta é a versão 1.1: em layer, as combinações mais pesadas (como órgão com piano) ainda podem dar pequenos estalos.": "Unofficial firmware, not affiliated with M-VAVE. The SMK-37 Elite, MKE-P37 and FM-1 versions are new and still in testing. This is version 1.1: in layer mode, the heaviest combinations (like organ with piano) may still cause small clicks.",
"Fixo (sempre a mesma força)": "Fixed (always the same velocity)",
"Flauta de FM": "FM flute",
"Formatado em FAT32, com as músicas em WAV de 16 bits e 44100 Hz. MP3 não toca: converta aqui embaixo.": "Formatted as FAT32, with the songs as 16-bit, 44100 Hz WAV. MP3 doesn't play: convert it below.",
"Força": "Velocity",
"Frodhes, de Leonardo Mirabal.": "Frodhes by Leonardo Mirabal.",
"Funções de base do sintetizador": "Synth building blocks",
"GLOBE (segurar)": "GLOBE (hold)",
"GeneralUser GS, de S. Christian Collins.": "GeneralUser GS by S. Christian Collins.",
"Geral": "General",
"Gravado! Aguarde: o teclado está reiniciando sozinho (até 1 minuto). Não desligue o teclado.": "Written! Wait: the keyboard is restarting by itself (up to 1 minute). Don't turn it off.",
"Grave": "Bass",
"Grave do equalizador, de −12 a +12 dB. Só muda depois que você mexe nele.": "EQ bass, from −12 to +12 dB. It only changes after you move it.",
"Grave, médio e agudo do som todo nos knobs 5, 6 e 7, com o KNOB BANK aceso.": "Bass, mid and treble for the whole sound on knobs 5, 6 and 7, with KNOB BANK lit.",
"Grave, médio e agudo do som todo, de −12 a +12 dB.": "Bass, mid and treble for the whole sound, from −12 to +12 dB.",
"Guarde o que você montou (os 8 pads, o layer e o mapa do controlador), uma configuração para cada show. Depois é só abrir o arquivo aqui.": "Save what you built (the 8 pads, the layer and the controller map), one setup for each gig. Then just open the file here.",
"Instalado": "Installed",
"Instalar": "Install",
"Instalar com backup, pelo M-Flasher": "Install with a backup, using M-Flasher",
"Instalar no meu teclado": "Install on my keyboard",
"Instalar no teclado": "Install on the keyboard",
"Instalar o V016": "Install V016",
"Instalar o V016 no teclado": "Install V016 on the keyboard",
"Instalar o firmware V016 da M-VAVE?": "Install M-VAVE's V016 firmware?",
"Instalação cancelada. Nada foi enviado.": "Installation cancelled. Nothing was sent.",
"Invertido": "Inverted",
"Início": "Home",
"Jazz, com percussão": "Jazz, with percussion",
"Jeito 1: pelo programa da M-VAVE (M-UPGRADE)": "Option 1: with M-VAVE's program (M-UPGRADE)",
"Jeito 2: por aqui, pelo navegador (novo, em teste)": "Option 2: right here, in the browser <small>(new, in testing)</small>",
"Já usa o Stage 37? Atualize para a 1.1": "Already using Stage 37? Update to 1.1",
"Knobs": "Knobs",
"Knobs 1 a 4": "Knobs 1 to 4",
"Laranja": "Orange",
"Layer para testar:": "Layer to try:",
"Layer: o que esperar": "Layer: what to expect",
"Layer: soma este timbre ao principal": "Layer: adds this sound to the main one",
"Leia e marque os avisos para continuar.": "Read and tick the warnings to continue.",
"Lento": "Slow",
"Leslie do órgão": "Organ Leslie",
"Leslie do órgão: lento ou rápido.": "Organ Leslie: slow or fast.",
"Leslie do órgão: lento ou rápido. A roda de modulação do outro teclado, no alto, também acelera.": "Organ Leslie: slow or fast. Pushing the other keyboard's modulation wheel up also speeds it up.",
"Leva alguns minutos e o teclado reinicia sozinho.": "It takes a few minutes and the keyboard restarts by itself.",
"Leve": "Light",
"Ligado": "On",
"Ligam o layer: a tecla 9 soma o timbre 1, a 10 soma o timbre 2, e assim por diante. A mesma tecla de novo desliga.": "Turn on the layer: key 9 adds sound 1, key 10 adds sound 2, and so on. The same key again turns it off.",
"Ligam o layer: somam aquele timbre ao principal. Apertar de novo desliga.": "Turn on the layer: they add that sound to the main one. Press again to turn it off.",
"Ligue o teclado com um cabo USB de dados e feche outros programas que usem o teclado.": "Connect the keyboard with a <b>USB data cable</b> and close other programs that use it.",
"Ligue o teclado no USB e confira:": "Connect the keyboard over USB and check:",
"Ligue o teclado no USB, feche outros programas que usem o teclado e clique em Instalar o V016.": "Connect the keyboard over USB, close other programs that use it and click <b>Install V016</b>.",
"Ligue o § no computador pelo USB e abra o M-Flasher.": "Connect the <span class=\"nm\">§</span> to the computer over USB and open <b>M-Flasher</b>.",
"Ligue o § pelo cabo USB e envie. O site grava o Stage 37 com estes timbres, as cores e o mapa do controlador.": "Connect the <span class=\"nm\">§</span> with the USB cable and send. The site installs Stage 37 with these sounds, the colors and the controller map.",
"Ligue um pendrive no teclado e toque junto com as suas músicas e bases, sem computador.": "Plug a flash drive into the keyboard and play along with your songs and backing tracks, no computer needed.",
"Limitação conhecida: o processador do SMK-37 é pequeno. Um timbre por vez toca sem problemas; em layer, as combinações mais pesadas (principalmente órgão com Leslie somado a piano ou DX, com muitas notas ou pedal) podem dar pequenos estalos. Estamos trabalhando para resolver isso nas próximas versões.": "<b>Known limitation:</b> the SMK-37's processor is small. One sound at a time plays without problems; in layer mode, the heaviest combinations (especially <b>organ with Leslie plus piano or DX</b>, with many notes or the pedal) may cause small clicks. We are working to fix this in the next versions.",
"M-VAVE e SMK-37 são marcas dos seus donos. Este projeto não tem ligação com a M-VAVE.": "M-VAVE and SMK-37 are trademarks of their owners. This project is not affiliated with M-VAVE.",
"MIDI OUT": "MIDI OUT",
"MIDI sem fio no modo controlador, para celular, tablet ou computador (só no SMK-37).": "Wireless MIDI in controller mode, to a phone, tablet or computer (SMK-37 only).",
"Mais sobre a instalação": "More about installing",
"Manual rápido": "Quick manual",
"Mapa do controlador de volta ao padrão.": "Controller map reset to default.",
"Marimba de FM": "FM marimba",
"Mensagem": "Message",
"Mesmo piano, metade da memória": "Same piano, half the memory",
"Meu FM-1 está com o firmware original V15 da M-VAVE": "My FM-1 has M-VAVE's original V15 firmware",
"Meu teclado está com o firmware original V016 da M-VAVE": "My keyboard has M-VAVE's original V016 firmware",
"Meu teclado:": "My keyboard:",
"Mistura": "Mix",
"Modo controlador": "Controller mode",
"Momentary: manda o valor \"Apertado\" ao apertar e o \"Solto\" ao soltar (127 e 0, se você não mudar).": "<b>Momentary:</b> sends the \"Pressed\" value when you press and the \"Released\" value when you let go (127 and 0, unless you change them).",
"Monte o seu §": "Build your <span class=\"nm0\">§</span>",
"Monte outra combinação na aba Timbres e clique em Enviar para o teclado: o site instala de novo por cima. Use Salvar configuração para guardar cada montagem (uma para cada show, por exemplo) e abrir quando quiser.": "Build another combination on the Sounds tab and click <b>Send to keyboard</b>: the site installs again on top. Use <b>Save setup</b> to keep each combination (one for each gig, for example) and open it whenever you want.",
"Mostra a carga do processador, as notas tocando e as falhas de áudio.": "Shows the processor load, the notes playing and audio dropouts.",
"Motor, camadas, efeitos, telas, modo controlador e este site": "Engine, layers, effects, screens, controller mode and this site",
"Máximo": "Maximum",
"Médio": "Medium",
"Médio do equalizador, de −12 a +12 dB.": "EQ mid, from −12 to +12 dB.",
"Mínimo": "Minimum",
"Músicas do pendrive": "Songs from a flash drive",
"Nada foi enviado": "Nothing was sent",
"Nada foi gravado": "Nothing was written",
"Nenhum teclado MIDI encontrado: ligue o cabo USB, ou toque com o mouse": "No MIDI keyboard found: plug in the USB cable, or play with the mouse",
"Nenhum teclado conectado": "No keyboard connected",
"No FM-1, o Stage 37 instala saindo do firmware original V15 da M-VAVE. O firmware Open da M-VAVE não aceita outro firmware: se o seu estiver com ele, volte antes ao V15 pelo programa M-UPGRADE, na página de downloads da M-VAVE.": "On the FM-1, Stage 37 installs from M-VAVE's original <b>V15</b> firmware. M-VAVE's <b>Open</b> firmware doesn't accept other firmware: if yours has it, go back to V15 first with the <b>M-UPGRADE</b> program, on <a href=\"https://www.m-vave.com/download\" target=\"_blank\" rel=\"noopener\">M-VAVE's download page</a>.",
"No FM-1, o Stage 37 vira um módulo de som. Ligue a saída MIDI OUT de outro teclado na entrada MIDI IN do FM-1 (cabo TRS, como o adaptador que vem com ele) ou toque pelo USB, do computador. O FM-1 recebe notas em qualquer canal, com a força do toque, o pedal sustain, o pitch bend e a roda de modulação do outro teclado. As teclas do próprio FM-1 servem para escolher os timbres; não tem modo controlador.": "On the FM-1, Stage 37 becomes a sound module. Connect another keyboard's MIDI OUT to the FM-1's MIDI IN (TRS cable, like the adapter that comes with it) or play over USB from a computer. The FM-1 receives notes on any channel, with velocity, sustain pedal, pitch bend and the other keyboard's modulation wheel. The FM-1's own keys choose the sounds; there is no controller mode.",
"No M-Flasher, use RESTORE FULL FLASH com o backup que você fez, ou grave em FLASH FIRMWARE o arquivo oficial da M-VAVE para o §.": "In M-Flasher, use <b>RESTORE FULL FLASH</b> with the backup you made, or write M-VAVE's official file for the <span class=\"nm\">§</span> with FLASH FIRMWARE.",
"No SMK-37 Pro e Elite, o Bluetooth funciona no modo controlador: o teclado manda MIDI sem fio para o celular, o tablet ou o computador. Entre no modo controlador (PATCH), segure GLOBE e gire o knob 8 para a direita. No aparelho, procure Stage 37 no app de música (não nos ajustes de Bluetooth do sistema). O topo da tela mostra BT quando está conectado. O Bluetooth começa desligado toda vez que você liga o teclado.": "On the SMK-37 Pro and Elite, Bluetooth works in controller mode: the keyboard sends wireless MIDI to your phone, tablet or computer. Enter controller mode (PATCH), hold GLOBE and turn knob 8 to the right. On the device, look for <b>Stage 37</b> in the music app (not in the system's Bluetooth settings). The top of the screen shows BT when connected. Bluetooth starts off every time you turn the keyboard on.",
"No SMK-37 Pro e Elite, toque músicas e bases do pendrive junto com os timbres do teclado.": "On the SMK-37 Pro and Elite, play songs and backing tracks from a flash drive along with the keyboard's sounds.",
"No teclado, KNOB BANK e FADER BANK trocam o banco dos knobs e dos faders. Os dois juntos trocam o banco dos pads.": "On the keyboard, <b>KNOB BANK</b> and <b>FADER BANK</b> switch the knob and fader banks. Both together switch the pad bank.",
"No teclado, o FADER BANK escolhe quais knobs ficam na tela: 1 a 4 ou 5 a 8. No modo controlador, troca os faders 1 a 4 pelos 5 a 8.": "On the keyboard, FADER BANK chooses which knobs stay on the screen: 1 to 4 or 5 to 8. In controller mode, it switches faders 1 to 4 to 5 to 8.",
"No teclado, segurar as duas setas por 3 segundos volta o timbre ao de fábrica.": "On the keyboard, holding both arrows for 3 seconds resets the sound to factory.",
"No teclado, segure GLOBE para os ajustes: K2 canal das teclas (ou as teclas 1 a 16), K4 sensibilidade das teclas (velocity) e K7 pedal.": "On the keyboard, hold GLOBE for settings: K2 keys' channel (or keys 1 to 16), K4 key sensitivity (velocity) and K7 pedal.",
"Nome (ex.: Culto de domingo)": "Name (e.g.: Sunday service)",
"Nome do mapa (ex.: XPS-10)": "Map name (e.g.: XPS-10)",
"Nota": "Note",
"Note: manda a nota enquanto você segura.": "<b>Note:</b> sends the note while you hold the pad.",
"Não achei o teclado. Confira o cabo USB e feche outros programas que usem o teclado (DAW, M-Flasher, outra aba).": "Couldn't find the keyboard. Check the USB cable and close other programs that use it (DAW, M-Flasher, another tab).",
"Não achei timbres de DX7 neste arquivo.": "No DX7 sounds found in this file.",
"Não cabe no teclado: tire ou diminua um timbre até o medidor sair do vermelho.": "It doesn't fit on the keyboard: remove or shrink a sound until the meter is out of the red.",
"Não cabe no teclado: tire ou diminua um timbre na aba Timbres.": "It doesn't fit on the keyboard: remove or shrink a sound on the Sounds tab.",
"Não está no V016? Veja como colocar": "Not on V016? See how to install it",
"Não reconheci este arquivo como o V016 oficial do SMK-37 Pro, do SMK-37 Elite ou do MKE-P37. Se for de outro modelo ou uma versão mais nova, use o programa M-UPGRADE da M-VAVE.": "I didn't recognize this file as the official V016 for the SMK-37 Pro, SMK-37 Elite or MKE-P37. If it is for another model or a newer version, use M-VAVE's M-UPGRADE program.",
"Não sobra espaço: tire um timbre de um pad (o × no canto) para abrir memória.": "No space left: remove a sound from a pad (the × in the corner) to free memory.",
"Não tem ligação com a M-VAVE, é um projeto gratuito e aberto, e eu instalo por minha conta.": "It isn't affiliated with M-VAVE, it is a free and open project, and I install it at my own risk.",
"Não tem o V016? Cancele e veja": "Don't have V016? Cancel and see",
"Não tem o V016? Cancele e veja como colocar o V016 antes.": "Don't have V016? Cancel and see <a href=\"#instalar\" class=\"irv016\">how to install V016</a> first.",
"Não vou mexer no cabo USB nem desligar o teclado": "I won't touch the USB cable or turn off the keyboard",
"O FM-1 não tem modo controlador: no Stage 37 ele é um módulo de som, tocado por outro teclado. O que você montar aqui só vale para o SMK-37.": "The FM-1 has no controller mode: with Stage 37 it is a sound module, played from another keyboard. What you set up here only applies to the SMK-37.",
"O Stage 37 existe graças ao trabalho de outros projetos abertos.": "Stage 37 exists thanks to the work of other open projects.",
"O Stage 37 só instala em teclado com o firmware original V016 da M-VAVE. Com uma versão mais antiga (V013, V015) a instalação trava no meio.": "Stage 37 only installs on a keyboard with M-VAVE's original <b>V016</b> firmware. With an older version (V013, V015) the install stops halfway.",
"O Stage 37 é software livre sob a licença GPL-3.0: pode usar, estudar, mudar e repassar, desde que o código-fonte acompanhe, sob a mesma licença. Créditos completos · Licença · Código-fonte no GitHub": "Stage 37 is free software under the GPL-3.0 license: you can use, study, change and share it, as long as the source code comes with it, under the same license. <a href=\"CREDITOS.md\">Full credits</a> · <a href=\"LICENSE.txt\">License</a> · <a href=\"https://github.com/williamteclado/stage37\" target=\"_blank\" rel=\"noopener\">Source code on GitHub</a>",
"O Stage 37 é um firmware gratuito e aberto. Oito timbres nos pads, dois somados em layer e um modo controlador MIDI.": "Stage 37 is a free, open-source firmware. Eight sounds on the pads, two stacked as a layer, and a MIDI controller mode.",
"O Stage 37 é um firmware não oficial, sem ligação com a M-VAVE, e você instala por sua conta. Pelo navegador não há backup do firmware que está no teclado; quem quer backup usa o M-Flasher. Testado em aparelho de verdade no SMK-37 Pro. As versões do SMK-37 Elite e do MKE-P37 são novas e ainda estão em teste.": "Stage 37 is an unofficial firmware, not affiliated with M-VAVE, and you install it at your own risk. Installing from the browser doesn't back up the firmware that is on the keyboard; if you want a backup, use M-Flasher. Tested on a real SMK-37 Pro. The SMK-37 Elite and MKE-P37 versions are new and still in testing.",
"O Stage 37 é um firmware não oficial, sem ligação com a M-VAVE, e você instala por sua conta. Pelo navegador não há backup do firmware que está no teclado; quem quer backup usa o M-Flasher. Testado em aparelho de verdade no SMK-37 Pro. As versões do SMK-37 Elite, do MKE-P37 e do FM-1 são novas e ainda estão em teste.": "Stage 37 is an unofficial firmware, not affiliated with M-VAVE, and you install it at your own risk. Installing from the browser doesn't back up the firmware that is on the keyboard; if you want a backup, use M-Flasher. Tested on a real SMK-37 Pro. The SMK-37 Elite, MKE-P37 and FM-1 versions are new and still in testing.",
"O aparelho ligado não é um SMK-37 Pro, SMK-37 Elite, MKE-P37 ou FM-1. Este firmware é só para esses modelos.": "The connected device isn't an SMK-37 Pro, SMK-37 Elite, MKE-P37 or FM-1. This firmware is only for those models.",
"O arquivo parece o V016, mas está diferente do original (download incompleto ou arquivo alterado). Baixe de novo da M-VAVE e escolha sem mexer nele.": "The file looks like V016, but it differs from the original (incomplete download or changed file). Download it again from M-VAVE and choose it without changing it.",
"O arquivo é da M-VAVE e vem do site dela. Esta página não guarda nem distribui esse arquivo: só confere se é o V016 certo e envia ao teclado. Este jeito é para o teclado que está com um firmware antigo da M-VAVE.": "The file belongs to M-VAVE and comes from its website. This page doesn't store or share it: it only checks that it is the right V016 and sends it to the keyboard. This option is for a keyboard running an old M-VAVE firmware.",
"O arquivo é o do meu teclado:": "The file is for my keyboard:",
"O botão PATCH entra e sai. Dois bancos de knobs, faders e pads (32 pads), pads do tipo Note, Momentary, Toggle, Program ou Custom, canal das teclas, do pitch e da modulação, e sensibilidade das teclas.": "The PATCH button goes in and out. Two banks of knobs, faders and pads (32 pads), pads of type Note, Momentary, Toggle, Program or Custom, MIDI channel for the keys, pitch and modulation, and key sensitivity.",
"O botão PATCH entra e sai. O som interno fica mudo e o teclado manda MIDI pelo USB e pelo MIDI OUT. São dois bancos: KNOB BANK troca os knobs 1 a 8 pelos 9 a 16, FADER BANK troca os faders 1 a 4 pelos 5 a 8, e os dois juntos trocam os pads 1 a 16 pelos 17 a 32 (os botões ficam acesos no banco 2). Cada pad pode ser Note, Momentary, Toggle, Program ou Custom, com os valores e a cor que você escolher na aba Controlador; knobs e faders mandam o CC que você escolher, na faixa de mínimo e máximo. O canal das teclas se escolhe segurando GLOBE e tocando uma das 16 primeiras teclas.": "The PATCH button enters and leaves it. The internal sound goes quiet and the keyboard sends MIDI over USB and MIDI OUT. There are two banks: <b>KNOB BANK</b> swaps knobs 1–8 for 9–16, <b>FADER BANK</b> swaps faders 1–4 for 5–8, and both together swap pads 1–16 for 17–32 (the buttons stay lit in bank 2). Each pad can be Note, Momentary, Toggle, Program or Custom, with the values and color you choose on the Controller tab; knobs and faders send the CC you choose, within the minimum and maximum range. To choose the keys' channel, hold GLOBE and press one of the first 16 keys.",
"O botão PATCH transforma o teclado em controlador MIDI (USB e MIDI OUT), com dois bancos de knobs, faders e pads.": "The PATCH button turns the keyboard into a MIDI controller (USB and MIDI OUT), with two banks of knobs, faders and pads.",
"O cabo foi desligado. Ligue de novo e clique em Instalar outra vez.": "The cable was disconnected. Plug it back in and click Install again.",
"O das teclas: segue o canal escolhido com GLOBE": "Same as the keys: follows the channel chosen with GLOBE",
"O equalizador vale para o som todo (timbre e layer juntos), como o de uma mesa de som, e fica guardado quando você desliga o teclado. Voltar o timbre ao padrão de fábrica não mexe no equalizador: para tirar o efeito dele, deixe os três em 0. Mexer nos knobs 5 a 8 mostra os valores deles na tela por 8 segundos; para deixar esses valores fixos, aperte FADER BANK.": "The EQ applies to the whole sound (main sound and layer together), like on a mixing desk, and it stays saved when you turn the keyboard off. Resetting a sound to factory does not change the EQ: to remove its effect, set all three to 0. Moving knobs 5 to 8 shows their values on the screen for 8 seconds; to keep those values on the screen, press <b>FADER BANK</b>.",
"O firmware do teclado não aceitou o arquivo e nada foi gravado. Desligue e ligue o teclado e tente de novo; se repetir, use o programa M-UPGRADE da M-VAVE (jeito 1).": "The keyboard's firmware didn't accept the file and nothing was written. Turn the keyboard off and on and try again; if it happens again, use M-VAVE's M-UPGRADE program (option 1).",
"O firmware ligou mas não achou os timbres: instale de novo.": "The firmware started but didn't find the sounds: install again.",
"O layer precisa ser um timbre diferente do principal.": "The layer has to be a different sound from the main one.",
"O layer soma dois timbres, e isso dobra o trabalho do processador do teclado. Piano com strings, pads ou flauta toca bem. O órgão com Leslie é o timbre mais pesado: sozinho vai tranquilo, mas somado a piano ou DX, com acordes cheios ou pedal, pode dar pequenos estalos. Nesses casos, toque menos notas ao mesmo tempo ou use o órgão sozinho.": "The layer plays two sounds at once, which doubles the work for the keyboard's processor. Piano with strings, pads or flute plays well. The <b>organ with Leslie</b> is the heaviest sound: on its own it runs fine, but with piano or DX, full chords or the pedal, it may cause small clicks. In those cases, play fewer notes at once or use the organ on its own.",
"O modo de atualização não apareceu. Tire e ponha o cabo USB e clique em Instalar de novo: o teclado fica esperando. Se o teclado não estava no V016, desligue e ligue ele e coloque o V016 antes.": "Update mode didn't appear. Unplug and replug the USB cable and click Install again: the keyboard keeps waiting. If the keyboard wasn't on V016, turn it off and on and install V016 first.",
"O motivo mais comum é o teclado não estar no V016: clique em Ver a versão do meu teclado, no passo 1. Se estiver com V013 ou V015, desligue e ligue o teclado, coloque o V016 e instale de novo.": "The most common reason is that the keyboard isn't on V016: click <b>Check my keyboard's version</b> in step 1. If it has V013 or V015, turn the keyboard off and on, install V016 and try again.",
"O navegador inteiro congelou nesse mesmo ponto": "The whole browser froze at that same point",
"O navegador não deixou usar MIDI. No Google Chrome, clique no ícone ao lado do endereço do site, deixe “Dispositivos MIDI” em Permitir e clique de novo.": "The browser didn't allow MIDI. In Google Chrome, click the icon next to the site address, set “MIDI devices” to Allow and click again.",
"O navegador não deixou usar MIDI: permita no cadeado ao lado do endereço.": "The browser didn't allow MIDI: allow it in the padlock next to the address.",
"O navegador travou durante a instalação": "The browser froze during the install",
"O que cada controle manda": "What each control sends",
"O que cada pad, knob, fader e botão faz no Stage 37.": "What each pad, knob, fader and button does in Stage 37.",
"O que ele guardou (ajustes, sons gravados nele) é substituído, e por este caminho não há backup. Quem quer backup usa a opção B, com o M-Flasher.": "What it stored (settings, sounds saved on it) is replaced, and this way there is no backup. If you want a backup, use option B, with M-Flasher.",
"O que estiver no teclado": "Whatever is set on the keyboard",
"O que mudou desde a 1.0:": "What changed since 1.0:",
"O que vem nele": "What's inside",
"O site ainda não enviou nada para o teclado por este navegador.": "The site hasn't sent anything to the keyboard from this browser yet.",
"O site encolhe o timbre para caber no teclado. Órgãos, pads, cordas e sintetizadores ficam bons.": "The site shrinks the sound to fit on the keyboard. Organs, pads, strings and synths sound good.",
"O som desta página é o mesmo motor que roda dentro do teclado. Dá para tocar pelo computador ou com o próprio SMK-37 ligado no USB.": "The sound on this page comes from the same engine that runs inside the keyboard. You can play from the computer or with the SMK-37 itself plugged in over USB.",
"O teclado está em modo de atualização, de uma instalação que parou. Clique em Instalar no teclado: ela continua.": "The keyboard is in update mode, from an install that stopped. Click Install on the keyboard: it continues.",
"O teclado não liga": "The keyboard doesn't turn on",
"O teclado parou de responder antes de gravar. Nada foi escrito. Confira em “Ver a versão do meu teclado” se ele está no V016 e tente de novo.": "The keyboard stopped responding before writing. Nothing was written. Check with “Check my keyboard's version” that it is on V016 and try again.",
"O teclado parou de responder. Ligue o cabo de novo e clique em Instalar o V016 outra vez.": "The keyboard stopped responding. Plug the cable back in and click Install V016 again.",
"O teclado pediu um pedaço que não existe no arquivo. Nada mais foi escrito; tente de novo.": "The keyboard asked for a part that doesn't exist in the file. Nothing else was written; try again.",
"O teclado recebe 8 timbres prontos nos pads. Depois você troca quantas vezes quiser, na aba Timbres.": "The keyboard gets 8 sounds ready on the pads. You can change them as often as you like on the Sounds tab.",
"O teclado também manda MIDI pela saída MIDI OUT, além do USB. Dá para comandar outro teclado ou módulo sem computador.": "The keyboard also sends MIDI from the MIDI OUT jack, besides USB. You can control another keyboard or sound module without a computer.",
"O teclado toca WAV de 16 bits e 44100 Hz. MP3 não toca. Escolha aqui um ou mais arquivos de áudio (MP3, M4A, AAC, FLAC, OGG, AIFF, WAV ou até um vídeo MP4, de onde sai o som): o site converte no seu computador, sem enviar nada para a internet, e baixa os arquivos prontos.": "The keyboard plays 16-bit, 44100 Hz WAV. MP3 doesn't play. Pick one or more audio files here (MP3, M4A, AAC, FLAC, OGG, AIFF, WAV or even an MP4 video, for its sound): the site converts them on your computer, without sending anything to the internet, and downloads the ready files.",
"O timbre atual volta ao padrão de fábrica.": "The current sound goes back to the factory default.",
"O visor mostra SEM TIMBRES: INSTALE PELO SITE": "The screen shows SEM TIMBRES: INSTALE PELO SITE (no sounds: install from the site)",
"OCTAVE − e +": "OCTAVE − and +",
"Oitava": "Octave",
"Oitava do timbre ou do layer, de −2 a +2.": "Octave of the sound or the layer, from −2 to +2.",
"Oitava só da camada escolhida pelo KNOB BANK (de −2 a +2); o botão fica aceso enquanto a oitava estiver alterada. Todo timbre vem na oitava normal: para um timbre abrir sempre em outra oitava, ajuste e segure o pad dele por 3 segundos. No modo controlador, a oitava das teclas.": "Octave of the layer chosen with KNOB BANK only (from −2 to +2); the button stays lit while the octave is changed. Every sound starts at the normal octave: to make a sound always open in another octave, set it and hold its pad for 3 seconds. In controller mode, the octave of the keys.",
"OrganVave, de Guilherme Ruppert, com o gerador de rodas e a caixa rotativa do setBfree (Fredrik Kilander, Robin Gareus, Will Panther e outros).": "OrganVave by Guilherme Ruppert, with the tonewheel generator and rotary speaker from setBfree (Fredrik Kilander, Robin Gareus, Will Panther and others).",
"Os knobs 1 a 4 ajustam brilho, ataque, release e efeito do timbre. Com o KNOB BANK aceso, ajustam o layer. O release agora vale para todos os timbres, e não só para o piano.": "Knobs 1 to 4 set the sound's brightness, attack, release and effect. With KNOB BANK lit, they set the layer. Release now works on every sound, not only the piano.",
"Os knobs 1 a 4 têm quatro páginas. O knob SELECT (ou o botão EDIT) troca de página, e a tela mostra qual é.": "Knobs 1 to 4 have four pages. The SELECT knob (or the EDIT button) changes the page, and the screen shows which one.",
"Os knobs da página Timbre e a oitava passam a ajustar o layer (aceso) ou o timbre principal.": "The Sound page knobs and the octave adjust the layer (lit) or the main sound.",
"Os pads de baixo somam um segundo timbre ao primeiro. Volume, brilho, reverb e oitava separados para cada camada.": "The bottom pads stack a second sound on the first. Separate volume, brightness, reverb and octave for each layer.",
"Os pads de cima escolhem o timbre. Os de baixo somam um segundo timbre, o layer. Toque aqui mesmo para ouvir.": "The top pads choose the sound. The bottom ones add a second sound, the layer. Play right here to hear it.",
"Os timbres tocam normalmente junto com a música. Enquanto a tela do pendrive está aberta, o computador não enxerga o teclado: feche a tela (SEQ) para usar o USB de novo.": "The sounds play normally along with the song. While the flash drive screen is open, the computer can't see the keyboard: close the screen (SEQ) to use USB again.",
"Os tipos de pad": "Pad types",
"Outros": "Other",
"Ouvir os timbres": "Hear the sounds",
"Ouça antes": "Listen first",
"PRESET e ALGORITHM": "PRESET and ALGORITHM",
"Pad de cordas": "String pad",
"Pad lento, cutoff baixo": "Slow pad, low cutoff",
"Pads de baixo": "Bottom pads",
"Pads de cima (1 a 8)": "Top pads (1 to 8)",
"Parou logo no começo, em “Entrando no modo de atualização”": "It stopped right at the start, at “Entering update mode”",
"Parou no meio da gravação": "It stopped halfway through writing",
"Passam o timbre e o layer um a um, sem olhar as teclas.": "Step through the sound and the layer one by one, without looking at the keys.",
"Pedal": "Pedal",
"Pendrive": "Flash drive",
"Pesado": "Heavy",
"Piano acústico (gravações)": "Acoustic piano (recordings)",
"Piano calculado": "Modeled piano",
"Piano de cauda completo": "Full grand piano",
"Piano elétrico": "Electric piano",
"Piano, pianos elétricos e DX, órgão com Leslie, strings, pads, solos de synth, flauta, marimba e mais. Aperte o pad e toque.": "Piano, electric and DX pianos, organ with Leslie, strings, pads, synth leads, flute, marimba and more. Press a pad and play.",
"Pilha Bluetooth da fm1-base (Optimist), de Charles Vestal, e o jeito de ligar o rádio no SMK-37 do SMKSYNTH, de Charles Vestal e Leo Kuroshita.": "fm1-base's Bluetooth stack (Optimist), by Charles Vestal, and SMKSYNTH's way of starting the radio on the SMK-37, by Charles Vestal and Leo Kuroshita.",
"Pitch, modulation, knobs e faders funcionam: arraste para cima e para baixo.": "Pitch, modulation, knobs and faders work: drag up and down.",
"Plataforma do teclado": "Keyboard platform",
"Ponha pelo menos um timbre em um pad, na aba Timbres.": "Put at least one sound on a pad, on the Sounds tab.",
"Ponha pelo menos um timbre em um pad.": "Put at least one sound on a pad.",
"Primeira versão pública. Traz 8 timbres nos pads com layer, ajustes salvos por timbre, reverb com tamanho de sala, transpose, oitava por camada, modo controlador com Program Change e cores nos pads, e este site para montar os timbres e instalar o firmware.": "First public version. It brings 8 sounds on the pads with layer, saved settings per sound, reverb with room size, transpose, octave per layer, controller mode with Program Change and pad colors, and this site to build your sounds and install the firmware.",
"Primeira vez? Comece pela aba": "First time? Start with the",
"Primeira vez? Comece pela aba Instalar: o teclado precisa estar com o firmware original V016 da M-VAVE.": "First time? Start with the <a href=\"#instalar\">Install</a> tab: the keyboard needs M-VAVE's original V016 firmware.",
"Procurando o teclado…": "Looking for the keyboard…",
"Procurar timbre": "Search sounds",
"Program: manda o número do programa (1 a 128) e, se você preencher, o banco antes dele (MSB e LSB; em branco não manda).": "<b>Program:</b> sends the program number (1 to 128) and, if you fill them in, the bank before it (MSB and LSB; blank sends nothing).",
"Programa": "Program",
"Pronto": "Done",
"Pronto para instalar.": "Ready to install.",
"Pronto! O teclado está com o firmware V016 da M-VAVE. Agora é só instalar o Stage 37, logo abaixo.": "Done! The keyboard has M-VAVE's V016 firmware. Now just install Stage 37, right below.",
"Pronto! O teclado reiniciou com o Stage 37.": "Done! The keyboard restarted with Stage 37.",
"Protocolo de atualização da fm1-base; leitura do arquivo oficial adaptada do Felucca / SLOOP, de Leo Kuroshita, e a regra do V016 vem da página SMK37 do genkigenki.": "fm1-base update protocol; reading of the official file adapted from Felucca / SLOOP by Leo Kuroshita; the V016 rule comes from genkigenki's SMK37 page.",
"Pânico: solta todas as notas presas.": "Panic: releases all stuck notes.",
"Quando o Chrome perguntar se o site pode usar os dispositivos MIDI, clique em Permitir. Sem isso o site não fala com o teclado.": "When Chrome asks whether the site can use <b>MIDI devices</b>, click <b>Allow</b>. Without that, the site can't talk to the keyboard.",
"Recomendado: instale o m-bootloader em FLASH BOOTLOADER. Com ele, se um firmware não ligar, basta segurar SEQ REC ao ligar o teclado para voltar ao modo de gravação.": "<b>Recommended:</b> install <b>m-bootloader</b> with <b>FLASH BOOTLOADER</b>. With it, if a firmware doesn't start, just hold <b>SEQ REC</b> while turning the keyboard on to get back to flash mode.",
"Recomeçar do padrão": "Start over from default",
"Release do piano": "Piano release",
"Release: quanto a nota demora para sumir depois que você solta (não vale para o órgão).": "Release: how long the note takes to fade after you let go (not on the organ).",
"Reverb do Clouds, de Émilie Gillet (Mutable Instruments), na versão Oliverb do Parasites, de Matthias Puech.": "Clouds reverb by Émilie Gillet (Mutable Instruments), in the Oliverb version from Parasites by Matthias Puech.",
"Reverb do layer": "Layer reverb",
"Reverb do layer.": "Layer reverb.",
"Reverb do timbre principal.": "Main sound reverb.",
"Rhodes: 150 KB, uma vez só": "Rhodes: 150 KB, only once",
"Roda de modulação": "Modulation wheel",
"Rosa": "Pink",
"Rosna quando aperta": "Growls when you dig in",
"Roxo": "Purple",
"Rápido": "Fast",
"SEQ abre a tela do pendrive, para tocar músicas e bases junto com os timbres. Tudo sobre o cabo, os arquivos e a conversão está na aba Pendrive.": "SEQ opens the flash drive screen, to play songs and backing tracks along with the sounds. Everything about the cable, the files and converting is on the <a href=\"#pendrive\">Flash drive</a> tab.",
"Sala": "Room",
"Salamander Grand Piano, de Alexander Holm.": "Salamander Grand Piano by Alexander Holm.",
"Salva os ajustes daquele timbre (brilho, ataque, efeito, reverb, release, oitava e volume). O visor mostra AJUSTES SALVOS.": "Saves that sound's settings (brightness, attack, effect, reverb, release, octave and volume). The screen shows AJUSTES SALVOS (settings saved).",
"Salva os ajustes daquele timbre. O botão SAVE seguro por 3 segundos faz o mesmo.": "Saves that sound's settings. Holding SAVE for 3 seconds does the same.",
"Salvar configuração": "Save setup",
"Salvar mapa": "Save map",
"Salve um mapa para cada teclado, módulo ou programa que você controla. O mapa que estiver aqui na hora de instalar é o que vai para o teclado.": "Save one map for each keyboard, module or program you control. The map that is here when you install is the one that goes to the keyboard.",
"Se algo der errado": "If something goes wrong",
"Se o teclado ligado for outro modelo, o site troca sozinho.": "If the connected keyboard is another model, the site switches by itself.",
"Se você montou os seus timbres neste mesmo celular ou computador, eles já estão aqui. É só conectar o teclado e enviar de novo: o que você salvou no teclado (volume, reverb, release e oitava de cada timbre) continua lá.": "If you set up your sounds on this same phone or computer, they are already here. Just connect the keyboard and send again: what you saved on the keyboard (volume, reverb, release and octave of each sound) stays there.",
"Segura as notas, como um pedal sustain preso. Aperte de novo para soltar.": "Holds the notes, like a sustain pedal held down. Press again to release.",
"Segurando as duas por 3 segundos, o timbre volta ao de fábrica.": "Hold both for 3 seconds and the sound goes back to factory.",
"Segurar a tecla do timbre por 3 segundos": "Hold the sound's key for 3 seconds",
"Segurar as duas setas por 3 segundos": "Hold both arrows for 3 seconds",
"Segurar o pad do timbre por 3 segundos": "Hold the sound's pad for 3 seconds",
"Sei que o Stage 37 não é oficial.": "I know Stage 37 isn't official.",
"Sei que o firmware do teclado será trocado": "I know the keyboard's firmware will be replaced",
"Sei que o firmware do teclado será trocado.": "I know the keyboard's firmware will be replaced.",
"Sem efeito": "No effect",
"Sem salvar, cada timbre volta ao padrão de fábrica toda vez que você troca de timbre. Ao desligar e ligar, o teclado volta como estava.": "Without saving, each sound goes back to its factory default every time you change sounds. When you turn it off and on, the keyboard comes back as it was.",
"Sensibilidade das teclas (velocity)": "Key sensitivity (velocity)",
"Sensibilidade das teclas (velocity): leve, normal, pesado ou fixo. Vem de fábrica no pesado.": "Key sensitivity (velocity): light, normal, heavy or fixed. Set to heavy from the factory.",
"Setas < e >": "&lt; and &gt; arrows",
"Seu SMK-37 viraum teclado de palco.": "Turn your SMK-37<br>into a <b>stage keyboard</b>.",
"Seus mapas": "Your maps",
"Seus timbres": "Your sounds",
"Sintetizador": "Synth",
"Sintetizador e seus timbres": "Synth and its sounds",
"Sobre": "About",
"Sobre o Stage 37": "About Stage 37",
"Software livre (GPL-3.0), feito sobre o trabalho de outros projetos abertos. Os créditos estão na aba Sobre.": "Free software (GPL-3.0), built on the work of other open projects. Credits are on the About tab.",
"Solto": "Released",
"Stage 37 · SMK-37 Pro · SMK-37 Elite": "Stage 37 · SMK-37 Pro · SMK-37 Elite",
"Stage 37 · firmware de palco para o SMK-37": "Stage 37 · stage firmware for the SMK-37",
"Stage 37 é um firmware não oficial, sem ligação com a M-VAVE, e é software livre (GPL-3.0). O órgão vem do OrganVave e o sintetizador do FMini-1, de Guilherme Ruppert; o piano elétrico vem do Frodhes, de Leonardo Mirabal. Créditos · Licença": "Stage 37 is an unofficial firmware, not affiliated with M-VAVE, and it is free software (GPL-3.0). The organ comes from OrganVave and the synth from FMini-1, by Guilherme Ruppert; the electric piano comes from Frodhes, by Leonardo Mirabal. <a href=\"#sobre\">Credits</a> · <a href=\"LICENSE.txt\">License</a>",
"Stage 77, do Frodhes": "Stage 77, from Frodhes",
"Suas configurações": "Your setups",
"Sustain normal ou invertido, ou pedal de expressão.": "Sustain, normal or reversed, or an expression pedal.",
"Synth: baixos": "Synth: bass",
"Synth: efeitos": "Synth: effects",
"Synth: solos": "Synth: leads",
"Synth: teclas": "Synth: keys",
"São três passos. O site confere o seu teclado e manda o arquivo certo para ele.": "Three steps. The site checks your keyboard and sends it the right file.",
"Só o banco (.plb)": "Bank only (.plb)",
"Tamanho da sala do reverb, de sala curta a catedral. Só muda depois que você mexe nele.": "Reverb room size, from a small room to a cathedral. It only changes after you move it.",
"Tamanho da sala do reverb, sensibilidade das teclas (velocity) e transpose.": "Reverb room size, key sensitivity (velocity) and transpose.",
"Tamanho que o timbre vai ocupar:": "Size the sound will take:",
"Tamanho:": "Size:",
"Teclas": "Keys",
"Teclas brancas 1 a 8": "White keys 1 to 8",
"Teclas brancas 9 a 16": "White keys 9 to 16",
"Teclas e tela": "Keys and screen",
"Timbre": "Sound",
"Timbres": "Sounds",
"Timbres gravados de strings": "Recorded string sounds",
"Tipo": "Type",
"Tirar do pad": "Remove from pad",
"Toca e para.": "Plays and stops.",
"Toca músicas e bases em WAV do pendrive junto com os timbres, com volume próprio no knob 1. O site converte MP3 e outros formatos para WAV (só no SMK-37).": "Plays WAV songs and backing tracks from a flash drive along with the sounds, with its own volume on knob 1. The site converts MP3 and other formats to WAV (SMK-37 only).",
"Toggle: um toque manda o valor \"Ligado\", o outro manda o \"Desligado\". Bom para armar timbres num app ou segurar o sustain (CC 64).": "<b>Toggle:</b> one press sends the \"On\" value, the next sends the \"Off\" value. Good for arming sounds in an app or holding sustain (CC 64).",
"Tom": "Transp.",
"Toque com o mouse, com as teclas do computador (A W S E D F T G Y H U J K) ou ligue o SMK-37 pelo cabo USB.": "Play with the mouse, the computer keys (A W S E D F T G Y H U J K) or plug in the SMK-37 with a USB cable.",
"Toque com o mouse, ou conecte o seu teclado": "Play with the mouse, or connect your keyboard",
"Traga timbres de DX7 (.syx), SoundFont (.sf2) ou de um áudio, escolha a cor de cada pad e salve configurações diferentes para cada show.": "Bring in sounds from DX7 (.syx), SoundFont (.sf2) or an audio file, choose each pad's color and save a different setup for each gig.",
"Transpose, de −12 a +12 semitons. O visor mostra TOM enquanto estiver ligado.": "Transpose, from −12 to +12 semitones. The screen shows TOM while it is on.",
"Trazer timbres de fora": "Import sounds",
"Trocar de timbres depois": "Changing sounds later",
"Trocou de aparelho ou de navegador? Abra o seu arquivo .stage37 ou escolha os timbres de novo na aba Timbres. O site não consegue ler os timbres de dentro do teclado.": "Using a different device or browser? Open your .stage37 file or pick the sounds again in the Sounds tab. The site can't read the sounds back from the keyboard.",
"USB host da felucca-bsp (Kerem Kilic, Adrien Tibi, Leo Kuroshita e outros), leitor de pendrive da fm1-base e FatFs, de ChaN.": "felucca-bsp's USB host (Kerem Kilic, Adrien Tibi, Leo Kuroshita and others), fm1-base's flash drive reader and FatFs, by ChaN.",
"Um SysEx começa com F0 e termina com F7.": "A SysEx starts with F0 and ends with F7.",
"Uma nota gravada vira um timbre. O site descobre a nota e cria a repetição do som.": "A recorded note becomes a sound. The site finds the note and creates the sound's loop.",
"Usar todo o espaço livre": "Use all free space",
"Use de 1 a 8 pads. Pad livre não gasta memória, e o × tira o timbre do pad.": "Use 1 to 8 pads. An empty pad uses no memory, and the <b>×</b> removes the sound from the pad.",
"Use o Google Chrome, no computador ou no celular Android. No iPhone e no iPad não funciona.": "<b>Use Google Chrome</b>, on a computer or an Android phone. It doesn't work on iPhone or iPad.",
"Use pares hexadecimais separados por espaço, até 16 bytes.": "Use hexadecimal pairs separated by spaces, up to 16 bytes.",
"Use um cabo OTG em Y: USB-C no teclado, entrada USB-A para o pendrive e entrada para o carregador. Cabo ou hub de USB-C para USB-C não funciona.": "Use a Y OTG cable: USB-C to the keyboard, a USB-A socket for the flash drive and an input for a charger. A USB-C to USB-C cable or hub doesn't work.",
"Use um pendrive formatado em FAT32 e copie os arquivos WAV soltos, fora de pastas. O teclado mostra até 64 músicas, na ordem em que foram copiadas: copie na ordem em que quer ver.": "Use a FAT32 flash drive and copy the WAV files to its top level, not inside folders. The keyboard shows up to 64 songs, in the order they were copied: copy them in the order you want to see them.",
"Vale para o som interno e para o MIDI que as teclas mandam. No teclado: segure GLOBE e gire o K4.": "Applies to the internal sound and to the MIDI the keys send. On the keyboard: hold GLOBE and turn K4.",
"Valor": "Value",
"Ver a versão do meu teclado": "Check my keyboard's version",
"Verde": "Green",
"Vermelho": "Red",
"Versão 1.0": "Version 1.0",
"Versão 1.1": "Version 1.1",
"Vibrato. Nos pads e strings, também abre o filtro.": "Vibrato. On pads and strings, it also opens the filter.",
"Voltar ao firmware original": "Going back to the original firmware",
"Voltar ao padrão": "Reset to default",
"Voltar os 8 pads, as cores e o mapa do controlador ao padrão de fábrica do site?": "Reset the 8 pads, the colors and the controller map to the site's factory default?",
"Volume da música (o knob 8 continua sendo o volume geral).": "Song volume (knob 8 is still the master volume).",
"Volume do layer": "Layer volume",
"Volume do layer.": "Layer volume.",
"Volume do timbre principal.": "Main sound volume.",
"Volume do timbre, volume do layer, reverb do timbre e reverb do layer (no SMK-37 são os faders).": "Main sound volume, layer volume, main sound reverb and layer reverb (on the SMK-37 these are the faders).",
"Volume geral.": "Master volume.",
"Volume master, igual ao banco A.": "Master volume, same as bank A.",
"Volume master.": "Master volume.",
"a roda da direita": "the right wheel",
"a roda da esquerda": "the left wheel",
"antes.": "first.",
"até aparecer “Pronto”, e vou deixar esta aba aberta e o computador acordado. Se parar no meio, ligo o cabo de novo e clico em Instalar o V016 outra vez.": "until it says “Done”, and I'll keep this tab open and the computer awake. If it stops halfway, I'll plug the cable back in and click Install V016 again.",
"até aparecer “Pronto”, e vou deixar esta aba aberta e o computador acordado. Se parar no meio, ligo o cabo de novo e clico em Instalar outra vez: ela continua.": "until it says “Done”, and I'll keep this tab open and the computer awake. If it stops halfway, I'll plug the cable back in and click Install again: it continues.",
"como colocar o V016": "how to install V016",
"da biblioteca · toque nas teclas": "from the library · play the keys",
"fm1-base e felucca-bsp.": "fm1-base and felucca-bsp.",
"força fixa 100": "fixed velocity 100",
"invertido": "inverted",
"lento": "slow",
"livre": "empty",
"não achei fw/": "couldn't find fw/",
"não cabe, tire ou diminua um timbre": "it doesn't fit, remove or shrink a sound",
"não gasta memória": "uses no memory",
"não é um arquivo de configuração do Stage 37": "is not a Stage 37 setup file",
"não é um arquivo do Stage 37": "is not a Stage 37 file",
"pelo V016 original, e que o que ele guardou pode ser substituído.": "by the original V016, and that what it stored may be replaced.",
"rápido": "fast",
"sem layer": "no layer",
"timbre com dados inválidos": "sound with invalid data",
"vazio: não manda": "empty: sends nothing",
"Áudio (.wav, .mp3)": "Audio (.wav, .mp3)",
"É o caminho mais seguro, porque faz backup antes. O M-Flasher é um programa gratuito que grava firmware no SMK-37 pelo cabo USB e fala direto com o chip, então funciona mesmo se algo der errado.": "This is the safest way, because it makes a backup first. M-Flasher is a free program that writes firmware to the SMK-37 over the USB cable and talks directly to the chip, so it works even if something goes wrong.",
"É o caminho oficial, no computador. Na página de downloads da M-VAVE, baixe o programa M-UPGRADE e o arquivo de firmware V016 do seu modelo (em Firmware PC). Abra o M-UPGRADE com o teclado ligado no USB, escolha o arquivo e atualize.": "This is the official way, on a computer. On <a href=\"https://www.m-vave.com/download\" target=\"_blank\" rel=\"noopener\">M-VAVE's download page</a>, download the <b>M-UPGRADE</b> program and the <b>V016</b> firmware file for your model (under Firmware PC). Open M-UPGRADE with the keyboard connected over USB, choose the file and update.",
"Órgão": "Organ",
"Órgão e Leslie": "Organ and Leslie",
"Órgãos": "Organs",
"órgão com Leslie: 65 KB, uma vez só": "organ with Leslie: 65 KB, only once"
};

  // textos que o app.js monta com números, nomes de arquivo e modelos
  const R = (re, f) => [re, f];
  const REGRAS = [
    R(/^Espaço usado: (\d+) de (\d+) KB(.*)$/, (m) => `Space used: ${m[1]} of ${m[2]} KB` + pedacos(m[3])),
    R(/^Pôr no pad (\d+)$/, (m) => `Put on pad ${m[1]}`),
    R(/^(.+) está no pad (\d+)$/, (m) => `${m[1]} is on pad ${m[2]}`),
    R(/^(Grave|Médio|Agudo): ([+-]?\d+) dB \(o do teclado se ajusta no teclado; aqui é só para ouvir\)$/,
      (m) => `${{ Grave: 'Bass', 'Médio': 'Mid', Agudo: 'Treble' }[m[1]]}: ${m[2]} dB (the keyboard's own EQ is set on the keyboard; this one is just for listening)`),
    R(/^Leslie do órgão: (rápido|lento)$/, (m) => `Organ Leslie: ${m[1] === 'rápido' ? 'fast' : 'slow'}`),
    R(/^Clique para editar o knob (\d+)$/, (m) => `Click to edit knob ${m[1]}`),
    R(/^Clique para editar o fader (\d+)$/, (m) => `Click to edit fader ${m[1]}`),
    R(/^Timbre do pad (\d+)$/, (m) => `Pad ${m[1]} sound`),
    R(/^Cor da luz do pad (\d+):$/, (m) => `Light color for pad ${m[1]}:`),
    R(/^pad (\d+)(?: · (.+))?$/, (m) => `pad ${m[1]}` + (m[2] ? ' · ' + (tr(m[2]) || m[2]) : '')),
    R(/^banco (\d+) · fileira de (cima|baixo)$/, (m) => `bank ${m[1]} · ${m[2] === 'cima' ? 'top' : 'bottom'} row`),
    R(/^banco (\d+)( · no modo timbres é a sala do reverb)?$/, (m) => `bank ${m[1]}` + (m[2] ? ' · in sound mode it is the reverb room size' : '')),
    R(/^(\d+) bytes, mandados ao apertar$/, (m) => `${m[1]} bytes, sent when pressed`),
    R(/^1 byte, mandado ao apertar$/, () => '1 byte, sent when pressed'),
    R(/^(\d+) timbres em (.+)\. Escolha um e clique em Converter\.$/, (m) => `${m[1]} sounds in ${m[2]}. Choose one and click Convert.`),
    R(/^Não consegui ler: (.*)$/s, (m) => `Couldn't read: ${tr2(m[1])}`),
    R(/^Memória do teclado: (\d+) KB · seus pads usam (\d+) KB · este timbre (\d+) KB ·?(.*)$/s,
      (m) => `Keyboard memory: ${m[1]} KB · your pads use ${m[2]} KB · this sound ${m[3]} KB ·` + (m[4].trim() ? ' ' + tr2(m[4].trim()) : '')),
    R(/^passa (\d+) KB: diminua o tamanho ou tire um timbre de um pad$/, (m) => `${m[1]} KB over: lower the size or remove a sound from a pad`),
    R(/^sobram (\d+) KB$/, (m) => `${m[1]} KB left`),
    R(/^(.+): (.+ KB), (\d+) (regiões|região) \((.*)\)\. Ouça antes de pôr no pad\.$/,
      (m) => `${m[1]}: ${m[2]}, ${m[3]} ${m[4] === 'região' ? 'region' : 'regions'} (${m[5]}). Listen before putting it on a pad.`),
    R(/^Não deu para converter: (.*)$/s, (m) => `Couldn't convert: ${tr2(m[1])}`),
    R(/^Não consegui abrir este áudio: (.*)$/s, (m) => `Couldn't open this audio: ${tr2(m[1])}`),
    R(/^Seu FM-1 está com o firmware (.+) da M-VAVE\. O Stage 37 instala saindo do V15: atualize antes pelo programa M-UPGRADE da M-VAVE\.$/,
      (m) => `Your FM-1 has M-VAVE firmware ${m[1]}. Stage 37 installs from V15: update first with M-VAVE's M-UPGRADE program.`),
    R(/^Seu (.+) está com o firmware (.+) da M-VAVE\. Assim o Stage 37 não instala: coloque o V016 primeiro \(veja “Como colocar o V016”\)\.$/,
      (m) => `Your ${m[1]} has M-VAVE firmware ${m[2]}. Stage 37 won't install like this: put V016 on it first (see “How to install V016”).`),
    R(/^Seu (.+) está com o firmware Open da M-VAVE \((.+)\), que não aceita outro firmware\. Volte antes ao firmware original V15 da M-VAVE pelo programa M-UPGRADE e instale de novo\.$/,
      (m) => `Your ${m[1]} has M-VAVE's Open firmware (${m[2]}), which doesn't accept other firmware. Go back to M-VAVE's original V15 firmware with the M-UPGRADE program first and install again.`),
    R(/^(.+) com o firmware (.+) da M-VAVE\. Pode instalar o Stage 37\.$/, (m) => `${m[1]} with M-VAVE firmware ${m[2]}. You can install Stage 37.`),
    R(/^(.+) já com o Stage 37 \(ou outro firmware da mesma família\)\. Pode instalar por cima\.$/,
      (m) => `${m[1]} already has Stage 37 (or another firmware of the same family). You can install on top.`),
    R(/^(.+) com outro firmware \(responde como (.+)\)\. Se a instalação não completar, volte antes ao firmware original V016\.$/,
      (m) => `${m[1]} with another firmware (it answers as ${m[2]}). If the install doesn't finish, go back to the original V016 firmware first.`),
    R(/^O teclado está no modo de atualização do firmware da M-VAVE \((.+)\), de uma instalação que parou\. Desligue e ligue o teclado para o firmware dele voltar\. Se não voltar, termine com o arquivo V016 em “Como colocar o V016”\.$/,
      (m) => `The keyboard is in M-VAVE's firmware update mode (${m[1]}), from an install that stopped. Turn the keyboard off and on so its firmware comes back. If it doesn't, finish with the V016 file in “How to install V016”.`),
    R(/^O aparelho ligado responde como (.+)\. O Stage 37 é só para o SMK-37 Pro, o SMK-37 Elite, o MKE-P37 e o FM-1\.$/,
      (m) => `The connected device answers as ${m[1]}. Stage 37 is only for the SMK-37 Pro, SMK-37 Elite, MKE-P37 and FM-1.`),
    R(/^Não consegui falar com o teclado: (.*)$/s, (m) => `Couldn't talk to the keyboard: ${tr2(m[1])}`),
    R(/^Teclado encontrado \((.+)\)\. Conferindo o arquivo…$/, (m) => `Keyboard found (${m[1]}). Checking the file…`),
    R(/^Gravando: (\d+)%\. Não mexa no cabo e não desligue o seu (.+)\.$/, (m) => `Writing: ${m[1]}%. Don't touch the cable and don't turn off your ${m[2]}.`),
    R(/^Achei um (.+) ligado: vou enviar a versão dele\.$/, (m) => `Found a ${m[1]} connected: sending its version.`),
    R(/^Estes timbres não cabem no (.+): tire ou diminua um timbre na aba Timbres e envie de novo\.$/,
      (m) => `These sounds don't fit on the ${m[1]}: remove or shrink a sound on the Sounds tab and send again.`),
    R(/^Teclado ligado: (.*) Vai ser instalado o Stage 37 para o (.+)\.$/s,
      (m) => `Connected keyboard: ${tr(m[1]) || m[1]} Stage 37 for the ${m[2]} will be installed.`),
    R(/^Teclado ligado: (.+) \((.+)\)\. Vai ser instalado o firmware original V016 da M-VAVE para o (.+)\.$/,
      (m) => `Connected keyboard: ${m[1]} (${m[2]}). M-VAVE's original V016 firmware for the ${m[3]} will be installed.`),
    R(/^Não deu certo: (.*)$/s, (m) => `It didn't work: ${tr2(m[1])}`),
    R(/^Arquivo certo: firmware V016 oficial da M-VAVE para o (.+)\. Ligue o teclado e clique em Instalar o V016\.$/,
      (m) => `Right file: M-VAVE's official V016 firmware for the ${m[1]}. Connect the keyboard and click Install V016.`),
    R(/^Este arquivo é de um firmware da comunidade \((.+)\), não é o original da M-VAVE\. Baixe o V016 pelo link do passo 1\.$/,
      (m) => `This file is a community firmware (${m[1]}), not M-VAVE's original. Download V016 from the link in step 1.`),
    R(/^Este arquivo é da M-VAVE, mas é a versão V(.+)\. Precisa ser o V016: baixe pelo link do passo 1\.$/,
      (m) => `This file is from M-VAVE, but it is version V${m[1]}. It has to be V016: download it from the link in step 1.`),
    R(/^Este teclado não está com o firmware da M-VAVE \(responde como (.+)\)\. Este botão é para atualizar o firmware original antigo\. Se o seu já está com o Stage 37, não precisa do V016 para instalar de novo; para voltar ao original, veja “Voltar ao firmware original”\. Nada foi enviado\.$/,
      (m) => `This keyboard doesn't have M-VAVE's firmware (it answers as ${m[1]}). This button is for updating an old original firmware. If yours already has Stage 37, you don't need V016 to install again; to go back to the original, see “Going back to the original firmware”. Nothing was sent.`),
    R(/^O arquivo é do (.+) e o teclado ligado é um (.+)\. Baixe o V016 do modelo que está escrito no seu teclado\. Nada foi enviado\.$/,
      (m) => `The file is for the ${m[1]} and the connected keyboard is a ${m[2]}. Download the V016 for the model written on your keyboard. Nothing was sent.`),
    R(/^o modelo escrito nele é (.+)\.$/, (m) => `the model written on it is ${m[1]}.`),
    R(/^Gravado, mas o teclado respondeu como (.+)\. Desligue e ligue o teclado e confira em “Ver a versão do meu teclado”\.$/,
      (m) => `Written, but the keyboard answered as ${m[1]}. Turn the keyboard off and on and check with “Check my keyboard's version”.`),
    R(/^Firmware do (.+) pronto \((\d+) KB, variante (.+)\)\. Grave com o M-Flasher, depois do backup\.$/,
      (m) => `Firmware for the ${m[1]} ready (${m[2]} KB, variant ${m[3]}). Write it with M-Flasher, after the backup.`),
    R(/^Não consegui montar o firmware: (.*)$/s, (m) => `Couldn't build the firmware: ${tr2(m[1])}`),
    R(/^Mapa "(.+)" salvo na pasta de downloads\.$/, (m) => `Map "${m[1]}" saved to the downloads folder.`),
    R(/^Mapa "(.+)" aberto\.( Peguei só o mapa do controlador desse arquivo; os timbres não mudaram\.)?$/,
      (m) => `Map "${m[1]}" opened.` + (m[2] ? ' I took only the controller map from that file; the sounds did not change.' : '')),
    R(/^Não consegui abrir esse arquivo: (.*)$/s, (m) => `Couldn't open that file: ${tr2(m[1])}`),
    R(/^Configuração "(.+)" salva na pasta de downloads\.$/, (m) => `Setup "${m[1]}" saved to the downloads folder.`),
    R(/^Configuração "(.+)" aberta\.(?: Não achei na biblioteca: (.+) \(o pad ficou livre\)\.)?( Atenção: ela passa do espaço do teclado\.)?$/,
      (m) => `Setup "${m[1]}" opened.` + (m[2] ? ` Not found in the library: ${m[2]} (the pad was left empty).` : '') + (m[3] ? ' Warning: it goes over the keyboard\'s space.' : '')),
    R(/^Último envio ao teclado: (.+) às (.+)\. (O que está na tela é o que está no teclado\.|Você mudou coisas depois disso: envie de novo para o teclado ficar igual à tela\.)$/,
      (m) => `Last sent to the keyboard: ${m[1]} at ${m[2]}. ` + (m[3][0] === 'O' ? 'What is on screen is what is on the keyboard.' : 'You changed things since then: send again so the keyboard matches the screen.')),
    R(/^(.*)· oitava ([+-]?\d+)$/, (m) => (m[1].trim() ? tr2(m[1].trim()) + ' ' : '') + '· octave ' + m[2]),
    R(/^Barras (\d+)$/, (m) => `Drawbars ${m[1]}`),
    R(/^Macio, (\d+)$/, (m) => `Soft, ${m[1]}`),
    R(/^Saturado, (\d+)$/, (m) => `Overdriven, ${m[1]}`),
    R(/^Áudio: (.+)$/, (m) => `Audio: ${m[1]}`),
  ];

  const norm = (s) => s.replace(/\s+/g, ' ').trim();
  function tr(s) {
    const k = norm(s);
    if (!k) return null;
    if (Object.prototype.hasOwnProperty.call(EN, k)) return EN[k];
    for (const [re, f] of REGRAS) { const m = k.match(re); if (m) return f(m); }
    if (k.includes(' · ')) {                     // pedaços separados por ·
      const p = k.split(' · '); let mudou = false;
      const q = p.map((x) => { const t = Object.prototype.hasOwnProperty.call(EN, x) ? EN[x] : null; if (t != null) mudou = true; return t == null ? x : t; });
      if (mudou) return q.join(' · ');
    }
    return null;
  }
  const tr2 = (s) => (s ? (tr(s) ?? s) : '');
  // " · a · b — c": traduz cada pedaço e mantém os separadores
  const pedacos = (s) => s.split(/( · | — )/).map((x, i) => (i % 2 || !x.trim()) ? x : (tr(x) ?? x)).join('');
  const semTag = (h) => h.replace(/<[^>]+>/g, '').replace(/&lt;/g, '<').replace(/&gt;/g, '>').replace(/&amp;/g, '&');

  let lingua = 'pt';
  let ocupado = false;
  const mudados = new Map();          // nó -> original (texto, html ou {atributo: valor})
  const LINHA = new Set(['B', 'STRONG', 'EM', 'I', 'SMALL', 'BR', 'CODE', 'KBD', 'SPAN', 'A', 'U', 'SUP', 'SUB']);
  const PULA = new Set(['SCRIPT', 'STYLE', 'TEXTAREA', 'INPUT', 'SVG', 'CANVAS']);   // <option> tem value: dá para traduzir o texto
  const ATRS = ['title', 'placeholder', 'aria-label'];

  function chave(el) {
    let s = '';
    for (const n of el.childNodes) {
      if (n.nodeType === 3) s += n.data;
      else if (n.nodeType === 1) s += (n.classList.contains('nm') || n.classList.contains('nm0')) ? '§' : chave(n);
    }
    return s;
  }
  // um bloco pode ser trocado inteiro se só tem texto e tags de linha sem função (nenhum id, nenhum link com classe)
  function blocoLimpo(el) {
    for (const c of el.querySelectorAll('*')) {
      if (!LINHA.has(c.tagName)) return false;
      if (c.id) return false;
      if (c.tagName === 'A' && c.className) return false;
      if (c.tagName === 'SPAN' && c.className && !c.classList.contains('nm') && !c.classList.contains('nm0')) return false;
    }
    return el.children.length > 0;
  }
  function trocaBloco(el, html) {
    const nomes = [...el.querySelectorAll('.nm, .nm0')].map((x) => x.textContent);
    if (!mudados.has(el)) mudados.set(el, { html: el.innerHTML });
    el.innerHTML = html;
    let i = 0;
    el.querySelectorAll('.nm, .nm0').forEach((x) => { if (x.textContent === '§') x.textContent = nomes[i] ?? ''; i++; });
  }
  function trocaTexto(n) {
    const t = tr(n.data);
    if (t == null) return;
    const ini = n.data.match(/^\s*/)[0], fim = n.data.match(/\s*$/)[0];
    if (!mudados.has(n)) mudados.set(n, { txt: n.data });
    n.data = ini + semTag(t) + fim;
  }
  function trocaAtrs(el) {
    for (const a of ATRS) {
      const v = el.getAttribute && el.getAttribute(a);
      if (!v) continue;
      const t = tr(v);
      if (t == null) continue;
      const o = mudados.get(el) || {};
      o.atr = o.atr || {};
      if (!(a in o.atr)) o.atr[a] = v;
      mudados.set(el, o);
      el.setAttribute(a, semTag(t));
    }
  }
  function aplica(no) {
    if (lingua !== 'en' || !no) return;
    if (no.nodeType === 3) { trocaTexto(no); return; }
    if (no.nodeType !== 1 || PULA.has(no.tagName) || no.id === 'idioma-troca') { if (no.nodeType === 1 && no.tagName === 'INPUT') trocaAtrs(no); return; }
    trocaAtrs(no);
    if (no.children.length && blocoLimpo(no)) {
      const k = norm(chave(no));
      if (Object.prototype.hasOwnProperty.call(EN, k)) { trocaBloco(no, EN[k]); return; }
    }
    for (const c of [...no.childNodes]) aplica(c);
  }
  function volta() {
    for (const [n, o] of mudados) {
      if (!n.isConnected) continue;
      if (o.txt != null) n.data = o.txt;
      if (o.html != null) {
        const nomes = [...n.querySelectorAll('.nm, .nm0')].map((x) => x.textContent);
        n.innerHTML = o.html; let i = 0;
        n.querySelectorAll('.nm, .nm0').forEach((x) => { x.textContent = nomes[i++] ?? x.textContent; });
      }
      if (o.atr) for (const a in o.atr) n.setAttribute(a, o.atr[a]);
    }
    mudados.clear();
  }

  const obs = new MutationObserver((lista) => {
    if (ocupado || lingua !== 'en') return;
    ocupado = true;
    try {
      for (const m of lista) {
        if (m.type === 'characterData') { mudados.delete(m.target); trocaTexto(m.target); }
        else if (m.type === 'attributes') { const o = mudados.get(m.target); if (o && o.atr) delete o.atr[m.attributeName]; trocaAtrs(m.target); }
        else {
          if (mudados.has(m.target) && mudados.get(m.target).html != null) mudados.delete(m.target);
          m.addedNodes.forEach((n) => aplica(n));
        }
      }
    } finally { obs.takeRecords(); ocupado = false; }
  });

  let tituloPt = document.title;
  function poe(l, guardar) {
    if (l === lingua) return;
    ocupado = true;
    try {
      if (l === 'en') { lingua = 'en'; aplica(document.body); tituloPt = document.title; const t = tr(tituloPt); if (t) document.title = semTag(t); }
      else { lingua = 'pt'; volta(); document.title = tituloPt; }
      obs.takeRecords();
    } finally { ocupado = false; }
    document.documentElement.lang = l === 'en' ? 'en' : 'pt-BR';
    if (guardar) try { localStorage.setItem('stage37.idioma', l); } catch (e) { /* sem localStorage */ }
    marca();
  }

  // janelas do navegador (confirm/alert) também
  const conf = window.confirm.bind(window), alerta = window.alert.bind(window);
  window.confirm = (m) => conf(lingua === 'en' ? semTag(tr(String(m)) ?? String(m)) : m);
  window.alert = (m) => alerta(lingua === 'en' ? semTag(tr(String(m)) ?? String(m)) : m);

  // botão PT | EN no alto
  let botao;
  function marca() {
    if (!botao) return;
    botao.querySelectorAll('button').forEach((b) => b.classList.toggle('on', b.dataset.l === lingua));
  }
  function poeBotao() {
    const css = document.createElement('style');
    css.textContent = '#idioma-troca{display:inline-flex;gap:2px;padding:3px;border-radius:999px;flex:none;' +
      'background:rgba(10,14,12,.82);border:1px solid rgba(46,230,112,.35);font:600 12px/1 system-ui,sans-serif}' +
      '#idioma-troca.solto{position:fixed;top:12px;right:14px;z-index:9999}' +
      '#idioma-troca button{all:unset;cursor:pointer;padding:6px 10px;border-radius:999px;color:#cfe9da;letter-spacing:.06em}' +
      '#idioma-troca button.on{background:#2ee670;color:#06110a}' +
      '#idioma-troca button:focus-visible{outline:2px solid #2ee670;outline-offset:2px}';
    document.head.appendChild(css);
    botao = document.createElement('div');
    botao.id = 'idioma-troca';
    botao.setAttribute('role', 'group');
    botao.setAttribute('aria-label', 'Idioma / Language');
    botao.innerHTML = '<button type="button" data-l="pt" title="Português">PT</button><button type="button" data-l="en" title="English">EN</button>';
    botao.addEventListener('click', (e) => { const b = e.target.closest('button'); if (b) poe(b.dataset.l, true); });
    const topo = document.querySelector('header.topo'), som = topo && topo.querySelector('.som');
    if (som) topo.insertBefore(botao, som);
    else { botao.classList.add('solto'); document.body.appendChild(botao); }
  }

  function inicio() {
    poeBotao();
    obs.observe(document.body, { childList: true, subtree: true, characterData: true, attributes: true, attributeFilter: ATRS });
    let l = null;
    const q = new URLSearchParams(location.search).get('lang');
    if (q === 'en' || q === 'pt') l = q;
    if (!l) try { l = localStorage.getItem('stage37.idioma'); } catch (e) { /* nada */ }
    if (!l) l = /^pt\b/i.test(navigator.language || '') ? 'pt' : 'en';
    poe(l, !!q);
    marca();
  }
  window.STAGE37_IDIOMA = { poe: (l) => poe(l, true), tr, get: () => lingua };
  if (document.readyState === 'loading') document.addEventListener('DOMContentLoaded', inicio); else inicio();
})();
