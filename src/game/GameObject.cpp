#include "GameObject.h"

using namespace engine::math;

GameObject::GameObject()
{
	mSprite = nullptr;
	transform.position = Vector2::zero();
	transform.scale = Vector2::one();
	transform.rotationAngle = 0;
}
//Update gameObject
void GameObject::update()
{

}