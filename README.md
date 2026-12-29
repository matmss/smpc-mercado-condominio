# SMPC - Sistema de Mercado para Condomínio

An Arduino Uno sketch that identifies registered users of a condominium market by RFID card. It reads a card, looks it up in a text file on an SD card, and shows the user's name and "Acesso liberado!" on an LCD. Unknown cards show "Sem Cadastro!".

This is version 2.0, from 18 October 2022. It is based on Stephane Driussi's RDM6300 example, as adapted by Arduino e Cia.

## Hardware

| Part | Connection |
|---|---|
| RDM6300 RFID reader (125 kHz) | TX to pin 2 |
| SD card module (SPI) | CS 10, MOSI 11, MISO 12, SCK 13 |
| 16x2 LCD with I2C adapter, address `0x27` | SDA A4, SCL A5 |

## User file

Save a file called `rfid.txt` in the root of a FAT16 or FAT32 SD card, with one user per line:

```
01 02 AB CD EF;Ana Silva
0A 00 5C 10 7F;Bruno Costa
```

- The card ID is five two-digit hex bytes, in capitals, separated by spaces.
- Use Windows (CRLF) line endings, and end every line, including the last. The sketch relies on them to separate and count users.
- Names longer than 16 characters are cut off on the LCD.

To find a card's ID, hold it to the reader with the Serial Monitor open. The monitor leaves out leading zeros, so `1 2 AB CD EF` goes in the file as `01 02 AB CD EF`.

Real `rfid.txt` files contain personal data, so this repository ignores them.

## Running it

The Arduino IDE needs the folder and the sketch to have the same name, so clone into a folder with that name:

```bash
git clone https://github.com/matmss/smpc-mercado-condominio.git "SMPC_-_Sistema_de_Mercado_para_condominio_V2.0_18-10-22"
```

Then install the libraries:

- **SD** and **LiquidCrystal I2C** (Frank de Brabander), from the Library Manager.
- **[RDM6300](https://github.com/garfield38/RDM6300)** (Stephane Driussi). Copy its `arduino` folder into your Arduino `libraries` folder and rename it to `RDM6300`. Its source is marked "Not for commercial use".

Open the `.ino` file, select **Arduino Uno**, upload, and open the Serial Monitor at **9600 baud**.

## Known limitations

- The sketch only shows messages. It doesn't control a lock or any other output.
- "Deseja Cadastrar?" appears on the LCD, but users can't be registered from the device. Edit `rfid.txt` instead.
- The last result stays on the LCD until another card is read.
- Reading the same card twice in a row has no effect the second time, because the RDM6300 library only reports a card when it changes.
- The status LED is on pin 13, which is also the SD card's clock line, so it isn't a reliable indicator.
- Global variables use 75% of the Uno's RAM, which leaves little room for new features.

## Testing

The compiled firmware was run in an ATmega328P simulator with a virtual RFID reader, SD card and LCD. The tests covered registered and unknown cards in sequence, a missing `rfid.txt` and a missing SD card. It has not been retested on physical hardware.
