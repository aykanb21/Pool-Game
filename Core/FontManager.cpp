#include"FontManager.h"

bool FontManager::Init()
{
	if (!TTF_Init())
	{
		std::cerr << "TTF Failed to initialize. " << SDL_GetError() << std::endl;
		return false;
	}

	m_Font = TTF_OpenFont("Assets/Fonts/IosevkaCharon-Bold.ttf", 40.f);
	if (!m_Font)
	{
		std::cerr << "Font could not be loaded. " << SDL_GetError() << std::endl;
		return false;
	}

	return true;
}

void FontManager::ShutDown()
{
	if (m_Font)
	{
		TTF_CloseFont(m_Font);
		m_Font = nullptr;
	}
}