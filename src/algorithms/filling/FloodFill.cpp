#include "FloodFill.h"
#include <stack>
#include <queue>
#include <vector>
#include <SDL2/SDL.h> // <--- ADICIONE ESTA LINHA


void FloodFill::run(SDL_Renderer* renderer, Point start, Color fillColor, Method method) {
    int width, height;
    SDL_GetRendererOutputSize(renderer, &width, &height);

    // --- Etapa 1: Ler a tela inteira para um buffer de pixels ---
    std::vector<Uint32> pixels(width * height);
    SDL_RenderReadPixels(renderer, NULL, SDL_PIXELFORMAT_RGBA8888, pixels.data(), width * sizeof(Uint32));

    // Pega a cor do ponto inicial a partir do nosso buffer (muito mais rápido)
    Uint32 targetColorValue = pixels[start.y * width + start.x];
    
    // Converte a cor de preenchimento para o mesmo formato
    SDL_PixelFormat* format = SDL_AllocFormat(SDL_PIXELFORMAT_RGBA8888);
    Uint32 fillColorValue = SDL_MapRGBA(format, fillColor.r, fillColor.g, fillColor.b, fillColor.a);
    SDL_FreeFormat(format);

    if (targetColorValue == fillColorValue) return;

    // --- Etapa 2: Executar o algoritmo escolhido no buffer ---
    if (method == Method::STACK) {
        std::stack<Point> points;
        points.push(start);
        while (!points.empty()) {
            Point p = points.top();
            points.pop();

            if (p.x < 0 || p.x >= width || p.y < 0 || p.y >= height || pixels[p.y * width + p.x] != targetColorValue) {
                continue;
            }
            pixels[p.y * width + p.x] = fillColorValue;
            points.push({p.x + 1, p.y});
            points.push({p.x - 1, p.y});
            points.push({p.x, p.y + 1});
            points.push({p.x, p.y - 1});
        }
    } else { // Method::QUEUE
        std::queue<Point> points;
        points.push(start);
        while (!points.empty()) {
            Point p = points.front();
            points.pop();

            if (p.x < 0 || p.x >= width || p.y < 0 || p.y >= height || pixels[p.y * width + p.x] != targetColorValue) {
                continue;
            }
            pixels[p.y * width + p.x] = fillColorValue;
            points.push({p.x + 1, p.y});
            points.push({p.x - 1, p.y});
            points.push({p.x, p.y + 1});
            points.push({p.x, p.y - 1});
        }
    }
    
    // --- Etapa 3: Desenhar o buffer modificado de volta na tela ---
    SDL_Texture* texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, width, height);
    SDL_UpdateTexture(texture, NULL, pixels.data(), width * sizeof(Uint32));
    SDL_RenderCopy(renderer, texture, NULL, NULL);
    SDL_DestroyTexture(texture);
}