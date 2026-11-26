[Español](../README.md) · [English](en.md) · **Português** · [Català](ca.md) · [Norsk](no.md) · [Deutsch](de.md) · [Français](fr.md) · [Hindi](hi.md)

# Forsal

Firmware da tese: medidor de salto e de força.

Placa Arduino Mega 2560 sobre RAMPS 1.4, tela 12864 (ST7920), encoder, buzzer, colchonete de contato e célula de carga HX711.

A altura do salto sai só do tempo de voo e de g:

```text
h = g * t^2 / 8
```

## Licença

Este programa é software livre: pode ser copiado, modificado e compartilhado sob a **GNU General Public License, versão 3** (ou qualquer versão posterior). Quem distribuir o programa ou uma versão modificada tem de fazê-lo sob a mesma licença e entregar o código-fonte.

O texto completo está em [LICENSE](../LICENSE).

Copyright (C) 2026 os autores de Forsal.

## Sketches

Cada programa de Arduino fica na própria pasta, com o mesmo nome do arquivo `.ino`.

```text
forsal/
  forsal.ino    firmware Forsal 1.0
```

Para abrir o firmware: Arduino IDE → Arquivo → Abrir → `forsal/forsal.ino`.

Biblioteca externa: [U8g2](https://github.com/olikraus/U8g2). `EEPROM`, `SPI` e `SD` vêm com o núcleo do Arduino para Mega.

Para acrescentar outro programa:

1. Criar uma pasta com o nome do sketch.
2. Colocar dentro `nome.ino` (o arquivo e a pasta têm o mesmo nome).
3. Copiar no início o aviso da GNU GPL que está em `forsal.ino`.

## Hardware de referência

- Arduino Mega 2560 em RAMPS 1.4 (`BOARD_RAMPS_MEGA`)
- LCD 12864KBA, encoder, clique e buzzer em EXP1/EXP2
- HX711 no header de servos: dados D4, relógio D5
- microSD da RAMPS (CS D53) para os CSV dos ensaios de força
- Diagrama de conexão da tela com o Mega: [docs/diagramas/pantalla-mega](diagramas/pantalla-mega/)
