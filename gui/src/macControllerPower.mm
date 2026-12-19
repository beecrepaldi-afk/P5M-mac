// SPDX-License-Identifier: LicenseRef-AGPL-3.0-only-OpenSSL

#include "macControllerPower.h"

#import <Foundation/Foundation.h>
#import <IOBluetooth/IOBluetooth.h>
#include <IOKit/hid/IOHIDManager.h>
#include <IOKit/hid/IOHIDKeys.h>

#include <QLoggingCategory>
#include <vector>

Q_DECLARE_LOGGING_CATEGORY(chiakiGui)

static bool isBluetoothTransport(IOHIDDeviceRef dev)
{
	CFTypeRef t = IOHIDDeviceGetProperty(dev, CFSTR(kIOHIDTransportKey));
	return t && CFGetTypeID(t) == CFStringGetTypeID()
		&& CFStringFind((CFStringRef)t, CFSTR("Bluetooth"), kCFCompareCaseInsensitive).location != kCFNotFound;
}

int macTurnOffBluetoothControllers()
{
	int count = 0;
	@autoreleasepool {
		IOHIDManagerRef manager = IOHIDManagerCreate(kCFAllocatorDefault, kIOHIDOptionsTypeNone);
		if(!manager)
			return 0;
		NSArray *matching = @[
			@{ @kIOHIDVendorIDKey: @0x054C, @kIOHIDProductIDKey: @0x0CE6 }, // DualSense
			@{ @kIOHIDVendorIDKey: @0x054C, @kIOHIDProductIDKey: @0x0DF2 }, // DualSense Edge
		];
		IOHIDManagerSetDeviceMatchingMultiple(manager, (__bridge CFArrayRef)matching);
		CFSetRef set = IOHIDManagerCopyDevices(manager);
		if(set)
		{
			std::vector<IOHIDDeviceRef> devices(static_cast<size_t>(CFSetGetCount(set)));
			CFSetGetValues(set, (const void **)devices.data());
			for(IOHIDDeviceRef dev : devices)
			{
				if(!isBluetoothTransport(dev))
					continue;
				// Over Bluetooth the HID serial number is the controller's address.
				CFTypeRef serial = IOHIDDeviceGetProperty(dev, CFSTR(kIOHIDSerialNumberKey));
				if(!serial || CFGetTypeID(serial) != CFStringGetTypeID())
					continue;
				NSString *address = [(__bridge NSString *)serial stringByReplacingOccurrencesOfString:@":" withString:@"-"];
				IOBluetoothDevice *bt = [IOBluetoothDevice deviceWithAddressString:address];
				if(!bt || !bt.isConnected)
					continue;
				IOReturn r = [bt closeConnection];
				if(r == kIOReturnSuccess)
					count++;
				else
					qCWarning(chiakiGui) << "Could not turn off a DualSense over Bluetooth:" << Qt::hex << r;
			}
			CFRelease(set);
		}
		CFRelease(manager);
	}
	qCInfo(chiakiGui) << "Turned off" << count << "DualSense controller(s) over Bluetooth after a minute unused";
	return count;
}
