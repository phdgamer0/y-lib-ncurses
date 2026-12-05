# Ncurses TUI Binding for y-- (Ymm)

GNU Ncurses terminal UI bindings for rich command-line interfaces in y--.

## Installation

This library is an official external module for the **y--** (**Ymm**) programming language. You can install it effortlessly via **`yenv`**:

```bash
yenv install ncurses
```

This will automatically clone the repository, build the shared library (`liby-ncurses.so` / `y-ncurses.dll`), and register it in `~/.yenv/lib/`.

## Usage

```ymm
import Ncurses
import * from Ncurses

define function main(): {
    initscr()
    cbreak()
    noecho()
    printw("Hello from Ncurses in y--!")
    refresh()
    getch()
    endwin()
}
```

## Documentation

Full documentation, including manual pages and reference texts, are available in the [`docs/`](docs/) directory:
- `ncurses.man`: UNIX troff man page
- `ncurses.txt`: Plaintext documentation reference

You can view the documentation using:
```bash
man -l docs/ncurses.man
```

## License

This project is licensed under the same license as the **y--** programming language. See the [LICENSE](LICENSE) file for details.
