# Farm Game

Farm Game is a little farming game I made for the M5Stack Cardputer ADV.

Your neighbor Bob thinks your farm is LAME. He sprays bad pesticides everywhere, so you have to prove him wrong by making more money than him in one year.

## Features
- 18 dirt plots
- 3 crops: Wheat, Corn, and Pumpkin
- Buy seeds, plant, harvest, and sell crops
- Different crop growing stages
- In-game shop
- 120-day timer
- Bob earns 5 coins every day
- Taxes every 30 days
- Pause and help screens
- Win and lose screens
- Original chiptune music

## How to Play
1. Start with 20 coins.
2. Buy seeds from the shop.
3. Plant them in your dirt plots.
4. Wait for them to grow and harvest them.
5. Sell your crops to earn coins.
6. Make more money than Bob before day 120!

The game starts paused so you can plan your farm. You can pause anytime.

The Tax Collector takes 50 coins every 30 days. You can go into debt, so keep farming!

## Crops
- Wheat: Costs 5 coins, grows in 2 days, sells for 9.
- Corn: Costs 10 coins, grows in 4 days, sells for 22.
- Pumpkin: Costs 20 coins, grows in 7 days, sells for 50.

## Controls
- Arrow keys: Move cursor
- OK: Plant / Harvest / Buy / Sell
- C: Change seed
- S: Shop
- P: Pause
- H: Help
- - / =: Volume

## Hardware
- M5Stack Cardputer ADV

## Demo
[Watch Farm Game on YouTube](https://youtu.be/v16WoS7wHas)

## Installation
Download the latest firmware from the [Releases](../../releases) page.

1. Download the firmware `.bin` file.
2. Connect your Cardputer ADV to your computer with USB-C.
3. Open an ESP32 flashing tool.
4. Connect to your Cardputer's serial port.
5. Select the firmware file and set the flash address to `0x0`.
6. Flash the firmware and restart your Cardputer.

## Source Code
The project was made in Arduino IDE using C++.

The music was made in BeepBox and plays through the Cardputer's speaker.

Made by me as a project to experiment with game development on the Cardputer ADV.

Meta Muse AI assisted with the code, and ChatGPT helped revise this README.
