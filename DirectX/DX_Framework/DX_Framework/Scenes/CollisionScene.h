#pragma once


class CollisionScene : public Scene
{
private:
	RectCollider* player;
	RectCollider* obstackle;
	RectCollider* cursor;

public:
	CollisionScene();
	~CollisionScene();

	// Scene을(를) 통해 상속됨
	void Update() override;

	void Render() override;

	void PostRender() override;
	


};