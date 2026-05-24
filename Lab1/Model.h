#ifndef MODEL_H
#define MODEL_H

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include "Mesh.h"
#include "GpuProgram.h"

#include <string>
#include <iostream>
#include <vector>

using namespace std;

class Model {
public:
    vector<Mesh> meshes;
    string directory;

    Model(string const& path) {
        loadModel(path);
    }

    void Draw(GpuProgram& shader, float baseAngle, float upperAngle, float forkMove) {
        glm::vec3 basePivot = glm::vec3(0.0f, 0.152446f, 1.171313f);
        glm::vec3 upperPivot = glm::vec3(0.004395f, 1.515304f, 0.298815f);

        glm::mat4 baseTransform = glm::mat4(1.0f);
        baseTransform = glm::translate(baseTransform, basePivot);
        baseTransform = glm::rotate(baseTransform, glm::radians(baseAngle), glm::vec3(0.0f, 1.0f, 0.0f));
        baseTransform = glm::translate(baseTransform, -basePivot);

        glm::mat4 upperTransform = glm::mat4(1.0f);
        upperTransform = glm::translate(upperTransform, upperPivot);
        upperTransform = glm::rotate(upperTransform, glm::radians(upperAngle), glm::vec3(0.0f, 1.0f, 0.0f));
        upperTransform = glm::translate(upperTransform, -upperPivot);

        glm::mat4 forkTransform = glm::mat4(1.0f);
        forkTransform = glm::translate(forkTransform, glm::vec3(0.0f, 0.0f, forkMove));

        for (unsigned int i = 0; i < meshes.size(); i++) {
            glm::mat4 transform = glm::mat4(1.0f);

            switch (i) {
            case 0:
                transform = baseTransform;
                break;

            case 1:
                transform = baseTransform;
                break;

            case 2:
                transform = baseTransform * upperTransform;
                break;

            case 3:
                transform = baseTransform * upperTransform * forkTransform;
                break;

            default:
                transform = glm::mat4(1.0f);
                break;
            }

            shader.SetUniform("transform", glm::value_ptr(transform), false);
            meshes[i].Draw();
        }
    }

private:
    void loadModel(string const& path) {
        Assimp::Importer importer;

        const aiScene* scene = importer.ReadFile(
            path,
            aiProcess_Triangulate |
            aiProcess_JoinIdenticalVertices |
            aiProcess_SortByPType |
            aiProcess_GenSmoothNormals
        );

        if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
            cout << "ERROR ASSIMP: " << importer.GetErrorString() << endl;
            return;
        }

        directory = path.substr(0, path.find_last_of('/'));

        processNode(scene->mRootNode, scene);
    }

    void processNode(aiNode* node, const aiScene* scene) {
        for (unsigned int i = 0; i < node->mNumMeshes; i++) {
            aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
            meshes.push_back(processMesh(mesh, scene));
        }

        for (unsigned int i = 0; i < node->mNumChildren; i++) {
            processNode(node->mChildren[i], scene);
        }
    }

    Mesh processMesh(aiMesh* mesh, const aiScene* scene) {
        vector<Vertex> vertices;
        vector<unsigned int> indices;

        for (unsigned int i = 0; i < mesh->mNumVertices; i++) {
            Vertex vertex;

            vertex.Position = glm::vec3(
                mesh->mVertices[i].x,
                mesh->mVertices[i].y,
                mesh->mVertices[i].z
            );

            if (mesh->HasNormals()) {
                vertex.Normal = glm::vec3(
                    mesh->mNormals[i].x,
                    mesh->mNormals[i].y,
                    mesh->mNormals[i].z
                );
            }
            else {
                vertex.Normal = glm::vec3(0.0f, 0.0f, 0.0f);
            }

            vertices.push_back(vertex);
        }

        for (unsigned int i = 0; i < mesh->mNumFaces; i++) {
            aiFace face = mesh->mFaces[i];

            for (unsigned int j = 0; j < face.mNumIndices; j++) {
                indices.push_back(face.mIndices[j]);
            }
        }

        return Mesh(vertices, indices);
    }
};

#endif