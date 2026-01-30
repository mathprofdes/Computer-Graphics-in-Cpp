#include "GraphicsEngine.h"

/**
    \file GraphicsEngine.cpp
    \brief Main graphics driver for the program.

    This class extends sf::RenderWindow.

    \author    Don Spickler
    \version   1.2
    \date      4/7/2019

*/

/**
    \brief Constructor

    \param title --- Title to be placed in the titlebar of the graphics window.
    \param MajorVer --- The OpenGL major version that is requested.
    \param MinorVer --- The OpenGL minor version that is requested.
    \param width --- The width (in pixels) of the graphics window.
    \param height --- The height (in pixels) of the graphics window.

    Creates rendering window, loads the shaders, and sets some initial data
   settings.

*/

GraphicsEngine::GraphicsEngine(std::string title, GLint MajorVer,
                               GLint MinorVer, int width, int height)
    : sf::RenderWindow(sf::VideoMode(width, height), title, sf::Style::Default,
                       sf::ContextSettings(24, 8, 4, MajorVer, MinorVer,
                                           sf::ContextSettings::Core)) {
  glClearColor(0, 0, 0, 1);

  // Set the seed of the random number generator to the clock value.
  srand(clock());

  mode = GL_FILL;
  minScale = 0.00000000001;
  maxMaxiter = 10000;
  boarderPer = 0.25;
  center.x = 0;
  center.y = 0;
  scale = 2;
  smooth = true;
  BailoutRad = 4;
  solidColor = glm::vec4(1, 0, 0, 1);
  colorScheme = 0;

  verticalSync = true;
  setVerticalSync(verticalSync);

  std::string vert = "#version 330 core\n"
                     "layout(location = 0) in vec4 position;\n"
                     "layout(location = 1) in vec4 icolor;\n"
                     "out vec4 color;\n"
                     "out vec4 pos;\n"
                     "uniform mat4 Projection;\n"
                     "void main()\n"
                     "{\n"
                     "    color = icolor;\n"
                     "    pos = position; \n"
                     "    gl_Position = Projection*position;\n"
                     "}\n";

  std::string frag =
      "#version 400 core\n"
      "in vec4 pos;\n"
      "out vec4 col;\n"
      "struct iterInfo\n"
      "{\n"
      "    int iter;\n"
      "    float rad;\n"
      "};\n"
      "uniform vec2 center;\n"
      "uniform dvec2 centerD;\n"
      "uniform float boarderPer;\n"
      "uniform float scale;\n"
      "uniform double scaleD;\n"
      "uniform float bailoutRad;\n"
      "uniform int exponent;\n"
      "uniform int maxiter;\n"
      "uniform bool doublePrec;\n"
      "uniform bool smoothRender;\n"
      "uniform vec4 setColor;\n"
      "uniform vec4 borderColor;\n"
      "uniform vec4 colorSet[100];\n"
      "uniform float iterationScale;\n"
      "uniform float colorsOffset;\n"
      "vec2 cmult(vec2 a, vec2 b)\n"
      "{\n"
      "    return vec2(a.x * b.x - a.y * b.y, a.x * b.y + a.y * b.x);\n"
      "}\n"
      "vec2 cadd(vec2 a, vec2 b)\n"
      "{\n"
      "    return vec2(a.x + b.x, a.y + b.y);\n"
      "}\n"
      "dvec2 cmultD(dvec2 a, dvec2 b)\n"
      "{\n"
      "    return dvec2(a.x * b.x - a.y * b.y, a.x * b.y + a.y * b.x);\n"
      "}\n"
      "dvec2 caddD(dvec2 a, dvec2 b)\n"
      "{\n"
      "    return dvec2(a.x + b.x, a.y + b.y);\n"
      "}\n"
      "iterInfo mandIter(vec4 p, int power)\n"
      "{\n"
      "    vec2 c = scale * vec2(p) - center;\n"
      "    vec2 q = vec2(0, 0);\n"
      "    int i = 0;\n"
      "    while(i < maxiter && length(q) < bailoutRad)\n"
      "    {\n"
      "        vec2 t = vec2(1, 0);\n"
      "        for(int j = 0; j < power; j++)\n"
      "            t = cmult(t, q);\n"
      "        q = cadd(t, c);\n"
      "        i++;\n"
      "    }\n"
      "    iterInfo info;\n"
      "    info.iter = i;\n"
      "    info.rad = length(q);\n"
      "    return info;\n"
      "}\n"
      "iterInfo mandIterD(vec4 p, int power)\n"
      "{\n"
      "    dvec2 c = scaleD * dvec2(p) - centerD;\n"
      "    dvec2 q = dvec2(0, 0);\n"
      "    int i = 0;\n"
      "    while(i < maxiter && length(q) < bailoutRad)\n"
      "    {\n"
      "        dvec2 t = dvec2(1, 0);\n"
      "        for(int j = 0; j < power; j++)\n"
      "            t = cmultD(t, q);\n"
      "        q = caddD(t, c);\n"
      "        i++;\n"
      "    }\n"
      "    iterInfo info;\n"
      "    info.iter = i;\n"
      "    info.rad = float(length(q));\n"
      "    return info;\n"
      "}\n"
      "vec4 mandColor(iterInfo info, bool smth)\n"
      "{\n"
      "    vec4 color = vec4(0, 0, 0, 1);\n"
      "    float siter = info.iter + 1 + log(log(bailoutRad) / log(info.rad)) "
      "/ log(exponent);\n"
      "    if(info.iter >= maxiter)\n"
      "        siter = maxiter + 1;\n"
      "    if(siter >= maxiter)\n"
      "        color = setColor;\n"
      "    else if(siter >= boarderPer * maxiter)\n"
      "        color = borderColor;\n"
      "    else\n"
      "    {\n"
      "        float scaledIter = siter * iterationScale + colorsOffset;\n"
      "        int loc = int(scaledIter) % 100;\n"
      "        int nextloc = (loc + 1) % 100;\n"
      "        if(smth)\n"
      "        {\n"
      "            vec4 color1 = colorSet[loc];\n"
      "            vec4 color2 = colorSet[nextloc];\n"
      "            float frac = scaledIter - int(scaledIter);\n"
      "            color = frac * color2 + (1 - frac) * color1;\n"
      "        }\n"
      "        else\n"
      "            color = colorSet[loc];\n"
      "    }\n"
      "    return color;\n"
      "}\n"
      "void main()\n"
      "{\n"
      "    iterInfo info;\n"
      "    if(doublePrec)\n"
      "        info = mandIterD(pos, exponent);\n"
      "    else\n"
      "        info = mandIter(pos, exponent);\n"
      "    col = mandColor(info, smoothRender);\n"
      "}\n";

  // program = LoadShadersFromFile("AspectRatioVert.glsl",
  // "MandelbrotFrag.glsl");
  program = LoadShadersFromMemory(vert, frag);

  if (!program) {
    std::cerr << "Could not load Shader programs." << std::endl;
    exit(EXIT_FAILURE);
  }

  // Turn on the shader.
  glUseProgram(program);

  // Find the location of the projection matrix.
  projLoc = glGetUniformLocation(program, "Projection");

  setCenterBySC(center.x, center.y);
  setScaleFactor(scale);
  setBorderFactor(boarderPer);
  setExponent(2);
  setMaximumIteration(100);
  setBailoutRadius(10);
  glUniform1i(glGetUniformLocation(program, "smoothRender"), smooth);

  doublePrec = false;
  glUniform1i(glGetUniformLocation(program, "doublePrec"), doublePrec);

  setColorScheme(1);
  setBorderColor();
  setSetColor();
  setIterationScale(2.5);

  setExponent(2);
  setProjectionMatrix();

  // Make it the active window for OpenGL calls
  setActive();
  glClearColor(0, 0, 0, 1);
}

/**
    \brief Destructor

    Nothing needed

*/

GraphicsEngine::~GraphicsEngine() {}

/**
    \brief Creates the color scheme and loads it to the shader.

    \param colorScheme --- number of the color scheme pattern to load.

*/

void GraphicsEngine::loadColorScheme(int colorScheme) {
  if (colorScheme == 1) {
    for (int i = 0; i < 50; i++) {
      char colorSetLoc[1000];
      sprintf(colorSetLoc, "colorSet[%d]", i);
      glm::vec4 thiscolor = solidColor * (float)(0.02 * i);
      thiscolor.w = 1;
      glUniform4fv(glGetUniformLocation(program, colorSetLoc), 1,
                   glm::value_ptr(thiscolor));
    }

    for (int i = 50; i < 100; i++) {
      char colorSetLoc[1000];
      sprintf(colorSetLoc, "colorSet[%d]", i);
      glm::vec4 thiscolor = solidColor * (float)((100 - i) * 0.02);
      thiscolor.w = 1;
      glUniform4fv(glGetUniformLocation(program, colorSetLoc), 1,
                   glm::value_ptr(thiscolor));
    }

    char titlebar[1000];
    sprintf(titlebar, "Color = <%5.3f, %5.3f, %5.3f>", solidColor.r,
            solidColor.g, solidColor.b);
    setTitle(titlebar);
  } else if (colorScheme == 2) {
    for (int i = 0; i < 50; i++) {
      char colorSetLoc[1000];
      sprintf(colorSetLoc, "colorSet[%d]", i);
      glm::vec4 thiscolor = solidColor * (float)(0.02 * i);

      if (i % 2 == 1)
        thiscolor = glm::vec4(0, 0, 0, 1);

      thiscolor.w = 1;
      glUniform4fv(glGetUniformLocation(program, colorSetLoc), 1,
                   glm::value_ptr(thiscolor));
    }

    for (int i = 50; i < 100; i++) {
      char colorSetLoc[1000];
      sprintf(colorSetLoc, "colorSet[%d]", i);
      glm::vec4 thiscolor = solidColor * (float)((100 - i) * 0.02);

      if (i % 2 == 1)
        thiscolor = glm::vec4(0, 0, 0, 1);

      thiscolor.w = 1;
      glUniform4fv(glGetUniformLocation(program, colorSetLoc), 1,
                   glm::value_ptr(thiscolor));
    }
  } else if (colorScheme >= 3) {
    glm::vec4 cols[25];
    int length = 25;

    if (colorScheme == 3) {
      length = 7;
      cols[0] = glm::vec4(1, 0, 0, 1);
      cols[1] = glm::vec4(1, 0.6, 0, 1);
      cols[2] = glm::vec4(1, 1, 0, 1);
      cols[3] = glm::vec4(0, 1, 0, 1);
      cols[4] = glm::vec4(0, 0, 1, 1);
      cols[5] = glm::vec4(0.75, 0.5, 0.75, 1);
      cols[6] = glm::vec4(0.5, 0.25, .75, 1);
    } else if (colorScheme == 4) {
      length = 3;
      cols[0] = glm::vec4(1, 0, 0, 1);
      cols[1] = glm::vec4(0, 1, 0, 1);
      cols[2] = glm::vec4(0, 0, 1, 1);
    } else if (colorScheme == 5) {
      length = 8;
      cols[0] = glm::vec4(0, 0, 0, 1);
      cols[1] = glm::vec4(1, 0, 0, 1);
      cols[2] = glm::vec4(1, 0.6, 0, 1);
      cols[3] = glm::vec4(1, 1, 0, 1);
      cols[4] = glm::vec4(0, 1, 0, 1);
      cols[5] = glm::vec4(0, 0, 1, 1);
      cols[6] = glm::vec4(0.75, 0.5, 0.75, 1);
      cols[7] = glm::vec4(0.5, 0.25, .75, 1);
    } else if (colorScheme == 6) {
      length = 4;
      cols[0] = glm::vec4(0, 0, 0, 1);
      cols[1] = glm::vec4(1, 0, 0, 1);
      cols[2] = glm::vec4(0, 1, 0, 1);
      cols[3] = glm::vec4(0, 0, 1, 1);
    } else if (colorScheme == 7) {
      length = 8;
      cols[0] = glm::vec4(0, 0, 0, 1);
      cols[1] = glm::vec4(1, 0, 0, 1);
      cols[2] = glm::vec4(0, 0, 0, 1);
      cols[3] = glm::vec4(0, 1, 0, 1);
      cols[4] = glm::vec4(0, 0, 0, 1);
      cols[5] = glm::vec4(0, 0, 1, 1);
      cols[6] = glm::vec4(0, 0, 0, 1);
      cols[7] = glm::vec4(1, 1, 1, 1);
    } else if (colorScheme == 8) {
      length = 8;
      cols[0] = glm::vec4(0, 0, 0, 1);
      cols[1] = glm::vec4(1, 0, 0, 1);
      cols[2] = glm::vec4(1, 1, 0, 1);
      cols[3] = glm::vec4(0, 1, 0, 1);
      cols[4] = glm::vec4(0, 1, 1, 1);
      cols[5] = glm::vec4(0, 0, 1, 1);
      cols[6] = glm::vec4(1, 0, 1, 1);
      cols[7] = glm::vec4(1, 1, 1, 1);
    } else if (colorScheme == 9) {
      length = 10;
      for (int j = 0; j < length; j++)
        cols[j] = glm::vec4((float)rand() / RAND_MAX, (float)rand() / RAND_MAX,
                            (float)rand() / RAND_MAX, 1);
    } else if (colorScheme == 10) {
      length = (rand() % 21) + 5;
      for (int j = 0; j < length; j++)
        cols[j] = glm::vec4((float)rand() / RAND_MAX, (float)rand() / RAND_MAX,
                            (float)rand() / RAND_MAX, 1);
    }

    float colspan = 100.0 / length;

    for (int i = 0; i < 100; i++) {
      char colorSetLoc[1000];
      sprintf(colorSetLoc, "colorSet[%d]", i);

      int col1pos = (int)(i / colspan);

      glm::vec4 col1 = cols[col1pos % length];
      glm::vec4 col2 = cols[(col1pos + 1) % length];

      float s = i / colspan - (int)(i / colspan);

      glm::vec4 thiscolor = (1 - s) * col1 + s * col2;
      glUniform4fv(glGetUniformLocation(program, colorSetLoc), 1,
                   glm::value_ptr(thiscolor));
    }
  }
}

/**

    \brief Sets the color scheme number and calls the color scheme loader.

    \param num --- The number of the color scheme.

*/

void GraphicsEngine::setColorScheme(int num) {
  colorScheme = num;
  loadColorScheme(colorScheme);
}

/**

    \brief Returns the color scheme number.

    \return The color scheme number.

*/

int GraphicsEngine::getColorScheme() { return colorScheme; }

/**

    \brief Sets the color of the solid color used in several color schemes.

    \param r --- The red component of the color.
    \param g --- The green component of the color.
    \param b --- The blue component of the color.
    \param a --- The alpha component of the color.

*/

void GraphicsEngine::setSolidColor(float r, float g, float b, float a) {
  solidColor = glm::vec4(r, g, b, a);

  char titlebar[1000];
  sprintf(titlebar, "Color = <%.2f, %.2f, %.2f>", solidColor.r, solidColor.g,
          solidColor.b);
  setTitle(titlebar);
}

/**

    \brief Sets the color of the solid color used in several color schemes.

    \param col --- glm vec4 storing the <r, g, b, a> components of the color.

*/

void GraphicsEngine::setSolidColor(glm::vec4 col) { solidColor = col; }

/**
    \brief Gets the color of the solid color used in several color schemes.

    \return glm vec4 storing the <r, g, b, a> components of the color.

*/

glm::vec4 GraphicsEngine::getSolidColor() { return solidColor; }

/**

    \brief Sets the color of the boarder for the fractal to white and loads the
   color to the graphics card.

*/

void GraphicsEngine::setBorderColor() {
  glm::vec4 col = glm::vec4(1, 1, 1, 1);
  glUniform4fv(glGetUniformLocation(program, "borderColor"), 1,
               glm::value_ptr(col));
}

/**

    \brief Sets the color of the inside of the fractal set to black and loads
   the color to the graphics card.

*/

void GraphicsEngine::setSetColor() {
  glm::vec4 col = glm::vec4(0, 0, 0, 1);
  glUniform4fv(glGetUniformLocation(program, "setColor"), 1,
               glm::value_ptr(col));
}

/**

    \brief Sets the scaling factor for the iteration range and loads it to the
   graphics card.

    \param iterscale --- The scaling factor for the iteration range.

*/

void GraphicsEngine::setIterationScale(float iterscale) {
  iterationScale = iterscale;

  if (iterationScale < 0.01)
    iterationScale = 0.01;

  if (iterationScale > 100)
    iterationScale = 100;

  glUniform1f(glGetUniformLocation(program, "iterationScale"), iterationScale);

  char titlebar[1000];
  sprintf(titlebar, "Color Scheme Scale = %0.2f", iterationScale);
  setTitle(titlebar);
}

/**

    \brief Multiplies the scaling factor for the iteration range and loads the
   new value to the graphics card.

    \param mult --- The number to multiply the scaling factor by.

*/

void GraphicsEngine::multIterationScale(float mult) {
  float newiterscale = iterationScale * mult;
  setIterationScale(newiterscale);
}

/**

    \brief Sets the iteration offset for the iteration range and loads the value
   to the graphics card.

    \param offset --- The new value of the offset.

*/

void GraphicsEngine::setIterationOffset(float offset) {
  iterationOffset = offset;

  if (iterationOffset < 0)
    iterationOffset = 0;

  if (iterationOffset > 100)
    iterationOffset = 100;

  glUniform1f(glGetUniformLocation(program, "colorsOffset"), iterationOffset);

  char titlebar[1000];
  sprintf(titlebar, "Color Scheme Offset = %0.2f", iterationOffset);
  setTitle(titlebar);
}

/**

    \brief Adds the parameter value to the iteration offset for the iteration
   range and loads the value to the graphics card.

    \param addOffset --- The value to add to the offset.

*/

void GraphicsEngine::addIterationOffset(float addOffset) {
  iterationOffset += addOffset;
  setIterationOffset(iterationOffset);
}

/**

    \brief Adds the <x, y> factor of the scale to the center of the fractal
   image.

    \param x --- The x coordinate of the addition.
    \param y --- The y coordinate of the addition.

*/

void GraphicsEngine::addToCenter(double x, double y) {
  center.x += x * scale;
  center.y += y * scale;

  glUseProgram(program);
  glUniform2dv(glGetUniformLocation(program, "centerD"), 1,
               glm::value_ptr(center));
  glUniform2fv(glGetUniformLocation(program, "center"), 1,
               glm::value_ptr(glm::vec2(center)));

  char titlebar[1000];
  sprintf(titlebar, "Center = (%0.15f, %0.15f)", -center.x, -center.y);
  setTitle(titlebar);
}

/**

    \brief Sets the center using the screen coordinates.

    \param x --- The x coordinate of the change.
    \param y --- The y coordinate of the change.

*/

void GraphicsEngine::setCenterBySC(double x, double y) {
  center.x -= x * scale;
  center.y -= y * scale;

  glUseProgram(program);
  glUniform2dv(glGetUniformLocation(program, "centerD"), 1,
               glm::value_ptr(center));
  glUniform2fv(glGetUniformLocation(program, "center"), 1,
               glm::value_ptr(glm::vec2(center)));

  char titlebar[1000];
  sprintf(titlebar, "Center = (%0.15f, %0.15f)", -center.x, -center.y);
  setTitle(titlebar);
}

/**

    \brief Multiplies the scaling factor by the parameter value.

    \param f --- The factor for the scale change.

*/

void GraphicsEngine::multScaleFactor(double f) {
  scale *= f;

  if (scale < minScale)
    scale = minScale;

  glUseProgram(program);
  glUniform1d(glGetUniformLocation(program, "scaleD"), scale);
  glUniform1f(glGetUniformLocation(program, "scale"), (float)scale);

  char titlebar[1000];
  sprintf(titlebar, "Scale = %0.15f", scale);
  setTitle(titlebar);
}

/**

    \brief Sets the scaling factor by the parameter value.

    \param f --- The new scaling factor.

*/

void GraphicsEngine::setScaleFactor(double f) {
  scale = f;

  if (scale < minScale)
    scale = minScale;

  glUseProgram(program);
  glUniform1d(glGetUniformLocation(program, "scaleD"), scale);
  glUniform1f(glGetUniformLocation(program, "scale"), (float)scale);

  char titlebar[1000];
  sprintf(titlebar, "Scale = %0.15f", scale);
  setTitle(titlebar);
}

/**

    \brief Adds the parameter value to the boarder percentage of points graphed
   in the border color.

    \param a --- The addition amount.

*/

void GraphicsEngine::addToBorderFactor(float a) {
  setBorderFactor(boarderPer + a);
}

/**

    \brief Sets the parameter value to the boarder percentage of points graphed
   in the border color.

    \param a --- The new boarder percentage amount.

*/

void GraphicsEngine::setBorderFactor(float a) {
  if (a < 0)
    a = 0;

  if (a > 1)
    a = 1;

  boarderPer = a;

  glUseProgram(program);
  glUniform1f(glGetUniformLocation(program, "boarderPer"), boarderPer);

  char titlebar[1000];
  sprintf(titlebar, "Border Percentage = %0.2f%c", (1 - boarderPer) * 100, '%');
  setTitle(titlebar);
}

/**

    \brief Sets the exponent, n, for the family z = z^n + c.

    \param e --- The new exponent n.

*/

void GraphicsEngine::setExponent(int e) {
  exponent = e;

  glUseProgram(program);
  glUniform1i(glGetUniformLocation(program, "exponent"), exponent);

  char titlebar[1000];
  sprintf(titlebar, "Exponent = %d", exponent);
  setTitle(titlebar);
}

/**

    \brief Sets the bailout iteration for the point orbit.

    \param iter --- The new bailout iteration.

*/

void GraphicsEngine::setMaximumIteration(int iter) {
  maxiter = iter;

  if (maxiter < 10)
    maxiter = 10;

  if (maxiter > maxMaxiter)
    maxiter = maxMaxiter;

  glUseProgram(program);
  glUniform1i(glGetUniformLocation(program, "maxiter"), maxiter);

  char titlebar[1000];
  sprintf(titlebar, "Maximum Iteration = %d", maxiter);
  setTitle(titlebar);
}

/**

    \brief Sets the bailout radius for the point orbit.

    \param rad --- The new bailout radius.

*/

void GraphicsEngine::setBailoutRadius(float rad) {
  BailoutRad = rad;

  if (BailoutRad < 2)
    BailoutRad = 2;
  else if (BailoutRad > 1000000)
    BailoutRad = 1000000;

  glUniform1f(glGetUniformLocation(program, "bailoutRad"), BailoutRad);

  char titlebar[1000];
  sprintf(titlebar, "Bailout Radius = %.1f", BailoutRad);
  setTitle(titlebar);
}

/**

    \brief Sets the parameter value to the bailout radius for the point orbit.

    \param rad --- The addition to the bailout radius.

*/

void GraphicsEngine::addToBailoutRadius(float rad) {
  setBailoutRadius(BailoutRad + rad);
}

/**

    \brief Sets multiplies the parameter value by the bailout radius for the
   point orbit.

    \param rad --- The factor for the bailout radius.

*/

void GraphicsEngine::multBailoutRadius(float rad) {
  setBailoutRadius(BailoutRad * rad);
}

/**

    \brief Gets the bailout radius for the point orbit.

    \return The bailout radius for the point orbit.

*/

float GraphicsEngine::getBailoutRadius() { return BailoutRad; }

/**

    \brief Toggles between single and double precision arithmetic for the
   fractal calculations.

*/

void GraphicsEngine::togglePrecision() {
  doublePrec = !doublePrec;
  glUniform1i(glGetUniformLocation(program, "doublePrec"), doublePrec);

  char titlebar[1000];

  if (doublePrec)
    sprintf(titlebar, "Double Precision");
  else
    sprintf(titlebar, "Single Precision");

  setTitle(titlebar);
}

/**

    \brief Toggles between smoothing mode and non smoothing mode for the fractal
   graphing.

*/

void GraphicsEngine::toggleSmooth() {
  smooth = !smooth;
  glUniform1i(glGetUniformLocation(program, "smoothRender"), smooth);

  char titlebar[1000];

  if (smooth)
    sprintf(titlebar, "Smooth Mode On");
  else
    sprintf(titlebar, "Smooth Mode Off");

  setTitle(titlebar);
}

/**
    \brief Resets the fractal to the original image.

*/

void GraphicsEngine::resetFractal() {
  glUseProgram(program);

  boarderPer = 0.25;
  scale = 2;

  if (doublePrec)
    togglePrecision();

  setMaximumIteration(100);
  setExponent(2);
  setScaleFactor(2);
  center.x = 0;
  center.y = 0;
  setCenterBySC(0, 0);
  setBailoutRadius(4);

  if (!smooth)
    toggleSmooth();

  setSolidColor(1, 0, 0, 1);
  setScaleFactor(scale);
  setBorderFactor(boarderPer);
  setMaximumIteration(100);
  setBailoutRadius(10);
  setColorScheme(1);
  setBorderColor();
  setSetColor();
  setIterationScale(2.5);

  setProjectionMatrix();

  char titlebar[1000];
  sprintf(titlebar, "Fractal Reset");
  setTitle(titlebar);
}

/**
    \brief Gets the maximum iteration for the orbit.

    \return The maximum iteration for the orbit.

*/

int GraphicsEngine::getMaximumIteration() { return maxiter; }

/**
    \brief The function responsible for drawing to the OpenGL frame buffer.

    This function clears the screen and calls the draw functions of the box and
   circle.

*/

void GraphicsEngine::display() {
  glClear(GL_COLOR_BUFFER_BIT);
  box.draw();
  sf::RenderWindow::display();
  printOpenGLErrors();
}

/**
    \brief Changes the fill, line, and point mode being used.

*/

void GraphicsEngine::changeMode() {
  if (mode == GL_FILL)
    mode = GL_LINE;
  else
    mode = GL_FILL;

  glPolygonMode(GL_FRONT_AND_BACK, mode);
}

/**
    \brief Handles the resizing events of the window.

*/

void GraphicsEngine::resize() {
  glViewport(0, 0, getSize().x, getSize().y);
  setProjectionMatrix();
}

/**
    \brief Sets the size of the rendering window.

    \param width --- the width in pixels of the new size.
    \param height --- the height in pixels of the new size.

*/

void GraphicsEngine::setSize(unsigned int width, unsigned int height) {
  sf::RenderWindow::setSize(sf::Vector2u(width, height));
}

/**
    \brief Returns a pointer to the box object.

*/

Box *GraphicsEngine::getBox() { return &box; }

/**
    \brief Saves a screenshot of the current display to a file,
   ScreenShot###.png.

*/

void GraphicsEngine::screenshot() { screenshot("png"); }

/**
    \brief Saves a screenshot of the current display to a file,
   ScreenShot###.ext.  Also saves an information file containing the fractal
   information of the specifications of the image.

    \param ext --- String holding the extension of the graphics file, this also
   sets the file format of the image.
*/

void GraphicsEngine::screenshot(std::string ext) {
  sf::Vector2u windowSize = getSize();
  sf::Texture texture;
  texture.create(windowSize.x, windowSize.y);
  texture.update(*this);
  sf::Image img = texture.copyToImage();
  std::string fn = getScreenShotFilename();
  img.saveToFile(fn);
  saveFractalInformation(fn);
}

/**
\brief Sets the vertical synchronization to the refresh rate if parameter is
true and sets it to maximum if false.

\param vs --- boolean for setting the framerate.
*/
void GraphicsEngine::setVerticalSync(bool vs) {
  if (vs) {
    setVerticalSyncEnabled(true);
    setFramerateLimit(60);
  } else {
    setVerticalSyncEnabled(false);
    setFramerateLimit(0);
  }
}

/**
\brief Toggles the vertical synchronization.
*/
void GraphicsEngine::toggleVerticalSync() {
  verticalSync = !verticalSync;
  setVerticalSync(verticalSync);
}

/**
    \brief Saves the fractal information of the specifications of the image.

    \param n --- The screenshot number.
    \param t --- The random number also used in the screen shot filename.
*/

void GraphicsEngine::saveFractalInformation(std::string fn) {
  std::fstream dataFile;
  char ssfilename[100];
  sprintf(ssfilename, "%s_info.txt", fn.c_str());

  dataFile.open(ssfilename, std::ios::out);

  double realCenterX = -center.x;
  double realCenterY = -center.y;

  double Width = scale * (ScreenBounds[1] - ScreenBounds[0]);
  double Height = scale * (ScreenBounds[3] - ScreenBounds[2]);

  double realLeft = realCenterX - Width / 2;
  double realRight = realCenterX + Width / 2;
  double realTop = realCenterY + Height / 2;
  double realBottom = realCenterY - Height / 2;

  char printstr1[100];
  char printstr2[100];
  sprintf(printstr1, "%0.15f", realCenterX);
  sprintf(printstr2, "%0.15f", realCenterY);

  dataFile << "Equation: z^" << exponent << " + c" << std::endl;
  dataFile << "Center: (" << printstr1 << ", " << printstr2 << ")" << std::endl;

  sprintf(printstr1, "%0.15f", scale);
  dataFile << "Scale Factor: " << printstr1 << std::endl;

  sprintf(printstr1, "%0.15f", realLeft);
  sprintf(printstr2, "%0.15f", realRight);

  dataFile << "Horizontal Range: [" << printstr1 << ", " << printstr2 << "]"
           << std::endl;

  sprintf(printstr1, "%0.15f", realBottom);
  sprintf(printstr2, "%0.15f", realTop);

  dataFile << "Vertical Range: [" << printstr1 << ", " << printstr2 << "]"
           << std::endl;

  sprintf(printstr1, "%0.15f", Width);

  dataFile << "Width: " << printstr1 << std::endl;

  sprintf(printstr1, "%0.15f", Height);

  dataFile << "Height: " << printstr1 << std::endl;
  dataFile << "Maximum Iteration: " << maxiter << std::endl;

  dataFile.close();
}

/**
    \brief Prints all OpenGL errors to stderr.

*/

void GraphicsEngine::printOpenGLErrors() {
  GLenum errCode;
  const GLubyte *errString;

  while ((errCode = glGetError()) != GL_NO_ERROR) {
    errString = gluErrorString(errCode);
    fprintf(stderr, "OpenGL Error: %s\n", errString);
  }
}

/**
    \brief Prints the glm matrix to the console window.  Remember that glm
    matrices are column major.

    \param m --- the glm matrix to be displayed.

*/

void GraphicsEngine::print_GLM_Matrix(glm::mat4 m) {
  for (int r = 0; r < 4; r++) {
    for (int c = 0; c < 4; c++)
      printf("%7.2f", m[c][r]);

    std::cout << std::endl;
  }

  std::cout << std::endl;
}

/**
    \brief Returns a pointer to the screen bounds array.

*/

GLfloat *GraphicsEngine::getScreenBounds() { return ScreenBounds; }

/**
    \brief Calculates the aspect ratio projection matrix for the current screen
   size and loads it into the shader.

    The later portion of the method calculates the "screen coordinates" and
   displays them along with the projection matrix to the console window.

*/

void GraphicsEngine::setProjectionMatrix() {
  glm::mat4 ProjectionMatrix = glm::mat4(1.0);

  if (getSize().x > getSize().y) {
    GLfloat aspratio = (GLfloat)getSize().x / getSize().y;
    ProjectionMatrix = glm::ortho(-aspratio, aspratio, -1.0f, 1.0f);
  } else {
    GLfloat aspratio = (GLfloat)getSize().y / getSize().x;
    ProjectionMatrix = glm::ortho(-1.0f, 1.0f, -aspratio, aspratio);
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

  box.setCenter((ScreenBounds[0] + ScreenBounds[1]) / 2,
                (ScreenBounds[2] + ScreenBounds[3]) / 2);
  box.setWidth(ScreenBounds[1] - ScreenBounds[0]);
  box.setHeight(ScreenBounds[3] - ScreenBounds[2]);
}
