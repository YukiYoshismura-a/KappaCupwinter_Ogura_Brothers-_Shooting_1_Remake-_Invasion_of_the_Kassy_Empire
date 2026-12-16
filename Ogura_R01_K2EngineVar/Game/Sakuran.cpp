#include"stdafx.h"
#include "Sakuran.h"
#include "Noruto.h"
#include "socreUI.h"
#include "Norutodan.h"
#include "gameover.h"

Sakuran::Sakuran()
{
	m_modelRender.Init("Assets/modelData/enemy/sakuran.tkm");

	Sa_HP = 20;
	m_attacktimer = 0.0f;
	m_damageStopTime = 0.0f;
	m_isSideMove = false;

	float x = (float)(rand() % 446 - 223);
	m_pos = Vector3{ x, 20.0f, 180.0f };
	m_modelRender.SetPosition(m_pos);

	Quaternion rot;
	rot.SetRotationDegY(180.0f);
	m_modelRender.SetRotation(rot);

	m_modelRender.Update();
}

Sakuran::~Sakuran()
{
}

void Sakuran::Init(float minX, float maxX)
{
	m_isSideMove = false;

	float range = maxX - minX;
	float x = minX + (float)(rand() % (int)(range + 1));

	m_pos = Vector3{ x, 20.0f, 180.0f };
	m_modelRender.SetPosition(m_pos);
	m_modelRender.Update();
}

void Sakuran::InitSideMove(float minZ, float maxZ)
{
	m_isSideMove = true;

	float range = maxZ - minZ;
	float z = minZ + (float)(rand() % (int)(range + 1));

	// ScratchのY軸 ＝ K2EngineLowのZ軸
	m_pos = Vector3{ 320.0f, 20.0f, z };
	m_modelRender.SetPosition(m_pos);
	m_modelRender.Update();
}

void Sakuran::Update()
{
	if (FindGO<gameover>("gameover") != nullptr)
	{
		DeleteGO(this);
		return;
	}

	float deltaTime = g_gameTime->GetFrameDeltaTime();

	if (m_attacktimer > 0.0f)
	{
		m_attacktimer -= deltaTime;
	}

	if (m_damageStopTime > 0.0f)
	{
		m_damageStopTime -= deltaTime;
	}
	else
	{
		Move();
	}

	Noruto* player = FindGO<Noruto>("Noruto");
	if (player != nullptr)
	{
		Vector3 playerPos = player->GetPosition();
		Vector3 diff = m_pos - playerPos;
		float distance = diff.Length();

		if (distance < 30.0f)
		{
			if (m_attacktimer <= 0.0f)
			{
				player->Damage(10);
				m_attacktimer = 1.0f;
			}
			Damage(6);
		}
	}

	bool isOutOfBounds = m_isSideMove ? (m_pos.x < -320.0f) : (m_pos.z < -173.0f);
	if (Sa_HP < 1 || isOutOfBounds)
	{
		socreUI* ui = FindGO<socreUI>("socreUI");
		if (ui != nullptr)
		{
			ui->AddScore(plasPoint);
		}
		DeleteGO(this);
		return;
	}

	m_modelRender.Update();
}

void Sakuran::Move()
{
	float deltaTime = g_gameTime->GetFrameDeltaTime();

	if (m_isSideMove)
	{
		float sideSpeed = 120.0f;
		m_pos.x -= sideSpeed * deltaTime;
	}
	else
	{
		float fallSpeed = 80.0f;
		m_pos.z -= fallSpeed * deltaTime;
	}

	m_modelRender.SetPosition(m_pos);

	Quaternion rot;
	rot.SetRotationDegY(180.0f);
	m_modelRender.SetRotation(rot);
}

void Sakuran::Damage(int pow)
{
	if (m_damageStopTime > 0.0f)
	{
		return;
	}

	Sa_HP -= pow;
	m_damageStopTime = 0.2f;
}

void Sakuran::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}