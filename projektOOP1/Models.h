/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#pragma once

#include <glad/gl.h>
#include "Model.h"
struct ModelData
{
    const float* vertices;
    GLsizei vertexCount;
    VertexFormat format;
};

namespace Models
{
    extern const ModelData sphere;
    extern const ModelData tree;
    extern const ModelData bushes;
    extern const ModelData login;
    extern const ModelData earth;
    extern const ModelData sun;
    extern const ModelData moon;
    extern const ModelData clock;
    extern const ModelData rocket;
    extern const ModelData plain;
    extern const ModelData shrek;
    extern const ModelData teren;
    extern const ModelData fiona;
    extern const ModelData door;
    extern const ModelData skybox;
    extern const ModelData eb408;
    extern const ModelData whiteboard;
    extern const ModelData table;
    extern const ModelData orangeChair;
}
