/*
 * pc-vulkan-probe: exits 0 when the Vulkan loader finds a GPU that runs Vulkan 1.1, what ANGLE and
 * Chromium ask for. pc-drivers.sh runs it at boot and takes the Vulkan features away without one.
 */
#include <stdint.h>

#include <vulkan/vulkan.h>

#define MAX_GPUS 8

static int has_vulkan_gpu(VkInstance instance)
{
	VkPhysicalDevice gpus[MAX_GPUS];
	uint32_t count = MAX_GPUS;
	VkResult result = vkEnumeratePhysicalDevices(instance, &count, gpus);
	if (result != VK_SUCCESS && result != VK_INCOMPLETE)
		return 0;
	for (uint32_t i = 0; i < count; i++) {
		VkPhysicalDeviceProperties properties;
		vkGetPhysicalDeviceProperties(gpus[i], &properties);
		if (properties.apiVersion >= VK_API_VERSION_1_1)
			return 1;
	}
	return 0;
}

int main(void)
{
	VkApplicationInfo app = {
		.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
		.pApplicationName = "pc-vulkan-probe",
		.apiVersion = VK_API_VERSION_1_1,
	};
	VkInstanceCreateInfo info = {
		.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
		.pApplicationInfo = &app,
	};
	VkInstance instance;
	if (vkCreateInstance(&info, NULL, &instance) != VK_SUCCESS)
		return 1;
	int found = has_vulkan_gpu(instance);
	vkDestroyInstance(instance, NULL);
	return found ? 0 : 1;
}
