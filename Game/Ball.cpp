#include"Ball.h"

void Ball::Init(PhysicsSystem& phys, SDL_Renderer& renderer, TextureHandler& tex_handler, int ballNumber,float px, float py, float radius, bool isBullet)
{
	//Load texture
	m_Tex = tex_handler.LoadTexture(renderer, "Assets/Textures/" + m_BallTexAddresses[ballNumber]);

	//Set initial position
	m_Dst.x = px;
	m_Dst.y = py;
	//Create ball body
	BodyUserData* data = new BodyUserData{ BODY_BALL,this };
	m_BodyId = phys.CreateCircle(px, py, radius, true , isBullet, data);
	if (!b2Body_IsValid(m_BodyId)) return;
	
	b2Body_SetBullet(m_BodyId, isBullet);
	b2Body_SetLinearDamping(m_BodyId, 0.55f);
	b2Body_SetAngularDamping(m_BodyId, 0.55f);

	//Set Dimensions
	m_Dst.w = m_Dst.h = radius * 2.f;
	m_CenterPoint = { m_Dst.w / 2,m_Dst.h / 2 };
	m_Radius = radius;
}

//void Ball::CreateBody(PhysicsSystem& phys, float px, float py, float radius, bool isBullet)
//{
//	m_BodyId = phys.CreateCircle(px, py, radius, true, isBullet);
//	if (!b2Body_IsValid(m_BodyId)) return;
//
//	b2Body_SetBullet(m_BodyId, true);
//	b2Body_SetFixedRotation(m_BodyId, true);
//	b2Body_SetLinearDamping(m_BodyId, 0.55f);
//}

void Ball::Reset(float px, float py)
{
	//...
	if (!b2Body_IsValid(m_BodyId)) return;

	b2Body_SetTransform(m_BodyId,{ px / PPM, py / PPM },{0.f,0.f});
	b2Body_SetLinearVelocity(m_BodyId, { 0.0f, 0.0f });
}

void Ball::SetDir(int dir_x, int dir_y)
{
	m_Dir.x = dir_x;
	m_Dir.y = dir_y;
}

void Ball::SetRatio(double cos, double sin)
{
	m_Ratio.x = static_cast<float>(cos);
	m_Ratio.y = static_cast<float>(sin);
}

void Ball::SetAmplitude(float amplitude)
{
	m_Amplitude.x = amplitude;
	m_Amplitude.y = amplitude;
}

void Ball::SetVel()
{
	m_LaunchVel.x = m_Dir.x * m_Ratio.x * m_Amplitude.x / PPM;
	m_LaunchVel.y = m_Dir.y * m_Ratio.y * m_Amplitude.y / PPM;
}

void Ball::SetPosX(float px)
{
	m_Dst.x = px;
}

void Ball::SetPosY(float py)
{
	m_Dst.y = py;
}

void Ball::SetDst(float px, float py)
{
	if (px != 0.0f)
	{
		m_Dst.x = px;
	}
	if (py != 0.0f)
	{
		m_Dst.y = py;
	}
}

void Ball::SetShadowHeight(float h)
{
	m_Dst_Shadow = { m_Dst.x,m_Dst.y,m_Dst.w,h };
}

void Ball::SetShadowAngle(float angle)
{
	m_Angle_Shadow = angle;
}

void Ball::Launch(b2Vec2 contact_offset)
{
	if (!b2Body_IsValid(m_BodyId)) return;

	//b2Body_SetLinearVelocity(m_BodyId, { m_LaunchVel.x, m_LaunchVel.y });
	/*b2Vec2 contact_real = { contact_point.x / PPM,contact_point.y / PPM };*/
	b2Vec2 center = b2Body_GetWorldCenterOfMass(m_BodyId);
	//b2Vec2 contact_offset_world = { contact_offset.x * m_Radius / PPM,contact_offset.y * m_Radius / PPM };
	b2Vec2 contact_offset_adjusted{ 0,0 };
	if (m_Dir.x == 1)
	{
		contact_offset_adjusted.x = contact_offset.y;
		contact_offset_adjusted.y = -contact_offset.x;
	}
	if (m_Dir.x == -1)
	{
		contact_offset_adjusted.x = -contact_offset.y;
		contact_offset_adjusted.y = contact_offset.x;
	}
	/*else contact_offset_adjusted = contact_offset;*/
	b2Vec2 contact_offset_world = { contact_offset_adjusted.x / PPM,contact_offset_adjusted.y / PPM };
	//b2Vec2 contact_test = { center.x - contact_offset.x / PPM , center.y - contact_offset.y / PPM };
	b2Vec2 contact_test = center + contact_offset_world;
	/*std::cout << "Center point: " << center.x << " , " << center.y << std::endl;
	std::cout << "Contact offset: " << contact_offset.x << " , " << contact_offset.y << std::endl;
	std::cout << "Contact offset adjusted: " << contact_offset_adjusted.x << " , " << contact_offset_adjusted.y << std::endl;
	std::cout << "Contact offset world: " << contact_offset_world.x << " , " << contact_offset_world.y << std::endl;
	std::cout << "Contact point: " << contact_test.x << " , " << contact_test.y << std::endl;*/
	std::cout << "Launch vector: x= " << m_Ratio.x * m_Dir.x << " , y= " << m_Ratio.y * m_Dir.y<< std::endl;
	std::cout << "Launch vector angular displacement: " << atan2(m_Ratio.x * m_Dir.x, m_Ratio.y * m_Dir.y) * 180.f / 3.1416 << std::endl;

	b2Body_ApplyLinearImpulse(m_BodyId, m_LaunchVel * 3.0f, contact_test, true);
	float angular_velocity = b2Body_GetAngularVelocity(m_BodyId);
}

void Ball::Update()
{
	if (!b2Body_IsValid(m_BodyId)) return;

	b2Vec2 pos = b2Body_GetPosition(m_BodyId);

	m_Dst.x = pos.x * PPM - m_Dst.w / 2.f;
	m_Dst.y = pos.y * PPM - m_Dst.h / 2.f;

}

void Ball::DestroyBody()
{
	if (b2Body_IsValid(m_BodyId))
	{
		b2DestroyBody(m_BodyId);
		m_BodyId = b2_nullBodyId;
	}
}

void Ball::DisableBody(float px, float py)
{
	b2Body_SetAwake(m_BodyId, false);
	b2Body_SetLinearVelocity(m_BodyId, { 0.0f,0.0f });
	//Places the disabled body to given coordinates
	b2Body_SetTransform(m_BodyId, { px / PPM,py / PPM }, b2MakeRot(0.f));
}

void Ball::EnableBody(float px, float py)
{
	b2Body_SetAwake(m_BodyId, true);
	b2Body_SetTransform(m_BodyId, { px / PPM,py / PPM }, b2MakeRot(0.f));
}

void Ball::ShutDown()
{
	if (b2Body_IsValid(m_BodyId))
	{
		b2DestroyBody(m_BodyId);
		m_BodyId = b2_nullBodyId;
	}
}

