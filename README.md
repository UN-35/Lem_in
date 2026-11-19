# lem-in

42 project (subject v2): move **n ants** through an ant farm, from the `##start`
room to the `##end` room, in the **fewest possible turns**.

The program reads a farm description on standard input, finds the best set of
paths, and prints every ant's moves, turn by turn. A bonus terminal
visualizer, `visu-hex`, animates the result.

---

## The problem in plain words

- The farm is a graph: **rooms** connected by **tunnels**.
- All ants start in `##start`. The goal is to bring them all to `##end`.
- Each turn, every ant may move **once**, through **one** tunnel.
- A room holds **one ant at a time**, except `##start` and `##end`, which can
  hold any number.
- The score is the number of turns (= output lines). Fewer is better.

Using only the shortest path is often not enough: when there are many ants it
is faster to spread them over several paths that don't share rooms. With few
ants, one short path can beat several long ones. The program finds the best
trade-off for the given number of ants.

---

## Build

```sh
make          # builds ./lem-in (and libft first)
make bonus    # also builds ./visu-hex
make clean    # removes object files
make fclean   # removes objects and binaries
make re       # fclean + all
```

Only `malloc`, `free`, `read`, `write`, `strerror`, `perror` and `exit` are used
in the mandatory part. Helpers come from the bundled `libft/`.

> **macOS note:** if linking fails with `ld: tapi error: malformed file`, the
> Command Line Tools linker is older than the default SDK. Update the Command
> Line Tools, or build with an older installed SDK, e.g.
> `export SDKROOT=/Library/Developer/CommandLineTools/SDKs/MacOSX26.5.sdk`.

---

## Usage

`lem-in` reads from **standard input**. Run on its own, it waits for you to
type a map (finish with `Ctrl+D`), so you will usually redirect a file:

```sh
./lem-in < map.txt
./lem-in < map.txt | grep '^L' | wc -l      # number of turns
./generator --big-superposition | ./lem-in   # with the 42 generator
```

### Input format

```
4                 <- number of ants (first line)
##start           <- the next room is the entrance
start 4 0         <- room: name x y
##end             <- the next room is the exit
end 4 6
1 4 2
2 4 4
start-1           <- tunnel: name1-name2
1-2
2-end
#comment          <- comments start with #
```

- Room names never start with `L` or `#`. Coordinates are integers.
- `##start` / `##end` apply to the next room. Other `##commands` are ignored.
- The **first empty or invalid line stops the reading**. The farm read so far
  is used if it is enough to solve. Otherwise the program prints `ERROR`.
- `ERROR` is printed when there are no or invalid ants, no start or end, or no
  path between start and end.

### Output format

The accepted input is echoed, then an empty line, then one line per turn:

```
L1-1 L2-3
L1-2 L2-4 L3-1
```

`Lx-y` means "ant number `x` moves into room `y`". Only ants that move are
listed.

### Example (subject example 3, 4 ants)

```
L1-3 L2-1
L1-4 L2-5 L3-3 L4-1
L1-2 L2-6 L3-4 L4-5
L1-end L2-end L3-2 L4-6
L3-end L4-end
```

5 turns, using two paths at once. The single shortest path would need 6.

---

## Algorithm

1. **Parsing.** stdin is read in one buffer. A state machine accepts the ant
   count, then rooms, then tunnels. Room names go in a hash table (FNV-1a,
   open addressing), so each lookup takes constant time on average.

2. **Graph.** Each room is split into `in → out` with capacity 1, so at most
   one path can use it. Each tunnel `a-b` becomes `out(a) → in(b)` and
   `out(b) → in(a)` with cost 1. The graph is stored as flat arrays
   (forward star), and each arc's reverse arc is at index `arc ^ 1`.

3. **Min-cost flow (successive shortest paths).** Each step, Dijkstra (binary
   heap + Johnson potentials, so the negative-cost reverse arcs are safe) finds
   the cheapest way to add one more path. Reverse arcs let a new path
   **reroute** earlier ones. After `k` steps, the flow is the set of `k`
   room-disjoint paths with the smallest total length.

4. **Choosing the best set.** With the `p` shortest paths of total length `S`,
   the number of turns is `T = (ants + S − 1) / p`. A path is only used if it
   gets at least one ant (`T ≥ its length`). The set with the smallest `T` is
   kept. The search stops early once a lower bound proves that adding more
   paths cannot help.

5. **Distribution and simulation.** Path `i` gets `T − len_i + 1` ants, and any
   extra ants are removed from the longest paths. Every turn, ants already on
   the way step forward, then each path sends a new ant out of start. Paths
   share no rooms and ants on one path move in lockstep, so no two ants are
   ever in the same room.

6. **Special case.** If start and end are directly linked, every ant crosses in
   a single turn.

Output is buffered (64 KB chunks), so maps of 10,000+ lines are read and
written quickly. Maps of 4,000–5,000 rooms run in well under a second.

---

## Bonus: `visu-hex`

An animated, colored view of the solution in the terminal:

```sh
make bonus
./lem-in < map.txt | ./visu-hex          # 400 ms per turn
./lem-in < map.txt | ./visu-hex 1000     # delay per turn in ms (0-10000)
```

- Rooms are placed using their coordinates and scaled to the terminal size.
  `S` = start, `E` = end, `o` = room, dots = tunnels, `@` = ant.
- Ants slide between rooms each turn. The status bar shows the turn number and
  how many ants are in start, on the way, and arrived.
- `Ctrl+C` quits and restores the cursor.

Extra functions used by the bonus only: `ioctl` (terminal size), `usleep`
(animation speed), `signal` (restore the cursor on `Ctrl+C`).

---

## Project structure

```
Makefile
includes/lem_in.h            structs and prototypes
libft/                       minimal libft with its own Makefile
src/main.c                   read → parse → solve → print → simulate
src/parsing/                 stdin reading, line rules, room/link parsing
src/graph/                   room hash table, links, flow graph
src/pathfinding/             heap, Dijkstra, min-cost flow, path extraction,
                             turn evaluation
src/simulation/              ant distribution, turn-by-turn output
src/utils/                   memory/error handling, buffered output
bonus/                       visu-hex sources and header
```

---

## Testing performed

- Subject examples give the expected line counts (5, 3, 3, and 5 for
  example 3).
- An independent checker replays the output and verifies: every move uses a
  tunnel, each ant moves at most once per turn, no two ants share a room, and
  all ants reach end.
- On random maps, the turn count matched the exact optimum computed by a
  brute-force solver (time-expanded max-flow) on every map tested.
- Malformed inputs (bad ant counts, missing start/end, duplicate rooms, rooms
  starting with `L`, bad coordinates, empty lines, unknown rooms in links,
  disconnected farms…) behave as described above.
- AddressSanitizer/UBSan builds are clean, and macOS `leaks` reports 0 leaks
  on both successful and error runs.
- Norminette: no errors.
