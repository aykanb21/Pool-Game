#pragma once
#include"../Core/TextureHandler.h"
#include<SDL3/SDL.h>

class Cue {
public:
	void Init(SDL_Renderer& renderer, TextureHandler& tex_handler, float px_cueball, float py_cueball);
	void ShutDown() { if(m_Tex) m_Tex = nullptr; }
	void Reset(float px_cueball, float py_cueball);
	void SetAngle(double angle) { m_Angle = angle; }
	void SetPos(float px, float py) { m_Dst.x = px; m_Dst.y = py; }

	SDL_FRect* GetDstPtr() { return &m_Dst; }
	SDL_FRect GetDstVal() const { return m_Dst; }
	SDL_Texture* GetTex() const { return m_Tex; }
	double GetAngle() const { return m_Angle; }
	SDL_FPoint GetCenterPos() const { return m_RotationCenterPixels; }
	SDL_FPoint* GetCenterPoint() { return &m_RotationCenterDst; }

private:
	void SetCenterPos() {
		m_RotationCenterPixels.x = m_Dst.x + m_Dst.w;
		m_RotationCenterPixels.y = m_Dst.y + m_Dst.h / 2;
		m_RotationCenterDst.x = m_Dst.w;
		m_RotationCenterDst.y = m_Dst.h / 2;
	}

private:
	SDL_FRect m_Dst{ 0,0,300.f,10.f };
	SDL_Texture* m_Tex = nullptr;
	double m_Angle = 0;
	SDL_FPoint m_RotationCenterPixels{ 0.f,0.f };
	SDL_FPoint m_RotationCenterDst{ 0.f,0.f };
};
