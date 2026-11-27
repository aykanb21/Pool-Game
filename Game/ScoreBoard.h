#pragma once
#include"../Core/TextureHandler.h"
#include"../Core/TextHandler.h"
#include<SDL3/SDL.h>
#include<SDL3_ttf/SDL_ttf.h>
#include<string>

class ScoreBoard {
public:
	void Init(SDL_Renderer& renderer, TextHandler& texthandler, TextureHandler& texture_handler, float px, float py, float w, float h, int player, bool is_Jolly = 0);
	void ShutDown();
	SDL_FRect* GetDstPtr_Board() { return &m_Dst_Board; }
	SDL_FRect* GetDstPtr_Text() { return &m_Dst_Text; }
	SDL_FRect* GetDstPtr_Outline() { return &m_Dst_Outline; }
	SDL_FRect GetDstVal_Board() const { return m_Dst_Board; }
	SDL_Texture* GetTex_Board() const { return m_Tex_Board; }
	SDL_Texture* GetTex_Text() const { return m_Tex_Text; }
	SDL_Texture* GetTex_Outline() const { return m_Tex_Outline; }
private:
	TextHandler m_TextHandler;
	SDL_Texture* m_Tex_Board = nullptr;
	SDL_Texture* m_Tex_Text = nullptr;
	SDL_Texture* m_Tex_Outline = nullptr;
	SDL_FRect m_Dst_Board{ 0.f,0.f,350.f,100.f };
	SDL_FRect m_Dst_Text{ 0.f,0.f,0.f,0.f };
	SDL_FRect m_Dst_Outline{ 0.f,0.f,0.f,0.f };
};
