/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#include "ShaderProgram.h"

#include <iostream>

#include "Camera.h"

ShaderProgram::ShaderProgram(const Shader& vertexShader, const Shader& fragmentShader)
{
    id = glCreateProgram();
    glAttachShader(id, fragmentShader.getId());
    glAttachShader(id, vertexShader.getId());
    glLinkProgram(id);
}

ShaderProgram::~ShaderProgram()
{
    if (camera)
        camera->detach(this);
    glDeleteProgram(id);
}

void ShaderProgram::setCamera(Camera* newCamera)
{
    if (camera)
        camera->detach(this);

    camera = newCamera;

    if (camera)
    {
        camera->attach(this);
        update(camera);
    }
}

void ShaderProgram::update(Subject* subject)
{
    if (subject != camera)
        return;

    use();
    setUniform("viewMatrix", camera->getViewMatrix());
    setUniform("projectionMatrix", camera->getProjectionMatrix());
    setUniform("cameraPosition", camera->getPosition());
    glUseProgram(0);
}

void ShaderProgram::use() const
{
    glUseProgram(id);
}

GLuint ShaderProgram::getId() const
{
    return id;
}

GLint ShaderProgram::getUniformLocation(const std::string& name)
{
    GLint location = glGetUniformLocation(id, name.c_str());
    if (location == -1 && missingUniforms.insert(name).second)
    {
        std::cout << "Uniform variable \"" << name << "\" not found in shader program " << id << std::endl;
    }
    return location;
}

bool ShaderProgram::setUniform(const std::string& name, int value)
{
    GLint location = getUniformLocation(name);
    if (location == -1)
        return false;
    glUniform1i(location, value);
    return true;
}

bool ShaderProgram::setUniform(const std::string& name, float value)
{
    GLint location = getUniformLocation(name);
    if (location == -1)
        return false;
    glUniform1f(location, value);
    return true;
}

bool ShaderProgram::setUniform(const std::string& name, float x, float y, float z)
{
    GLint location = getUniformLocation(name);
    if (location == -1)
        return false;
    glUniform3f(location, x, y, z);
    return true;
}

bool ShaderProgram::setUniform(const std::string& name, const glm::vec3& value)
{
    return setUniform(name, value.x, value.y, value.z);
}

bool ShaderProgram::setUniform(const std::string& name, const glm::vec4& value)
{
    GLint location = getUniformLocation(name);
    if (location == -1)
        return false;
    glUniform4f(location, value.x, value.y, value.z, value.w);
    return true;
}

bool ShaderProgram::setUniform(const std::string& name, const glm::mat4& value)
{
    GLint location = getUniformLocation(name);
    if (location == -1)
        return false;
    glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(value));
    return true;
}
