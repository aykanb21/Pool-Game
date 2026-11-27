#pragma once
#include<SDL3_ttf/SDL_ttf.h>
#include"TextureHandler.h"
#include"FontManager.h"
#include<iostream>
#include<string>

class TextHandler {
public:
	void Init(FontManager& fontmanager);
	void SetDst(float px, float py, float w, float h) { m_Dst = { px,py,w,h }; }
	SDL_Texture* CreateText(SDL_Renderer& renderer, const std::string& txt, size_t len, SDL_Color col);
	void ShutDown();
	SDL_FRect* GetDstPtr() { return &m_Dst; }
	SDL_Texture* GetTexture() const { return m_Tex; }

private:
	TTF_Font* m_Font = nullptr;
	SDL_Texture* m_Tex = nullptr;
	SDL_FRect m_Dst{ 0.f,0.f,0.f,0.f };

	TextureHandler m_TextureHandler;
	FontManager* m_FontManager = nullptr;

};
