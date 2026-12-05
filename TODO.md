# Input System
- The keyboard autorepeat (when keeping a key pressed) has a very low frequency compared to a typical game FPS. One necessarily needs to keep the input until the effective update (id est : if a key is not released after being pressed, it should not be released by default when no event is received).

# Data structures
- Optimized hash table
- V-Partitions (see the Nanite article)
- Bounding volume hierarchy within scenes graph
- Optimizing bits set representation with *y-fast-tries*

# Files
Files formats to read:
- JSON => needed for configuration files, parameters, etc...
- OBJ => needed for basic mesh testing
- TTF or OTF => font families

# Vulkan
**Features to upgrade:**
- GraphicsPipeline to module by layers, to get more flexible and manipulate more easily rendering components
- Buffers and memory layout:
	- In buffers copy, wait using fences allows to parallelize fills
	- Needs to create a custom memory allocator to use only once vkAllocateMemory and uses offsets to simulate multiple allocations
	- store multiple buffers in one using offsets to be more cache-friendly
	- Si certains blocs mémoires ne sont pas utilisés pour les opérations de rendu et sont *refreshed*, les réutiliser permet aussi d'être cache-friendly et donc d'aller plus vite (connu sous le nom d'*aliasing*)
	- add index buffering 
- Graphics Pipeline :
	- Add JSON building files to configure pipeline (shaders, parameters, ...)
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

# Application architecture 
- Parallelize independents components systems

<!-- # Signal System (?) --> <!---->
<!-- Ajouter un système de communication par signal à l'intérieur d'une application. Cela simplifiera grandement la programmation des entités et le design -->
<!---->
<!-- Deux types de signaux : -->
<!-- - Signaux synchrones -->
<!-- - Signaux asynchrones -->
<!---->
<!-- Asynchrones : plus simple. Les signaux sont traités dès que possible et on n'a pas de préoccupation d'ordonnancement. -->
<!---->
<!-- Synchrones : Paquets sous forme de file. -->
<!---->
<!-- Par ailleurs, les entités doivent pouvoir faire efficacement la distinction entre un signal qui leur est destiné ou un signal qui ne l'est pas. Si on  a un paquet de $n$ signaux à traiter, il faut pour une entité fixée pouvoir sélectionner tous les $k$ signaux dont il existe une fonction pour les traiter. Idée : table de hachage des $n$ signaux selon leur identifiant -->
