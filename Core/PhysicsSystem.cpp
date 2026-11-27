#include"PhysicsSystem.h"

void PhysicsSystem::Init(float gravityX, float gravityY)
{
	b2WorldDef worldDef = b2DefaultWorldDef();
	worldDef.enableSleep = true;
	worldDef.gravity = { gravityX,gravityY };

	m_WorldId = b2CreateWorld(&worldDef);
}

void PhysicsSystem::Step(float dt)
{
	b2World_Step(m_WorldId, dt, 6);

	m_ContacsThisFrame.clear();

	b2ContactEvents events = b2World_GetContactEvents(m_WorldId);

	for (int i = 0; i < events.beginCount; ++i)
	{
		b2ContactBeginTouchEvent event = events.beginEvents[i];

		b2BodyId bodyA = b2Shape_GetBody(event.shapeIdA);
		b2BodyId bodyB = b2Shape_GetBody(event.shapeIdB);

		m_ContacsThisFrame.push_back({ bodyA,bodyB });
	}
}

bool PhysicsSystem::DidBodiesTouch(b2BodyId a, b2BodyId b)
{
	for (const auto& contact : m_ContacsThisFrame)
	{
		if ((BodyIsEqual(contact.bodyA,a) && BodyIsEqual(contact.bodyB, b)) || (BodyIsEqual(contact.bodyA, b) && BodyIsEqual(contact.bodyB, a)))
		{
			return true;
		}
	}
	return false;
}

b2BodyId PhysicsSystem::CreateBox(float px, float py, float w, float h, bool isDynamic, float density, float restitution, float friction)
{
	b2BodyDef bd = b2DefaultBodyDef();
	bd.position = { px / PPM, py / PPM };
	bd.type = isDynamic ? b2_dynamicBody : b2_staticBody;

	b2BodyId bodyId = b2CreateBody(m_WorldId, &bd);

	b2Polygon box = b2MakeBox(w / 2 / PPM, h / 2 / PPM);

	b2ShapeDef shapeDef = b2DefaultShapeDef();
	b2SurfaceMaterial material = b2DefaultSurfaceMaterial();
	shapeDef.density = density;
	material.friction = friction;
	material.restitution = restitution;
	shapeDef.material = material;

	b2CreatePolygonShape(bodyId, &shapeDef, &box);
	return bodyId;
}

b2BodyId PhysicsSystem::CreateTrapezoid(float px, float py, b2Vec2 vertices[4], BodyUserData* userData, bool isDynamic, float density, float restitution, float friction)
{

	b2BodyDef bd = b2DefaultBodyDef();
	bd.position = { px / PPM,py / PPM };
	bd.type = isDynamic ? b2_dynamicBody : b2_staticBody;
	bd.userData = userData;
	
	b2BodyId bodyId = b2CreateBody(m_WorldId, &bd);

	b2Hull hull = b2ComputeHull(vertices, 4);
	b2Polygon polygon = b2MakePolygon(&hull, 0.0f);

	b2ShapeDef shapeDef = b2DefaultShapeDef();
	b2SurfaceMaterial material = b2DefaultSurfaceMaterial();
	shapeDef.density = density;
	shapeDef.material = material;
	material.friction = friction;
	material.restitution = restitution;

	b2CreatePolygonShape(bodyId, &shapeDef, &polygon);
	return bodyId;
}

b2BodyId PhysicsSystem::CreateCircle(float px, float py, float radius, bool isDynamic, bool isBullet, BodyUserData* userData,float density, float restitution, float friction)
{
	b2BodyDef bd = b2DefaultBodyDef();
	bd.position = { px / PPM, py / PPM };
	bd.type = isDynamic ? b2_dynamicBody : b2_staticBody;
	bd.isBullet = isBullet ? true : false;
	bd.userData = userData;

	b2BodyId bodyId = b2CreateBody(m_WorldId, &bd);

	b2Circle circle = { {0.f,0.f},radius / PPM };

	b2ShapeDef shapeDef = b2DefaultShapeDef();
	b2SurfaceMaterial material = b2DefaultSurfaceMaterial();
	shapeDef.density = density;
	shapeDef.enableContactEvents = true;
	material.friction = friction;
	material.restitution = restitution;
	shapeDef.material = material;
	shapeDef.material.friction = 0.3f;
	shapeDef.material.rollingResistance = 0.3f;

	b2CreateCircleShape(bodyId, &shapeDef, &circle);
	return bodyId;
}
