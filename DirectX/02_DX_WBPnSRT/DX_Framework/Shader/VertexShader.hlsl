struct VertexInput
{
	float4 pos : POSITION;
	float4 color : COLOR;
};
struct PixelInput
{
	float4 position : SV_Position;
	float4 color : COLOR;
};
PixelInput VS(VertexInput input)
{
	PixelInput output;
	output.position = input.pos;
	output.color = input.color;
	
	return output;
}

float4 PS(PixelInput input) : SV_TARGET
{
	return input.color;
	// 입력받은 색상 데이터를 그대로 출력하는 처리만 함
	// 추가적인 설명은 다음 시간에 진행 예정
	
	// 원래대로라면 PixelInput을 통해 입력받은 데이터들을 통해서
	// 어떤 색으로 처리할 것인지를 연산하고 그 결과를 리턴해야 함
	// 그리고 이 PixelInput에는 색상만 지정된 것이 아닌, 입력받은 정점의 위치까지 같이 기록되어 있음
	// 나중에는 이 위치를 가지고 특정 위치에 있는 정점이면 색을 변화시키는 필터 기능도 만들어볼 예정
	// 이런 필터 기능은 한 달 정도 지나서 만들어볼 것이고
	// 지금 당장은 입력받은 색을 출력시키는 데만 집중할 예정
}
