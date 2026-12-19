// SPDX-License-Identifier: LicenseRef-AGPL-3.0-only-OpenSSL
#pragma once

// P5M: ends the Bluetooth link of every DualSense / DualSense Edge, which
// turns the controller off (the PS5 turns controllers off the same way).
// USB controllers are left alone. Returns how many were disconnected.
int macTurnOffBluetoothControllers();
