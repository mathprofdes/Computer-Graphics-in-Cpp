#include "Polygon.h"

/**
\file Polygon.cpp
\brief Simple polygon object for drawing

Simple polygon object with OpenGL data loading and drawing interfaces.  The
vertex data that is being stored is a single array of floats that represent the
center vertex and then vertices around the center, one vertex for each side with
the first and last being the same vertex. The colors are stored as (r, g, b)
values in an array of floats, one set for each vertex. These blocks of data are
transferred to a single array buffer on the graphics card in two separate
locations (that is the data is not intermixed) and hence we can set up the
reading pointers as having tightly packed data.  There is also an index array of
sides + 2 values {0, 1, 2, ..., sides + 2} that represents the vertices that
will be drawn in sides triangles.  Since we are using a triangle fan style, the
triangles will use vertices (0, 1, 2), (0, 2, 3), (0, 3, 4), ... (0, sides,
sides + 1).  This class also incorporates its own shader program, the vertex
shader is an aspect ratio shader and the fragment shader is a constant color
shader.

\author    Don Spickler
\version   1.2
\date      1/10/2018

*/

/**
\brief Constructor

\param cx --- X position of the center.
\param cx --- Y position of the center.
\param r --- Radius of the polygon.
\param s --- The number of sides of the polygon.

Creates a polygon object, loads the attributes, generates the needed buffers
and IDs, and finally loads the object data up to the graphics card.

*/

Polygon::Polygon(GLfloat cx, GLfloat cy, GLfloat r, GLint s) {
  radius = r;
  sides = s;
  centerX = cx;
  centerY = cy;
  color[0] = 1;
  color[1] = 0;
  color[2] = 0;
  color[3] = 1;

  glGenVertexArrays(1, &PolygonVAO);
  glGenBuffers(1, &ArrayBuffer);
  glGenBuffers(1, &PolygonEBO);

  LoadDataToGraphicsCard();

  std::string vertShade = "#version 330 core\n"
                          "layout(location = 0) in vec4 position;\n"
                          "layout(location = 1) in vec4 icolor;\n"
                          "out vec4 color;\n"
                          "uniform mat4 Projection;\n"
                          "void main()\n"
                          "{\n"
                          "    color = icolor;\n"
                          "    gl_Position = Projection*position;\n"
                          "}\n";

  std::string fragShade = "#version 330 core\n"
                          "uniform vec4 ConstantColor;\n"
                          "out vec4 col;\n"
                          "void main()\n"
                          "{\n"
                          "    col = ConstantColor;\n"
                          "}\n";

  // program = LoadShadersFromFile("AspectRatioVert.glsl",
  // "ConstantColorFrag.glsl");
  program = LoadShadersFromMemory(vertShade, fragShade);

  if (!program) {
    std::cerr << "Could not load Shader programs." << std::endl;
    exit(EXIT_FAILURE);
  }

  // Turn on the shader.
  glUseProgram(program);

  // Find the location of the constant color.
  ColorLoc = glGetUniformLocation(program, "ConstantColor");
  glUniform4fv(ColorLoc, 1, color);

  // Find the location of the projection matrix.
  projLoc = glGetUniformLocation(program, "Projection");
}

/**
\brief Destructor

Clears the graphics memory used for the rectangle.

*/

Polygon::~Polygon() {
  glBindVertexArray(PolygonVAO);
  glDeleteBuffers(1, &ArrayBuffer);
  glDeleteBuffers(1, &PolygonEBO);
}

/**
\brief Loads the box data to the graphics card.

Creates an array of vertex positions and colors from the data stored in the
object, creates an index array, allocates graphics memory for the arrays and
loads the arrays into graphics memory.  Finally, it sets up pointers to the
vertex and color data positions in the array.

*/

void Polygon::LoadDataToGraphicsCard() {
  vPosition = 0;

  // Vertex data array for the polygon.
  GLfloat vertices[2 * (sides + 2)];
  vertices[0] = centerX;
  vertices[1] = centerY;

  for (int s = 1; s <= sides + 1; s++) {
    vertices[2 * s] =
        centerX + radius * cos((GLfloat)(s - 1) / sides * (2 * PI));
    vertices[2 * s + 1] =
        centerY + radius * sin((GLfloat)(s - 1) / sides * (2 * PI));
  }

  GLuint indices[sides + 2];
  for (int i = 0; i < sides + 2; i++)
    indices[i] = i;

  // Bind (turn on) a vertex array.
  glBindVertexArray(PolygonVAO);

  // Load the indexing array on the graphics card.
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, PolygonEBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices,
               GL_STATIC_DRAW);

  // Bind (turn on) the vertex buffer (storage location).
  glBindBuffer(GL_ARRAY_BUFFER, ArrayBuffer);

  // Allocate space for the vertex data and loads it.
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);

  // Setup vertex data position information. Note that the 5th parameter is 0,
  // indicating tightly packed.
  glVertexAttribPointer(vPosition, 2, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));

  // Set position indexes for shader streams.
  glEnableVertexAttribArray(vPosition);
}

/**
\brief Resets the radius of the polygon.

\param r --- The radius of the polygon.

Resets the radius and then calls the data loading method.

*/

void Polygon::setRadius(GLfloat r) {
  radius = r;
  LoadDataToGraphicsCard();
}

/**
\brief Resets the number of sides of the polygon.

\param r --- The number of sides of the polygon.

Resets the number of sides of the polygon and then calls the data loading
method.

*/

void Polygon::setSides(GLint s) {
  sides = s;
  LoadDataToGraphicsCard();
}

/**
\brief Resets the center of the polygon.

\param cx --- X position of the center.

\param cx --- Y position of the center.

Resets the center of the polygon and then calls the data loading method.

*/

void Polygon::setCenter(GLfloat cx, GLfloat cy) {
  centerX = cx;
  centerY = cy;
  LoadDataToGraphicsCard();
}

/**
\brief Changes the color of the polygon.

\param r --- Red intensity for the polygon.
\param g --- Green intensity for the polygon.
\param b --- Blue intensity for the polygon.
\param a --- Alpha intensity for the polygon.

Resets the color of the polygon to the new (r, g, b, a) value and calls the data
loading method.

*/

void Polygon::setColor(GLfloat r, GLfloat g, GLfloat b, GLfloat a) {
  color[0] = r;
  color[1] = g;
  color[2] = b;
  color[3] = a;

  glUseProgram(program);
  glUniform4fv(ColorLoc, 1, color);
}

/**
\brief Returns the radius of the polygon.

*/

GLfloat Polygon::getRadius() { return radius; }

/**
\brief Returns the number of sides of the polygon.

*/

GLint Polygon::getSides() { return sides; }

/**
\brief Populates the array c with the (x, y) coordinates of the center.

The array c must have length at least two.

*/

void Polygon::getCenter(GLfloat *c) {
  c[0] = centerX;
  c[1] = centerY;
}

/**
\brief Loads the projection matrix into the shader.

*/

void Polygon::setProjectionMatrix(glm::mat4 ProjectionMatrix) {
  glUseProgram(program);
  glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(ProjectionMatrix));
}

/**
\brief Draws the polygon to the OpenGL window.

*/

void Polygon::draw() {
  glUseProgram(program);
  glBindVertexArray(PolygonVAO);
  glDrawElements(GL_TRIANGLE_FAN, sides + 2, GL_UNSIGNED_INT, NULL);
}
