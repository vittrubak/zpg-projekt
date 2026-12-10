/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#pragma once

#include <glad/gl.h>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <string>
#include <unordered_set>
#include <glm/mat4x4.hpp>
#include "Shader.h"
#include "Observer.h"
#include <glm/gtc/type_ptr.hpp>

class Camera; // forward declaration

class ShaderProgram : public Observer
{
public:
    ShaderProgram(const Shader& vertexShader, const Shader& fragmentShader);
    ~ShaderProgram();

    void setCamera(Camera* newCamera);
    void update(Subject* subject) override;

    ShaderProgram(const ShaderProgram&) = delete;
    ShaderProgram& operator=(const ShaderProgram&) = delete;

    void use() const;
    GLuint getId() const;

    // program must be in use()
    bool setUniform(const std::string& name, int value);
    bool setUniform(const std::string& name, float value);
    bool setUniform(const std::string& name, float x, float y, float z);
    bool setUniform(const std::string& name, const glm::vec3& value);
    bool setUniform(const std::string& name, const glm::vec4& value);
    bool setUniform(const std::string& name, const glm::mat4& value);
private:
    GLuint id;
    Camera* camera = nullptr;
    std::unordered_set<std::string> missingUniforms;

    GLint getUniformLocation(const std::string& name);
};
