#pragma once
#include<SDL3/SDL.h>
#include<box2d/box2d.h>
#include"../Core/TextureHandler.h"


class ContactGuide {
public:
	void Init(SDL_Renderer& renderer, TextureHandler& tex_handler, float px, float py);
	void ShutDown();
	void ResetSelector();
	void SetSelectorDst(float px, float py);
	void SetSelectorCenter();

	SDL_Texture* GetTexBackground() const { return m_Tex_Background; }
	SDL_Texture* GetTexSelector() const { return m_Tex_Selector; }
	SDL_FRect* GetDstBackgroundPtr() { return &m_Dst_Background; }
	SDL_FRect* GetDstSelectorPtr() { return &m_Dst_Selector; }
	SDL_FRect GetDstBackground() const { return m_Dst_Background; }
	b2Vec2 GetContactPoint(float ball_radius) const { return { m_ContactPoint.x / (m_BackgroundRadius / ball_radius) , m_ContactPoint.y / (m_BackgroundRadius / ball_radius)}; }
	/*b2Vec2 GetContactPoint() const { return { m_ContactPoint.x / 3.5f, m_ContactPoint.y / 3.5f}; }*/
private:
	void SetContactPoint();
private:
	SDL_Texture* m_Tex_Background = nullptr;
	SDL_Texture* m_Tex_Selector = nullptr;
	SDL_FRect m_Dst_Background{ 0.f,0.f,80.f,80.f };
	float m_BackgroundRadius = (m_Dst_Background.w - 10.f) / 2;
	SDL_FRect m_Dst_Selector{ 0.f,0.f,8.f,8.f };
	b2Vec2 m_ContactPoint{ 0.f,0.f };
	b2Vec2 m_SelectorCenter{ 0.f,0.f };
};
