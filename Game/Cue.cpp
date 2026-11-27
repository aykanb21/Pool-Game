#include"Cue.h"

void Cue::Init(SDL_Renderer& renderer, TextureHandler& tex_handler, float px_cueball, float py_cueball)
{
	//Fixes the initial position of the cue relative to the cue ball's position
	Reset(px_cueball, py_cueball);
	//Load cue texture
	m_Tex = tex_handler.LoadTexture(renderer, "Assets/Textures/cue.png");
}

void Cue::Reset(float px_cueball, float py_cueball)
{
	//Resets the cue's position relative to the cue ball's new position
	m_Dst.x = px_cueball - m_Dst.w;
	m_Dst.y = py_cueball - 5.f;
	SetCenterPos();
}
