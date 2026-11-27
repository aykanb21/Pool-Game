#include"ContactGuide.h"

void ContactGuide::Init(SDL_Renderer& renderer, TextureHandler& tex_handler, float px, float py)
{
	//Set up positions
	m_Dst_Background.x = px;
	m_Dst_Background.y = py;
	ResetSelector();

	//Initialize textures
	m_Tex_Background = tex_handler.LoadTexture(renderer, "Assets/Textures/cueball_contact_guide.png");
	m_Tex_Selector = tex_handler.LoadTexture(renderer, "Assets/Textures/cueball_contact_guide_selector.png");
}

void ContactGuide::ResetSelector()
{
	m_Dst_Selector.x = m_Dst_Background.x + m_Dst_Background.w / 2 - m_Dst_Selector.w / 2;
	m_Dst_Selector.y = m_Dst_Background.y + m_Dst_Background.h / 2 - m_Dst_Selector.h / 2;
	SetSelectorCenter();
	SetContactPoint();
}

void ContactGuide::SetSelectorDst(float px, float py)
{
	m_Dst_Selector.x = px - m_Dst_Selector.w / 2;
	m_Dst_Selector.y = py - m_Dst_Selector.h / 2;

	SetSelectorCenter();
	SetContactPoint();
}

void ContactGuide::SetSelectorCenter()
{
	//Calculates the center point of the selector
	m_SelectorCenter.x = m_Dst_Selector.x + m_Dst_Selector.w / 2;
	m_SelectorCenter.y = m_Dst_Selector.y + m_Dst_Selector.h / 2;
}

void ContactGuide::SetContactPoint()
{
	//Sets contact point
	/*m_ContactPoint = { m_Dst_Background.x + m_Dst_Background.w / 2 - m_Dst_Selector.x, m_Dst_Background.y + m_Dst_Background.h / 2 - m_Dst_Selector.y };*/

	m_ContactPoint = { (m_SelectorCenter.x - (m_Dst_Background.x + m_Dst_Background.w / 2)) ,(m_SelectorCenter.y - (m_Dst_Background.y + m_Dst_Background.h / 2)) };
	std::cout << "Contact point in pixels: " << m_ContactPoint.x << " , " << m_ContactPoint.y << std::endl;
}

void ContactGuide::ShutDown()
{
	if(m_Tex_Background)
		m_Tex_Background = nullptr;
	if (m_Tex_Selector)
		m_Tex_Selector = nullptr;
}