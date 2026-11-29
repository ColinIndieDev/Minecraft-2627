#include "Sun.hpp"

namespace Sun {
    void Init() {
        float vertices[] = {
            -0.5f, -0.5f,
             0.5f, -0.5f,
            -0.5f,  0.5f,
             0.5f,  0.5f 
        };

        glCreateVertexArrays(1, &Vao);
        glCreateBuffers     (1, &Vbo);

        glNamedBufferData(Vbo, sizeof(vertices), vertices, GL_STATIC_DRAW);

        glVertexArrayVertexBuffer (Vao, 0, Vbo, 0, 2 * sizeof(float));
        glVertexArrayAttribFormat (Vao, 0, 2, GL_FLOAT, GL_FALSE, 0);
        glEnableVertexArrayAttrib (Vao, 0);
        glVertexArrayAttribBinding(Vao, 0, 0);
    }

    void Destroy() {
        GLUtil::DestroyVertexArray (Vao); 
        GLUtil::DestroyVertexBuffer(Vbo); 
    }

    void Draw(const Shader &shader, Camera3D &camera, const glm::mat4 &projection, const glm::vec3 &lightDirection) {
        glDepthFunc(GL_LEQUAL);
        glDepthMask(GL_FALSE);

        glBlendFunc(GL_SRC_ALPHA, GL_ONE);

        shader.Use();
        shader.SetVector3("cameraPos", camera.pos);
        shader.SetVector3("lightDirection", lightDirection);
        shader.SetMatrix4("view", camera.GetViewMatrix());
        shader.SetMatrix4("projection", projection);

        glBindVertexArray(Vao);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        glDepthMask(GL_TRUE);
        glDepthFunc(GL_LESS);
    }
}
