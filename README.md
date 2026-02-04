# Untitled Game

Procedural world test in C++.

## Class Diagram

```mermaid
classDiagram
    class Material {
        +utils::Handle<Shader> shader
        +std::vector<utils::Handle<graphics::Texture>> textures
        +std::unordered_map<std::string, MaterialValue> uniformValues
    }

    class Mesh {
        -bool indexed
        -uint32_t vao
        -uint32_t vbo
        -uint32_t ebo
        -size_t floatsPerVertex
        -size_t vertexCount
        -std::vector<float> vertexData
        -std::vector<VertexAttribute> vertexAttributes
        -std::vector<unsigned int> indices
        +draw() Result<void>
        +addVertexAttribute(std::string_view name, size_t size) Result<void>
    }

    class Shader {
        +uint32_t programId
        +std::string name
        +bind() Result<void>
        +hasUniform(std::string_view name) Result<bool>
        +setUniform(std::string_view name, int value) Result<void>
        +setUniform(std::string_view name, float value) Result<void>
        +setUniform(std::string_view name, const glm::vec2& vector) Result<void>
        +setUniform(std::string_view name, const glm::vec3& vector) Result<void>
        +setUniform(std::string_view name, const glm::vec4& vector) Result<void>
        +setUniform(std::string_view name, const glm::mat4& matrix) Result<void>
        +setUniform(std::string_view name, bool value) Result<void>
        +setTexture(uint8_t unit, std::string_view name, uint32_t id) Result<void>
        +setUniformVec3Array(std::string_view name, const std::vector<glm::vec3>& vectors) Result<void>
    }

    class Texture {
        +uint32_t id
        +uint8_t channels
        +std::pair<uint32_t, uint32_t> size
        +std::string name
        +TextureType type
    }

    class Scene {
        -std::vector<std::unique_ptr<GameObject>> gameObjects
        -std::optional<size_t> activeCameraIndex
        -std::vector<size_t> cameras
        -std::vector<size_t> lights
        +getGameObject(size_t index) Result<GameObject*>
        +addGameObject(GameObject&& gameObject) Result<size_t>
        +getActiveCamera() Result<GameObject*>
        +setActiveCamera(size_t cameraIndex) Result<void>
        +getGameObjectsWithComponent() std::vector<GameObject*>
    }

    class GameObject {
        +Transform transform
        +std::string name
        -std::vector<std::unique_ptr<Component>> components
        -bool componentsLocked
        +getComponent() T*
        +addComponent(Args&&... args) Result<void>
        +lockComponents() void
        +areComponentsLocked() bool
    }

    class Transform {
        +glm::vec3 position
        +glm::quat rotation
        +glm::vec3 scale
        +getModelMatrix() glm::mat4
        +forward() glm::vec3
        +right() glm::vec3
        +up() glm::vec3
    }

    class Component {
        <<interface>>
        +destructor()
    }

    class MeshRenderer {
        +std::vector<utils::Handle<graphics::Mesh>> meshes
        +utils::Handle<graphics::Material> material
        +addMesh(const utils::Handle<graphics::Mesh>& meshHandle) void
    }

    class Camera {
        +float fov
        +float aspectRatio
        +float nearPlane
        +float farPlane
        +getProjectionMatrix() glm::mat4
        +getViewMatrix(const Transform& transform) glm::mat4
    }

    class Light {
        +glm::vec3 color
        +float intensity
    }

    Component <|-- MeshRenderer
    Component <|-- Camera
    Component <|-- Light
```
