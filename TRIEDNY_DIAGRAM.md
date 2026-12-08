# Triedny diagram

```mermaid
classDiagram
    class Application {
        GLFWwindow* window
        vector~Scene~ scenes
        int activeScene
        CompositeTransformation* triangleTransformation
        run()
        handleKey(key, action)
    }
    class Scene {
        vector~DrawableObject~ objects
        add(object)
        draw(time)
    }
    class DrawableObject {
        Model* model
        ShaderProgram* shader
        mat4 modelMatrix
        Transformation* transformation
        vec3 position
        float scale
        float rotation
        vec3 color
        bool vertexColors
        draw(time)
    }
    class Model {
        GLuint VAO
        GLuint VBO
        int vertexCount
        draw()
    }
    class ShaderProgram {
        GLuint program
        createShaderFromFile(type, file)
        getUniformLocation(name)
        use()
        setUniform(name, float)
        setUniform(name, int)
        setUniform(name, vec3)
        setUniform(name, mat4)
    }
    class Transformation {
        getMatrix(time)
    }
    class Translation {
        vec3 position
        getMatrix(time)
    }
    class Rotation {
        float angle
        vec3 axis
        float speed
        getMatrix(time)
    }
    class Scale {
        vec3 size
        getMatrix(time)
    }
    class CompositeTransformation {
        vector~Transformation*~ transformations
        add(transformation)
        getMatrix(time)
    }
    Application "1" *-- "5" Scene
    Scene "1" *-- "1..*" DrawableObject
    DrawableObject "0..*" --> "1" Model : používa
    DrawableObject "0..*" --> "1" ShaderProgram : používa
    DrawableObject --> Transformation : používa
    Transformation <|-- Translation
    Transformation <|-- Rotation
    Transformation <|-- Scale
    Transformation <|-- CompositeTransformation
    CompositeTransformation --> "0..*" Transformation : skladá
```

`Application` vytvára zdieľané modely, shader a priradené transformácie v `run()`. `Scene` uchováva konkrétne objekty. Každý objekt skladá posun, mierku, uhol a prípadnú priradenú transformáciu do modelovej matice. Kompozit na svoje transformácie iba odkazuje.
