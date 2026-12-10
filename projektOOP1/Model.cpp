/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#include "Model.h"
#include <iostream>
Model::Model(const float* vertices, GLsizei vertexCount, VertexFormat format)
    : vao(0), vbo(0), vertexCount(vertexCount)
{
    GLsizei stride = floatsPerVertex(format) * sizeof(float);

    int normalOffset = 3;
    int colorOffset = -1;
    if (format == VertexFormat::PositionNormalColor)
        colorOffset = 6;
    if (format == VertexFormat::PositionColorNormal)
    {
        colorOffset = 3;
        normalOffset = 6;
    }

    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, stride * vertexCount, vertices, GL_STATIC_DRAW);

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (GLvoid*)0);

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (GLvoid*)(normalOffset * sizeof(float)));

    if (format == VertexFormat::PositionNormalUV)
    {
        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (GLvoid*)(6 * sizeof(float)));
    }
    else if (colorOffset >= 0)
    {
        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, stride, (GLvoid*)(colorOffset * sizeof(float)));
    }
    else
    {
        glVertexAttrib3f(2, 1.0f, 1.0f, 1.0f); // no colors: shaders get white
    }
}

Model::~Model()
{
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    glDeleteBuffers(1, &instanceVbo);
}

void Model::setInstances(const std::vector<glm::mat4>& matrices)
{
    instanceCount = (GLsizei)matrices.size();

    glBindVertexArray(vao);
    glGenBuffers(1, &instanceVbo);
    glBindBuffer(GL_ARRAY_BUFFER, instanceVbo);
    glBufferData(GL_ARRAY_BUFFER, matrices.size() * sizeof(glm::mat4), matrices.data(), GL_STATIC_DRAW);

    
    for (int i = 0; i < 4; i++)
    {
        glEnableVertexAttribArray(3 + i);
        glVertexAttribPointer(3 + i, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4), (GLvoid*)(i * sizeof(glm::vec4)));
        glVertexAttribDivisor(3 + i, 1);
    }
    glBindVertexArray(0);
}

void Model::draw() const
{
    glBindVertexArray(vao);
    if (instanceCount > 0)
        glDrawArraysInstanced(GL_TRIANGLES, 0, vertexCount, instanceCount);
    else
        glDrawArrays(GL_TRIANGLES, 0, vertexCount);
}

GLsizei Model::floatsPerVertex(VertexFormat format)
{
    if (format == VertexFormat::PositionNormal)
        return 6;
    if (format == VertexFormat::PositionNormalUV)
        return 8;
    return 9;
}
