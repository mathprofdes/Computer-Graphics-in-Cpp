#include "GraphicsEngine.h"

/**
\file GraphicsEngine.cpp
\brief Main graphics driver for the program.

This class extends sf::RenderWindow.

\author    Don Spickler
\version   1.1
\date      Written: 1/9/2016  <BR> Revised: 1/20/2016

*/

/**
\brief Constructor

\param title --- Title to be placed in the titlebar of the graphics window.
\param MajorVer --- The OpenGL major version that is requested.
\param MinorVer --- The OpenGL minor version that is requested.
\param width --- The width (in pixels) of the graphics window.
\param height --- The height (in pixels) of the graphics window.

Creates rendering window, loads the shaders, and sets some initial data settings.

*/

GraphicsEngine::GraphicsEngine(std::string title, GLint MajorVer, GLint MinorVer, int width, int height) :
    sf::RenderWindow(sf::VideoMode(width, height), title, sf::Style::Default,
                     sf::ContextSettings(24, 8, 4, MajorVer, MinorVer, sf::ContextSettings::Core))
{
    srand(clock());
    LaserClock.restart();
    ShieldClock.restart();
    GameClock.restart();
    MinAsteroids = 10;
    Score = 0;

    // Setup the text display objects.
    ttftr.loadFont("fonts/times.ttf");
    ttftr.setFontSize(26);
    ttftr.setColor(1, 1, 1, 1);
    ttftr.setScreenSize(getSize().x, getSize().y);

    ttftr2.loadFont("fonts/arial.ttf");
    ttftr2.setFontSize(24);
    ttftr2.setColor(1, 1, 1, 1);
    ttftr2.setScreenSize(getSize().x, getSize().y);

    setActive();
    glClearColor(0, 0, 0, 1);

    // Create and load shaders.
    std::string vertShade =
        "#version 330 core\n"
        "layout(location = 0) in vec4 position;\n"
        "layout(location = 1) in vec4 icolor;\n"
        "out vec4 color;\n"
        "uniform mat4 Projection;\n"
        "void main()\n"
        "{\n"
        "    color = icolor;\n"
        "    gl_Position = Projection*position;\n"
        "}\n";

    std::string fragShade =
        "#version 330 core\n"
        "in  vec4 color;\n"
        "out vec4 fColor;\n"
        "void main()\n"
        "{\n"
        "    fColor = color;\n"
        "}\n";

    program = LoadShadersFromMemory(vertShade, fragShade);

    if (!program)
    {
        std::cerr << "Could not load Shader programs." << std::endl;
        exit(EXIT_FAILURE);
    }

    // Turn on the shader.
    glUseProgram(program);

    // Find the location of the projection matrix.
    projLoc = glGetUniformLocation(program, "Projection");
    setProjectionMatrix();
    sscount = 1;

    // Set Framerate
    setVerticalSyncEnabled(false);
    setFramerateLimit(200);

    // Load game start data.
    PlayingGame = GL_FALSE;
    GameOver = GL_FALSE;
    SoundMuted = GL_FALSE;
    soundVol = 25;

    //  Load sounds.
    bool loaded = LaserBuffer.loadFromFile("sounds/Laser.wav");
    if (!loaded)
        std::cout << "Laser.wav not loaded." << std::endl;
    LaserSound.setBuffer(LaserBuffer);
    LaserSound.setVolume(soundVol);

    loaded = BoomBuffer.loadFromFile("sounds/Boom.wav");
    if (!loaded)
        std::cout << "Boom.wav not loaded." << std::endl;
    BoomSound.setBuffer(BoomBuffer);
    BoomSound.setVolume(soundVol);
}

/**
\brief Destructor

Currently empty, no allocated memory to clear.

*/

GraphicsEngine::~GraphicsEngine() {}

/**
\brief Adds an asteroid to the game play.

The structure of the program stores all asteroids in an array, so this method
simply searches for an open position in the asteroids array and if found, loads
in the attributes for the asteroid.  If there are no open spots in the array the
method will not load in any new asteroid.

\param x --- X position of the center of the asteroid.

\param y --- Y position of the center of the asteroid.

\param sz --- The size of the asteroid.

\param fromHit --- Boolean that determines if the asteroid is to be generated from
a laser hit or if it is a new asteroid.  Asteroids generated from a laser hit start
at the position of the hit, whereas those that are new are started on the edge
of the game window.

*/

void GraphicsEngine::AddAsteroid(GLfloat x, GLfloat y, GLfloat sz, GLboolean fromHit)
{
    //  Find open position.
    int pos = 0;
    while (Asteroids[pos].isInPlay() && pos < MAX_ASTERIODS)
        pos++;

    if (pos >= MAX_ASTERIODS)
        return;

    //  Set attributes
    float AsteroidSpeedIncrease = GameClock.getElapsedTime().asSeconds()/30.0;

    GLfloat movespeed = frand(10 + AsteroidSpeedIncrease, 20 + AsteroidSpeedIncrease);
    GLfloat rotatespeed = frand(-360, 360);
    glm::vec2 position(frand(-100, 100), frand(-100,100));

    if (fromHit)
    {
        position.x = x;
        position.y = y;
    }
    else
    {
        GLint side = rand(0, 3);
        if (side == 0)
            position.x = ScreenBounds[0] - 0.9*sz;
        else if (side == 1)
            position.x = ScreenBounds[1] + 0.9*sz;
        else if (side == 2)
            position.y = ScreenBounds[2] - 0.9*sz;
        else if (side == 3)
            position.y = ScreenBounds[3] + 0.9*sz;
    }

    glm::vec2 direction(cos(frand()*2*PI), sin(frand()*2*PI));

    //  Load attribute information into open asteroid object.
    Asteroids[pos].LoadAsteroidInfo(GameClock.getElapsedTime(), movespeed, rotatespeed, sz, position, direction, 1, 1, 1, GL_TRUE);
}

/**
\brief Adds a blast to the game play.

The structure of the program stores all blasts in an array, so this method
simply searches for an open position in the blasts array and if found, loads
in the attributes for the blast.  If there are no open spots in the array the
method will not load in any new blast.

\param p --- glm::vec2 type holding the coordinates of the center of the blast.

\param sz --- The size of the blast.

*/

void GraphicsEngine::AddBlast(glm::vec2 p, GLfloat sz)
{
    if (!SoundMuted)
        BoomSound.play();

    int pos = 0;
    while (Blasts[pos].isInPlay() && pos < MAX_BLASTS)
        pos++;

    if (pos >= MAX_BLASTS)
        return;

    Blasts[pos].LoadBlastInfo(p, sz, GameClock.getElapsedTime(), GL_TRUE);
}

/**
\brief Adds a laser fire to the game play.

The structure of the program stores all laser fires in an array, so this method
simply searches for an open position in the laser fire array and if found, loads
in the attributes for the laser fire.  If there are no open spots in the array the
method will not load in any new laser fires.

The attributes of the laser fire can be easily obtained from the attributes of the
ship, so no parameters are necessary.

*/

void GraphicsEngine::FireLaser()
{
    if (LaserClock.getElapsedTime().asSeconds() < 0.1)
        return;

    int pos = 0;
    while (Lasers[pos].isInPlay() && pos < MAX_LASERS)
        pos++;

    if (pos >= MAX_LASERS)
        return;

    if (!SoundMuted)
        LaserSound.play();

    GLfloat rad = Ship.getRadius();
    GLfloat rot = Ship.getRotation();

    Lasers[pos].LoadLaserInfo(glm::vec2(rad*cos(rot*deg), rad*sin(rot*deg)),
                              glm::vec2(rad*cos(rot*deg), rad*sin(rot*deg)),
                              20, GameClock.getElapsedTime(), 1, 1, 1, GL_TRUE);

    LaserClock.restart();
}

/**
\brief Updates all of the attributes of the game.

- Adds in large asteroids if more need to be loaded.
- Updates positions and states of the asteroids, lasers, and blasts.


*/

void GraphicsEngine::UpdateGame()
{
    MinAsteroids = 10 + (int)(GameClock.getElapsedTime().asSeconds()/30.0);

    //  Count large asteroids and add in more if below the MinAsteroids value.
    int count = 0;
    for (int i = 0; i < MAX_ASTERIODS; i++)
        if (Asteroids[i].isInPlay() && Asteroids[i].getSize() > 7)
            count++;

    for (int i = 0; i < MinAsteroids - count; i++)
        AddAsteroid(0, 0, 8, GL_FALSE);

    //  Update positions of objects.
    for (int i = 0; i < MAX_ASTERIODS; i++)
        Asteroids[i].UpdatePosition(GameClock.getElapsedTime());

    for (int i = 0; i < MAX_LASERS; i++)
        Lasers[i].UpdatePosition(GameClock.getElapsedTime());

    for (int i = 0; i < MAX_BLASTS; i++)
        Blasts[i].UpdateBlast(GameClock.getElapsedTime());

    //  If an asteroid moves out of the screen remove it from game play.
    for (int i = 0; i < MAX_ASTERIODS; i++)
    {
        if (Asteroids[i].isInPlay())
        {
            glm::vec2 p = Asteroids[i].getPosition();
            GLfloat sz = 2*Asteroids[i].getSize();
            if (p.x < ScreenBounds[0] - sz
                    || p.x > ScreenBounds[1] + sz
                    || p.y < ScreenBounds[2] - sz
                    || p.y > ScreenBounds[3] + sz)
                Asteroids[i].setInPlayOff();
        }
    }

    //  If a laser moves out of the screen remove it from game play.
    for (int i = 0; i < MAX_LASERS; i++)
    {
        if (Lasers[i].isInPlay())
        {
            glm::vec2 p = Lasers[i].getPosition();
            if (p.x < ScreenBounds[0]
                    || p.x > ScreenBounds[1]
                    || p.y < ScreenBounds[2]
                    || p.y > ScreenBounds[3])
                Lasers[i].setInPlayOff();
        }
    }

    //  Check for collisions between lasers and asteroids.  If there is a collision
    //  break a large asteroid into smaller asteroids, and if a small asteroid remove
    //  it from game play.  This will also update the score accordingly.
    for (int i = 0; i < MAX_ASTERIODS; i++)
        for (int j = 0; j < MAX_LASERS; j++)
        {
            if (Asteroids[i].isInPlay() && Lasers[j].isInPlay())
            {
                glm::vec2 Ap = Asteroids[i].getPosition();
                GLfloat sz = Asteroids[i].getSize();
                glm::vec2 Lp = Lasers[j].getPosition();

                if (glm::distance(Ap, Lp) < sz)
                {
                    Lasers[j].setInPlayOff();
                    Asteroids[i].setInPlayOff();
                    if (sz > 7)
                    {
                        Score += 20;
                        GLint numnew = rand(2, 4);
                        for (int i = 0; i < numnew; i++)
                            AddAsteroid(Ap.x, Ap.y, 4, GL_TRUE);
                    }
                    else
                    {
                        Score += 50;
                    }

                    AddBlast(Ap, sz);
                }
            }
        }

    GLfloat shipsize = Ship.getRadius();
    glm::vec2 Sp = Ship.getPosition();

    //  Check for collisions between the ship and asteroids.  If there is a collision
    //  remove the asteroid from game play and update the shield level accordingly.
    //  Also, it will check the shield level to determine if the game has ended.
    for (int i = 0; i < MAX_ASTERIODS; i++)
    {
        if (Asteroids[i].isInPlay())
        {
            glm::vec2 Ap = Asteroids[i].getPosition();
            GLfloat sz = Asteroids[i].getSize();

            if (glm::distance(Ap, Sp) < sz + shipsize)
            {
                Asteroids[i].setInPlayOff();
                AddBlast(Ap, sz);

                if (sz < 7)
                    Ship.addToShieldStrength(-10);
                else
                    Ship.addToShieldStrength(-15);

                ShieldClock.restart();

                if (Ship.getShieldStrength() < 0)
                {
                    GameOver = GL_TRUE;
                    PlayingGame = GL_FALSE;
                }
            }
        }
    }

    //  This checks the amount of time between the ship getting hit.  For each
    //  5 second interval the ship goes unhit we add one shield percentage to the
    //  shield value.
    GLfloat shieldtime = ShieldClock.getElapsedTime().asSeconds();
    if (shieldtime > 5)
    {
        ShieldClock.restart();
        Ship.addToShieldStrength(1);
        if (Ship.getShieldStrength() > 100)
            Ship.setShieldStrength(100);
    }
}

/**
\brief The function responsible for drawing to the OpenGL frame buffer.

-  At the beginning it will display the title screen.
-  When a game is ended, it will display Game Over along with the final score.
-  When a game is in progress, it displays the objects of the game along with
the score, shield value, and game time.

*/

void GraphicsEngine::display()
{
    if (GameOver)
    {
        glClearColor(0, 0, 0, 1);

        glClear(GL_COLOR_BUFFER_BIT);

        int ftsz = 200;
        ttftr.setColor(1, 1, 1, 1);
        ttftr.setFontSize(ftsz);

        while (ttftr.textWidth("Game Over") > getSize().x * 0.9)
            ttftr.setFontSize(--ftsz);

        int x = (getSize().x - ttftr.textWidth("Game Over"))/2;
        int y = (getSize().y)/2;

        if (x < 1)
            x = 1;
        if (y < 1)
            y = 1;

        ttftr.draw("Game Over", x, y);

        ttftr2.setFontSize(24);
        ttftr2.setColor(1, 1, 1, 1);

        x = (getSize().x - ttftr2.textWidth("Press S to start a new game."))/2;

        if (x < 1)
            x = 1;

        ttftr2.draw("Press S to start a new game.", x, 10);

        char scoretext[100];
        sprintf(scoretext, "Final Score: %d", Score);
        ttftr2.setFontSize(36);

        x = (getSize().x - ttftr2.textWidth(scoretext))/2;
        y = getSize().y - 40;

        if (x < 1)
            x = 1;
        if (y < 1)
            y = 1;

        ttftr2.draw(scoretext, x, y);
    }
    else if (!PlayingGame)
    {
        glClearColor(0, 0, 0, 1);

        glClear(GL_COLOR_BUFFER_BIT);

        int ftsz = 200;
        ttftr.setColor(1, 1, 1, 1);
        ttftr.setFontSize(ftsz);

        while (ttftr.textWidth("Asteroids-ish") > getSize().x * 0.9)
            ttftr.setFontSize(--ftsz);

        int x = (getSize().x - ttftr.textWidth("Asteroids-ish"))/2;
        int y = (getSize().y)/2;

        if (x < 1)
            x = 1;
        if (y < 1)
            y = 1;

        ttftr.draw("Asteroids-ish", x, y);

        ttftr2.setFontSize(24);
        x = (getSize().x - ttftr2.textWidth("Press S to start a new game."))/2;

        if (x < 1)
            x = 1;

        ttftr2.setColor(1, 1, 1, 1);
        ttftr2.draw("Press S to start a new game.", x, 10);
    }
    else
    {
        glUseProgram(program);
        glClearColor(0, 0, 0, 1);

        UpdateGame();

        // Clear the screen (Frame Buffer)
        glClear(GL_COLOR_BUFFER_BIT);

        for (int i = 0; i < MAX_ASTERIODS; i++)
            Asteroids[i].draw();

        for (int i = 0; i < MAX_LASERS; i++)
            Lasers[i].draw();

        for (int i = 0; i < MAX_BLASTS; i++)
            Blasts[i].draw();

        Ship.draw();

        char timetext[100];
        sprintf(timetext, "Time: %.2f", GameClock.getElapsedTime().asSeconds());

        ttftr2.setColor(1, 1, 1, 1);
        ttftr2.setFontSize(18);

        int y = getSize().y - 26;

        if (y < 1)
            y = 1;

        ttftr2.draw(timetext, 20, y);

        char scoretext[100];
        sprintf(scoretext, "Score: %d", Score);

        ttftr2.draw(scoretext, 20, 10);

        std::string perstr = "%";
        char shieldtext[100];
        sprintf(shieldtext, "Shields: %d%s", (int)Ship.getShieldStrength(), perstr.c_str());

        int wdth = ttftr2.textWidth("Shields: 100%");
        int x = getSize().x - wdth - 20;

        if (x < 1)
            x = 1;

        ttftr2.draw(shieldtext, x, 10);

    }

    sf::RenderWindow::display();
    printOpenGLErrors();
}

/**
\brief Returns a pointer to the ship object.

\return A pointer to the ship object.

*/

SpaceShip* GraphicsEngine::getShip()
{
    return &Ship;
}

/**
\brief Saves a screenshot of the current display to a file, ScreenShot###.png.

*/

void GraphicsEngine::screenshot()
{
    char ssfilename[100];
    sprintf(ssfilename, "ScreenShot%d.png", sscount);
    sf::Vector2u windowSize = getSize();
    sf::Texture texture;
    texture.create(windowSize.x, windowSize.y);
    texture.update(*this);
    sf::Image img = texture.copyToImage();
    img.saveToFile(ssfilename);
    sscount++;
}

/**
\brief Handles the resizing events of the window.

*/

void GraphicsEngine::resize()
{
    glViewport(0, 0, getSize().x, getSize().y);
    setProjectionMatrix();
    ttftr.setScreenSize(getSize().x, getSize().y);
    ttftr2.setScreenSize(getSize().x, getSize().y);
}

/**
\brief Sets the size of the rendering window.

\param width --- the width in pixels of the new size.

\param height --- the height in pixels of the new size.

*/

void GraphicsEngine::setSize(unsigned int width, unsigned int height)
{
    sf::RenderWindow::setSize(sf::Vector2u(width, height));
}

/**
\brief Returns the current game time.

\return sf::Time object holding the current game time.

*/

sf::Time GraphicsEngine::getGameTime()
{
    return GameClock.getElapsedTime();
}

/**
\brief Calculates the aspect ratio projection matrix for the current screen size
and loads it into the shader.

The later portion of the method calculates the "screen coordinates" and displays
them along with the projection matrix to the console window.

*/

void GraphicsEngine::setProjectionMatrix()
{
    glUseProgram(program);

    glm::mat4 ProjectionMatrix = glm::mat4(1.0);
    GLfloat MaxCoord = 100;

    if (getSize().x > getSize().y)
    {
        GLfloat aspratio = (GLfloat)getSize().x / getSize().y;
        ProjectionMatrix = glm::ortho(-MaxCoord*aspratio, MaxCoord*aspratio, -MaxCoord, MaxCoord);
    }
    else
    {
        GLfloat aspratio = (GLfloat)getSize().y / getSize().x;
        ProjectionMatrix = glm::ortho(-MaxCoord, MaxCoord, -MaxCoord*aspratio, MaxCoord*aspratio);
    }

    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(ProjectionMatrix));

    glm::mat4 inv = glm::inverse(ProjectionMatrix);
    glm::vec4 preImage = inv * glm::vec4(-1, 0, 0, 1);
    ScreenBounds[0] = preImage.x;
    preImage = inv * glm::vec4(1, 0, 0, 1);
    ScreenBounds[1] = preImage.x;
    preImage = inv * glm::vec4(0, -1, 0, 1);
    ScreenBounds[2] = preImage.y;
    preImage = inv * glm::vec4(0, 1, 0, 1);
    ScreenBounds[3] = preImage.y;
}

/**
\brief Returns true if a game is in progress and false otherwise.

\return GLboolean: true if a game is in progress and false otherwise.

*/

GLboolean GraphicsEngine::gameInProgress()
{
    return PlayingGame;
}

/**
\brief Increases or decreases the volume of the sounds.

\param a --- Amount of increase (+) or decrease (-) of the volume.

*/

void GraphicsEngine::addToVolume(int a)
{
    soundVol += a;

    if (soundVol > 100)
        soundVol = 100;

    if (soundVol < 0)
        soundVol = 0;

    LaserSound.setVolume(soundVol);
    BoomSound.setVolume(soundVol);
}

/**
\brief Toggles the sound being muted.

*/

void GraphicsEngine::toggleMute()
{
    SoundMuted = !SoundMuted;
}

/**
\brief Resets the program for the start of a new game.

*/

void GraphicsEngine::StartNewGame()
{
    if (PlayingGame)
        return;

    for (int i = 0; i < MAX_ASTERIODS; i++)
        Asteroids[i].setInPlayOff();

    for (int i = 0; i < MAX_LASERS; i++)
        Lasers[i].setInPlayOff();

    for (int i = 0; i < MAX_BLASTS; i++)
        Blasts[i].setInPlayOff();

    Score = 0;
    Ship.setShieldStrength(100);
    GameClock.restart();
    LaserClock.restart();
    ShieldClock.restart();
    Ship.ResetShipClock();

    PlayingGame = GL_TRUE;
    GameOver = GL_FALSE;
}

/**
\brief Prints all OpenGL errors to stderr.

*/

void GraphicsEngine::printOpenGLErrors()
{
    GLenum errCode;
    const GLubyte *errString;

    while ((errCode = glGetError()) != GL_NO_ERROR)
    {
        errString = gluErrorString(errCode);
        fprintf(stderr, "OpenGL Error: %s\n", errString);
    }
}
