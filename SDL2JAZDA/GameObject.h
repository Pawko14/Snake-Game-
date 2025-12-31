#pragma once


class GameObject {
public:
	GameObject(const char* textureSheet, SDL_Renderer* ren,int x,int y);
	~GameObject();

	void Update();
	void Render();
private:
	int xpos;
	int ypos;
	SDL_Texture* objTexture;
	SDL_Rect srcR, destR;
	SDL_Renderer* renderer;
};