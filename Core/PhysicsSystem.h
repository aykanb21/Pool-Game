#pragma once
#include<Box2D/Box2D.h>
#include<vector>

constexpr float PPM = 10.f;

enum BodyType {
	BODY_BALL,
	BODY_RAIL
};

struct BodyUserData {
	BodyType type;
	void* object; //Ball* or nullptr
};

struct ContactInfo {
	b2BodyId bodyA;
	b2BodyId bodyB;
};

class PhysicsSystem {
public:
	void Init(float gravityX, float gravityY);
	void ShutDown() { b2DestroyWorld(m_WorldId); m_WorldId = b2_nullWorldId; }
	void Step(float dt);
	bool DidBodiesTouch(b2BodyId a, b2BodyId b);
	b2BodyId CreateBox(float px, float py, float w, float h, bool isDynamic, float density = 1.f, float restitution = 0.7f, float friction = 0.f);
	b2BodyId CreateTrapezoid(float px, float py, b2Vec2 vertices[4], BodyUserData* userData, bool isDynamic = false, float density = 1.f, float restitution = 0.7f, float friction = 0.f);
	b2BodyId CreateCircle(float px, float py, float radius, bool isDynamic, bool isBullet , BodyUserData* userData, float density = 1.f, float restitution = 0.7f, float friction = 0.f);

	const std::vector<ContactInfo>& GetContacts() const { return m_ContacsThisFrame; }
private:
	inline bool BodyIsEqual(b2BodyId a, b2BodyId b)
	{
		return a.index1 == b.index1 && a.generation == b.generation;
	}
private:
	b2WorldId m_WorldId = b2_nullWorldId;
	std::vector<ContactInfo> m_ContacsThisFrame;
};
