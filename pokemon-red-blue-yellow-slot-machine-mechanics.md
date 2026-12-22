# Pokémon R/B/Y Slot Machine Mechanics

This is a paraphrased guide to the mechanics explained in [“Pokemon R/B/Y - Mechanics and hidden secrets of slot machines”](https://www.youtube.com/watch?v=u4fjbJnz7O4). It summarizes the sampled on-screen explanations rather than reproducing the video text verbatim.

## Machines and the lucky machine

- The Game Corner has 36 slot machines. Eight are occupied by NPCs and three cannot be played, leaving 25 playable machines.
- Each machine has an ID from 0 to 35. On entering the Game Corner, the game chooses a “lucky number” from 0 to 31. If it draws 0, it changes the number to 1.
- The machine whose ID matches that number is lucky for that visit. IDs 31–35 cannot be selected as lucky machines. ID 1 (the machine at the bottom right) has a slightly better overall chance of being the lucky one because both a draw of 0 and a draw of 1 resolve to 1.
- Leaving and re-entering the Game Corner can select a different lucky machine.

The video gives these chances for the hidden reel modes:

| Machine | “Super” mode | “Good” mode |
| --- | ---: | ---: |
| Regular | 2/256 | 3/52 |
| Lucky | 5/256 | 50/256 |

“Super” is the state that can produce the high-value seven and bar combinations. The video describes “good” as allowing ordinary matches and “bad” as steering the reels toward no match. The player’s button timing alone does not determine the result.

## Reels and hidden stopping behavior

- Reel symbols follow fixed, repeating sequences rather than being independently randomized on every spin. Each of the three reels has its own sequence of 18 symbols and its own symbol frequencies.
- In Pokémon Red, the reel icons correspond to Pokémon; Pokémon Yellow uses different Pokémon icons (including Mewtwo, Arbok, and Koffing). The wheel data is listed in the [Pokémon Red disassembly](https://github.com/pret/pokered/blob/6057f285a/data/slot_machine_wheels.asm).
- When the player presses A, the game may advance a reel several more times to steer the result. The video describes up to four additional advances in some cases, so trying to time the button press on a seven is not a reliable strategy.
- The first reel is treated differently in “super” mode: the game tries to put a seven on it, while other states try to avoid leaving a cherry in the middle. The video points out an implementation quirk that can make the first reel advance at least three times regardless.
- The second reel’s stopping logic checks for potential seven/bar matches in “super” mode. The video notes an apparent side effect in that logic that can stop the reel in an unfavorable position and reduce the player’s odds.
- The third reel is also manipulated. In favorable states it may be advanced repeatedly to find a match; in “bad” mode it is advanced until a match is avoided. The video estimates that, on an ordinary spin, the game often prevents a win, while eligible spins can receive extra attempts to line up a result.

## Temporary favorable streak

- The video describes a 1-in-256 event that activates a hidden counter at 60. While active, it makes “good” mode much more likely or guaranteed, depending on the state of the other mode.
- Qualifying small wins decrement the counter. Large wins can end “super” mode: a three-bar win ends it, while a three-seven win has a 50% chance to end it.
- Leaving a machine clears the temporary mode/counter, so changing machines interrupts a favorable streak.

## Practical strategy from the video

1. Prefer the bottom-right machine (ID 1); its advantage is small, but it is more likely to be the lucky machine.
2. Bet three coins to use all three win lines. The video argues that this makes ordinary matches more likely and makes a favorable streak easier to notice.
3. Don’t spend time trying to stop the reels on a particular symbol; the game’s extra advances largely override that timing. Spin quickly instead.
4. If a favorable streak starts, keep playing through it rather than leaving the machine. Leave when the streak is over or when you are ready to stop.

