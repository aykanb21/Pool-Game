#pragma once
#include<SDL3/SDL.h>
#include"TextureHandler.h"

class LightingManager {
public:
	void Init(SDL_Renderer& renderer, TextureHandler& tex_handler, float px, float py, float w_table, float h_table, float w_window, float h_window)
	{
		m_Dst_Spotlight = { px,py,w_table,h_table };
		m_Tex_Spotlight = tex_handler.LoadTexture(renderer, "Assets/Textures/table_light.png");
		SDL_SetTextureBlendMode(m_Tex_Spotlight, SDL_BLENDMODE_ADD);

		m_Dst_RoomShadow = { 0.f,0.f,w_window,h_window };
		m_Tex_RoomShadow = tex_handler.LoadTexture(renderer, "Assets/Textures/background_shadow_2.png");
		SDL_SetTextureBlendMode(m_Tex_RoomShadow, SDL_BLENDMODE_BLEND);
		SDL_SetTextureAlphaMod(m_Tex_RoomShadow, 60);

		m_Dst_TableShadow = { px - 17.f,py - 14.f,w_table + 40.f,h_table + 44.f };
		m_Tex_TableShadow = tex_handler.LoadTexture(renderer, "Assets/Textures/table_shadow.png");
		SDL_SetTextureBlendMode(m_Tex_TableShadow, SDL_BLENDMODE_BLEND);
		SDL_SetTextureAlphaMod(m_Tex_TableShadow, 80);

		m_Tex_BallShadow = tex_handler.LoadTexture(renderer, "Assets/Textures/ball_shadow.png");
		SDL_SetTextureAlphaMod(m_Tex_BallShadow, 80);
	}

	void ShutDown() 
	{ 
		if(m_Tex_Spotlight) m_Tex_Spotlight = nullptr;
		if(m_Tex_RoomShadow) m_Tex_RoomShadow = nullptr;
		if(m_Tex_TableShadow) m_Tex_TableShadow = nullptr;
		if(m_Tex_BallShadow) m_Tex_BallShadow = nullptr;
	}
	SDL_Texture* GetTex_Spotlight() const { return m_Tex_Spotlight; }
	SDL_Texture* GetTex_RoomShadow() const { return m_Tex_RoomShadow; }
	SDL_Texture* GetTex_TableShadow() const { return m_Tex_TableShadow; }
	SDL_Texture* GetTex_BallShadow() const { return m_Tex_BallShadow; }
	SDL_FRect* GetDst_Spotlight() { return &m_Dst_Spotlight; }
	SDL_FRect* GetDst_RoomShadow() { return &m_Dst_RoomShadow; }
	SDL_FRect* GetDst_TableShadow() { return &m_Dst_TableShadow; }
private:
	SDL_Texture* m_Tex_Spotlight = nullptr;
	SDL_Texture* m_Tex_RoomShadow = nullptr;
	SDL_Texture* m_Tex_TableShadow = nullptr;
	SDL_Texture* m_Tex_BallShadow = nullptr;
	SDL_FRect m_Dst_Spotlight;
	SDL_FRect m_Dst_RoomShadow;
	SDL_FRect m_Dst_TableShadow;
	SDL_FRect m_Dst_BallShadow;
};