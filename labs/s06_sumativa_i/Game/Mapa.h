#pragma once

#include <SDL.h>

#include <string>

#include "Engine/Aabb.h"
#include "Engine/Vector2D.h"

// Mapa de 16 x 64 celdas. Cada celda mide 32 px.
// unitScale = 1 / 32 pasa de celdas a pixeles.
constexpr int kColumnas = 16;
constexpr int kFilas = 64;
constexpr int kTile = 32;
constexpr float kUnitScale = 1.0f / 32.0f;
constexpr int kMapaAncho = kColumnas * kTile;
constexpr int kMapaAlto = kFilas * kTile;

// Meta arriba del mapa. Estas filas van en 0 (caminables) y llevan el mantel.
// La fila de abajo es solo el filo, con transparencia.
constexpr int kFilaMetaDesde = 0;
constexpr int kFilaMetaHasta = 1;
constexpr int kFilaMantelBorde = 2;
constexpr int kMantelTile = 16;

// Carga el nivel (mapa.txt y mapa.bmp), convierte coordenadas y dibuja el fondo.
class Mapa {
public:
    Mapa() = default;
    ~Mapa();
    Mapa(const Mapa&) = delete;
    Mapa& operator=(const Mapa&) = delete;

    bool cargar(SDL_Renderer* r, const std::string& txt, const std::string& bmp);
    void soltar();
    void reiniciarVisual(SDL_Renderer* r);
    void dibujar(SDL_Renderer* r, int camY, int margenX, int altoVista) const;

    bool dentro(int col, int fila) const;
    int valorEn(int col, int fila) const;
    // Victoria: celda caminable de la meta. Coincide con el mantel entero.
    bool esZonaMeta(int col, int fila) const;
    int filaDe(float y) const;
    Vector2D centroCelda(int col, int fila) const;
    Aabb cajaCelda(int col, int fila) const;

    SDL_Surface* superficie() const { return superficie_; }

private:
    void refrescarTextura(SDL_Renderer* r);

    int valor_[kFilas][kColumnas]{};
    SDL_Surface* base_ = nullptr;
    SDL_Surface* superficie_ = nullptr;
    SDL_Texture* textura_ = nullptr;
};
