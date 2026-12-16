// player.h
#ifndef PLAYER_H
#define PLAYER_H

#include "entity.h"

enum class Facing {
    Down,
    Up,
    Left,
    Right
};

class Player : public Entity {
    SFW_OBJECT(Player, Entity)
public:

    Player();
    ~Player();

    void Init(Vector2 position, Vector2 size, float speed);
    void SetMoveDirection(Vector2 dir);
    void Update(float dt) override;
    Facing facing = Facing::Down;
    float anim_timer = 0.0f;
    int anim_frame = 0;
    int anim_step = 0;

private:
    Vector2 velocity{0.0f, 0.0f};
    float speed = 200.0f;
};

#endif