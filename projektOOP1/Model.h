/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#pragma once

#include <glad/gl.h>
#include <glm/mat4x4.hpp>
#include <vector>
enum class VertexFormat
{
    PositionNormal,
    PositionNormalColor,
    PositionColorNormal,
    PositionNormalUV      // uv on location 2
};

class Model
{
public:
    Model(const float* vertices, GLsizei vertexCount, VertexFormat format);
    ~Model();

    Model(const Model&) = delete;
    Model& operator=(const Model&) = delete;

    void draw() const;
    void setInstances(const std::vector<glm::mat4>& matrices);

    static GLsizei floatsPerVertex(VertexFormat format);
private:
    GLuint vao;
    GLuint vbo;
    GLsizei vertexCount;
    GLuint instanceVbo = 0;
    GLsizei instanceCount = 0;
};
