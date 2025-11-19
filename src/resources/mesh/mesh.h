#ifndef MESH_H
#define MESH_H

#include <string>

#include "components/vao.h"
#include "components/vbo.h"
#include "components/ebo.h"
#include "shaderClass.h"


class Mesh {
    private:
        unsigned int VAO, VBO, EBO;

    public:
        Mesh();
        ~Mesh();
        void draw();
};

#endif // MESH_H