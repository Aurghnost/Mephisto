# Entity Components System (ECS)
- Parallelize independents components systems
- scene graph
- find a way to allow any count of archetypes/of components
- differentiate between components with no data and components with data, to allow more components count
- events observers
- add conditions to queries and ability to specify the query cache data structure for optimization

# Data structures
- Optimized hash table to replace std::unordered_map
- V-Partitions (see the Nanite article)
- Bounding volume hierarchy within scenes graph
- TO TEST AND BENCHMARK : optimizing bits set representation with *y-fast-tries*

# Files
Files formats to read:
- OBJ => needed for basic mesh testing
- TTF or OTF => font families

# Vulkan
**Features to upgrade:**
- GraphicsPipeline to module by layers, to get more flexible and manipulate more easily rendering components
- Buffers and memory layout:
	- In buffers copy, wait using fences allows to parallelize fills
	- Needs to create a custom memory allocator to use only once vkAllocateMemory and uses offsets to simulate multiple allocations
	- store multiple buffers in one using offsets to be more cache-friendly
	- *aliasing* : if some memory blocks aren't used for rendering operations *and* are refreshed, it should be possible to reuse them
- Graphics Pipeline :
	- Add building files to configure pipeline (shaders, parameters, ...)
	- **Minimizing** pipelines count 
- Context :
	- Context configuration file
- Cmd transfers:
	- add a transfer queue instead of using the graphics queue to do everything (most hardware has at least 16 queues, queues are read in parallel). Note : commands buffers on different queues are independents except if synchronized with a VkSemaphore

**Everything to be done:**
- Uniform Buffers
- Texture mapping
- Depth buffering
- Mipmaps
- Multisampling
- Stencil buffering
- Loading models
- Geometric Instancing
