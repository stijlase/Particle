#include "Engine.h"

Engine::Engine()
{
	int windowWidth = VideoMode::getDesktopMode().width / 2;
	int windowHeight = VideoMode::getDesktopMode().height / 2;
	m_Window.create(VideoMode(windowWidth, windowHeight), "Particle Engine");
}

void Engine::run()
{
	Clock clock;
	Time dt;

	cout << "Starting Particle unit tests..." << endl;
	Particle p(m_Window, 4, { (int)m_Window.getSize().x / 2, (int)m_Window.getSize().y / 2 });
	p.unitTests();
	cout << "Unit tests complete.  Starting engine..." << endl;

	// Main game loop
	while (m_Window.isOpen())
	{
		dt = clock.restart();
		input();
		update(dt.asSeconds());
		draw();
	}
}

void Engine::input()
{
	Event event;
	while (m_Window.pollEvent(event))
	{
		if (event.type == Event::Closed) m_Window.close();
		if (event.type == Event::KeyPressed &&event.key.code == Keyboard::Escape) m_Window.close();
		if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left)
			held = true;
		if (event.type == Event::MouseButtonReleased && event.mouseButton.button == Mouse::Left)
			held = false;
		if (event.type == Event::MouseMoved)
			setMouseLocation(Vector2i(event.mouseMove.x, event.mouseMove.y));
	}

	if (held)
	{
		int numPoints = rand() % 26 + 25;
		m_particles.push_back(Particle(m_Window, numPoints, m_mouseLocation));
	}
}

void Engine::update(float dtAsSeconds)
{
	int i = 0;
	while (i < m_particles.size())
	{
		if (m_particles[i].getTTL() > 0.0) 
		{
			m_particles[i].update(dtAsSeconds);
			i++;
		}

		else m_particles.erase(m_particles.begin() + i);
	}
}

void Engine::draw()
{
	m_Window.clear(Color::Black);
	for (const auto& particle : m_particles)
	{
		m_Window.draw(particle);
	}
	m_Window.display();
}

void Engine::setMouseLocation(Vector2i mouseCoords)
{
	m_mouseLocation = mouseCoords;
}