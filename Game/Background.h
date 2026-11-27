#pragma once
#include<SDL3/SDL.h>
#include"../Core/TextureHandler.h"

class Background {
public:
	void Init(SDL_Renderer& renderer, TextureHandler& tex_handler , float w, float h) { m_Dst.w = w; m_Dst.h = h; m_Tex = tex_handler.LoadTexture(renderer, "Assets/Textures/background1.png"); }
	void ShutDown() { if(m_Tex) m_Tex = nullptr; }
	SDL_Texture* GetTex() const { return m_Tex; }
	SDL_FRect* GetDst() { return &m_Dst; }
private:
	SDL_FRect m_Dst{ 0.f,0.f,0.f,0.f };
	SDL_Texture* m_Tex = nullptr;
};