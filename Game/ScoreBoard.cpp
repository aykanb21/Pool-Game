#include"ScoreBoard.h"

void ScoreBoard::Init(SDL_Renderer& renderer, TextHandler& texthandler, TextureHandler& texture_handler, float px, float py, float w, float h, int player, bool is_Jolly)
{
	//Set dst
	m_Dst_Board = { px,py,w,h };

	//Set turn outline
	m_Dst_Outline = { px - 6.f,py - 6.f,w + 6.f,h + 6.f };

	//Load texture
	if (!is_Jolly)
		m_Tex_Board = texture_handler.LoadTexture(renderer, "Assets/Textures/scoreboard_p" + std::to_string(player) + ".png");
	else if(is_Jolly)
		m_Tex_Board = texture_handler.LoadTexture(renderer, "Assets/Textures/scoreboardfun_p" + std::to_string(player) + ".png");



	//Load text player 1
	if (player == 1)
	{
		m_Dst_Text = { px + 150.f,py + 20.f,80.f,20.f };
		m_Tex_Text = texthandler.CreateText(renderer, "Player 1", 8, { 255,255,255,255 });
	}

	//Load text player 2
	if (player == 2)
	{
		m_Dst_Text = { px + 100.f,py + 20.f,80.f,20.f };
		m_Tex_Text = texthandler.CreateText(renderer, "Player 2", 8, { 255,255,255,255 });
	}

	//Load outline
	m_Tex_Outline = texture_handler.LoadTexture(renderer, "Assets/Textures/turnoutline.png");
}

void ScoreBoard::ShutDown()
{
	if(m_Tex_Board) m_Tex_Board = nullptr;
	if(m_Tex_Text) m_Tex_Text = nullptr;
	if(m_Tex_Outline) m_Tex_Outline = nullptr;
}