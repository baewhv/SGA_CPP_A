#include "framework.h"

CollisionScene::CollisionScene()
{
	player = new RectCollider(Vector2(200, 200));
	player->pos = Vector2(WIN_CENTER_X, WIN_CENTER_Y);
	player->is_active = true;

	obstackle = new RectCollider(Vector2(50, 400));
	obstackle->pos = Vector2(WIN_CENTER_X + 300, WIN_CENTER_Y);
	obstackle->is_active = true;

	cursor = new RectCollider(Vector2(50, 50));
	//cursor->pos = Vector2(WIN_CENTER_X, WIN_CENTER_Y);
	cursor->is_active = true;
}

CollisionScene::~CollisionScene()
{
	delete player;
	delete obstackle;
	delete cursor;
}

void CollisionScene::Update()
{
	cursor->pos = MouseManager::Get()->GetMousePos();
	player->WorldUpdate();
	obstackle->WorldUpdate();
	cursor->WorldUpdate();
}

void CollisionScene::Render()
{
	Vector2 pow = { 0,0 };
	if (cursor->isCollision(player, &pow))
	{
		if (pow.x > pow.y)
		{
			if (player->pos.y > cursor->pos.y)
				player->pos.y += pow.y;
			else
				player->pos.y -= pow.y;
		}
		else
		{
			if (player->pos.x > cursor->pos.x)
				player->pos.x += pow.x;
			else
				player->pos.x -= pow.x;
		}

		//if (pow.x != 0)
		//{
		//	if (player->pos.x < cursor->pos.x)
		//		player->pos.x -= cursor->Size().x - pow.x;
		//	else
		//		player->pos.x += cursor->Size().x - pow.x;
		//}
		//if (pow.y != 0)
		//{
		//	if (player->pos.y < cursor->pos.y)
		//		player->pos.y -= cursor->Size().y - pow.y;
		//	else
		//		player->pos.y += cursor->Size().x - pow.x;
		//}
		//if (player->pos.x < cursor->pos.x) //방향 측정은 맞는듯
		//	pow.x = -pow.x;
		//if (player->pos.y < cursor->pos.y)
		//	pow.y = -pow.y;
		//player->pos.x += cursor->Size().x - pow.x;
		//player->pos.y += cursor->Size().y - pow.y;

	}
	ImGui::Text("Pos X : %f, Y : %f", pow.x, pow.y);
	//Vector2 pow;
	//if (cursor->isCollision(player, &pow))
	//{
	//	player->pos -= pow;
	//}
	//else if (player->isRectCollision(obstackle))
	//{
	//	player->SetColor(1, 0, 0);
	//}
	//else
	//{
	//	player->SetColor(0, 1, 0);
	//}


	player->Render();
	obstackle->Render();
	cursor->Render();
}

void CollisionScene::PostRender()
{
	

	ImGui::SliderFloat("x", (float*)&player->pos.x, 0, WIN_WIDTH);
	ImGui::SameLine();
	ImGui::SliderFloat("y", (float*)&player->pos.y, 0, WIN_WIDTH);

	ImGui::SliderFloat("player's angle", (float*)&player->rot.z, -180, 180);
	ImGui::Text("Cursor Pos X : %f, Y : %f", cursor->pos.x, cursor->pos.y);
}
