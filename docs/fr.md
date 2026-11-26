[Español](../README.md) · [English](en.md) · [Português](pt.md) · [Català](ca.md) · [Norsk](no.md) · [Deutsch](de.md) · **Français** · [Hindi](hi.md)

# Forsal

Firmware du mémoire : mesure du saut et de la force.

Carte Arduino Mega 2560 sur RAMPS 1.4, écran 12864 (ST7920), encodeur, buzzer, tapis de contact et cellule de charge HX711.

La hauteur du saut ne vient que du temps de vol et de g :

```text
h = g * t^2 / 8
```

## Licence

Ce programme est un logiciel libre : il peut être copié, modifié et partagé selon la **GNU General Public License, version 3** (ou toute version ultérieure). Qui distribue le programme ou une version modifiée doit le faire sous la même licence et fournir le code source.

Le texte complet est dans [LICENSE](../LICENSE).

Copyright (C) 2026 les auteurs de Forsal.

## Sketches

Chaque programme Arduino va dans son propre dossier, avec le même nom que le fichier `.ino`.

```text
forsal/
  forsal.ino    firmware Forsal 1.0
```

Pour ouvrir le firmware : Arduino IDE → Fichier → Ouvrir → `forsal/forsal.ino`.

Bibliothèque externe : [U8g2](https://github.com/olikraus/U8g2). `EEPROM`, `SPI` et `SD` sont fournis avec le cœur Arduino pour Mega.

Pour ajouter un autre programme :

1. Créer un dossier au nom du sketch.
2. Y placer `nom.ino` (le fichier et le dossier portent le même nom).
3. Copier en tête l'avis GNU GPL qui figure dans `forsal.ino`.

## Matériel de référence

- Arduino Mega 2560 sur RAMPS 1.4 (`BOARD_RAMPS_MEGA`)
- LCD 12864KBA, encodeur, clic et buzzer sur EXP1/EXP2
- HX711 sur l'en-tête des servos : données D4, horloge D5
- microSD de la RAMPS (CS D53) pour les CSV des essais de force
- Schéma de connexion de l'écran et du Mega : [docs/diagramas/pantalla-mega](diagramas/pantalla-mega/)
