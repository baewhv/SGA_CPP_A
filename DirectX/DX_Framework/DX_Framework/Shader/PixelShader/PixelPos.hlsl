cbuffer Color : register(b0)
{
    float4 color;
}
// VS측과 마찬가지로 색상버퍼를 0번 슬롯으로 받아들이도록 설정

struct PixelInput
{
    float4 position : SV_Position;
};

float4 PS(PixelInput input) : SV_TARGET
{
    return color;
}