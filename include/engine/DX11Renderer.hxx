#pragma once
#include "IRenderer.hxx"
#include <Windows.h>
#include <d3d11.h>
#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

class DX11Renderer : public IRenderer {
public:
	DX11Renderer();
	virtual ~DX11Renderer();

	bool Initialize(int w, int h, const char* title) override;
	void BeginFrame() override;
	void EndFrame() override;
	bool ShouldClose() override;

private:
	HWND m_hWnd;
	static LRESULT CALLBACK WindowProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

	ComPtr<ID3D11Device> m_device;
	ComPtr<ID3D11DeviceContext> m_context;
	ComPtr<IDXGISwapChain> m_swapChain;
	ComPtr<ID3D11RenderTargetView> m_renderTargetView;
};