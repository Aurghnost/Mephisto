#include "mephisto/gpu/vulkan/graphicspipeline.hpp"

#include <chrono>
using namespace mephisto;

using namespace vulkan;

std::vector<char> read_file(const std::string& filename) {
	std::ifstream file(filename, std::ios::ate | std::ios::binary);
	if (!file.is_open()) {
		throw std::runtime_error("Failed to open file !");
	}

	size_t file_size = (size_t)file.tellg();
	std::vector<char> buffer(file_size);
	file.seekg(0);
	file.read(buffer.data(), file_size);
	file.close();
	return buffer;
}
void GraphicsPipeline::create_descriptor_set_layout() {
	VkDescriptorSetLayoutBinding samplerLayoutBinding{};
	samplerLayoutBinding.binding = 1;
	samplerLayoutBinding.descriptorCount = 1;
	samplerLayoutBinding.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
	samplerLayoutBinding.pImmutableSamplers = nullptr;
	samplerLayoutBinding.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;

	VkDescriptorSetLayoutBinding uboLayoutBinding{};
	uboLayoutBinding.binding = 0;
	uboLayoutBinding.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
	uboLayoutBinding.descriptorCount = 1;
	uboLayoutBinding.stageFlags = VK_SHADER_STAGE_VERTEX_BIT;
	uboLayoutBinding.pImmutableSamplers = nullptr;

	std::array<VkDescriptorSetLayoutBinding, 2> bindings = {uboLayoutBinding, samplerLayoutBinding};

	VkDescriptorSetLayoutCreateInfo layoutInfo{};
	layoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;

	layoutInfo.bindingCount = static_cast<uint32_t>(bindings.size());
	layoutInfo.pBindings = bindings.data();
	if (vkCreateDescriptorSetLayout(_context.logical_device(), &layoutInfo, nullptr,
									&_descriptor_set_layout) != VK_SUCCESS) {
		throw std::runtime_error("failed to create descriptor set layout!");
	}
}

void GraphicsPipeline::create_descriptor_pool() {
	std::array<VkDescriptorPoolSize, 2> pools_sizes{};
	pools_sizes[0].type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
	pools_sizes[0].descriptorCount = static_cast<uint32_t>(MAX_FRAMES_IN_FLIGHT);
	pools_sizes[1].type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
	pools_sizes[1].descriptorCount = static_cast<uint32_t>(MAX_FRAMES_IN_FLIGHT);

	VkDescriptorPoolCreateInfo poolInfo{};
	poolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
	poolInfo.poolSizeCount = static_cast<uint32_t>(pools_sizes.size());
	poolInfo.pPoolSizes = pools_sizes.data();
	poolInfo.maxSets = static_cast<uint32_t>(MAX_FRAMES_IN_FLIGHT);

	if (vkCreateDescriptorPool(_context.logical_device(), &poolInfo, nullptr, &_descriptor_pool) !=
		VK_SUCCESS) {
		throw std::runtime_error("Failed to create Descriptor Pool.");
	}
}

void GraphicsPipeline::create_descriptor_sets() {
	std::vector<VkDescriptorSetLayout> layouts(MAX_FRAMES_IN_FLIGHT, _descriptor_set_layout);

	VkDescriptorSetAllocateInfo allocInfo{};
	allocInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
	allocInfo.descriptorPool = _descriptor_pool;
	allocInfo.descriptorSetCount = static_cast<uint32_t>(MAX_FRAMES_IN_FLIGHT);
	allocInfo.pSetLayouts = layouts.data();

	if (vkAllocateDescriptorSets(_context.logical_device(), &allocInfo, _descriptors_set.data()) !=
		VK_SUCCESS) {
		throw std::runtime_error("Failed to create descriptors set.");
	}

	update_descriptor_sets();
}

void GraphicsPipeline::update_descriptor_sets() {
	for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
		VkDescriptorBufferInfo bufferInfo{};
		bufferInfo.buffer = _uniform_buffers.data()[i].buffer();
		bufferInfo.offset = 0;
		bufferInfo.range = VK_WHOLE_SIZE;  // or sizeof(UniformBufferObject)

		VkDescriptorImageInfo imageInfo{};
		imageInfo.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
		imageInfo.imageView = _texture_view;
		imageInfo.sampler = _texture_sampler;

		std::array<VkWriteDescriptorSet, 2> descriptor_writes{};
		descriptor_writes[0].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
		descriptor_writes[0].dstSet = _descriptors_set[i];
		descriptor_writes[0].dstBinding = 0;
		descriptor_writes[0].dstArrayElement = 0;
		descriptor_writes[0].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
		descriptor_writes[0].descriptorCount = 1;

		descriptor_writes[0].pBufferInfo = &bufferInfo;
		descriptor_writes[0].pImageInfo = nullptr;		  // Optional
		descriptor_writes[0].pTexelBufferView = nullptr;  // Optional

		descriptor_writes[1].sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
		descriptor_writes[1].dstSet = _descriptors_set[i];
		descriptor_writes[1].dstBinding = 1;
		descriptor_writes[1].dstArrayElement = 0;
		descriptor_writes[1].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
		descriptor_writes[1].descriptorCount = 1;

		descriptor_writes[1].pBufferInfo = nullptr;
		descriptor_writes[1].pImageInfo = &imageInfo;
		descriptor_writes[1].pTexelBufferView = nullptr;

		uint32_t descriptor_writes_size = static_cast<uint32_t>(descriptor_writes.size());

		vkUpdateDescriptorSets(_context.logical_device(), descriptor_writes_size,
							   descriptor_writes.data(), 0, nullptr);
	}
}

void GraphicsPipeline::create_pipeline_layout() {
	VkPushConstantRange range_vertex = {};
	range_vertex.stageFlags = VK_SHADER_STAGE_VERTEX_BIT;
	range_vertex.offset = 0;
	range_vertex.size = 128;  // 2 * %m4float (mat4)

	VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
	pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
	pipelineLayoutInfo.setLayoutCount = 1;					   // Optional
	pipelineLayoutInfo.pSetLayouts = &_descriptor_set_layout;  // Optional
	pipelineLayoutInfo.pushConstantRangeCount = 1;			   // Optional
	pipelineLayoutInfo.pPushConstantRanges = &range_vertex;	   // Optional

	if (vkCreatePipelineLayout(_context.logical_device(), &pipelineLayoutInfo, nullptr,
							   &_pipeline_layout) != VK_SUCCESS) {
		throw std::runtime_error("Failed to create pipeline layout!");
	}
}

void GraphicsPipeline::create_pipeline(std::vector<char> vert_shader_code,
									   std::vector<char> frag_shader_code) {
	VkShaderModule vert_shader_module = create_shader_module(vert_shader_code);
	VkShaderModule frag_shader_module = create_shader_module(frag_shader_code);

	VkPipelineShaderStageCreateInfo vert_shader_stage_info{};
	vert_shader_stage_info.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
	vert_shader_stage_info.stage = VK_SHADER_STAGE_VERTEX_BIT;
	vert_shader_stage_info.module = vert_shader_module;
	vert_shader_stage_info.pName = "main";
	vert_shader_stage_info.pSpecializationInfo =
		nullptr;  // permet de définir des constantes dans un shader, pour éviter de le faire
				  // directement dedans et permettre les optis du genre suppression des "if"

	VkPipelineShaderStageCreateInfo frag_shader_stage_info{};
	frag_shader_stage_info.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
	frag_shader_stage_info.stage = VK_SHADER_STAGE_FRAGMENT_BIT;
	frag_shader_stage_info.module = frag_shader_module;
	frag_shader_stage_info.pName = "main";
	frag_shader_stage_info.pSpecializationInfo =
		nullptr;  // permet de définir des constantes dans un shader, pour éviter de le faire
				  // directement dedans et permettre les optis du genre suppression des "if"

	VkPipelineShaderStageCreateInfo shader_stages[] = {vert_shader_stage_info,
													   frag_shader_stage_info};

	std::vector<VkDynamicState> dynamic_states = {VK_DYNAMIC_STATE_VIEWPORT,
												  VK_DYNAMIC_STATE_SCISSOR};

	VkPipelineDynamicStateCreateInfo dynamic_state{};
	dynamic_state.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
	dynamic_state.dynamicStateCount = static_cast<uint32_t>(dynamic_states.size());
	dynamic_state.pDynamicStates = dynamic_states.data();

	auto bindingDescription = Vertex::get_binding_description();
	auto attributeDescriptions = Vertex::get_attribute_descriptions();

	VkPipelineVertexInputStateCreateInfo vertexInputInfo{};
	vertexInputInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
	vertexInputInfo.vertexBindingDescriptionCount = 1;
	vertexInputInfo.pVertexBindingDescriptions = &bindingDescription;  // Optional
	vertexInputInfo.vertexAttributeDescriptionCount = attributeDescriptions.size();
	vertexInputInfo.pVertexAttributeDescriptions = attributeDescriptions.data();  // Optional

	VkPipelineInputAssemblyStateCreateInfo input_assembly{};
	input_assembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
	input_assembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
	input_assembly.primitiveRestartEnable = VK_FALSE;

	VkPipelineViewportStateCreateInfo viewport_state{};
	viewport_state.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
	viewport_state.viewportCount = 1;
	viewport_state.scissorCount = 1;

	VkPipelineRasterizationStateCreateInfo rasterizer{};
	rasterizer.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
	rasterizer.depthClampEnable = VK_FALSE;
	rasterizer.rasterizerDiscardEnable = VK_FALSE;
	rasterizer.polygonMode = VK_POLYGON_MODE_FILL;
	rasterizer.lineWidth = 1.0f;
	rasterizer.cullMode = VK_CULL_MODE_BACK_BIT;
	rasterizer.frontFace = VK_FRONT_FACE_CLOCKWISE;
	rasterizer.depthBiasEnable = VK_FALSE;
	rasterizer.depthBiasConstantFactor = 0.0f;	// Optional
	rasterizer.depthBiasClamp = 0.0f;			// Optional
	rasterizer.depthBiasSlopeFactor = 0.0f;		// Optional

	VkPipelineMultisampleStateCreateInfo multisampling{};
	multisampling.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
	multisampling.sampleShadingEnable = VK_FALSE;
	multisampling.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
	multisampling.minSampleShading = 1.0f;			 // Optional
	multisampling.pSampleMask = nullptr;			 // Optional
	multisampling.alphaToCoverageEnable = VK_FALSE;	 // Optional
	multisampling.alphaToOneEnable = VK_FALSE;		 // Optional

	// Color blending
	VkPipelineColorBlendAttachmentState colorBlendAttachment{};
	colorBlendAttachment.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT |
										  VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
	colorBlendAttachment.blendEnable = VK_FALSE;
	colorBlendAttachment.srcColorBlendFactor = VK_BLEND_FACTOR_ONE;	  // Optional
	colorBlendAttachment.dstColorBlendFactor = VK_BLEND_FACTOR_ZERO;  // Optional
	colorBlendAttachment.colorBlendOp = VK_BLEND_OP_ADD;			  // Optional
	colorBlendAttachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;	  // Optional
	colorBlendAttachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;  // Optional
	colorBlendAttachment.alphaBlendOp = VK_BLEND_OP_ADD;			  // Optional
																	  //
	VkPipelineColorBlendStateCreateInfo colorBlending{};
	colorBlending.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
	colorBlending.logicOpEnable = VK_FALSE;
	colorBlending.logicOp = VK_LOGIC_OP_COPY;  // Optional
	colorBlending.attachmentCount = 1;
	colorBlending.pAttachments = &colorBlendAttachment;
	colorBlending.blendConstants[0] = 0.0f;	 // Optional
	colorBlending.blendConstants[1] = 0.0f;	 // Optional
	colorBlending.blendConstants[2] = 0.0f;	 // Optional
	colorBlending.blendConstants[3] = 0.0f;	 // Optional
	
	VkPipelineRenderingCreateInfo pipeline_rendering_info{};
	pipeline_rendering_info.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO;
	pipeline_rendering_info.colorAttachmentCount = 1;
	pipeline_rendering_info.pColorAttachmentFormats = &_format;

	VkGraphicsPipelineCreateInfo pipelineInfo{};
	pipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
	pipelineInfo.stageCount = 2;
	pipelineInfo.pStages = shader_stages;
	pipelineInfo.pVertexInputState = &vertexInputInfo;
	pipelineInfo.pInputAssemblyState = &input_assembly;
	pipelineInfo.pViewportState = &viewport_state;
	pipelineInfo.pRasterizationState = &rasterizer;
	pipelineInfo.pMultisampleState = &multisampling;
	pipelineInfo.pDepthStencilState = nullptr;	// Optional
	pipelineInfo.pColorBlendState = &colorBlending;
	pipelineInfo.pDynamicState = &dynamic_state;
	pipelineInfo.layout = _pipeline_layout;
	pipelineInfo.renderPass = nullptr; // _context.render_pass();
	pipelineInfo.subpass = 0;
	pipelineInfo.basePipelineHandle = VK_NULL_HANDLE;  // Optional
	pipelineInfo.basePipelineIndex = -1;			   // Optional
	pipelineInfo.pNext = &pipeline_rendering_info;

	if (vkCreateGraphicsPipelines(_context.logical_device(), VK_NULL_HANDLE, 1, &pipelineInfo,
								  nullptr, &_graphics_pipeline) != VK_SUCCESS) {
		throw std::runtime_error("Failed to create graphics pipeline !");
	}


	vkDestroyShaderModule(_context.logical_device(), frag_shader_module, nullptr);
	vkDestroyShaderModule(_context.logical_device(), vert_shader_module, nullptr);
}

void GraphicsPipeline::update_uniform_buffer(struct UniformBufferObject ubo) {
	for (unsigned frame = 0; frame < MAX_FRAMES_IN_FLIGHT; frame++) {
		memcpy(_uniform_buffers_mapped[frame], &ubo, sizeof(ubo));
	}
}

GraphicsPipeline::GraphicsPipeline(Context& context, VkFormat& format, const std::string& vert_filename,
								   const std::string& frag_filename)
	: _context(context),
		_format(format),
	  _uniform_buffers(create_uniform_buffers(std::make_index_sequence<MAX_FRAMES_IN_FLIGHT>{})) {
	create_descriptor_set_layout();
	create_pipeline_layout();

	std::vector<char> vert_shader_code = read_file(vert_filename);
	std::vector<char> frag_shader_code = read_file(frag_filename);
	create_pipeline(vert_shader_code, frag_shader_code);

	for (unsigned i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
		_uniform_buffers[i].maps_to(&_uniform_buffers_mapped[i]);
	}
	create_descriptor_pool();
	create_descriptor_sets();

	_texture_view = VK_NULL_HANDLE;
	create_image_sampler();
}

GraphicsPipeline::~GraphicsPipeline() {
	vkDestroySampler(_context.logical_device(), _texture_sampler, nullptr);
	vkDestroyImageView(_context.logical_device(), _texture_view, nullptr);

	vkDestroyDescriptorPool(_context.logical_device(), _descriptor_pool, nullptr);
	vkDestroyDescriptorSetLayout(_context.logical_device(), _descriptor_set_layout, nullptr);

	vkDestroyPipeline(_context.logical_device(), _graphics_pipeline, nullptr);
	vkDestroyPipelineLayout(_context.logical_device(), _pipeline_layout, nullptr);
}

VkShaderModule GraphicsPipeline::create_shader_module(const std::vector<char>& code) {
	VkShaderModuleCreateInfo create_info{};
	create_info.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
	create_info.codeSize = code.size();
	create_info.pCode = reinterpret_cast<const uint32_t*>(code.data());
	VkShaderModule shader_module;
	if (vkCreateShaderModule(_context.logical_device(), &create_info, nullptr, &shader_module) !=
		VK_SUCCESS) {
		throw std::runtime_error("Failed to create shader module !");
	}
	return shader_module;
}

void GraphicsPipeline::update_texture(Texture& texture) {
	if (_texture_view != VK_NULL_HANDLE) {
		vkDestroyImageView(_context.logical_device(), _texture_view, nullptr);
	}

	create_image_view(texture.image(), texture.format());

	update_descriptor_sets();
}

void GraphicsPipeline::create_image_view(VkImage image, VkFormat format) {
	VkImageViewCreateInfo viewInfo{};
	viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
	viewInfo.image = image;
	viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
	viewInfo.format = format;
	viewInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
	viewInfo.subresourceRange.baseMipLevel = 0;
	viewInfo.subresourceRange.levelCount = 1;
	viewInfo.subresourceRange.baseArrayLayer = 0;
	viewInfo.subresourceRange.layerCount = 1;

	if (vkCreateImageView(_context.logical_device(), &viewInfo, nullptr, &_texture_view) !=
		VK_SUCCESS) {
		throw std::runtime_error("failed to create texture image view!");
	}
}

void GraphicsPipeline::create_image_sampler() {
	VkSamplerCreateInfo samplerInfo{};
	samplerInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
	samplerInfo.magFilter = VK_FILTER_LINEAR;
	samplerInfo.minFilter = VK_FILTER_LINEAR;

	samplerInfo.addressModeU = VK_SAMPLER_ADDRESS_MODE_REPEAT;
	samplerInfo.addressModeV = VK_SAMPLER_ADDRESS_MODE_REPEAT;
	samplerInfo.addressModeW = VK_SAMPLER_ADDRESS_MODE_REPEAT;

	VkPhysicalDeviceProperties properties{};
	vkGetPhysicalDeviceProperties(_context.physical_device(), &properties);
	samplerInfo.anisotropyEnable = VK_TRUE;
	samplerInfo.maxAnisotropy = properties.limits.maxSamplerAnisotropy;

	samplerInfo.borderColor = VK_BORDER_COLOR_INT_OPAQUE_BLACK;
	samplerInfo.unnormalizedCoordinates = VK_FALSE;

	samplerInfo.compareEnable = VK_FALSE;
	samplerInfo.compareOp = VK_COMPARE_OP_ALWAYS;

	samplerInfo.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR;
	samplerInfo.mipLodBias = 0.0f;
	samplerInfo.minLod = 0.0f;
	samplerInfo.maxLod = 0.0f;

	if (vkCreateSampler(_context.logical_device(), &samplerInfo, nullptr, &_texture_sampler) !=
		VK_SUCCESS) {
		throw std::runtime_error("failed to create texture sampler!");
	}
}
