PROJECT PECUNIA - IS1500 Mini project
HT 2026
Anton Lennström and Axel Åhman

PROJECT DESCRIPTION:

Our project is a virtual casino simulated on the DTEK-V board. 
We have implemented two playable games; Ride the bus, and Blackjack. For more information about the games, see:
Ride the bus: https://en.wikipedia.org/wiki/Around_the_world_(card_game).
Blackjack: https://sv.wikipedia.org/wiki/Black_Jack.

HOW TO COMPILE:

We have added a custom makefile in src/ which compiles all relevant files.
From src/, run 'make' in the terminal. This creates src/main.bin

HOW TO RUN:

Run the program main.bin on the DTEK-V board using: 'dtekv-run main.bin'

I/O:
Our program uses KEY1 to navigate the menu and play the games. 
Short press (<1000ms) switches choice.
Long press (>1000ms) confirms choice.

When the game has been chosen, select 'BET' to change bet amount. 
Navigate to 'START' to play.