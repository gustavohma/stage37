# Pilha do Bluetooth (BLE MIDI)

Cópia sem mudanças dos arquivos da fm1-base que o Bluetooth do modo controlador usa (`app/radio/ble_own.c`),
na versão que o SMKSYNTH usa: https://github.com/charlesvestal/fm1-base, commit 1842e0b (com a felucca-bsp bf64799).

- `bt/ble/`: a pilha BLE inteira (link layer, host, GATT, BLE MIDI)
- `device/`: `radio.c`, `bt_own.c`, `bt_own_stream.h`, `bt_own_central.c`, `ble_peers_none.c`, `shim_lock.c`
- `include/`: `plat.h`, `plat_uid.h`
- `bsp/chip/`: os cabeçalhos do rádio (`fm1_ble*.h`, `fm1_rf_*.h`, `fm1_clock.h`, `fm1_wifi.h`, `ble_rf_tables_v15.h`)

Licença: Mozilla Public License 2.0 (`LICENSE`). `sim/compila.py --ble` compila daqui.
