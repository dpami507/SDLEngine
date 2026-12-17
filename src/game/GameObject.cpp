#include "GameObject.h"

using namespace engine::math;

GameObject::GameObject()
{
	mSprite = nullptr;
	transform.position = Vector2::zero();
	transform.rotationAngle = 0;
}
//Update gameObject
void GameObject::update()
{

}