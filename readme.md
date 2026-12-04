# Puck

<img src="assets/puck.png" alt="Puck" align="right" width="180">

My first AI written in C, from scratch. She's called Puck!

**Puck** is a little creature living on a grid. At first she knows nothing: she wanders around at random, bumps into walls and falls into traps. Through trial and error, she **teaches herself** to head straight for the nearest food while avoiding danger.

She learns with **Q-learning**: nobody tells her where the food is, she figures it out from the rewards she receives.

<p>
  <img src="assets/heatmap.png" alt="Heatmap of Puck's brain after training" width="700">
  <br>
  <em>Puck's brain after 1000 episodes</em>
</p>

*Puck's "brain" after training: on each cell, the direction she has learned to take. The arrows lead to the food `o` and steer around the traps `x`. Each cell is colored from red to green according to how much she expects to earn from there: green cells are close to food, red ones are far from it. A `?` marks a cell where several directions are equally good, and `.` a cell where all four directions are equally good.*

---

## Running the project

```bash
make run
```

`make` builds the `build/puck` executable; `make run` builds and runs it; `make clean` removes generated files.

After run the program you should see something like this:

<p>
<img src="assets/average.png" alt="Training statistics, every 100 episodes" width="700">
<br>
<em>average number of steps drops from 25 to under 4, and Puck almost never dies after the first 300 episodes!</em>
</p>

- `step`: average number of steps per episode. It goes down as Puck learns.
- `eat` / `dead`: percentage of episodes that ended by eating or in a trap.

(the few deaths left at the end come from exploration (see ε below): even once she knows the way, Puck still takes 10% random steps during training)

---

## How it works

### The world
A grid surrounded by rocks, with food and traps placed at random.

| cell | symbol | reward |
|---|---|---|
| empty | ` ` | -1 (every step costs a little) |
| rocks | `*` | -2 (Puck bumps into it and doesn't move) |
| food | `o` | +5, ends the episode |
| trap | `x` | -5, ends the episode |

An **episode** starts with Puck on a random empty cell and ends when she eats or dies. The map stays the same for the whole training; only Puck's body is reset between episodes. Her brain is kept.

### The brain: the Q-table
The brain is an array `book[y][x][action]`, a kind of notebook with one page per cell and 4 lines per page (up, down, left, right).

Each value answers the question:
> "If I'm on this cell and take this action, how much do I expect to earn **from now on** until the end of the episode?"

All values start at 0. To pick an action, Puck reads the page for her cell and takes the best value (choosing at random when there's a tie).

### Learning
After every step, Puck updates **a single value**: the one for the cell she just left and the action she just took.

```
target = reward + γ × best value of the new cell
         (or just the reward if the episode is over)

value  = value + α × (target − value)
```

- The **target** is what the value should have been: what she just earned, plus what she can still hope for from where she landed.
- **α** (learning rate): only part of the gap is corrected, so a single experience isn't trusted too much.
- **γ** (patience): what comes later counts a bit less than what is earned right now.

### Exploration: ε-greedy
With probability ε, Puck plays a random action instead of the best one. This lets her discover better paths instead of repeating the first one that worked. Exploration is only used during training, never during a demonstration.

---

## Settings

| parameter | file | value | role |
|---|---|---|---|
| `WORLD_X_MAX`, `WORLD_Y_MAX` | `world.h` | 30 × 20 | map size |
| `NB_FEED`, `NB_TRAP` | `world.h` | 20, 4 | number of food cells and traps |
| `ALPHA` | `brain.c` | 0.5 | learning rate |
| `GAMMA` | `brain.c` | 0.9 | patience |
| `EPSILON` | `brain.c` | 0.1 | share of random actions during training |
| rewards | `puck.c` (`puck_step_reward`) | -1 / -2 / +5 / -5 | what gets encouraged or punished |

---

## Code layout

| file | contents |
|---|---|
| `src/world.c`, `include/world.h` | the grid, cell types, map generation |
| `src/puck.c`, `include/puck.h` | the creature: spawning, moving, rewards |
| `src/brain.c`, `include/brain.h` | the Q-table: action choice, exploration, learning |
| `src/render.c`, `include/render.h` | terminal display: the map and the brain heatmap |
| `src/average.c`, `include/average.h` | training statistics, grouped by batches of episodes |
| `src/main.c` | the training loop |

---

---

## License

Released under the [MIT License](LICENSE).
