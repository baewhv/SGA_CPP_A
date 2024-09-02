#include "framework.h"
#include "Background.h"

Background::Background(wstring file_loc,
	Vector2 pos, Vector2 size,
	Vector2 scale, float angle)
	:Transform(pos, scale, angle)
{
	BG[0] = new NewUV(file_loc, Vector2(0, 0), scale, angle, new RectUV(size, Vector2(0, 0), Vector2(1, 1)));
	BG[1] = new NewUV(file_loc, Vector2(size.x, 0), scale, angle, new RectUV(size, Vector2(0, 0), Vector2(1, 1)));
	BG[0]->SetParent(GetWorld());
	BG[1]->SetParent(GetWorld());

	//ScratchImage img;
	//LoadFromWICFile(file_loc.c_str(), WIC_FLAGS_NONE, nullptr, img);
	//CreateShaderResourceView(DEVICE, img.GetImages(), img.GetImageCount(), img.GetMetadata(), &srv);
}

Background::~Background()
{
	for (auto b : BG)
	{
		delete b;
	}
}

void Background::Update()
{
	for (auto b : BG)
	{
		b->pos.x -= 2.0f;
		if (b->pos.x < -WIN_WIDTH)
			b->pos.x += WIN_WIDTH * 2;
		b->Update(GetWorld());
	}
	WorldUpdate();
}

void Background::Render()
{
	BG[0]->Render();
	BG[1]->Render();

	ImGui::SliderFloat2("bg[0]", (float*)&(BG[0]->pos), -WIN_WIDTH, WIN_WIDTH * 2);
	ImGui::SliderFloat2("bg[1]", (float*)&(BG[1]->pos), -WIN_WIDTH, WIN_WIDTH * 2);
}
