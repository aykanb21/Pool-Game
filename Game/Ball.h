#pragma once
#include<SDL3/SDL.h>
#include<string>
#include<iostream>
#include"../Core/PhysicsSystem.h"
#include"../Core/TextureHandler.h"
#include"../Core/LightingManager.h"

class Ball {
public:
	void Init(PhysicsSystem& phys, SDL_Renderer& renderer, TextureHandler& tex_handler, int ballNumber, float px, float py, float radius = 10.f, bool isBullet = true);
	//void CreateBody(PhysicsSystem& phys, float px, float py, float radius, bool isBullet);
	void Reset(float px, float py);
	void SetDir(int dir_x, int dir_y);
	void SetRatio(double cos, double sin);
	void SetAmplitude(float amplitude);
	void SetVel();
	void SetPosX(float px);
	void SetPosY(float py);
	void SetDst(float px, float py);
	void SetShadowHeight(float h);
	void SetShadowAngle(float angle);
	void Launch(b2Vec2 contact_offset);
	void Update();
	void DestroyBody();
	void DisableBody(float px, float py);
	void EnableBody(float px, float py);

	b2BodyId Body() const { return m_BodyId; }
	SDL_FRect GetDstVal()const { return m_Dst; }
	SDL_FRect* GetDstPtr() { return &m_Dst; }
	SDL_FRect* GetDstPtr_Shadow() { return &m_Dst_Shadow; }
	float GetAngle_Shadow() { return m_Angle_Shadow; }
	float GetHeight_Shadow() { return m_Dst_Shadow.h; }
	SDL_Texture* GetTex() const { return m_Tex; }
	b2Vec2 GetPos() { return b2Body_GetPosition(m_BodyId) * PPM; }
	b2Vec2 GetRatio() const { return m_Ratio; }
	b2Vec2 GetVel() const { return m_LaunchVel; }
	b2Vec2 GetCenter() const { return { m_Dst.x + m_Dst.w / 2,m_Dst.y + m_Dst.h / 2 }; }
	SDL_FPoint* GetCenterPoint() { return &m_CenterPoint; }
	void ShutDown();
private:

	//Characteristics
	std::string m_BallTexAddresses[16] = { "cueball.png","oneball.png","twoball.png","threeball.png","fourball.png","fiveball.png","sixball.png","sevenball.png","eightball.png","nineball.png","tenball.png","elevenball.png","twelveball.png","thirteenball.png","fourteenball.png","fifteenball.png" };
	SDL_Texture* m_Tex = nullptr;
	b2BodyId m_BodyId = b2_nullBodyId;
	SDL_FRect m_Dst{ 0,0,0,0 };
	float m_Radius = 10.f;

	//Shadow
	SDL_FRect m_Dst_Shadow{ 0,0,0,0 };
	float m_Angle_Shadow = 0.f;

	//Class objects
	LightingManager m_LightingManager;

	//Ball speed
	b2Vec2 m_Dir{ 1.f,1.f };
	b2Vec2 m_Ratio{ 0.f,0.f };
	b2Vec2 m_Amplitude{ 1000.f,1000.f };
	b2Vec2 m_LaunchVel{ 0.f,0.f };

	SDL_FPoint m_CenterPoint{ 0,0 };

};