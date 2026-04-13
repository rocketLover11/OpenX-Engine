#include <iostream>
#include "engine/IRenderer.hxx"
#ifdef _WIN32
#include "engine/DX11Renderer.hxx"
#endif
#include "engine/GLRenderer.hxx"

#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
	IRenderer* renderer = nullptr;
	
#ifdef _WIN32
	if (argc > 1 && std::string(argv[1]) == "--use-gl") {
		std::cout << "Using OpenGL renderer..." << std::endl;
		renderer = new GLRenderer();
	} else {
		std::cout << "Using DirectX 11 renderer..." << std::endl;
		renderer = new DX11Renderer();
	}
#else
	std::cout << "Using OpenGL renderer..." << std::endl;
	GLRenderer* renderer = new GLRenderer();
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