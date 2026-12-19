#pragma once

#include "core/span.h"
#include "engine/lumix.h"   // u32, i32, ...
#include "engine/plugin.h"  // ISystem

namespace physx {
struct PxControllerManager;
class PxCooking;
class PxPhysics;
} // namespace physx

namespace Lumix {

// forward declarations must live at namespace scope,
// not inside a template-argument list
struct Vec3;
struct IOutputStream;

struct CollisionLayers {
	enum { MAX_LAYERS = 32, MAX_NAME_LENGTH = 30 };

	// one bit per layer => the mask type must be at least MAX_LAYERS bits wide
	static_assert(sizeof(u32) * 8 >= MAX_LAYERS, "collision filter mask too narrow");

	u32 filter[MAX_LAYERS] = {};
	char names[MAX_LAYERS][MAX_NAME_LENGTH] = {};
	u32 count = 0;
};

struct PhysicsSystem : ISystem {
	const char* getName() const override { return "physics"; }

	virtual physx::PxPhysics* getPhysics() = 0;
	virtual physx::PxCooking* getCooking() = 0;

	virtual CollisionLayers& getCollisionLayers() = 0;
	virtual const CollisionLayers& getCollisionLayers() const = 0;

	virtual const char* getCollisionLayerName(u32 index) const = 0;
	virtual void setCollisionLayerName(u32 index, const char* name) = 0;

	virtual bool canLayersCollide(u32 layer1, u32 layer2) const = 0;
	virtual void setLayersCanCollide(u32 layer1, u32 layer2, bool can_collide) = 0;

	virtual u32 getCollisionLayersCount() const = 0;
	virtual void addCollisionLayer() = 0;
	virtual void removeCollisionLayer() = 0;

	virtual bool cookTriMesh(Span<const Vec3> verts, Span<const u32> indices, IOutputStream& blob) = 0;
	virtual bool cookConvex(Span<const Vec3> verts, IOutputStream& blob) = 0;
};

} // namespace Lumix
