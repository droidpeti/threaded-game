#include "player.h"

Player::Player() {}
Player::~Player() {}

void Player::Init(Vector2 position, Vector2 size, float speed) {
    this->position = position;
    this->size = size;
    this->speed = speed;
    this->velocity = {0.0f, 0.0f};
    this->facing = Facing::Down;
    this->anim_timer = 0.0f;
    this->anim_step = 0;
    this->anim_frame = 0;
}

void Player::SetMoveDirection(Vector2 dir) {
    velocity = dir;
}

void Player::Update(float dt) {
    bool moving = velocity.length_squared() > 0.0001f;

    if (moving) {
        if (Math::abs(velocity.x) > Math::abs(velocity.y)) {
            facing = (velocity.x < 0.0f) ? Facing::Left : Facing::Right;
        } else {
            facing = (velocity.y < 0.0f) ? Facing::Up : Facing::Down;
        }

        Vector2 dir = velocity.normalized();
        position += speed * dir * dt;

        static const int walk_sequence[] = { 0, 1, 0, 2 };
        static const int sequence_length = sizeof(walk_sequence) / sizeof(walk_sequence[0]);

        const float frame_duration = 0.15f;
        anim_timer += dt;
        if (anim_timer >= frame_duration) {
            anim_timer -= frame_duration;
            anim_step = (anim_step + 1) % sequence_length;
            anim_frame = walk_sequence[anim_step];
        }
    } else {
        anim_timer = 0.0f;
        anim_step = 0;
        anim_frame = 0;
    }
}
