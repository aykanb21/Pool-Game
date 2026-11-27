#pragma once
#include"../Core/PhysicsSystem.h"
#include"../Core/TextureHandler.h"
#include"../Core/LightingManager.h"
#include<SDL3/SDL.h>

class Table {
public:
	void Init(PhysicsSystem& phys, SDL_Renderer& renderer, TextureHandler& tex_handler, float px, float py, float w, float h)
	{
		//Table's texture rect
		m_DstTable.w = w;
		m_DstTable.h = h;

		m_DstTable.x = px;
		m_DstTable.y = py;

		//UserData definitions
		BodyUserData* dataTopLeft = new BodyUserData{ BODY_RAIL,nullptr };
		BodyUserData* dataTopRight = new BodyUserData{ BODY_RAIL,nullptr };
		BodyUserData* dataRight = new BodyUserData{ BODY_RAIL,nullptr };
		BodyUserData* dataLeft = new BodyUserData{ BODY_RAIL,nullptr };
		BodyUserData* dataBottomRight = new BodyUserData{ BODY_RAIL,nullptr };
		BodyUserData* dataBottomLeft = new BodyUserData{ BODY_RAIL,nullptr };

		//Table's texture
		m_Tex = tex_handler.LoadTexture(renderer, "Assets/Textures/table.png");

		//Table's top edge body
		m_TopEdgeLeft.position = { 489.f,233.f };
		m_TopEdgeRight.position = { 793.f,233.f };

		m_TopEdgeLeft.vertices[0] = { -136.f / PPM,-4.f / PPM };
		m_TopEdgeLeft.vertices[1] = { -126.6f / PPM,4.f / PPM };
		m_TopEdgeLeft.vertices[2] = { 134.6f / PPM,4.f / PPM };
		m_TopEdgeLeft.vertices[3] = { 136.f / PPM,-4.f / PPM };

		m_TopEdgeRight.vertices[0] = { -134.6f / PPM,-4.f / PPM };
		m_TopEdgeRight.vertices[1] = { -133.3f / PPM,4.f / PPM };
		m_TopEdgeRight.vertices[2] = { 128.6f / PPM,4.f / PPM };
		m_TopEdgeRight.vertices[3] = { 137.3f / PPM,-4.f / PPM };

		m_TopEdgeLeft.body = phys.CreateTrapezoid(m_TopEdgeLeft.position.x, m_TopEdgeLeft.position.y, m_TopEdgeLeft.vertices, dataTopLeft);
		m_TopEdgeRight.body = phys.CreateTrapezoid(m_TopEdgeRight.position.x, m_TopEdgeRight.position.y, m_TopEdgeRight.vertices, dataTopRight);

		//Table's bottom edge body
		m_BottomEdgeLeft.position = { 489.f,544.f };
		m_BottomEdgeRight.position = { 785.f,544.f };

		m_BottomEdgeLeft.vertices[0] = { -127.f / PPM,-4.f / PPM };
		m_BottomEdgeLeft.vertices[1] = { -134.f / PPM,4.f / PPM };
		m_BottomEdgeLeft.vertices[2] = { 137.3f / PPM,4.f / PPM };
		m_BottomEdgeLeft.vertices[3] = { 134.6f / PPM,-4.f / PPM };

		m_BottomEdgeRight.vertices[0] = { -134.6f / PPM,-5.f / PPM };
		m_BottomEdgeRight.vertices[1] = { -137.3f / PPM,4.f / PPM };
		m_BottomEdgeRight.vertices[2] = { 134.f / PPM,4.f / PPM };
		m_BottomEdgeRight.vertices[3] = { 127.f / PPM,-5.f / PPM };

		m_BottomEdgeLeft.body = phys.CreateTrapezoid(m_BottomEdgeLeft.position.x, m_BottomEdgeLeft.position.y, m_BottomEdgeLeft.vertices, dataBottomLeft);
		m_BottomEdgeRight.body = phys.CreateTrapezoid(m_BottomEdgeRight.position.x, m_BottomEdgeRight.position.y, m_BottomEdgeLeft.vertices, dataBottomRight);

		//Table's left edge body
		m_LeftEdge.position = { 332.f,390.f };

		m_LeftEdge.vertices[0] = { 4.f / PPM, -129.3f / PPM };
		m_LeftEdge.vertices[1] = { -4.f / PPM , -136.f / PPM };
		m_LeftEdge.vertices[2] = { -4.f / PPM,133.3f / PPM };
		m_LeftEdge.vertices[3] = { 4.f / PPM,126.f / PPM };

		m_LeftEdge.body = phys.CreateTrapezoid(m_LeftEdge.position.x, m_LeftEdge.position.y, m_LeftEdge.vertices, dataLeft);

		//Table's right edge body

		m_RightEdge.position = { 950.f,390.f };

		m_RightEdge.vertices[0] = { 4.f / PPM , -136.f / PPM };
		m_RightEdge.vertices[1] = { -6.f / PPM, -128.6f / PPM };
		m_RightEdge.vertices[2] = { -6.f / PPM,126.6f / PPM };
		m_RightEdge.vertices[3] = { 4.f / PPM,133.3f / PPM };

		m_RightEdge.body = phys.CreateTrapezoid(m_RightEdge.position.x, m_RightEdge.position.y,m_RightEdge.vertices, dataRight);

	}
	void ShutDown() { if (m_Tex) m_Tex = nullptr; }
	SDL_Texture* GetTex() const { return m_Tex; }
	SDL_FRect* GetTableDst() { return &m_DstTable; }
	b2Vec2 GetTableCenter() { return { m_DstTable.x + m_DstTable.w / 2,m_DstTable.y + m_DstTable.h / 2 }; }
	b2Vec2 GetPocketCenter(int iteration) { return m_PocketCenters[iteration]; }

private:

	b2BodyId m_BodyBottom = b2_nullBodyId;
	b2BodyId m_BodyTop = b2_nullBodyId;
	b2BodyId m_BodyRight = b2_nullBodyId;
	b2BodyId m_BodyLeft = b2_nullBodyId;

	SDL_FRect m_DstTable{ 0,0,0,0 };
	SDL_FRect m_DstBottom{ 0,0,0,29.f };
	SDL_FRect m_DstTop{ 0,0,0,29.f };
	SDL_FRect m_DstRight{ 0,0,29.f,0 };
	SDL_FRect m_DstLeft{ 0,0,29.f,0 };

	struct Trapezoid { b2BodyId body; b2Vec2 position; b2Vec2 vertices[4]; };
	Trapezoid m_TopEdgeLeft;
	Trapezoid m_TopEdgeRight;
	Trapezoid m_RightEdge;
	Trapezoid m_BottomEdgeLeft;
	Trapezoid m_BottomEdgeRight;
	Trapezoid m_LeftEdge;

	b2Vec2 m_TopLeftPocketCenter{ 334.6f,234.6f };
	b2Vec2 m_TopMiddlePocketCenter{ 642.f,222.f };
	b2Vec2 m_TopRightPocketCenter{ 947.3f,234.6f };
	b2Vec2 m_BottomLeftPocketCenter{ 334.6f,543.3f };
	b2Vec2 m_BottomMiddlePocketCenter{ 642.f,555.6f };
	b2Vec2 m_BottomRightPocketCenter{ 947.3f,544.6f };

	b2Vec2 m_PocketCenters[6] = { m_TopLeftPocketCenter,m_TopMiddlePocketCenter,m_TopRightPocketCenter , m_BottomLeftPocketCenter ,m_BottomMiddlePocketCenter ,m_BottomRightPocketCenter };

	float m_PocketRad = 22.f; //Temp var

	SDL_Texture* m_Tex = nullptr;
};
