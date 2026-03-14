# Diamond-Square in C

## Description

This is an implementation of the Diamond-Square algorithm for heightmap
generation, using C.

## Usage

If you want, you could install this by changing the prefix in the Makefile to
somewhere in your PATH and then `make` to install and `make clean` to uninstall.

I use the kitty terminal which has a "kitten" called `icat`, which I use for
rendering images. So I simply pipe `diamond_square` to `icat`  as follows:

```./diamond_square | kitten icat```

You can use any other software that takes ppm files (`feh`, for instance).

For further details on the usage, checkout the command line help
`./diamond_square -h`, or simply read the code.

## Example

![Example generated heightmap](./example.png)
