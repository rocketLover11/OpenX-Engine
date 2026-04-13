#include <iostream>
#ifdef _WIN32
#include "DX11Renderer.hxx"
#endif

#include <iostream>

int main() {
#ifdef _WIN32
	DX11Renderer* renderer = new DX11Renderer();
#endif

	std::cout << "Starting game..." << std::endl;

	if (!renderer->Initialize(1280, 720, "OpenX-Test")) {
		std::cerr << "OpenX: Failed to initialize renderer!" << std::endl;
		delete renderer;
		return -1;
	}

	while (!renderer->ShouldClose()) {
		renderer->BeginFrame();

		// Game Logic and Rendering would go here

		renderer->EndFrame();
	}

	std::cout << "Exiting game..." << std::endl;
	delete renderer;

	return 0;
}