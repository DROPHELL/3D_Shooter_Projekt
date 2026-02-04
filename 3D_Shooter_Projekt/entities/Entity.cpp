#include "Entity.h"

Entity::Entity() {
    transform.position = glm::vec3(0.0f);
    transform.rotation = glm::vec3(0.0f);
    transform.scale = glm::vec3(1.0f);
}

void Entity::SetPosition(const glm::vec3& pos) {
    transform.position = pos;
}

void Entity::SetRotation(const glm::vec3& rot) {
    transform.rotation = rot;
}

void Entity::SetScale(const glm::vec3& scl) {
    transform.scale = scl;
}

glm::vec3 Entity::GetPosition() const {
    return transform.position;
}

glm::vec3 Entity::GetRotation() const {
    return transform.rotation;
}

glm::vec3 Entity::GetScale() const {
    return transform.scale;
}

glm::mat4 Entity::GetModelMatrix() const {
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, transform.position);

    model = glm::rotate(model, transform.rotation.x, glm::vec3(1.0f, 0.0f, 0.0f));
    model = glm::rotate(model, transform.rotation.y, glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::rotate(model, transform.rotation.z, glm::vec3(0.0f, 0.0f, 1.0f));

    model = glm::scale(model, transform.scale);

    return model;
}