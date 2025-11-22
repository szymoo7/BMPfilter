#include "helpers.h"
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int row = 0; row < height; row++)
    {
        for (int col = 0; col < width; col++)
        {
            int r = image[row][col].rgbtRed;
            int g = image[row][col].rgbtGreen;
            int b = image[row][col].rgbtBlue;

            int gray = round((r + g + b) / 3.0);

            image[row][col].rgbtRed = gray;
            image[row][col].rgbtGreen = gray;
            image[row][col].rgbtBlue = gray;
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    for (int row = 0; row < height; row++)
    {
        if (width % 2 == 0)
        {
            for (int col = 0; col < width / 2; col++)
            {
                RGBTRIPLE temp[height][width];
                temp[row][col] = image[row][col];
                image[row][col] = image[row][width - (col + 1)];
                image[row][width - (col + 1)] = temp[row][col];
            }
        }
        else
        {
            for (int col = 0; col < (width - 1) / 2; col++)
            {
                RGBTRIPLE temp[height][width];
                temp[row][col] = image[row][col];
                image[row][col] = image[row][width - (col + 1)];
                image[row][width - (col + 1)] = temp[row][col];
            }
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE temp[height][width];

    for (int row = 0; row < height; row++)
    {
        for (int col = 0; col < width; col++)
        {
            int avgr = 0;
            int avgb = 0;
            int avgg = 0;
            int counter = 0;
            for (int a = -1; a < 2; a++)
            {
                for (int b = -1; b < 2; b++)
                {
                    int cx = row + a;
                    int cy = col + b;
                    if (cx >= 0 && cy >= 0 && cx <= (width - 1) && cy <= (height - 1))
                    {
                        avgr = avgr + image[cx][cy].rgbtRed;
                        avgb = avgb + image[cx][cy].rgbtBlue;
                        avgg = avgg + image[cx][cy].rgbtGreen;
                        counter++;
                    }
                }
            }
            temp[row][col].rgbtRed = round(avgr / (float) counter);
            temp[row][col].rgbtBlue = round(avgb / (float) counter);
            temp[row][col].rgbtGreen = round(avgg / (float) counter);
        }
    }
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            image[y][x].rgbtRed = temp[y][x].rgbtRed;
            image[y][x].rgbtBlue = temp[y][x].rgbtBlue;
            image[y][x].rgbtGreen = temp[y][x].rgbtGreen;
        }
    }
    return;
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    int gx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
    int gy[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

    RGBTRIPLE temp[height][width];

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int redx = 0;
            int greenx = 0;
            int bluex = 0;
            int redy = 0;
            int greeny = 0;
            int bluey = 0;
            for (int a = -1; a < 2; a++)
            {
                for (int b = -1; b < 2; b++)
                {
                    int cx = i + a;
                    int cy = j + b;
                    if (cx >= 0 && cy >= 0 && cx <= (height - 1) && cy <= (width - 1))
                    {
                        redx += image[cx][cy].rgbtRed * gx[a + 1][b + 1];
                        greenx += image[cx][cy].rgbtGreen * gx[a + 1][b + 1];
                        bluex += image[cx][cy].rgbtBlue * gx[a + 1][b + 1];
                        redy += image[cx][cy].rgbtRed * gy[a + 1][b + 1];
                        greeny += image[cx][cy].rgbtGreen * gy[a + 1][b + 1];
                        bluey += image[cx][cy].rgbtBlue * gy[a + 1][b + 1];
                    }
                }
            }
            int blue = round(sqrt(bluex * bluex + bluey * bluey));
            int red = round(sqrt(redx * redx + redy * redy));
            int green = round(sqrt(greenx * greenx + greeny * greeny));

            temp[i][j].rgbtRed = (red > 255) ? 255 : red;
            temp[i][j].rgbtGreen = (green > 255) ? 255 : green;
            temp[i][j].rgbtBlue = (blue > 255) ? 255 : blue;
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            image[i][j].rgbtBlue = temp[i][j].rgbtBlue;
            image[i][j].rgbtRed = temp[i][j].rgbtRed;
            image[i][j].rgbtGreen = temp[i][j].rgbtGreen;
        }
    }
    return;
}
