#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SDL2/SDL.h>

int main() {
    //Открываем
    char filename[100] = "\0";
    printf("ENTER IMAGE NAME: ");
    fgets(filename, 100, stdin);
    if (strlen(filename) > 0 && filename[strlen(filename) - 1] == '\n') {
        filename[strlen(filename) - 1] = '\0';
    }
    FILE* in = fopen(filename, "rt");
    char *pthrowaway = (char*)calloc(1000, sizeof(char));

    //Убираем P6
    fgets(pthrowaway, 1000, in);
    free(pthrowaway);

    int width = -1;
    int height = -1;

    char* pdimensions = (char*)calloc(1000, sizeof(char));
    fgets(pdimensions, 1000, in);
    sscanf(pdimensions, "%d %d\n", &width, &height);

    printf("%d %d\n", width, height);
    //Убираем 255
    pthrowaway = (char*)calloc(1000, sizeof(char));

    SDL_Window *pwindow = SDL_CreateWindow(
        "Image Viewer",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        width, height, 0);
    SDL_Surface *psurface = SDL_GetWindowSurface(pwindow);

    Uint32 color = 0;

    SDL_Rect pixel = (SDL_Rect){0, 0, 1, 1};
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {

            Uint8 r, g, b;
            r = (char)fgetc(in);
            g = (char)fgetc(in);
            b = (char)fgetc(in);

            color = SDL_MapRGB(psurface->format, r, g, b);

            pixel.x = x;
            pixel.y = y;
            SDL_FillRect(psurface, &pixel, color);
        }
    }

    SDL_UpdateWindowSurface(pwindow);

    int app_running = 1;
    while (app_running) {
        SDL_Event event;
        while(SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                app_running = 0;
            }
        }
        SDL_Delay(10);
    }

    free(pdimensions);
    fclose(in);

    return 1;
}