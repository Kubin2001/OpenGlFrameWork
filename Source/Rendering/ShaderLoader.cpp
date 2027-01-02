#include "ShaderLoader.h"

#include <fstream>
#include <sstream>

#include "Logger.h"

std::string LoadShaderFile(const char* fileName) {
    std::ifstream file;
    std::stringstream buf;

    std::string ret = "";
    file.open(fileName);
    if (file.is_open()) {
        buf << file.rdbuf();
        ret = buf.str();
        Logger::Log(std::format("Shader : {} loaded ", fileName), LogType::Info);
    }
    else{
        Logger::Log(std::format("Error cannot open file: {}", fileName), LogType::Error);
    }
    file.close();

    return ret;
}

void ShaderLoader::LoadShader(const std::string& name, const std::string& path, GLenum shaderType) {
    //Compile Fragment Shader
    unsigned int shaderID;
    shaderID = glCreateShader(shaderType);
    std::string shaderSrc = LoadShaderFile(path.c_str());
    const GLchar* shader = shaderSrc.c_str();
    glShaderSource(shaderID, 1, &shader, nullptr);

    glCompileShader(shaderID);

    //catch compile error
    glGetShaderiv(shaderID, GL_COMPILE_STATUS, &success);

    if (!success) {
        glGetShaderInfoLog(shaderID, 512, nullptr, infoLog);
        Logger::Log(std::format("Error with shader compilation NAME: {} ERROR:{}", name, infoLog), LogType::Error);
    }
    else{
        shaders[name] = shaderID;
        Logger::Log(std::format("Shader Compilation succesfull: {}", name), LogType::Info);
    }
}

void ShaderLoader::LoadShaderStr(const std::string& name, const std::string& shaderText, GLenum shaderType) {
    //Compile Fragment Shader
    unsigned int shaderID;
    shaderID = glCreateShader(shaderType);
    std::string shaderSrc = shaderText;
    const GLchar* shader = shaderSrc.c_str();
    glShaderSource(shaderID, 1, &shader, nullptr);

    glCompileShader(shaderID);

    //catch compile error
    glGetShaderiv(shaderID, GL_COMPILE_STATUS, &success);

    if (!success) {
        glGetShaderInfoLog(shaderID, 512, nullptr, infoLog);
        Logger::Log(std::format("Error with shader compilation NAME: {} ERROR:{}", name, infoLog), LogType::Error);
    }
    else {
        shaders[name] = shaderID;
        Logger::Log(std::format("Shader Compilation succesfull: {}", name), LogType::Info);
    }
}

unsigned int& ShaderLoader::GetShader(const std::string& name) {
    if (shaders.find(name) != shaders.end()) {
        return shaders[name];
    }
    else {
        throw std::runtime_error("Shader: " + name + " not found");
    }
}


void ShaderLoader::CreateProgram(std::vector<std::string> &names, const std::string& programName, bool deleteShader) {
    for (auto& it : names) {
        if (shaders.find(it) == shaders.end()) {
            Logger::Log(std::format("Shader {} not found program creation stopped",it), LogType::Error);
            return;
        }
    }
   
    unsigned int shaderProgram = 0;

    shaderProgram = glCreateProgram();
    shaderPrograms[programName] = shaderProgram;
    for (auto& it : names) {
        glAttachShader(shaderPrograms[programName], ShaderLoader::GetShader(it));
    }
    glLinkProgram(shaderPrograms[programName]);

    //catch error
    glGetProgramiv(shaderPrograms[programName], GL_LINK_STATUS, &success);

    if (!success) {
        glGetProgramInfoLog(shaderPrograms[programName], 512, nullptr, infoLog);
        Logger::Log(std::format("Cannot create shader program: {} ERROR: {}", programName, infoLog), LogType::Error);
    }
    else{
        Logger::Log("Linking succesfull",LogType::Info);
    }

    //Usuwanie shaderów bo z racji po³¹czenia w program s¹ niepotrzebne
    if (deleteShader) {
        for (auto& it : names) {
            glDeleteShader(ShaderLoader::GetShader(it));
            shaders.erase(it);
        }
    }

}

unsigned int ShaderLoader::LoadShaderStrRaw(const char* shaderText, GLenum shaderType) {
    //Compile Shader
    unsigned int shaderID;
    shaderID = glCreateShader(shaderType);
    const GLchar* shader = shaderText;
    glShaderSource(shaderID, 1, &shader, nullptr);

    glCompileShader(shaderID);

    //catch compile error
    glGetShaderiv(shaderID, GL_COMPILE_STATUS, &success);

    if (!success) {
        glGetShaderInfoLog(shaderID, 512, nullptr, infoLog);
        Logger::Log(std::format("Error with shader compilation  ERROR: {} in \n {}", infoLog, shaderText), LogType::Error);
        return 0;
    }
    Logger::Log("Raw Shader Compilation succesfull", LogType::Info);
    return shaderID;
}

bool ShaderLoader::CreateProgramStr(const std::string name, const char* vertexStr, const char* fragmentStr) {
    unsigned int vertex = LoadShaderStrRaw(vertexStr, GL_VERTEX_SHADER);
    unsigned int fragment = LoadShaderStrRaw(fragmentStr, GL_FRAGMENT_SHADER);

    unsigned int shaderProgram = 0;

    shaderProgram = glCreateProgram();
    shaderPrograms[name] = shaderProgram;
    glAttachShader(shaderPrograms[name], vertex);
    glAttachShader(shaderPrograms[name], fragment);

    glLinkProgram(shaderPrograms[name]);

    //catch error
    glGetProgramiv(shaderPrograms[name], GL_LINK_STATUS, &success);

    bool created = false;

    if (!success) {
        glGetProgramInfoLog(shaderPrograms[name], 512, nullptr, infoLog);
        Logger::Log(std::format("Cannot create shader program: {} ERROR: {}", name, infoLog), LogType::Error);

    }
    else{
        Logger::Log("Linking succesfull", LogType::Info);
        created = true;
    }

    //Usuwanie shaderów bo z racji po³¹czenia w program s¹ niepotrzebne
    glDeleteShader(vertex);
    glDeleteShader(fragment);

    return created;
}

unsigned int& ShaderLoader::GetProgram(const std::string& name) {
    if (shaderPrograms.find(name) != shaderPrograms.end()) {
        return shaderPrograms[name];
    }
    else {
        throw std::runtime_error("Shader Program: " +  name + " not found");
    }
}

bool ShaderLoader::IsProgram(const std::string& name) {
    if (shaderPrograms.find(name) == shaderPrograms.end()) {
        return false;
    }
    return true;
}


ShaderLoader::~ShaderLoader() {
    for (auto& [name, program] : shaderPrograms) {
        glDeleteProgram(program);
    }
    shaderPrograms.clear(); 
}

static std::string GenSwitch(int maxTextures) {
    std::string out;
    out.reserve(2000);
    out += "switch(oTexId){";
    for (int i = 0; i < maxTextures; i++) {
        out += std::format("case {}: texColor = texture(uTextures[{}], oTexCoord); break;\n", i, i);
    }
    out += "}";

    return out;
}

static std::string GenSwitchFun(int maxTextures) {
    std::string out;
    out.reserve(2000);
    out += "vec4 SwitchTex(int texId, vec2 uv) {\n";
    out += "switch(texId) {\n";
    for (int i = 0; i < maxTextures; i++) {
        out += std::format("case {}: return texture(uTextures[{}], uv);\n", i, i);
    }
    out += "}\n";
    out += "return vec4(1.0);\n";
    out += "}\n";

    return out;
}

static void EmbedMaxTexMacro(std::string &shader,  const std::string &macro) {
    constexpr std::string_view maxTexPlaceholder = "__MAXTEXSLOTSMACRO";

    size_t strIndex = shader.find(maxTexPlaceholder);
    if (strIndex != std::string::npos) {
        shader.replace(strIndex, maxTexPlaceholder.length(), macro);
    }
}

static void EmbedSwitchMacro(std::string& shader, const std::string& macro) {
    constexpr std::string_view switchPlaceholder = "__SWITCHGENMACRO";

    size_t strIndex = shader.find(switchPlaceholder);
    if (strIndex != std::string::npos) {
        shader.replace(strIndex, switchPlaceholder.length(), macro);
    }
}

static void EmbedSwitchFunMacro(std::string& shader, const std::string& macro) {
    constexpr std::string_view switchPlaceholder = "__SWITCHFUNGENMACRO";

    size_t strIndex = shader.find(switchPlaceholder);
    if (strIndex != std::string::npos) {
        shader.replace(strIndex, switchPlaceholder.length(), macro);
    }
}


void ShaderLoader::LoadSavedShaders() {
    // Generating Macros

    // Max Textures
    int maxTextures = 0;
    glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &maxTextures);
    maxTextures = std::min(maxTextures, 32);
    const std::string maxTexMacro = std::to_string(maxTextures);

    // Switch
    const std::string switchStrMacro = GenSwitch(maxTextures);

    const std::string switchFunStrMacro = GenSwitchFun(maxTextures);

    std::println("{}", switchFunStrMacro);

    // Shaders Code
    if (!IsProgram("RenderRect")) {
        constexpr const char* vertexStr = R"glsl(
        #version 330 core
        layout(location = 0) in vec4 aRect;
        layout(location = 1) in float aColorPacked;

        out vec4 ourColor;
        out float vAlpha;

        layout(std140) uniform ViewportBlock {
            vec2 uVievPort;
        };

        vec4 unpackColor(float packedColor){
            uint col = floatBitsToUint(packedColor);
    
            float r = float((col >> 24) & 255u); 
            float g = float((col >> 16) & 255u); 
            float b = float((col >> 8)  & 255u);  
            float a = float(col & 255u);
            r /=255.0;
            g /=255.0;
            b /=255.0;
            a /=255.0;
            return vec4(r, g, b ,a);
        }

        vec2 indexPos[6] = vec2[](
            vec2(0.0, -1.0), // Left Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, -1.0), // Right Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, 0.0),  // Right Up
            vec2(1.0, -1.0)  // Right Down
        );

        void main() {
            float ndcX = (aRect.x / uVievPort.x) * 2.0 - 1.0;
            float ndcY = 1.0 - (aRect.y / uVievPort.y) * 2.0;
            float ndcW = (aRect.z / uVievPort.x) * 2.0;
            float ndcH = (aRect.w / uVievPort.y) * 2.0;

            vec2 localPos = indexPos[gl_VertexID % 6];

            vec2 finalPos = vec2(ndcX + localPos.x * ndcW, ndcY + localPos.y * ndcH);

            gl_Position = vec4(finalPos, 0.0, 1.0);

            ourColor = unpackColor(aColorPacked);
        }
        )glsl";

        constexpr const char* fragmentStr = R"glsl(
            #version 330 core

            out vec4 FragColor;

            in vec4 ourColor;

            void main(){
	            FragColor = vec4(ourColor.xyz,1.0 * ourColor.w);
            }
        )glsl";

        CreateProgramStr("RenderRect", vertexStr, fragmentStr);
    }

    if (!IsProgram("RenderRectEx")) {
        constexpr const char* vertexStr = R"glsl(
        #version 330 core
        layout(location = 0) in vec4 aRect;
        layout(location = 1) in float aPackedColor;
        layout(location = 2) in float aRot;
        layout(location = 3) in vec2 aCenter;

        out vec4 oColor;

        layout(std140) uniform ViewportBlock {
            vec2 uVievPort;
        };

        vec4 unpackColor(float packedColor){
            uint col = floatBitsToUint(packedColor);

            float r = float((col >> 24) & 255u); 
            float g = float((col >> 16) & 255u); 
            float b = float((col >> 8)  & 255u);  
            float a = float(col & 255u);
            r /=255.0;
            g /=255.0;
            b /=255.0;
            a /=255.0;
            return vec4(r, g, b ,a);
        }

        vec2 indexPos[6] = vec2[](
            vec2(0.0, 0.0), // Left Down
            vec2(0.0, 1.0), // Left Up
            vec2(1.0, 0.0), // Right Down
            vec2(0.0, 1.0), // Left Up
            vec2(1.0, 1.0), // Right Up
            vec2(1.0, 0.0)  // Right Down
        );

        void main() {
            vec2 normalizedOffset = indexPos[gl_VertexID % 6];

            vec2 absolutePos = aRect.xy + (normalizedOffset * aRect.zw);

            vec2 posRelToPivot = absolutePos - aCenter;

            float rad = radians(aRot);
            float cosA = cos(rad);
            float sinA = sin(rad);

            vec2 rotatedPos;
            rotatedPos.x = posRelToPivot.x * cosA - posRelToPivot.y * sinA;
            rotatedPos.y = posRelToPivot.x * sinA + posRelToPivot.y * cosA;

            vec2 worldPos = aCenter + rotatedPos;

            float ndcX = (worldPos.x / uVievPort.x) * 2.0 - 1.0;
            float ndcY = 1.0 - (worldPos.y / uVievPort.y) * 2.0;

            gl_Position = vec4(ndcX, ndcY, 0.0, 1.0);

            oColor = unpackColor(aPackedColor);
        }
        )glsl";

        constexpr const char* fragmentStr = R"glsl(
        #version 330 core

        out vec4 FragColor;

        in vec4 oColor;

        void main(){
            FragColor = vec4(oColor.rgb,1.0 * oColor.a);
        }
        )glsl";

        CreateProgramStr("RenderRectEx", vertexStr, fragmentStr);
    }


    if (!IsProgram("FlatRenderCopy")) {
        constexpr const char* vertexStr = R"glsl(
        #version 330 core
        layout(location = 0) in vec4 aRect;

        out vec2 oUV;

        layout(std140) uniform ViewportBlock {
            vec2 uVievPort;
        };


        const vec2 uvs[6] = vec2[6](
            vec2(0.0, 0.0), // 0
            vec2(0.0, 1.0), // 1
            vec2(1.0, 0.0), // 2
            vec2(0.0, 1.0), // 3
            vec2(1.0, 1.0), // 4
            vec2(1.0, 0.0)  // 5
        );

        vec2 indexPos[6] = vec2[](
            vec2(0.0, -1.0), // Left Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, -1.0), // Right Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, 0.0),  // Right Up
            vec2(1.0, -1.0)  // Right Down
        );

        void main() {
            float ndcX = (aRect.x / uVievPort.x) * 2.0 - 1.0;
            float ndcY = 1.0 - (aRect.y / uVievPort.y) * 2.0;
            float ndcW = (aRect.z / uVievPort.x) * 2.0;
            float ndcH = (aRect.w / uVievPort.y) * 2.0;

	        vec2 localPos = indexPos[gl_VertexID % 6];

            vec2 finalPos = vec2(ndcX + localPos.x * ndcW, ndcY + localPos.y * ndcH);

            gl_Position = vec4(finalPos, 0.0, 1.0);

            oUV = uvs[gl_VertexID % 6];
        }
        )glsl";

        constexpr const char* fragmentStr = R"glsl(
        #version 330 core

        out vec4 FragColor;

        in vec2 oUV;

        uniform sampler2D texture1;

        void main(){
	        vec4 texcolor = texture(texture1,oUV);
	        FragColor = texcolor;
        }
        )glsl";

        CreateProgramStr("FlatRenderCopy", vertexStr, fragmentStr);
    }

    if (!IsProgram("RenderCopy")) {
        std::string  vertexStr = R"glsl(
        #version 330 core
        layout(location = 0) in vec4 aRect;
        layout(location = 1) in float aAlpha;
        layout(location = 2) in float aTexId;

        out vec2 oTexCoord;
        out float oAlpha;
        flat out int oTexId;


        layout(std140) uniform ViewportBlock {
            vec2 uVievPort;
        };


        const vec2 uvs[6] = vec2[6](
            vec2(0.0, 0.0), // 0
            vec2(0.0, 1.0), // 1
            vec2(1.0, 0.0), // 2
            vec2(0.0, 1.0), // 3
            vec2(1.0, 1.0), // 4
            vec2(1.0, 0.0)  // 5
        );

        vec2 indexPos[6] = vec2[](
            vec2(0.0, -1.0), // Left Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, -1.0), // Right Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, 0.0),  // Right Up
            vec2(1.0, -1.0)  // Right Down
        );

        void main() {
            float ndcX = (aRect.x / uVievPort.x) * 2.0 - 1.0;
            float ndcY = 1.0 - (aRect.y / uVievPort.y) * 2.0;
            float ndcW = (aRect.z / uVievPort.x) * 2.0;
            float ndcH = (aRect.w / uVievPort.y) * 2.0;

	        vec2 localPos = indexPos[gl_VertexID % 6];

            vec2 finalPos = vec2(ndcX + localPos.x * ndcW, ndcY + localPos.y * ndcH);

            gl_Position = vec4(finalPos, 0.0, 1.0);

            oTexCoord = uvs[gl_VertexID % 6];

            oAlpha = aAlpha / 255.0;

            oTexId = int(aTexId + 0.5);
        }
        )glsl";

        std::string fragmentStr = R"glsl(
        #version 330 core

        out vec4 FragColor;

        in vec2 oTexCoord;
        in float oAlpha;
        flat in int oTexId;

        uniform sampler2D uTextures [__MAXTEXSLOTSMACRO];


        void main(){
	        vec4 texColor;

	        __SWITCHGENMACRO;

	        texColor.a *= oAlpha;
	        FragColor = texColor;
        }
        )glsl";

        EmbedMaxTexMacro(fragmentStr, maxTexMacro);
        EmbedSwitchMacro(fragmentStr, switchStrMacro);

        CreateProgramStr("RenderCopy", vertexStr.c_str(), fragmentStr.c_str());
    }

    if (!IsProgram("RenderCopyPart")) {
        std::string vertexStr = R"glsl(
        #version 330 core
        layout(location = 0) in vec4 aRect;
        layout(location = 1) in vec4 aSourceRect;
        layout(location = 2) in float aAlpha;
        layout(location = 3) in float aTexId;

        out vec2 oTexCoord;
        out float oAlpha;
        flat out int oTexId;

        layout(std140) uniform ViewportBlock {
            vec2 uVievPort;
        };


        const vec2 uvs[6] = vec2[6](
            vec2(0.0, 0.0), // 0
            vec2(0.0, 1.0), // 1
            vec2(1.0, 0.0), // 2
            vec2(0.0, 1.0), // 3
            vec2(1.0, 1.0), // 4
            vec2(1.0, 0.0)  // 5
        );

        vec2 indexPos[6] = vec2[](
            vec2(0.0, -1.0), // Left Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, -1.0), // Right Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, 0.0),  // Right Up
            vec2(1.0, -1.0)  // Right Down
        );

        void main() {
            float ndcX = (aRect.x / uVievPort.x) * 2.0 - 1.0;
            float ndcY = 1.0 - (aRect.y / uVievPort.y) * 2.0;
            float ndcW = (aRect.z / uVievPort.x) * 2.0;
            float ndcH = (aRect.w / uVievPort.y) * 2.0;

	        vec2 localPos = indexPos[gl_VertexID % 6];

            vec2 finalPos = vec2(ndcX + localPos.x * ndcW, ndcY + localPos.y * ndcH);

            gl_Position = vec4(finalPos, 0.0, 1.0);

            vec2 texUvs = uvs[gl_VertexID % 6];

            float u = aSourceRect.x + texUvs.x * aSourceRect.z;
    
            float v0 = 1.0 - aSourceRect.y - aSourceRect.w; 
            float v = v0 + texUvs.y * aSourceRect.w;        

            oTexCoord = vec2(u, v);
            oAlpha = aAlpha / 255.0;

            oTexId = int(aTexId + 0.5);
        }
        )glsl";

        std::string  fragmentStr = R"glsl(
        #version 330 core

        out vec4 FragColor;

        in vec2 oTexCoord;
        in float oAlpha;
        flat in int oTexId;

        uniform sampler2D uTextures [__MAXTEXSLOTSMACRO];

        void main(){
	        vec4 texColor;

	        __SWITCHGENMACRO;

	        texColor.a *= oAlpha;
	        FragColor = texColor;
        }
        )glsl";

        EmbedMaxTexMacro(fragmentStr, maxTexMacro);
        EmbedSwitchMacro(fragmentStr, switchStrMacro);

        CreateProgramStr("RenderCopyPart", vertexStr.c_str(), fragmentStr.c_str());
    }


    if (!IsProgram("RenderCopyEx")) {
        std::string vertexStr = R"glsl(
        #version 330 core
        layout(location = 0) in vec4 aRect;
        layout(location = 1) in vec4 aSourceRect;
        layout(location = 2) in vec2 aAlphaRot;
        layout(location = 3) in vec2 aRotCenter;
        layout(location = 4) in float aTexId;


        out vec2 oTexCoord;
        out float oAlpha;
        flat out int oTexId;

        layout(std140) uniform ViewportBlock {
            vec2 uVievPort;
        };


        const vec2 uvs[6] = vec2[6](
            vec2(0.0, 1.0), // 0:
            vec2(0.0, 0.0), // 1
            vec2(1.0, 1.0), // 2: 
            vec2(0.0, 0.0), // 3: 
            vec2(1.0, 0.0), // 4: 
            vec2(1.0, 1.0)  // 5:
        );

        vec2 indexPos[6] = vec2[](
            vec2(0.0, 0.0), // Left Down
            vec2(0.0, 1.0), // Left Up
            vec2(1.0, 0.0), // Right Down
            vec2(0.0, 1.0), // Left Up
            vec2(1.0, 1.0), // Right Up
            vec2(1.0, 0.0)  // Right Down
        );

        void main() {   
            vec2 localPos = indexPos[gl_VertexID % 6];
            vec2 absolutePos = aRect.xy + (localPos * aRect.zw);

            vec2 posRelToPivot = absolutePos - aRotCenter;

            float rad = radians(aAlphaRot.y);
            float cosA = cos(rad);
            float sinA = sin(rad);
    
            // 2D Rotation Matrix
            vec2 rotatedPos;
            rotatedPos.x = posRelToPivot.x * cosA - posRelToPivot.y * sinA;
            rotatedPos.y = posRelToPivot.x * sinA + posRelToPivot.y * cosA;

            vec2 worldPos = aRotCenter + rotatedPos;

            float ndcX = (worldPos.x / uVievPort.x) * 2.0 - 1.0;
            float ndcY = 1.0 - (worldPos.y / uVievPort.y) * 2.0;

            gl_Position = vec4(ndcX, ndcY, 0.0, 1.0);

            vec2 texUvs = uvs[gl_VertexID % 6];
            float u = aSourceRect.x + (texUvs.x * aSourceRect.z);
            float v = aSourceRect.y + (texUvs.y * aSourceRect.w);  

            oTexCoord = vec2(u, v);
            oAlpha = aAlphaRot.x / 255.0;

            oTexId = int(aTexId + 0.5);
        }
        )glsl";

        std::string fragmentStr = R"glsl(
        #version 330 core

        out vec4 FragColor;

        in vec2 oTexCoord;
        in float oAlpha;
        flat in int oTexId;

        uniform sampler2D uTextures [__MAXTEXSLOTSMACRO];

        void main(){
	        vec4 texColor;

	        __SWITCHGENMACRO;

	        texColor.a *= oAlpha;
	        FragColor = texColor;
        }
        )glsl";


        EmbedMaxTexMacro(fragmentStr, maxTexMacro);
        EmbedSwitchMacro(fragmentStr, switchStrMacro);

        CreateProgramStr("RenderCopyEx", vertexStr.c_str(), fragmentStr.c_str());
    }

    if (!IsProgram("RenderCopyCircle")) {
        std::string vertexStr = R"glsl(
        #version 330 core
        layout(location = 0) in vec4 aRect;
        layout(location = 1) in vec2 aRadiusAlpha;
        layout(location = 2) in float aTexId;

        out vec2 oTexCoord;
        out vec2 oRadiusAlpha; 
        flat out int oTexId;

        layout(std140) uniform ViewportBlock {
            vec2 uVievPort;
        };

        const vec2 uvs[6] = vec2[6](
            vec2(0.0, 0.0), // 0
            vec2(0.0, 1.0), // 1
            vec2(1.0, 0.0), // 2
            vec2(0.0, 1.0), // 3
            vec2(1.0, 1.0), // 4
            vec2(1.0, 0.0)  // 5
        );

        vec2 indexPos[6] = vec2[](
            vec2(0.0, -1.0), // Left Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, -1.0), // Right Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, 0.0),  // Right Up
            vec2(1.0, -1.0)  // Right Down
        );

        void main() {
            float ndcX = (aRect.x / uVievPort.x) * 2.0 - 1.0;
            float ndcY = 1.0 - (aRect.y / uVievPort.y) * 2.0;
            float ndcW = (aRect.z / uVievPort.x) * 2.0;
            float ndcH = (aRect.w / uVievPort.y) * 2.0;

	        vec2 localPos = indexPos[gl_VertexID % 6];

            vec2 finalPos = vec2(ndcX + localPos.x * ndcW, ndcY + localPos.y * ndcH);
            gl_Position = vec4(finalPos, 0.0, 1.0);
            oTexCoord = uvs[gl_VertexID % 6];
            oRadiusAlpha = aRadiusAlpha;
            oRadiusAlpha.y /= 255.0 ;

            oTexId = int(aTexId + 0.5);
        }
        )glsl";

        std::string fragmentStr = R"glsl(
        #version 330 core
        in vec2 oTexCoord;
        in vec2 oRadiusAlpha; 
        flat in int oTexId;

        out vec4 FragColor;

        uniform sampler2D uTextures [__MAXTEXSLOTSMACRO];

        void main(){
            vec2 center = vec2(0.5, 0.5);

            float dist = distance(oTexCoord.xy, center);

            if (dist > oRadiusAlpha.x){ discard;}

            vec4 texColor;

	        __SWITCHGENMACRO;

            texColor.a *= oRadiusAlpha.y;
            FragColor = texColor;
        }
        )glsl";

        EmbedMaxTexMacro(fragmentStr, maxTexMacro);
        EmbedSwitchMacro(fragmentStr, switchStrMacro);

        CreateProgramStr("RenderCopyCircle", vertexStr.c_str(), fragmentStr.c_str());
    }

    if (!IsProgram("RenderCircle")) {
        constexpr const char* vertexStr = R"glsl(
        #version 330 core
        layout(location = 0) in vec4 aRect;
        layout(location = 1) in float aRadius;
        layout(location = 2) in float aPackedColor;

        out vec4 oColor;
        out vec2 oUV;
        out float oRadius; 

        layout(std140) uniform ViewportBlock {
            vec2 uVievPort;
        };


        vec2 indexPos[6] = vec2[](
            vec2(0.0, -1.0), // Left Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, -1.0), // Right Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, 0.0),  // Right Up
            vec2(1.0, -1.0)  // Right Down
        );

        vec4 unpackColor(float packedColor){
            uint col = floatBitsToUint(packedColor);

            float r = float((col >> 24) & 255u); 
            float g = float((col >> 16) & 255u); 
            float b = float((col >> 8)  & 255u);  
            float a = float(col & 255u);
            r /=255.0;
            g /=255.0;
            b /=255.0;
            a /=255.0;
            return vec4(r, g, b ,a);
        }

        const vec2 uvs[6] = vec2[6](
            vec2(0.0, 1.0), 
            vec2(0.0, 0.0), 
            vec2(1.0, 1.0), 
            vec2(0.0, 0.0),
            vec2(1.0, 0.0), 
            vec2(1.0, 1.0)  
        );

        void main() {
            float ndcX = (aRect.x / uVievPort.x) * 2.0 - 1.0;
            float ndcY = 1.0 - (aRect.y / uVievPort.y) * 2.0;
            float ndcW = (aRect.z / uVievPort.x) * 2.0;
            float ndcH = (aRect.w / uVievPort.y) * 2.0;

            vec2 localPos = indexPos[gl_VertexID % 6];

            vec2 finalPos = vec2(ndcX + localPos.x * ndcW, ndcY + localPos.y * ndcH);

            gl_Position = vec4(finalPos, 0.0, 1.0);
            oColor = unpackColor(aPackedColor);
            oUV = uvs[gl_VertexID % 6];
            oRadius = aRadius;
        }
        )glsl";

        constexpr const char* fragmentStr = R"glsl(
        #version 330 core
        in vec4 oColor;
        in vec2 oUV;
        in float oRadius; 

        out vec4 FragColor;

        void main(){
            vec2 center = vec2(0.5, 0.5);
            float dist = distance(oUV, center);
            if (dist > oRadius)
                discard;

            FragColor = vec4(oColor);
        }
        )glsl";

        CreateProgramStr("RenderCircle", vertexStr, fragmentStr);
    }

    if (!IsProgram("RenderCopyFilter")) {
        std::string vertexStr = R"glsl(
        #version 330 core
        layout(location = 0) in vec4 aRect;
        layout(location = 1) in vec4 aSourceRect;
        layout(location = 2) in float aColorPacked;
        layout(location = 3) in float aTexId;


        out vec2 oTexCoord;
        out vec4 oFilter;
        flat out int oTexId;

        layout(std140) uniform ViewportBlock {
            vec2 uVievPort;
        };


        const vec2 uvs[6] = vec2[6](
            vec2(0.0, 0.0), // 0
            vec2(0.0, 1.0), // 1
            vec2(1.0, 0.0), // 2
            vec2(0.0, 1.0), // 3
            vec2(1.0, 1.0), // 4
            vec2(1.0, 0.0)  // 5
        );

        vec2 indexPos[6] = vec2[](
            vec2(0.0, -1.0), // Left Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, -1.0), // Right Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, 0.0),  // Right Up
            vec2(1.0, -1.0)  // Right Down
        );

        vec4 unpackColor(float packedColor){
            uint col = floatBitsToUint(packedColor);

            float r = float((col >> 24) & 255u); 
            float g = float((col >> 16) & 255u); 
            float b = float((col >> 8)  & 255u);  
            float a = float(col & 255u);
            r /=255.0;
            g /=255.0;
            b /=255.0;
            a /=255.0;
            return vec4(r, g, b ,a);
        }

        void main() {
            float ndcX = (aRect.x / uVievPort.x) * 2.0 - 1.0;
            float ndcY = 1.0 - (aRect.y / uVievPort.y) * 2.0;
            float ndcW = (aRect.z / uVievPort.x) * 2.0;
            float ndcH = (aRect.w / uVievPort.y) * 2.0;

            vec2 localPos = indexPos[gl_VertexID % 6];

            vec2 finalPos = vec2(ndcX + localPos.x * ndcW, ndcY + localPos.y * ndcH);

            gl_Position = vec4(finalPos, 0.0, 1.0);

            vec2 texUvs = uvs[gl_VertexID % 6];

            float u = aSourceRect.x + texUvs.x * aSourceRect.z;

            float v0 = 1.0 - aSourceRect.y - aSourceRect.w; 
            float v = v0 + texUvs.y * aSourceRect.w;        

            oTexCoord = vec2(u, v);

            oFilter = unpackColor(aColorPacked);

            oTexId = int(aTexId + 0.5);
        }
        )glsl";

        std::string fragmentStr = R"glsl(
        #version 330 core
        out vec4 FragColor;

        in vec2 oTexCoord;
        in vec4 oFilter;
        flat in int oTexId;

        uniform sampler2D uTextures [__MAXTEXSLOTSMACRO];


        void main(){
            vec4 texColor;

	        __SWITCHGENMACRO;

	        texColor *= oFilter; 
	        FragColor = texColor;
        }
        )glsl";

        EmbedMaxTexMacro(fragmentStr, maxTexMacro);
        EmbedSwitchMacro(fragmentStr, switchStrMacro);

        CreateProgramStr("RenderCopyFilter", vertexStr.c_str(), fragmentStr.c_str());
    }

    if (!IsProgram("RenderRoundedRectangle")) {
        constexpr const char* vertexStr = R"glsl(
        #version 330 core
        layout(location = 0) in vec4 aRect;
        layout(location = 1) in float aColorPacked;
        layout(location = 2) in float aRounding;

        out vec4 oColor;
        out vec2 oUV;
        out vec2 oWH;
        out float oRounding;

        layout(std140) uniform ViewportBlock {
            vec2 uVievPort;
        };

        vec2 indexPos[6] = vec2[](
            vec2(0.0, -1.0), // Left Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, -1.0), // Right Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, 0.0),  // Right Up
            vec2(1.0, -1.0)  // Right Down
        );

        const vec2 uvs[6] = vec2[6](
            vec2(0.0, 1.0), 
            vec2(0.0, 0.0), 
            vec2(1.0, 1.0), 
            vec2(0.0, 0.0), 
            vec2(1.0, 0.0),
            vec2(1.0, 1.0)  
        );

        vec4 unpackColor(float packedColor){
            uint col = floatBitsToUint(packedColor);

            float r = float((col >> 24) & 255u); 
            float g = float((col >> 16) & 255u); 
            float b = float((col >> 8)  & 255u);  
            float a = float(col & 255u);
            r /=255.0;
            g /=255.0;
            b /=255.0;
            a /=255.0;
            return vec4(r, g, b ,a);
        }

        void main() {
            float ndcX = (aRect.x / uVievPort.x) * 2.0 - 1.0;
            float ndcY = 1.0 - (aRect.y / uVievPort.y) * 2.0;
            float ndcW = (aRect.z / uVievPort.x) * 2.0;
            float ndcH = (aRect.w / uVievPort.y) * 2.0;

            vec2 localPos = indexPos[gl_VertexID % 6];

            vec2 finalPos = vec2(ndcX + localPos.x * ndcW, ndcY + localPos.y * ndcH);

            gl_Position = vec4(finalPos, 0.0, 1.0);

            // Unpacks 32 float into vec4 (reversed)
            oColor = unpackColor(aColorPacked); 
            oUV = uvs[gl_VertexID % 6];
            oWH = aRect.zw;
            oRounding = aRounding;
        }
        )glsl";

        constexpr const char* fragmentStr = R"glsl(
        #version 330 core

        out vec4 FragColor;

        in vec4 oColor;
        in vec2 oUV;
        in vec2 oWH;
        in float oRounding;

        float roundedBoxSDF(vec2 p, vec2 size, float r){
            float safeR = min(r, min(size.x, size.y) * 0.5);
            vec2 halfSize = size * 0.5;
            vec2 d = abs(p) - halfSize + safeR;
    
            return length(max(d, 0.0)) + min(max(d.x, d.y), 0.0) - safeR;
        }

        void main(){
            vec2 pX = oUV * oWH - oWH * 0.5;

            float d = roundedBoxSDF(pX, oWH, oRounding);

            float alpha = 1.0 - smoothstep(-1.0, 1.0, d);

            if (alpha <= 0.001) discard;

            FragColor = vec4(oColor.rgb, oColor.a * alpha);
        }
        )glsl";

        CreateProgramStr("RenderRoundedRectangle", vertexStr, fragmentStr);
    }

    if (!IsProgram("RenderCopyRounded")) {
        std::string vertexStr = R"glsl(
        #version 330 core
        layout(location = 0) in vec4 aRect;
        layout(location = 1) in float aAlpha;
        layout(location = 2) in float aRounding;
        layout(location = 3) in float aTexId;

        out vec2 oTexCoord;
        out vec2 oWH;
        out float oAlpha;
        out float oRounding;
        flat out int oTexId;

        layout(std140) uniform ViewportBlock {
            vec2 uVievPort;
        };


        vec2 indexPos[6] = vec2[](
            vec2(0.0, -1.0), // Left Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, -1.0), // Right Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, 0.0),  // Right Up
            vec2(1.0, -1.0)  // Right Down
        );

        const vec2 uvs[6] = vec2[6](
            vec2(0.0, 0.0), // 0
            vec2(0.0, 1.0), // 1
            vec2(1.0, 0.0), // 2
            vec2(0.0, 1.0), // 3
            vec2(1.0, 1.0), // 4
            vec2(1.0, 0.0)  // 5
        );

        void main() {
            float ndcX = (aRect.x / uVievPort.x) * 2.0 - 1.0;
            float ndcY = 1.0 - (aRect.y / uVievPort.y) * 2.0;
            float ndcW = (aRect.z / uVievPort.x) * 2.0;
            float ndcH = (aRect.w / uVievPort.y) * 2.0;

	        vec2 localPos = indexPos[gl_VertexID % 6];

            vec2 finalPos = vec2(ndcX + localPos.x * ndcW, ndcY + localPos.y * ndcH);

            gl_Position = vec4(finalPos, 0.0, 1.0);

            oTexCoord = uvs[gl_VertexID % 6];
            oWH = aRect.zw;
            oAlpha = aAlpha / 255.0;
            oRounding = aRounding;

            oTexId = int(aTexId + 0.5);
        }
        )glsl";

        std::string fragmentStr = R"glsl(
        #version 330 core

        out vec4 FragColor;

        in vec2 oTexCoord;
        in vec2 oWH;
        in float oAlpha;
        in float oRounding;
        flat in int oTexId;

        uniform sampler2D uTextures [__MAXTEXSLOTSMACRO];

        float roundedBoxSDF(vec2 p, vec2 size, float r){
            float safeR = min(r, min(size.x, size.y) * 0.5);
            vec2 halfSize = size * 0.5;
            vec2 d = abs(p) - halfSize + safeR;
    
            return length(max(d, 0.0)) + min(max(d.x, d.y), 0.0) - safeR;
        }

        void main(){

            vec2 pX = oTexCoord * oWH - oWH * 0.5;
            float d = roundedBoxSDF(pX, oWH, oRounding);

            float alpha = 1.0 - smoothstep(-1.0, 1.0, d);

            if (alpha <= 0.001) discard;
            
            vec4 texColor;

	        __SWITCHGENMACRO;
	        texColor.a *= oAlpha * alpha;

	        FragColor = texColor;
        }
        )glsl";

        EmbedMaxTexMacro(fragmentStr, maxTexMacro);
        EmbedSwitchMacro(fragmentStr, switchStrMacro);

        CreateProgramStr("RenderCopyRounded", vertexStr.c_str(), fragmentStr.c_str());
    }

    if (!IsProgram("RenderBorder")) {
        constexpr const char* vertexStr = R"glsl(
        #version 330 core
        layout(location = 0) in vec4 aRect;
        layout(location = 1) in float aColorPacked;
        layout(location = 2) in float aWidth;

        out vec4 oColor;
        out vec2 oUV;
        out vec2 oRectSize;
        out float oWidth;

        layout(std140) uniform ViewportBlock {
            vec2 uVievPort;
        };


        vec4 unpackColor(float packedColor){
            uint col = floatBitsToUint(packedColor);

            float r = float((col >> 24) & 255u); 
            float g = float((col >> 16) & 255u); 
            float b = float((col >> 8)  & 255u);  
            float a = float(col & 255u);
            r /=255.0;
            g /=255.0;
            b /=255.0;
            a /=255.0;
            return vec4(r, g, b ,a);
        }

        vec2 indexPos[6] = vec2[](
            vec2(0.0, -1.0), // Left Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, -1.0), // Right Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, 0.0),  // Right Up
            vec2(1.0, -1.0)  // Right Down
        );

        const vec2 uvs[6] = vec2[6](
            vec2(0.0, 0.0), // 0
            vec2(0.0, 1.0), // 1
            vec2(1.0, 0.0), // 2
            vec2(0.0, 1.0), // 3
            vec2(1.0, 1.0), // 4
            vec2(1.0, 0.0)  // 5
        );

        void main() {
            float ndcX = (aRect.x / uVievPort.x) * 2.0 - 1.0;
            float ndcY = 1.0 - (aRect.y / uVievPort.y) * 2.0;
            float ndcW = (aRect.z / uVievPort.x) * 2.0;
            float ndcH = (aRect.w / uVievPort.y) * 2.0;

            vec2 localPos = indexPos[gl_VertexID % 6];

            vec2 finalPos = vec2(ndcX + localPos.x * ndcW, ndcY + localPos.y * ndcH);

            gl_Position = vec4(finalPos, 0.0, 1.0);

            oColor = unpackColor(aColorPacked);

            oUV.xy = uvs[gl_VertexID % 6];
            oRectSize = aRect.zw;
            oWidth = aWidth;
        }
        )glsl";

        constexpr const char* fragmentStr = R"glsl(
        #version 330 core

        in vec4 oColor;
        in vec2 oUV;
        in vec2 oRectSize;
        in float oWidth;

        out vec4 FragColor;


        float boxSDF(vec2 p, vec2 size) {
            vec2 d = abs(p - size * 0.5) - (size * 0.5);
            return length(max(d, 0.0)) + min(max(d.x, d.y), 0.0);
        }

        void main(){
            vec2 p_px = oUV * oRectSize;
    
            float d = boxSDF(p_px, oRectSize);

            float finalAlpha = smoothstep(-oWidth - 1.0, -oWidth, d);

            if (finalAlpha <= 0.001) discard;

            FragColor = vec4(oColor.rgb, oColor.a * finalAlpha);
        }
        )glsl";

        CreateProgramStr("RenderBorder", vertexStr, fragmentStr);
    }

    if (!IsProgram("RenderRoundedBorder")) {
        constexpr const char* vertexStr = R"glsl(
        #version 330 core
        layout(location = 0) in vec4 aRect;
        layout(location = 1) in float aColorPacked;
        layout(location = 2) in float aWidth;
        layout(location = 3) in float aRoundingSize;

        out vec4 oColor;
        out vec2 oUV;
        out vec2 oRectSize;
        out float oWidth;
        out float oRoundingSize;

        layout(std140) uniform ViewportBlock {
            vec2 uVievPort;
        };

        vec4 unpackColor(float packedColor){
            uint col = floatBitsToUint(packedColor);

            float r = float((col >> 24) & 255u); 
            float g = float((col >> 16) & 255u); 
            float b = float((col >> 8)  & 255u);  
            float a = float(col & 255u);
            r /=255.0;
            g /=255.0;
            b /=255.0;
            a /=255.0;
            return vec4(r, g, b ,a);
        }

        vec2 indexPos[6] = vec2[](
            vec2(0.0, -1.0), // Left Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, -1.0), // Right Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, 0.0),  // Right Up
            vec2(1.0, -1.0)  // Right Down
        );

        const vec2 uvs[6] = vec2[6](
            vec2(0.0, 0.0), // 0
            vec2(0.0, 1.0), // 1
            vec2(1.0, 0.0), // 2
            vec2(0.0, 1.0), // 3
            vec2(1.0, 1.0), // 4
            vec2(1.0, 0.0)  // 5
        );

        void main() {
            float ndcX = (aRect.x / uVievPort.x) * 2.0 - 1.0;
            float ndcY = 1.0 - (aRect.y / uVievPort.y) * 2.0;
            float ndcW = (aRect.z / uVievPort.x) * 2.0;
            float ndcH = (aRect.w / uVievPort.y) * 2.0;

            vec2 localPos = indexPos[gl_VertexID % 6];

            vec2 finalPos = vec2(ndcX + localPos.x * ndcW, ndcY + localPos.y * ndcH);

            gl_Position = vec4(finalPos, 0.0, 1.0);

            oColor = unpackColor(aColorPacked);

            oUV.xy = uvs[gl_VertexID % 6];
            oRectSize = aRect.zw;
            oWidth = aWidth;
            oRoundingSize = aRoundingSize;
        }
        )glsl";

        constexpr const char* fragmentStr = R"glsl(
        #version 330 core

        in vec4 oColor;
        in vec2 oUV;
        in vec2 oRectSize;
        in float oWidth;
        in float oRoundingSize;

        out vec4 FragColor;


        float roundedBoxSDF(vec2 p, vec2 size, float r){
            vec2 d = abs(p - size * 0.5) - (size * 0.5 - vec2(r));
            return length(max(d, 0.0)) + min(max(d.x, d.y), 0.0) - r; 
        }

        void main(){
            vec2 pPX = oUV * oRectSize;

            float d = roundedBoxSDF(pPX, oRectSize, oRoundingSize);

            float alphaOuter = 1.0 - smoothstep(0.0, 1.0, d);

            float alphaInner = 1.0 - smoothstep(0.0, 1.0, d + oWidth);

            float finalAlpha = alphaOuter - alphaInner;

            finalAlpha = clamp(finalAlpha, 0.0, 1.0);

            if (finalAlpha <= 0.001) discard;

            FragColor = vec4(oColor.rgb, oColor.a * finalAlpha);
        }
        )glsl";

        CreateProgramStr("RenderRoundedBorder", vertexStr, fragmentStr);
    }

    if (!IsProgram("RenderMasked")) {
        std::string vertexStr = R"glsl(
        #version 330 core
        layout(location = 0) in vec4 aRect;
        layout(location = 1) in vec4 aSourceRect;
        layout(location = 2) in float aAlpha;
        layout(location = 3) in float aTexId;
        layout(location = 4) in float aTexId2;

        out vec4 oTexCoord;
        out float oAlpha;
        flat out int oTexId;
        flat out int oTexId2;

        layout(std140) uniform ViewportBlock {
            vec2 uVievPort;
        };


        const vec2 uvs[6] = vec2[6](
            vec2(0.0, 0.0), // 0
            vec2(0.0, 1.0), // 1
            vec2(1.0, 0.0), // 2
            vec2(0.0, 1.0), // 3
            vec2(1.0, 1.0), // 4
            vec2(1.0, 0.0)  // 5
        );

        vec2 indexPos[6] = vec2[](
            vec2(0.0, -1.0), // Left Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, -1.0), // Right Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, 0.0),  // Right Up
            vec2(1.0, -1.0)  // Right Down
        );

        void main() {
            float ndcX = (aRect.x / uVievPort.x) * 2.0 - 1.0;
            float ndcY = 1.0 - (aRect.y / uVievPort.y) * 2.0;
            float ndcW = (aRect.z / uVievPort.x) * 2.0;
            float ndcH = (aRect.w / uVievPort.y) * 2.0;

	        vec2 localPos = indexPos[gl_VertexID % 6];

            vec2 finalPos = vec2(ndcX + localPos.x * ndcW, ndcY + localPos.y * ndcH);

            gl_Position = vec4(finalPos, 0.0, 1.0);

            vec2 texUvs = uvs[gl_VertexID % 6];

            float u = aSourceRect.x + texUvs.x * aSourceRect.z;
    
            float v0 = 1.0 - aSourceRect.y - aSourceRect.w; 
            float v = v0 + texUvs.y * aSourceRect.w;        

            oTexCoord = vec4(vec2(u, v),uvs[gl_VertexID % 6]);
            oAlpha = aAlpha / 255.0;

            oTexId = int(aTexId +0.5);
            oTexId2 = int(aTexId2 +0.5);
        }
        )glsl";

        std::string fragmentStr = R"glsl(
        #version 330 core

        out vec4 FragColor;

        in vec4 oTexCoord;
        in float oAlpha;
        flat in int oTexId;
        flat in int oTexId2;

        uniform sampler2D uTextures [__MAXTEXSLOTSMACRO];

        __SWITCHFUNGENMACRO


        void main(){
	        //vec4 texcolor = texture(texture1,oTexCoord.xy);
	        //vec4 texcolor2 = texture(texture2,oTexCoord.zw);
	        vec4 texColor  = SwitchTex(oTexId, oTexCoord.xy);
	        vec4 texColor2 = SwitchTex(oTexId2, oTexCoord.zw);

	        texColor.a *= oAlpha;
	        FragColor = vec4(texColor.r * texColor2.r, texColor.g * texColor2.g, 
		        texColor.b * texColor2.b, texColor.a);
        }
        )glsl";

        EmbedMaxTexMacro(fragmentStr, maxTexMacro);
        EmbedSwitchFunMacro(fragmentStr, switchFunStrMacro);

        CreateProgramStr("RenderMasked", vertexStr.c_str(), fragmentStr.c_str());
    }


    if (!IsProgram("RenderDoubleMasked")) {
        constexpr const char* vertexStr = R"glsl(
        #version 330 core
        layout(location = 0) in vec4 aRect;
        layout(location = 1) in vec4 aSourceRect;
        layout(location = 2) in vec4 aSourceRectTwo;
        layout(location = 3) in float aAlpha;

        out vec4 oTexCoord;
        out float oAlpha;

        layout(std140) uniform ViewportBlock {
            vec2 uVievPort;
        };


        const vec2 uvs[6] = vec2[6](
            vec2(0.0, 0.0), // 0
            vec2(0.0, 1.0), // 1
            vec2(1.0, 0.0), // 2
            vec2(0.0, 1.0), // 3
            vec2(1.0, 1.0), // 4
            vec2(1.0, 0.0)  // 5
        );

        vec2 indexPos[6] = vec2[](
            vec2(0.0, -1.0), // Left Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, -1.0), // Right Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, 0.0),  // Right Up
            vec2(1.0, -1.0)  // Right Down
        );

        void main() {
            float ndcX = (aRect.x / uVievPort.x) * 2.0 - 1.0;
            float ndcY = 1.0 - (aRect.y / uVievPort.y) * 2.0;
            float ndcW = (aRect.z / uVievPort.x) * 2.0;
            float ndcH = (aRect.w / uVievPort.y) * 2.0;

	        vec2 localPos = indexPos[gl_VertexID % 6];

            vec2 finalPos = vec2(ndcX + localPos.x * ndcW, ndcY + localPos.y * ndcH);

            gl_Position = vec4(finalPos, 0.0, 1.0);

            vec2 texUvs = uvs[gl_VertexID % 6];

            float u = aSourceRect.x + texUvs.x * aSourceRect.z;
    
            float v0 = 1.0 - aSourceRect.y - aSourceRect.w; 
            float v = v0 + texUvs.y * aSourceRect.w;  
    
            float uTwo = aSourceRectTwo.x + texUvs.x * aSourceRectTwo.z;
    
            float v0Two = 1.0 - aSourceRectTwo.y - aSourceRectTwo.w; 
            float vTwo = v0Two + texUvs.y * aSourceRectTwo.w;  

            oTexCoord = vec4(vec2(u, v),vec2(uTwo, vTwo));
            oAlpha = aAlpha / 255.0;
        }
        )glsl";

        constexpr const char* fragmentStr = R"glsl(
        #version 330 core

        out vec4 FragColor;

        in vec4 oTexCoord;
        in float oAlpha;

        uniform sampler2D texture1;
        uniform sampler2D texture2;


        void main(){
	        vec4 texcolor = texture(texture1,oTexCoord.xy);
	        vec4 texcolor2 = texture(texture2,oTexCoord.zw);
	        texcolor.a *= oAlpha;
	        FragColor = vec4(texcolor.r * texcolor2.r, texcolor.g * texcolor2.g, 
		        texcolor.b * texcolor2.b, texcolor.a);
        }
        )glsl";

        CreateProgramStr("RenderDoubleMasked", vertexStr, fragmentStr);
    }

    if (!IsProgram("RenderShape")) {
        constexpr const char* vertexStr = R"glsl(
        #version 330 core
        layout(location = 0) in vec4 aRect;
        layout(location = 1) in float aColorPacked;

        out vec4 oFilter;
        out vec2 oUV;

        layout(std140) uniform ViewportBlock {
            vec2 uVievPort;
        };


        const vec2 uvs[6] = vec2[6](
            vec2(0.0, 0.0), // 0
            vec2(0.0, 1.0), // 1
            vec2(1.0, 0.0), // 2
            vec2(0.0, 1.0), // 3
            vec2(1.0, 1.0), // 4
            vec2(1.0, 0.0)  // 5
        );

        vec2 indexPos[6] = vec2[](
            vec2(0.0, -1.0), // Left Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, -1.0), // Right Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, 0.0),  // Right Up
            vec2(1.0, -1.0)  // Right Down
        );

        vec4 unpackColor(float packedColor){
            uint col = floatBitsToUint(packedColor);

            float r = float((col >> 24) & 255u); 
            float g = float((col >> 16) & 255u); 
            float b = float((col >> 8)  & 255u);  
            float a = float(col & 255u);
            r /=255.0;
            g /=255.0;
            b /=255.0;
            a /=255.0;
            return vec4(r, g, b ,a);
        }

        void main() {
            float ndcX = (aRect.x / uVievPort.x) * 2.0 - 1.0;
            float ndcY = 1.0 - (aRect.y / uVievPort.y) * 2.0;
            float ndcW = (aRect.z / uVievPort.x) * 2.0;
            float ndcH = (aRect.w / uVievPort.y) * 2.0;

            vec2 localPos = indexPos[gl_VertexID % 6];

            vec2 finalPos = vec2(ndcX + localPos.x * ndcW, ndcY + localPos.y * ndcH);

            gl_Position = vec4(finalPos, 0.0, 1.0);

            oFilter = unpackColor(aColorPacked);
            oUV = uvs[gl_VertexID % 6];
        }
        )glsl";

        constexpr const char* fragmentStr = R"glsl(
        #version 330 core
        out vec4 FragColor;

        in vec2 oUV;
        in vec4 oFilter;

        uniform sampler2D texture1;

        void main(){
	        vec4 texcolor = texture(texture1,oUV);
	        vec4 finalColor = oFilter;
	        finalColor.a = texcolor.a * oFilter.a;
	        FragColor = finalColor;
        }
        )glsl";

        CreateProgramStr("RenderShape", vertexStr, fragmentStr);
    }

    if (!IsProgram("RenderShadow")) {
        constexpr const char* vertexStr = R"glsl(
        #version 330 core
        layout(location = 0) in vec4 aRect;
        layout(location = 1) in float aColorPacked;
        layout(location = 2) in vec3 aLightPos;

        out vec4 oFilter;
        out vec2 oUV;

        layout(std140) uniform ViewportBlock {
            vec2 uVievPort;
        };


        const vec2 uvs[6] = vec2[6](
            vec2(0.0, 0.0), // 0
            vec2(0.0, 1.0), // 1
            vec2(1.0, 0.0), // 2
            vec2(0.0, 1.0), // 3
            vec2(1.0, 1.0), // 4
            vec2(1.0, 0.0)  // 5
        );

        vec2 indexPos[6] = vec2[](
            vec2(0.0, -1.0), // Left Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, -1.0), // Right Down
            vec2(0.0, 0.0),  // Left Up
            vec2(1.0, 0.0),  // Right Up
            vec2(1.0, -1.0)  // Right Down
        );

        vec4 unpackColor(float packedColor){
            uint col = floatBitsToUint(packedColor);

            float r = float((col >> 24) & 255u); 
            float g = float((col >> 16) & 255u); 
            float b = float((col >> 8)  & 255u);  
            float a = float(col & 255u);
            r /=255.0;
            g /=255.0;
            b /=255.0;
            a /=255.0;
            return vec4(r, g, b ,a);
        }

        void main() {
            float x = aRect.x;
            float y = aRect.y;
            float w = aRect.z;
            float h = aRect.w;

            vec2 centerDown = vec2(x + (aRect.z *0.5), y + h);
            vec2 dir = centerDown - aLightPos.xy;
            float len = length(dir);

            vec2 dirNorm = vec2(0.0);
            if (length(dir) > 0.001) {
                dirNorm = normalize(dir); 
            }

            vec2 localPos = indexPos[gl_VertexID % 6];
            float isTop = 1.0 - abs(localPos.y); // Only top verticles are moved down ones (one the feet stay in place)

            float shadowLen = h / max(0.1 , aLightPos.z); // To remember rect.w is rect.h
            vec2 shadowOffset = dirNorm * shadowLen * isTop;

            vec2 flatPos = vec2(x + localPos.x * w, y + h);

            vec2 worldPos = flatPos + shadowOffset;


            float ndcX = (worldPos.x / uVievPort.x) * 2.0 - 1.0;
            float ndcY = 1.0 - (worldPos.y / uVievPort.y) * 2.0;


            gl_Position = vec4(ndcX, ndcY, 0.0, 1.0);

            vec2 texUvs = uvs[gl_VertexID % 6];

            oFilter = unpackColor(aColorPacked);
            oUV = uvs[gl_VertexID % 6];
        }
        )glsl";

        constexpr const char* fragmentStr = R"glsl(
        #version 330 core
        out vec4 FragColor;

        in vec2 oUV;
        in vec4 oFilter;

        uniform sampler2D texture1;

        void main(){
	        vec4 texcolor = texture(texture1,oUV);
	        vec4 finalColor = oFilter;
	        finalColor.a = texcolor.a * oFilter.a;
	        FragColor = finalColor;
        }
        )glsl";

        CreateProgramStr("RenderShadow", vertexStr, fragmentStr);
    }

    if (!IsProgram("RenderUPR")) {
        constexpr const char* vertexStr = R"glsl(
        #version 330 core
        layout(location = 0) in vec4 aRect;
        layout(location = 1) in vec4 aVecOne;
        layout(location = 2) in vec4 aVecTwo;
        layout(location = 3) in float aLastVal;
        layout(location = 4) in float aShaderId;

        out vec4 oVecOne;
        out vec4 oVecTwo;
        out vec2 oVecThree;
        flat out int oShaderId;

        layout(std140) uniform ViewportBlock {
            vec2 uVievPort;
        };


        const vec2 uvs[6] = vec2[6](
            vec2(0.0, 0.0), 
            vec2(0.0, 1.0), 
            vec2(1.0, 0.0), 
            vec2(0.0, 1.0), 
            vec2(1.0, 1.0), 
            vec2(1.0, 0.0)  
        );

        vec2 indexPos[6] = vec2[](
            vec2(0.0, 1.0), // Left Down
            vec2(0.0, 0.0), // Left Up
            vec2(1.0, 1.0), // Right Down
            vec2(0.0, 0.0), // Left Up
            vec2(1.0, 0.0), // Right Up
            vec2(1.0, 1.0)  // Right Down
        );


        vec2 unpackHalfColor(float packedColor){
	        int col = int(packedColor);
	        float r  = float((col >> 8) & 255); // in RG it would be R
	        float g = float(col & 255); // This would be B
	        r /=255.0;
	        g /=255.0;
	        return vec2(r, g);
        }

        vec4 GetStandardPos(vec4 aRect){
            vec2 localPos = indexPos[gl_VertexID % 6];
            vec2 absolutePos = aRect.xy + (localPos * aRect.zw);
            float ndcX = (absolutePos.x / uVievPort.x) * 2.0 - 1.0;
            float ndcY = 1.0 - (absolutePos.y / uVievPort.y) * 2.0;
    
            return vec4(ndcX, ndcY, 0.0, 1.0);
        }

        vec4 GetRotPos(vec4 aRect, float rot, vec2 rotCenter){
            vec2 localPos = indexPos[gl_VertexID % 6];
    
            vec2 absolutePos = aRect.xy + (localPos * aRect.zw);

            vec2 posRelToPivot = absolutePos - rotCenter;

            float rad = radians(rot);
            float cosA = cos(rad);
            float sinA = sin(rad);
    
            // 2D Rotation Matrix
            vec2 rotatedPos;
            rotatedPos.x = posRelToPivot.x * cosA - posRelToPivot.y * sinA;
            rotatedPos.y = posRelToPivot.x * sinA + posRelToPivot.y * cosA;

            vec2 worldPos = rotCenter + rotatedPos;

            float ndcX = (worldPos.x / uVievPort.x) * 2.0 - 1.0;
            float ndcY = 1.0 - (worldPos.y / uVievPort.y) * 2.0;

            return vec4(ndcX, ndcY, 0.0, 1.0);
        }

        vec2 CalcUVS(vec4 source){
            vec2 texUvs = uvs[gl_VertexID % 6]; 
            float u = source.x + (texUvs.x * source.z);
            float v0 = 1.0 - source.y - source.w; 
            float v = v0 + (texUvs.y * source.w);

            return vec2(u, v);
        }


        void main() {
	        oShaderId = int(aShaderId);

            switch(oShaderId){
                case 0:{ // Render Rect
                    gl_Position = GetStandardPos(aRect);
                    oVecOne = aVecOne / 255.0;
                    break;
                }
                case 1:{ // Render Rect EX
                    gl_Position = GetRotPos(aRect,aVecTwo.x, vec2(aVecTwo.y, aVecTwo.z));
                    oVecOne = aVecOne / 255.0;
                    break;
                }
                case 2:{ // Render Copy
                    gl_Position = GetStandardPos(aRect);
                    oVecOne.xy = uvs[gl_VertexID % 6]; //UV
                    oVecOne.z = aVecOne.x / 255.0; //Alpha
                    break;
                }
                case 3:{ // Render Copy Part 
                    gl_Position = GetStandardPos(aRect);
                    oVecOne.xy = CalcUVS(aVecOne);
                    oVecOne.z = aVecTwo.x / 255.0;  //Alpha
                    break;
                }
                case 4:{ // Render Copy Ex
                    gl_Position = GetRotPos(aRect,aVecTwo.y, vec2(aVecTwo.z, aVecTwo.w));
                    oVecOne.xy = CalcUVS(aVecOne);
                    oVecOne.z = aVecTwo.x / 255.0;  //Alpha
                    break;
                }
                case 5:{ // Render Copy Circle
                    gl_Position = GetStandardPos(aRect);
                    oVecOne.xy = uvs[gl_VertexID % 6]; //UV
                    oVecOne.z = aVecOne.x; // radius 
                    oVecOne.w = aVecOne.y / 255.0;  //Alpha
                    break;
                }
                case 6:{ // Render  Circle
                    gl_Position = GetStandardPos(aRect);
                    oVecOne = aVecOne / 255.0;
                    oVecTwo.xy = uvs[gl_VertexID % 6]; //UV
                    oVecTwo.z = aVecTwo.x; // radius 
                    break;
                }
                case 7:{ // Render  Rounded Rect 
                    gl_Position = GetStandardPos(aRect);
                    oVecOne = aVecOne / 255.0;
                    oVecTwo.xy = uvs[gl_VertexID % 6]; //UV
                    oVecTwo.zw = aRect.zw; // Rect width and Height
                    oVecThree.x = aVecTwo.x; // Rounding Radius
                    break;
                }
                case 8:{ // Render Copy Rounded Rect 
                    gl_Position = GetStandardPos(aRect);
                    oVecOne.xy = uvs[gl_VertexID % 6];
                    oVecOne.zw = aRect.zw; // Rect width and Height
                    oVecTwo.x = aVecOne.x / 255.0;  //Alpha
                    oVecTwo.y = aVecOne.y; // Rounding Radius
                    break;
                }

                case 9:{ // Render Copy Filtered 
                    gl_Position = GetStandardPos(aRect);
                    oVecOne.xy = CalcUVS(aVecOne); // UV
                    oVecTwo.rgb = aVecTwo.rgb / 255.0;  // Color.rgb
                    oVecTwo.a = aVecTwo.a / 255.0;  //Alpha
                    break;
                }
                case 10:{ // Render Border
                    gl_Position = GetStandardPos(aRect);
                    oVecOne.xy = uvs[gl_VertexID % 6]; // UV
                    oVecOne.zw = aRect.zw; // Rect width and Height
                    oVecTwo = aVecOne / 255.0; //Color + alpha
                    oVecThree.x = aVecTwo.x;
                    break;
                }
                case 11:{ // Render Rounded Border
                    gl_Position = GetStandardPos(aRect);
                    oVecOne.xy = uvs[gl_VertexID % 6]; // UV
                    oVecOne.zw = aRect.zw; // Rect width and Height
                    oVecTwo = aVecOne / 255.0; //Color + alpha
                    oVecThree.x = aVecTwo.x; // width
                    oVecThree.y = aVecTwo.y; // rounding size
                    break;
                }
                case 12:{ // Render Masked
                    gl_Position = GetStandardPos(aRect);
                    vec2 firstTexCoord = CalcUVS(aVecOne); // UV of sourced tex
                    oVecOne = vec4(firstTexCoord,uvs[gl_VertexID % 6]);
                    oVecTwo.x = aVecTwo.x / 255.0;  //Alpha
                    break;
                }
                case 13:{ // Render Double Masked
                    gl_Position = GetStandardPos(aRect);
                    vec2 firstTexCoord = CalcUVS(aVecOne); // UV of sourced tex
                    vec2 secondTexCoord = CalcUVS(aVecTwo); // UV of sourced tex
                    oVecOne = vec4(firstTexCoord,secondTexCoord);
                    oVecTwo.x = aLastVal / 255.0;  //Alpha
                    break;
                }
                case 14:{ // Render Shape
                    gl_Position = GetStandardPos(aRect);
                    oVecOne.xy = uvs[gl_VertexID % 6]; //UV
                    oVecTwo = aVecOne / 255.0;
                    break;
                }
                case 15:{ // Render Shadow
                    float x = aRect.x;
                    float y = aRect.y;
                    float w = aRect.z;
                    float h = aRect.w;
                    vec3 aLightPos = aVecTwo.xyz;
                    vec2 centerDown = vec2(x + (w *0.5), y + h);
                    vec2 dir = centerDown - aLightPos.xy;
                    float len = length(dir);

                    vec2 dirNorm = vec2(0.0);
                    if (length(dir) > 0.001) {
                        dirNorm = normalize(dir); 
                    }

                    vec2 localPos = indexPos[gl_VertexID % 6];
                    float isTop = 1.0 - abs(localPos.y); // Only top verticles are moved down ones (one the feet stay in place)

                    float shadowLen = h / max(0.1 , aLightPos.z); // To remember rect.w is rect.h
                    vec2 shadowOffset = dirNorm * shadowLen * isTop;

                    vec2 flatPos = vec2(x + localPos.x * w, y + h);

                    vec2 worldPos = flatPos + shadowOffset;


                    float ndcX = (worldPos.x / uVievPort.x) * 2.0 - 1.0;
                    float ndcY = 1.0 - (worldPos.y / uVievPort.y) * 2.0;
   

                    gl_Position = vec4(ndcX, ndcY, 0.0, 1.0);

                    oVecOne = aVecOne / 255.0; // Color
                    oVecTwo.xy = uvs[gl_VertexID % 6]; // UV
                    break;
                }
            }
        }
        )glsl";

        constexpr const char* fragmentStr = R"glsl(
        #version 330 core

        out vec4 FragColor;

        in vec4 oVecOne;
        in vec4 oVecTwo;
        in vec2 oVecThree;
        flat in int oShaderId;

        uniform sampler2D texture1;
        uniform sampler2D texture2;

        float roundedBoxSDF(vec2 p, vec2 size, float r){
            float safeR = min(r, min(size.x, size.y) * 0.5);
            vec2 halfSize = size * 0.5;
            vec2 d = abs(p) - halfSize + safeR;
    
            return length(max(d, 0.0)) + min(max(d.x, d.y), 0.0) - safeR;
        }

        float boxSDF(vec2 p, vec2 size) {
            vec2 d = abs(p - size * 0.5) - (size * 0.5);
            return length(max(d, 0.0)) + min(max(d.x, d.y), 0.0);
        }

        float roundedBoxBorderSDF(vec2 p, vec2 size, float r){
            vec2 d = abs(p - size * 0.5) - (size * 0.5 - vec2(r));
            return length(max(d, 0.0)) + min(max(d.x, d.y), 0.0) - r; 
        }

        void main(){
            switch(oShaderId){
                case 0:{ // Render Rect
                    FragColor = oVecOne;
                    break;
                }
                case 1:{ // Render Rect EX
                    FragColor = oVecOne;
                    break;
                }
                case 2:{ // Render Copy
                    FragColor = texture(texture1,oVecOne.xy);
                    FragColor.a *= oVecOne.z;
                    break;
                }
                case 3:{ // Render Copy Part 
                    FragColor = texture(texture1,oVecOne.xy);
                    FragColor.a *= oVecOne.z;
                    break;
                }
                case 4:{ // Render Copy Ex
                    FragColor = texture(texture1,oVecOne.xy);
                    FragColor.a *= oVecOne.z;
                    break;
                }
                case 5:{ // Render Copy Circle
                    vec2 center = vec2(0.5, 0.5);
                    float dist = distance(oVecOne.xy, center);
                    if (dist > oVecOne.z)
                        discard;

                    vec4 texColor = texture(texture1, oVecOne.xy);
                    FragColor = vec4(texColor.rgb, texColor.a * oVecOne.w);
                    break;
                }

                case 6:{ // Render  Circle
                    vec2 center = vec2(0.5, 0.5);
                    float dist = distance(oVecTwo.xy, center);
                    if (dist > oVecTwo.z)
                        discard;

                    FragColor = vec4(oVecOne);
                    break;
                }

                case 7:{ // Render  Rounded Rect 
                    vec2 pX = oVecTwo.xy * oVecTwo.zw - oVecTwo.zw * 0.5;

                    float d = roundedBoxSDF(pX, oVecTwo.zw, oVecThree.x); 

                    float alpha = 1.0 - smoothstep(-1.0, 1.0, d);

                    if (alpha <= 0.001) discard;

                    FragColor = vec4(oVecOne.rgb, oVecOne.a * alpha);
                    break;
                }
                case 8:{ // Render Copy  Rounded Rect 
                    vec2 pX = oVecOne.xy * oVecOne.zw - oVecOne.zw * 0.5;
                    float d = roundedBoxSDF(pX, oVecOne.zw, oVecTwo.y); 

                    float alpha = 1.0 - smoothstep(-1.0, 1.0, d);

                    if (alpha <= 0.001) discard;
            
                    vec4 texcolor = texture(texture1,oVecOne.xy);
	                texcolor.a *= oVecTwo.x * alpha;

	                FragColor = texcolor;
                    break;
                }
                case 9:{ // Render Copy Filtered
	                vec4 texcolor = texture(texture1,oVecOne.xy);
	                texcolor *= oVecTwo; 
	                FragColor = texcolor;
                    break;
                }
                case 10:{ // Render Border
                    vec2 pX = oVecOne.xy * oVecOne.zw;
    
                    float d = boxSDF(pX, oVecOne.zw);
                    float width = oVecThree.x;

                    float finalAlpha = smoothstep(-width - 1.0, -width, d);

                    if (finalAlpha <= 0.001) discard;

                    FragColor = vec4(oVecTwo.rgb, oVecTwo.a * finalAlpha);
                    break;
                }
                case 11:{ // Render Rounded Border
                    vec2 pPX = oVecOne.xy *  oVecOne.zw;
                    float width = oVecThree.x;
                    float d = roundedBoxBorderSDF(pPX, oVecOne.zw, oVecThree.y); // 8.0 is the size of a curve if nedded the change uniform is requied

                    float alphaOuter = 1.0 - smoothstep(0.0, 1.0, d);

                    float alphaInner = 1.0 - smoothstep(0.0, 1.0, d + width);

                    float finalAlpha = alphaOuter - alphaInner;

                    finalAlpha = clamp(finalAlpha, 0.0, 1.0);

                    if (finalAlpha <= 0.001) discard;

                    FragColor = vec4(oVecTwo.rgb, oVecTwo.a * finalAlpha);
                    break;
                }
                case 12:{ // Render Masked
	                vec4 texcolor = texture(texture1,oVecOne.xy);
	                vec4 texcolor2 = texture(texture2,oVecOne.zw);
	                texcolor.a *= oVecTwo.x;
	                FragColor = vec4(texcolor.r * texcolor2.r, texcolor.g * texcolor2.g, 
		                texcolor.b * texcolor2.b, texcolor.a);
                    break;
                }
                case 13:{ // Render Double Masked
	                vec4 texcolor = texture(texture1,oVecOne.xy);
	                vec4 texcolor2 = texture(texture2,oVecOne.zw);
	                texcolor.a *= oVecTwo.x;
	                FragColor = vec4(texcolor.r * texcolor2.r, texcolor.g * texcolor2.g, 
		                texcolor.b * texcolor2.b, texcolor.a);
                    break;
                }
                case 14:{ // Render Shape
	                vec4 texColor = texture(texture1,oVecOne.xy);
                    vec4 finalColor = oVecTwo;
                    finalColor.a = texColor.a * oVecTwo.a;
	                FragColor = finalColor;
                    break;
                }
                case 15:{ // Render Shadow
	                vec4 texColor = texture(texture1,oVecTwo.xy);
                    vec4 finalColor = oVecOne;
                    finalColor.a = texColor.a * oVecOne.a;
	                FragColor = finalColor;
                    break;
                }
            }
        }
        )glsl";

        CreateProgramStr("RenderUPR", vertexStr, fragmentStr);
    }
}