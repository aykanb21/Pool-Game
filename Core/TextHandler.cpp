#include"TextHandler.h"

void TextHandler::Init(FontManager& fontmanager)
{
	m_FontManager = &fontmanager;
}

void TextHandler::ShutDown()
{
	if (m_Tex)
	{
		SDL_DestroyTexture(m_Tex);
		m_Tex = nullptr;
	}
}

SDL_Texture* TextHandler::CreateText(SDL_Renderer& renderer, const std::string& txt, size_t len, SDL_Color col)
{
	m_Font = m_FontManager->GetFont();
	SDL_Surface* surf = TTF_RenderText_Blended(m_Font, txt.c_str(), len, col);
	m_Tex = SDL_CreateTextureFromSurface(&renderer, surf);
	SDL_DestroySurface(surf);
	return m_Tex;
}