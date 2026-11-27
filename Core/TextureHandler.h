#pragma once
#include"SDL3/SDL.h"
#include"SDL3_image/SDL_image.h"
#include<string>
#include<iostream>
#include<vector>

class TextureHandler {
public:

	SDL_Texture* LoadTexture(SDL_Renderer& renderer, const std::string& path)
	{
		SDL_Surface* surface = IMG_Load(path.c_str());
		if (!surface) { std::cerr << "Image failed to load. " << SDL_GetError() << std::endl; return nullptr; }

		SDL_Texture* tex = SDL_CreateTextureFromSurface(&renderer, surface);
		if (!tex) std::cerr << "Texture failed to load. " << path << " " << SDL_GetError() << std::endl;
		SDL_DestroySurface(surface);
		m_Textures.push_back(tex);
		int tex_loaded = 0;
		for (auto tex : m_Textures)
			tex_loaded++;
		std::cout << "Texture Handler loaded: " << tex_loaded << " textures." << " Path: "<< path << "\n";
		return tex;
	}
	void ShutDown() 
	{ 
		int tex_destroyed = 0;
		for (auto tex : m_Textures)
		{
			SDL_DestroyTexture(tex);
			tex_destroyed++;
		}
		std::cout << "Texture Handler destroyed: " << tex_destroyed << " textures" << std::endl;
		m_Textures.clear();
	}
private:
	std::vector<SDL_Texture*> m_Textures;
};