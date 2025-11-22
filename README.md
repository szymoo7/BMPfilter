# BMP Filter

A program for processing BMP format images (24-bit uncompressed BMP 4.0) with various graphic filters.

## Description

The application allows applying four different filters to BMP images:
- **Grayscale** - converts image to grayscale
- **Reflect** - horizontally mirrors the image
- **Blur** - applies box blur effect
- **Edges** - edge detection using Sobel operator

## Features

- Support for 24-bit uncompressed BMP 4.0 format
- Four independent image filters
- Memory-efficient processing
- Proper handling of BMP padding

## Requirements

- C compiler (GCC/Clang)
- CMake 3.10 or higher
- Math library (libm)

## Compilation

### Using CMake:

```bash
mkdir build
cd build
cmake ..
make
```

### Manual compilation:

```bash
gcc -ggdb3 -gdwarf-4 -O0 -Wall -Werror -Wextra -Wno-sign-compare \
    -Wno-unused-parameter -Wno-unused-variable -Wshadow \
    -o filter filter.c helpers.c -lm
```

## Usage

```bash
./filter [flag] infile outfile
```

### Flags:

- `-b` - blur filter
- `-e` - edge detection filter
- `-g` - grayscale filter
- `-r` - reflect (horizontal mirror) filter

### Examples:

```bash
# Convert to grayscale
./filter -g input.bmp output.bmp

# Apply blur effect
./filter -b photo.bmp blurred.bmp

# Detect edges
./filter -e image.bmp edges.bmp

# Reflect horizontally
./filter -r picture.bmp mirrored.bmp
```

## File Structure

```
.
├── filter.c          # Main program file
├── helpers.c         # Filter implementations
├── helpers.h         # Helper function declarations
├── bmp.h            # BMP structure definitions
├── CMakeLists.txt   # CMake configuration
└── README.md        # Documentation
```

## Filter Algorithms

### Grayscale
Converts each pixel to grayscale by averaging RGB values:
```
gray = (R + G + B) / 3
```

### Reflect
Horizontally mirrors the image by swapping pixels from opposite sides of each row.

### Blur
Applies 3x3 box blur by averaging each pixel with its 8 neighbors (or fewer at edges).

### Edges
Sobel operator-based edge detection using Gx and Gy kernels:
```
Gx = [[-1, 0, 1],     Gy = [[-1, -2, -1],
      [-2, 0, 2],           [ 0,  0,  0],
      [-1, 0, 1]]           [ 1,  2,  1]]
```

## Error Codes

- `1` - Invalid filter flag
- `2` - Multiple filters specified (only one allowed)
- `3` - Incorrect usage/arguments
- `4` - Cannot open input file
- `5` - Cannot create output file
- `6` - Unsupported file format
- `7` - Insufficient memory

## Limitations

- Only supports 24-bit uncompressed BMP 4.0 format
- Input file must have `bfType = 0x4d42`, `bfOffBits = 54`, `biSize = 40`
- Single filter per execution
- Image must fit in available memory

## Technical Details

- Uses Microsoft BMP structure definitions
- Handles scanline padding correctly (4-byte alignment)
- Processes images row by row
- Edge pixels handled appropriately (treated as black pixels for blur/edges)
