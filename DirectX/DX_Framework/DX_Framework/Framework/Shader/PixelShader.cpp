#include "framework.h"

unordered_map<wstring, PixelShader*> PixelShader::shader_data;


PixelShader::PixelShader(LPCWSTR file_loc, DWORD flags)
{
    ID3DBlob* pixelBlob;
    D3DCompileFromFile(file_loc, nullptr, nullptr, "PS",
        "ps_5_0", flags, 0, &pixelBlob, nullptr);

    Device::Get()->GetDevice()->CreatePixelShader(pixelBlob->GetBufferPointer(),
        pixelBlob->GetBufferSize(), nullptr, &PS);

    pixelBlob->Release();
}

PixelShader::~PixelShader()
{
	Release();
}

PixelShader* PixelShader::GetInstance(wstring file_loc)
{
    if (shader_data.count(file_loc) > 0)
    {
        return shader_data[file_loc];
    }
    PixelShader* instance = new PixelShader(file_loc.c_str());

    shader_data[file_loc] = instance;
    //새로 추가.

    return instance;
}

void PixelShader::Delete()
{
}

void PixelShader::Release()
{
	PS->Release();
}

void PixelShader::Set()
{
    DVC->PSSetShader(PS, nullptr, 0);
}