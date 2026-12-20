// ShaderXdroid: makes the vkBasalt layer loadable by the Android Vulkan loader.
// Android looks for the plain Vulkan names below. vkBasalt only exports vkBasalt_* names.
#define VK_NO_PROTOTYPES
#include <cstring>
#include <vulkan/vulkan.h>
#include <vulkan/vk_layer.h>

#define SX_EXPORT extern "C" __attribute__((visibility("default")))
#define SX_LAYER_NAME "VK_LAYER_VKBASALT_post_processing"

extern "C" PFN_vkVoidFunction VKAPI_CALL vkBasalt_GetInstanceProcAddr(VkInstance instance, const char* pName);
extern "C" PFN_vkVoidFunction VKAPI_CALL vkBasalt_GetDeviceProcAddr(VkDevice device, const char* pName);

static VkResult sxLayerProps(uint32_t* pCount, VkLayerProperties* pProps)
{
    if (!pCount)
        return VK_INCOMPLETE;
    if (!pProps)
    {
        *pCount = 1;
        return VK_SUCCESS;
    }
    if (*pCount < 1)
        return VK_INCOMPLETE;
    std::memset(pProps, 0, sizeof(VkLayerProperties));
    std::strncpy(pProps->layerName, SX_LAYER_NAME, VK_MAX_EXTENSION_NAME_SIZE - 1);
    std::strncpy(pProps->description, "ShaderXdroid post processing layer", VK_MAX_DESCRIPTION_SIZE - 1);
    pProps->implementationVersion = 1;
    pProps->specVersion = VK_MAKE_VERSION(1, 2, 0);
    *pCount = 1;
    return VK_SUCCESS;
}

static VkResult sxNoExtensions(const char* pLayerName, uint32_t* pCount)
{
    if (pLayerName && std::strcmp(pLayerName, SX_LAYER_NAME) == 0)
    {
        if (pCount)
            *pCount = 0;
        return VK_SUCCESS;
    }
    return VK_ERROR_LAYER_NOT_PRESENT;
}

SX_EXPORT VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL vkGetInstanceProcAddr(VkInstance instance, const char* pName)
{
    return vkBasalt_GetInstanceProcAddr(instance, pName);
}

SX_EXPORT VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL vkGetDeviceProcAddr(VkDevice device, const char* pName)
{
    return vkBasalt_GetDeviceProcAddr(device, pName);
}

SX_EXPORT VKAPI_ATTR VkResult VKAPI_CALL vkEnumerateInstanceLayerProperties(uint32_t* pCount, VkLayerProperties* pProps)
{
    return sxLayerProps(pCount, pProps);
}

SX_EXPORT VKAPI_ATTR VkResult VKAPI_CALL vkEnumerateDeviceLayerProperties(VkPhysicalDevice, uint32_t* pCount, VkLayerProperties* pProps)
{
    return sxLayerProps(pCount, pProps);
}

SX_EXPORT VKAPI_ATTR VkResult VKAPI_CALL vkEnumerateInstanceExtensionProperties(const char* pLayerName, uint32_t* pCount, VkExtensionProperties*)
{
    return sxNoExtensions(pLayerName, pCount);
}

SX_EXPORT VKAPI_ATTR VkResult VKAPI_CALL vkEnumerateDeviceExtensionProperties(VkPhysicalDevice, const char* pLayerName, uint32_t* pCount, VkExtensionProperties*)
{
    return sxNoExtensions(pLayerName, pCount);
}
