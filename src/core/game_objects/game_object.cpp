#include "proc_world/core/game_objects/game_object.h"

#include "proc_world/core/game_objects/component.h" // Needed to resolve forward declaration

using namespace proc_world;
using namespace proc_world::game_objects;

GameObject::GameObject(std::string_view name) : name(name) {}
