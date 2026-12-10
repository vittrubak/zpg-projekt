/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>
#undef GLAD_GL_IMPLEMENTATION

#include "Application.h"

int main(void)
{
    Application* app = new Application();
    app->initialization();
    app->createScenes();
    app->run();
}
