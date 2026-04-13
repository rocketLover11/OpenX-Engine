#include "engine/DX11Renderer.hxx"
#include <iostream>

DX11Renderer::DX11Renderer() : m_hWnd(nullptr) {}

DX11Renderer::~DX11Renderer() {
	// ComPtr will automatically release resources
}

LRESULT CALLBACK DX11Renderer::WindowProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
	if (message == WM_DESTROY) {
		PostQuitMessage(0);
		return 0;
	}
	return DefWindowProc(hWnd, message, wParam, lParam);
}

bool DX11Renderer::Initialize(int w, int h, const char* title) {
	// Register window class
	WNDCLASSEX wc = { sizeof(WNDCLASSEX), CS_CLASSDC, WindowProc, 0L, 0L, GetModuleHandle(NULL), NULL, NULL, NULL, NULL, TEXT("OpenX_DX11"), NULL};
	RegisterClassEx(&wc);

	// Create window
	m_hWnd = CreateWindow(wc.lpszClassName, title, WS_OVERLAPPEDWINDOW, 100, 100, w, h, NULL, NULL, wc.hInstance, NULL);
	if (!m_hWnd) {
		std::cerr << "OpenX: Failed to create window!" << std::endl;
		return false;
	}

	ShowWindow(m_hWnd, SW_SHOWDEFAULT);

	// DX11 Swap chain description
	DXGI_SWAP_CHAIN_DESC sd = {};
	sd.BufferCount = 1;
	sd.BufferDesc.Width = w;
	sd.BufferDesc.Height = h;
	sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	sd.BufferDesc.RefreshRate.Numerator = 60;
	sd.BufferDesc.RefreshRate.Denominator = 1;
	sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	sd.OutputWindow = m_hWnd;
	sd.SampleDesc.Count = 1;
	sd.Windowed = TRUE;

	// Create device and swap chain
	HRESULT hr = D3D11CreateDeviceAndSwapChain(NULL, D3D_DRIVER_TYPE_HARDWARE, NULL, 0, NULL, 0, D3D11_SDK_VERSION, &sd, &m_swapChain, &m_device, NULL, &m_context);
	if (FAILED(hr)) {
		std::cerr << "OpenX: Failed to create D3D11 device and swap chain! HRESULT: " << std::hex << hr << std::dec << std::endl;
		return false;
	}

	// Create render target view
	ComPtr<ID3D11Texture2D> pBackBuffer;
	m_swapChain->GetBuffer(0, IID_PPV_ARGS(&pBackBuffer));
	m_device->CreateRenderTargetView(pBackBuffer.Get(), NULL, &m_renderTargetView);

	m_context->OMSetRenderTargets(1, m_renderTargetView.GetAddressOf(), NULL);

	// Setup viewport
	D3D11_VIEWPORT vp = { 0, 0, (float)w, (float)h, 0, 1 };
	m_context->RSSetViewports(1, &vp);

	return true;
}

bool DX11Renderer::ShouldClose() {
	MSG msg;
	while (PeekMessage(&msg, NULL, 0U, 0U, PM_REMOVE)) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
		if (msg.message == WM_QUIT) return true;
	}
	return false;
}

void DX11Renderer::BeginFrame() {
	// Clear the back buffer
	const float clearColor[] = { 1.0f, 0.0f, 0.0f, 1.0f };
	m_context->ClearRenderTargetView(m_renderTargetView.Get(), clearColor);
}

void DX11Renderer::EndFrame() {
	m_swapChain->Present(1, 0); // V-sync
}