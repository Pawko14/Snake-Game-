#pragma once


class TextureMan {
public:
	static SDL_Texture* LoadTexture(const char* fileName, SDL_Renderer* renderer);
};