# cityu-sidc-reader-pico

## Pinout

| Part    | Pin  | GPIO     |
| ------- | ---- | -------- |
| MFRC522 | 3.3V | Any 3.3v |
| MFRC522 | GND  | Any GND  |
| MFRC522 | MISO | GP4      |
| MFRC522 | MOSI | GP3      |
| MFRC522 | SCK  | GP2      |
| MFRC522 | CS   | GP5      |
| SSD1306 | VCC  | Any 3.3v |
| SSD1306 | GND  | Any GND  |
| SSD1306 | SCL  | GP17     |
| SSD1306 | SDA  | GP16     |

The MFRC522 uses SPI to communicate with the Pico. SPI OLED works as well but requires you to use a SPI1 which may not be supported by all library.

## Software

ArduinoIDE and VSCode. To use VScode to write Arduino program you need to add `%localappdata%\Arduino15\** ` and `%userprofile%\Documents\Arduino\libraries\**` to your c++ include path to get intelesense auto complete. The warning about not being able to find `WProgram.h` is fine as long as you have settedup your arduino IDE enviroment correctly.

Use [https://github.com/earlephilhower/arduino-pico](https://github.com/earlephilhower/arduino-pico) as your board manager source. Install the following libraries:

- MFRC522 by GithubCommunity
- Adafruit SSD1306 by Adafruit

Before Flashing, put the pi in uf2 flashing mode by holding down the `BOOTSEL` button.

## Usage

From the way this code is setup, after a correct card is read, `{card uid};{block 1 byte 2-10}` the area of the student id will be typed to the serial, keyboard, the sid will appear on the oled for 500ms and for the time the sid is shown, the onboard LED will be lit.

All of this shit took me way too long to figure out.