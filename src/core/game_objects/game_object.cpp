#include "wgj_2026/core/game_objects/game_object.h"

#include "wgj_2026/core/game_objects/component.h" // Needed to resolve forward declaration

using namespace wgj_2026;
using namespace wgj_2026::game_objects;

GameObject::GameObject(std::string_view name) : name(name) {}
