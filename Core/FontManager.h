#pragma once
#include<SDL3_ttf/SDL_ttf.h>
#include<iostream>

class FontManager {
public:
	bool Init();
	void ShutDown();
	TTF_Font* GetFont() const { return m_Font; }
private:
	TTF_Font* m_Font = nullptr;
};
