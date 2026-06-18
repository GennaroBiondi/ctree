ctree — directory tree viewer
=============================

Displays a directory tree, like `tree`, with optional flags.

Build
-----

    make

Usage
-----

    ctree [-al] [path]

If no path is given, defaults to current directory.

Flags
-----

`-a`  Show hidden files (those starting with `.`). Hidden files are
     omitted by default.

`-l`  Show file sizes alongside entry names.

Clean
-----

    make clean

## Note: This program is no longer maintained, Please use the [Rust Version](https://github.com/GennaroBiondi/forst) instead
