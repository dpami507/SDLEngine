#pragma once
#include "Sprite.h"
#include "Tracked.h"
#include "Transform.h"

class GameObject : public engine::memory::Tracked
{
public:
	engine::graphics::Sprite* sprite() { return mSprite; }
	void setSprite(engine::graphics::Sprite* sprite) { mSprite = sprite; }

	void update();

	Transform transform;
private:
	friend class GameObjectManager;

	engine::graphics::Sprite* mSprite;

	GameObject();
	~GameObject() = default;
};