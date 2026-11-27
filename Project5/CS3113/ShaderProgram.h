#ifndef SHADER_PROGRAM_H
#define SHADER_PROGRAM_H

#include "Menu.h"
#include "LevelB.h"
#include "LevelC.h"
#include "Win.h"
#include "Lose.h"

class ShaderProgram
{
private:
    Shader mShader;
    bool   mIsLoaded;

public:
    static constexpr int NOT_LOADED = -1;

    ShaderProgram();
    ~ShaderProgram();

    bool load(const std::string &vertexPath, const std::string &fragmentPath);
    void unload();

    void begin();
    void end();

    void setVector2(const std::string &name, const Vector2 &value);
};

#endif // SHADER_PROGRAM_H