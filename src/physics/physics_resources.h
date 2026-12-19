#pragma once

#include "core/span.h"
#include "engine/resource.h"
#include "engine/resource_manager.h"

namespace physx {
class PxConvexMesh;
class PxMaterial;
class PxTriangleMesh;
} // namespace physx

namespace Lumix {

struct PhysicsSystem;

struct PhysicsMaterialManager final : ResourceManager {
	PhysicsMaterialManager(PhysicsSystem& system, IAllocator& allocator);
	~PhysicsMaterialManager() override;

	Resource* createResource(const Path& path) override;
	void destroyResource(Resource& resource) override;

	// order matches ctor/init-list order
	PhysicsSystem& system;
	IAllocator& allocator;
};

struct PhysicsMaterial final : Resource {
	struct Header {
		static constexpr u32 MAGIC = 0x5f504d41; // '_PMA'
		u32 magic = MAGIC;
		u32 version = 0;
	};
	static_assert(sizeof(Header) == 8, "PhysicsMaterial::Header layout changed");

	PhysicsMaterial(const Path& path, ResourceManager& resource_manager, PhysicsSystem& system, IAllocator& allocator);
	~PhysicsMaterial() override;

	ResourceType getType() const override { return TYPE; }
	static const ResourceType TYPE;

	physx::PxMaterial* material = nullptr;

private:
	void unload() override;
	bool load(Span<const u8> mem) override;

	PhysicsSystem& system;
};

struct PhysicsGeometry final : Resource {
	enum class Version : u32 {
		FIRST = 0,
		COOKED,
		COUNT // sentinel, not a real version
	};

	struct Header {
		static constexpr u32 MAGIC = 0x5f4c5046; // '_LPF'
		u32 magic = MAGIC;
		u32 version = static_cast<u32>(Version::FIRST);
		u32 convex = 0; // 1 = convex mesh, 0 = triangle mesh; u32 kept for file layout
	};
	static_assert(sizeof(Header) == 12, "PhysicsGeometry::Header layout changed");

	PhysicsGeometry(const Path& path, ResourceManager& resource_manager, PhysicsSystem& system, IAllocator& allocator);
	~PhysicsGeometry() override;

	ResourceType getType() const override { return TYPE; }
	static const ResourceType TYPE;

	// exactly one of these is non-null, depending on Header::convex
	physx::PxTriangleMesh* tri_mesh = nullptr;
	physx::PxConvexMesh* convex_mesh = nullptr;

private:
	void unload() override;
	bool load(Span<const u8> mem) override;

	PhysicsSystem& system;
};

} // namespace Lumix
